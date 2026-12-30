// Functions of game/ai/combat/CombatThreatMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include <float.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <string.h>
#include <stdint.h>
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatObjectBase.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/Registrant.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/ScatterEntry.h"
#include "shared/NiRefObj.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/HandleManager.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/Point3.h"
#include "types/ScrapHeap.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatThreatMap.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "enums/BSContainer.h"

// @f4 0x1410a6260  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatThreatMap_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatThreatMap_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatThreatMap_lambda_3917b636_operator_call

// @f4 0x1410a62b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatThreatMap_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatThreatMap_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatThreatMap_lambda_4b841932_operator_call

// @f4 0x1410a6400  game/ai/combat/CombatThreatMap.cpp:165
namespace ns_CombatThreat_CheckCollision_CombatMathUtilities {
namespace CombatMathUtilities {
class GenericShape
{
public:
    GenericShape() : eType(0xFF) {}
    uint8_t pad0[2];
    uint8_t eType;
    uint8_t data[0xa0 - 3];
};
}

typedef bool (*ShapeCollideFn)(const CombatMathUtilities::GenericShape&, const CombatMathUtilities::GenericShape&);
extern ShapeCollideFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

class CombatThreat
{
public:
    bool CheckCollision(const CombatMathUtilities::GenericShape& arShape, float afStartTime, float afEndTime) const;
protected:
    bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape& arShape) const;
};

// src: PC_PDB_2019 0x1410a6400
bool CombatThreat::CheckCollision(const CombatMathUtilities::GenericShape& arShape, float afStartTime, float afEndTime) const
{
    CombatMathUtilities::GenericShape threatShape;
    if (CreateCollisionShape(afStartTime, afEndTime, threatShape))
        return CombatMathUtilities_pCheckIntersectionFunctionArray[threatShape.eType][arShape.eType](threatShape, arShape);
    return false;
}
}   // namespace ns_CombatThreat_CheckCollision_CombatMathUtilities

// @f4 0x1410a6460  game/ai/combat/CombatThreatMap.cpp:182
namespace ns_CombatThreat_CheckCollision_Actor {
class Actor;

extern NiPoint3 NiPoint3_ZERO;
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t flags;
        uint8_t shapeType;
        uint8_t pad03;
    };

    class Capsule : public Shape
    {
    public:
        NiPoint3 pointA;
        NiPoint3 pointB;
        float radius;
        float height;

        Capsule()
        {
            flags = 0;
            shapeType = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
            pad03 = 0;
            pointA = NiPoint3_ZERO;
            pointB = NiPoint3_ZERO;
            radius = 0.0f;
            height = 0.0f;
        }
    };

    class GenericShape : public Shape
    {
    public:
        uint8_t storage[0x9C];

        GenericShape()
        {
            shapeType = 0xFF;
        }
    };

    void CreateCapsule(Actor* apActor, NiPoint3 const& arLocation, Capsule& arCapsule, float afRadius);
}

typedef bool (*CollisionTestFn)(CombatMathUtilities::Shape const*, CombatMathUtilities::Shape const*);
extern CollisionTestFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

class CombatThreat
{
protected:
    bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape& arShape) const;

public:
    bool CheckCollision(Actor* apActor, NiPoint3 const& arLocation, float afStartTime, float afEndTime) const;
};

// src: PC_PDB_2019 0x1410a6460
bool CombatThreat::CheckCollision(Actor* apActor, NiPoint3 const& arLocation, float afStartTime, float afEndTime) const
{
    CombatMathUtilities::GenericShape threatShape;
    if (CreateCollisionShape(afStartTime, afEndTime, threatShape))
    {
        CombatMathUtilities::Capsule actorCapsule;
        CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
        return CombatMathUtilities_pCheckIntersectionFunctionArray[threatShape.shapeType][actorCapsule.shapeType](&threatShape, &actorCapsule);
    }

    return false;
}
}   // namespace ns_CombatThreat_CheckCollision_Actor

// @f4 0x1410a6610  game/ai/combat/CombatThreatMap.cpp:331
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatThreat_SaveGame {
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BGSSaveGameBuffer;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

void AITimeStamp_SaveGame(const AITimeStamp* apTimeStamp, BGSSaveGameBuffer* apBuffer);

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    T iFlags;
};


class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(unsigned int auiFormID, unsigned int auiFlags);
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    template <class T>
    __forceinline void SaveData(T aValue) {
        unsigned int uiEnd = iBufferPosition + sizeof(T);
        if (uiEnd > iBufferSize)
            ExpandBuffer(uiEnd);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiEnd;
    }

    __forceinline static TESObjectREFR* ResolveHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > kCopy = arHandle;
        NiPointer<TESObjectREFR> spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(kCopy, spRef);
        return spRef.m_pObject;
    }

    __forceinline void SaveHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) {
        NiPointer<TESObjectREFR> spOwned;
        spOwned.m_pObject = ResolveHandle(arHandle);
        SaveFormID(spOwned.m_pObject, 0);
        spOwned.Release();
    }

protected:
    void ExpandBuffer(unsigned int auiSize);

public:
    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class CombatObject : public NiRefObject {
public:
    virtual unsigned int GetObjectID() const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

class CombatThreat : public CombatObject {
public:
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    unsigned int iThreatID;                                                         // +0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;      // +0x14
    NiPoint3 ThreatLocation;                                                        // +0x18
    NiPoint3 ThreatAngle;                                                           // +0x24
    float fRadius;                                                                  // +0x30
    float fDamage;                                                                  // +0x34
    float fLength;                                                                  // +0x38
    float fHeight;                                                                  // +0x3c
    float fAngle;                                                                   // +0x40
    float fGravity;                                                                 // +0x44
    AITimeStamp fStartTimeStamp;                                                    // +0x48
    AITimeStamp fEndTimeStamp;                                                      // +0x4c
    CombatFlagsT<int> Flags;                                                        // +0x50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;          // +0x54
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;         // +0x58
    NiPoint3 CachedLinearVelocity;                                                  // +0x5c
    AITimer CachedLinearVelocityTimer;                                              // +0x68
};

// src: PC_PDB_2019 0x1410a6610
void CombatThreat::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    apSaveGameBuffer->SaveFormID(iThreatID, 0);
    apSaveGameBuffer->SaveHandle(hThreatRef);
    unsigned int uiPad;
    if (&uiPad == 0) return;
    apSaveGameBuffer->SaveData(fRadius);
    AITimeStamp_SaveGame(&fStartTimeStamp, apSaveGameBuffer);
    AITimeStamp_SaveGame(&fEndTimeStamp, apSaveGameBuffer);
    apSaveGameBuffer->SaveData(fDamage);
    apSaveGameBuffer->SaveData(ThreatLocation);
    apSaveGameBuffer->SaveData(ThreatAngle);
    apSaveGameBuffer->SaveData(fLength);
    apSaveGameBuffer->SaveData(fHeight);
    apSaveGameBuffer->SaveData(fAngle);
    apSaveGameBuffer->SaveData(fGravity);
    apSaveGameBuffer->SaveData(CachedLinearVelocity);
    apSaveGameBuffer->SaveHandle(hOwner);
    apSaveGameBuffer->SaveHandle(hTarget);
    Flags.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatThreat_SaveGame
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1410a6950  game/ai/combat/CombatThreatMap.cpp:353
namespace ns_CombatThreat_LoadGame {
// src: checked FO4 Buffer serialization reference; target member offsets and typed member readers recovered from assembly.
struct BGSLoadGameBuffer{void BGSLoadGameBuffer_LoadFormID(unsigned*);void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned*);void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);};struct Point{float x,y,z;};struct Scalar{unsigned value;void AITimeStamp_LoadGame(BGSLoadGameBuffer*);};struct Flags{unsigned value;void CombatFlagsT_int_LoadGame(BGSLoadGameBuffer*);};
struct CombatThreat{void* unk0;void* unk8;unsigned field10,field14;Point field18,field24;unsigned field30,field34,field38,field3c,field40,field44;Scalar field48,field4c;Flags field50;unsigned field54,field58;Point field5c;void CombatThreat_LoadGame(BGSLoadGameBuffer*);};
void CombatThreat::CombatThreat_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID(&field10);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&field14);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field30,4,4);field48.AITimeStamp_LoadGame(apLoadGameBuffer);field4c.AITimeStamp_LoadGame(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field34,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field18,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field24,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field38,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field3c,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field40,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field44,4,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&field5c,12,4);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&field54);apLoadGameBuffer->BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(&field58);field50.CombatFlagsT_int_LoadGame(apLoadGameBuffer);}
}   // namespace ns_CombatThreat_LoadGame

// @f4 0x1410a73e0  game/ai/combat/CombatThreatMap.cpp:232
namespace ns_CombatThreat_UpdateCachedLinearVelocity {
extern float AITimer_fTimer;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float fCombatThreatProjectileCacheVelocityTime_uValue_str;
extern float fCombatThreatCacheVelocityTime_uValue_str;

struct TESObjectREFR {
    void** vtable;
};

struct CombatThreat {
    void** vtable;
    uint8_t pad8[0x54];
    float CachedLinearVelocity_x;
    float CachedLinearVelocity_y;
    float CachedLinearVelocity_z;
    float CachedLinearVelocityTimer_fStartTime;
    float CachedLinearVelocityTimer_fTargetTime;
    void UpdateCachedLinearVelocity(TESObjectREFR* target);
};

void CombatThreat::UpdateCachedLinearVelocity(TESObjectREFR* apThreat)
{
    if (AITimer_fTimer - CachedLinearVelocityTimer_fStartTime >= CachedLinearVelocityTimer_fTargetTime) {
        CachedLinearVelocity_x = NiPoint3_ZERO;
        CachedLinearVelocity_y = NiPoint3_ZERO_y;
        CachedLinearVelocity_z = NiPoint3_ZERO_z;
        ((void (*)(CombatThreat*))vtable[10])(this);
        void* r = ((void* (*)(TESObjectREFR*))apThreat->vtable[0xb6])(apThreat);
        float v = (r != 0) ? fCombatThreatProjectileCacheVelocityTime_uValue_str : fCombatThreatCacheVelocityTime_uValue_str;
        float now = AITimer_fTimer;
        CachedLinearVelocityTimer_fTargetTime = v;
        CachedLinearVelocityTimer_fStartTime = now;
    }
}
}   // namespace ns_CombatThreat_UpdateCachedLinearVelocity

// @f4 0x1410a7480  game/ai/combat/CombatThreatMap.cpp:107
namespace ns_CombatThreat_Initialize {
// src: PC_PDB_2019 0x1410a7480

template <unsigned int N, unsigned int B>
class BSUntypedPointerHandle {
public:
    char pad[4];
};

template <class T, class H>
class BSPointerHandle {
public:
    unsigned int m_value;
};

class TESObjectREFR {
public:
    char pad00[0x14];
    unsigned int m_formID;
    BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

class CombatThreatData {
public:
    unsigned int uiThreatType;
    char pad04[4];
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

class CombatThreat {
protected:
    virtual void Initialize(const CombatThreatData& arThreatData);
    void UpdateCachedLinearVelocity(TESObjectREFR* pThreat) const;

    char pad08[8];
    unsigned int iThreatID;
    unsigned int hThreatRef;
    float ThreatLocation[3];
    float ThreatAngle[3];
    float fRadius;
    float fDamage;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int fStartTimeStamp;
    unsigned int fEndTimeStamp;
    unsigned int Flags;
    unsigned int hOwner;
    unsigned int hTarget;
    float CachedLinearVelocity[3];
    unsigned int CachedLinearVelocityTimer[2];
};

extern "C" float AITimer_fTimer;
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

void CombatThreat::Initialize(const CombatThreatData& arThreatData)
{
    iThreatID = arThreatData.pThreat->m_formID;
    hThreatRef = arThreatData.pThreat->GetHandle().m_value;
    hOwner = hThreatRef;
    fRadius = arThreatData.fRadius;
    fDamage = arThreatData.fDamage;
    fLength = arThreatData.fLength;
    fHeight = arThreatData.fHeight;
    fAngle = arThreatData.fAngle;
    fGravity = arThreatData.fGravity;
    float t0 = AITimer_fTimer + arThreatData.fStartTime;
    fStartTimeStamp = *(unsigned int*)&t0;
    float t1 = AITimer_fTimer + arThreatData.fEndTime;
    fEndTimeStamp = *(unsigned int*)&t1;
    Flags = arThreatData.uiFlags & ~2u;
    CachedLinearVelocity[0] = NiPoint3_ZERO;
    CachedLinearVelocity[1] = NiPoint3_ZERO_y;
    float* p64 = &CachedLinearVelocity[2];
    *p64 = NiPoint3_ZERO_z;
    CachedLinearVelocityTimer[0] = 0xff7fffffu;
    CachedLinearVelocityTimer[1] = 0xff7fffffu;

    typedef void (*UpdateFn)(CombatThreat*, TESObjectREFR*);
    ((UpdateFn)(*(void***)this)[9])(this, arThreatData.pThreat);
    UpdateCachedLinearVelocity(arThreatData.pThreat);
}
}   // namespace ns_CombatThreat_Initialize

// @f4 0x1410a75c0  game/ai/combat/CombatThreatMap.cpp:255
namespace ns_CombatThreat_CheckExpired {
class CombatThreat;

bool CombatThreat_CheckExpired(const CombatThreat*)
{
    return true;
}
}   // namespace ns_CombatThreat_CheckExpired

// @f4 0x1410a7670  game/ai/combat/CombatThreatMap.cpp:274
namespace ns_CombatThreat_CalculateLocationData {
struct TESObjectREFR;
struct CombatThreat;

struct TESObjectREFR
{
	char pad00[0xc0];
	unsigned int data_Angle_x;
	unsigned int data_Angle_y;
	unsigned int data_Angle_z;
	char padcc[0x4];
	unsigned int data_Location_x;
	unsigned int data_Location_y;
	unsigned int data_Location_z;
};

struct CombatThreat
{
	char pad00[0x18];
	unsigned int ThreatLocation_x;
	unsigned int ThreatLocation_y;
	unsigned int ThreatLocation_z;
	unsigned int ThreatAngle_x;
	unsigned int ThreatAngle_y;
	unsigned int ThreatAngle_z;
};

void CombatThreat_CalculateLocationData(CombatThreat* apThis, const TESObjectREFR* apThreat)
{
	apThis->ThreatLocation_x = apThreat->data_Location_x;
	apThis->ThreatLocation_y = apThreat->data_Location_y;
	apThis->ThreatLocation_z = apThreat->data_Location_z;
	apThis->ThreatAngle_x = apThreat->data_Angle_x;
	apThis->ThreatAngle_y = apThreat->data_Angle_y;
	unsigned int uc82 = apThreat->data_Angle_z;
	apThis->ThreatAngle_z = uc82;
}
}   // namespace ns_CombatThreat_CalculateLocationData

// @f4 0x1410a76b0  game/ai/combat/CombatThreatMap.cpp:282
class CombatThreat_CalculateCachedLinearVelocity_Target
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();    virtual void Handle(void* data); // 0x560
};

// Reasoned: hands this object's data (0x5c) to the target.
struct CombatThreat_CalculateCachedLinearVelocity_Owner
{
    void CombatThreat_CalculateCachedLinearVelocity(CombatThreat_CalculateCachedLinearVelocity_Target* target);

    uint8_t unk00[0x5c];
    uint8_t data[4]; // 0x5c
};

void CombatThreat_CalculateCachedLinearVelocity_Owner::CombatThreat_CalculateCachedLinearVelocity(CombatThreat_CalculateCachedLinearVelocity_Target* target)
{
    target->Handle(data);
}

// @f4 0x1410a76d0  game/ai/combat/CombatThreatMap.cpp:381
namespace ns_CombatThreatExplosion_CheckExpired {
struct CombatThreatExplosion
{
    char pad0[76];
    int fEndTimeStamp; // +0x4c
    int Flags; // +0x50
    char pad54[0x8];
    float CachedLinearVelocity_x; // +0x5c
    float CachedLinearVelocity_y; // +0x60
    float CachedLinearVelocity_z; // +0x64
};

extern float fCombatThreatExplosionExpireTime_uValue_str;
extern float AITimer_fTimer;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

static inline void Help_1(CombatThreatExplosion* apArg1)
{
    apArg1->CachedLinearVelocity_y = NiPoint3_ZERO_y;
    (&apArg1->CachedLinearVelocity_z)[0] = NiPoint3_ZERO_z;
}

char CombatThreatExplosion_CheckExpired(CombatThreatExplosion* apArg1)
{
    float tmp;
    if (((uint8_t)((uint32_t)apArg1->Flags >> 1) & 1) == 0)
    {
        tmp = AITimer_fTimer + fCombatThreatExplosionExpireTime_uValue_str;
        (&apArg1->fEndTimeStamp)[0] = (*(int*)&tmp);
        apArg1->CachedLinearVelocity_x = NiPoint3_ZERO;
        Help_1(apArg1);
        apArg1->Flags |= 2;
    }
    return (char)((AITimer_fTimer > (*(float*)&apArg1->fEndTimeStamp)));
}
}   // namespace ns_CombatThreatExplosion_CheckExpired

// @f4 0x1410a7740  game/ai/combat/CombatThreatMap.cpp:399
namespace ns_CombatThreatExplosion_CheckDetection {
extern float AITimer_fTimer;
extern float fCombatThreatExplosionDetectionDistance_uValue_str;

class NiPoint3 {
public:
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct CombatThreatExplosion {
    uint8_t pad0[0x18]; // +0x0
    float ThreatLocation_x; // +0x18
    float ThreatLocation_y; // +0x1c
    float ThreatLocation_z; // +0x20
    uint8_t pad24[0x24]; // +0x24
    float fStartTimeStamp_fTimeStamp; // +0x48
};

bool CombatThreat_CheckDetection(CombatThreatExplosion* self, const NiPoint3& actorLoc, float heading);

static inline NiPoint3 SubPoints(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

bool CombatThreatExplosion_CheckDetection(CombatThreatExplosion* self, const NiPoint3& arActorLocation, float afActorHeading)
{
    if (AITimer_fTimer - self->fStartTimeStamp_fTimeStamp >= 0.0f) {
        NiPoint3 center = { self->ThreatLocation_x, self->ThreatLocation_y, self->ThreatLocation_z };
        NiPoint3 d = SubPoints(center, arActorLocation);
        float sum = d.x * d.x + d.y * d.y;
        float threshold = fCombatThreatExplosionDetectionDistance_uValue_str * fCombatThreatExplosionDetectionDistance_uValue_str;
        sum += d.z * d.z;
        if (sum > threshold)
            return CombatThreat_CheckDetection(self, arActorLocation, afActorHeading);
        return true;
    }
    return false;
}
}   // namespace ns_CombatThreatExplosion_CheckDetection

// @f4 0x1410a77b0  game/ai/combat/CombatThreatMap.cpp:421
namespace ns_CombatThreatProjectile_Initialize {
struct PathingSubject;
struct PathingAgent;

struct PathingSubjectDispatch
{
    void (*otherMethods[182])();
    PathingAgent* (*getAgent)(PathingSubject* subject);
};

struct PathingSubject
{
    const PathingSubjectDispatch* dispatch;
};

struct PathingAgentDispatch
{
    void (*otherMethods[200])();
    bool (*usesSpecialTraversal)(PathingAgent* agent);
};

struct PathingAgent
{
    const PathingAgentDispatch* dispatch;
    uint8_t agentState[0x1a0];
    uint32_t navigationId;
};

struct PathingRequest
{
    void* owner;
    PathingSubject* subject;
};

struct CombatThreatProjectile
{
    uint8_t requestData[0x50];
    uint32_t Flags;
    uint32_t hOwner;

    void CombatThreatProjectile_Initialize(const PathingRequest& request);
};

void CombatThreat_Initialize(CombatThreatProjectile* state, const PathingRequest& request);

void CombatThreatProjectile::CombatThreatProjectile_Initialize(const PathingRequest& arThreatData)
{
    CombatThreat_Initialize(this, arThreatData);
    PathingSubject* subject = arThreatData.subject;
    PathingAgent* agent = subject->dispatch->getAgent(subject);
    hOwner = agent->navigationId;
    if (agent->dispatch->usesSpecialTraversal(agent))
    {
        Flags |= 1;
    }
    else
    {
        Flags &= ~1u;
    }
}
}   // namespace ns_CombatThreatProjectile_Initialize

// @f4 0x1410a7810  game/ai/combat/CombatThreatMap.cpp:435
namespace ns_CombatThreatProjectile_CalculateCachedLinearVelocity {
typedef uint64_t code_t(...);


extern "C" __declspec(noalias) void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);

static inline void Help_1(int64_t *& a3, int64_t a1)
{
    (**(code_t **)(*(&a3)[0] + 0x560))((&a3)[0],a1 + 0x5c);
}

static __forceinline void Help_2(int64_t *& pl4, int64_t *& a2, uint8_t& c3)
{
    pl4 = (int64_t *)(**(code_t **)(*a2 + 0x5b0))(a2);
    c3 = ((**(char (**)(...))(*pl4 + 0x640))(pl4));
}

static __forceinline bool Cond_1(int32_t l2)
{
    return ((int)l2 - 1U & 0x3ff) == 0;
}

static __forceinline void Help_3(int32_t& l2, int64_t * sub90)
{
    l2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
}

bool Cond_2(uint8_t c3)
{
    return !('\0' == c3);
}

void CombatThreatProjectile_CalculateCachedLinearVelocity(int64_t self, int64_t *apThreat)
{
    {
      __declspec(align(16)) int64_t * spshooter;

    int32_t interlockedExchangeAdd;
    {
      uint8_t c3;
      unsigned int h10 [2];
      int64_t *pl4;

      Help_2(pl4, apThreat, c3);
      if (!(c3 == '\0')) {
        h10[0] = (unsigned int)pl4[0x35];
        (&spshooter)[0] = (int64_t *)0x0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h10,(&spshooter));
        pl4 = (int64_t*)((&spshooter)[0]);
        if ((&spshooter)[0] != (int64_t *)0x0) {
          Help_1(spshooter, self);
          int64_t *sub90 = (int64_t *)(4 + pl4);
          interlockedExchangeAdd = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
          if (((int)interlockedExchangeAdd - 1U & 0x3ff) == 0) {


            (**(code_t **)(*sub90 + 8u))(sub90);
            return;
          }
        }
      } else {
        (**(code_t **)(*pl4 + 0x560))(pl4,self + 0x5c);
      }
    }
    }
  return;
}
}   // namespace ns_CombatThreatProjectile_CalculateCachedLinearVelocity

// @f4 0x1410a78c0  game/ai/combat/CombatThreatMap.cpp:457
namespace ns_CombatThreatLOF_Initialize {
// src: PC_PDB_2019 0x1410a78c0
extern "C" void CombatThreat_Initialize(void* self, const void* data);
extern const float fCombatThreatLOFMaxLength_uValue_str;
extern const float fCombatThreatLOFExpireTime_uValue_str;
extern const float AITimer_fTimer;

struct CombatThreatLOF
{
    char pad0[0x38];
    float fLength;      // 0x38
    char pad3c[0x10];
    uint32_t fEndTimeStamp;   // 0x4c
    uint32_t Flags;   // 0x50
};

void CombatThreatLOF_Initialize(CombatThreatLOF* self, const void* arThreatData)
{
    uint32_t* tail = &self->Flags;
    CombatThreat_Initialize(self, arThreatData);
    float v = self->fLength;
    if (v >= fCombatThreatLOFMaxLength_uValue_str)
        v = fCombatThreatLOFMaxLength_uValue_str;
    self->fLength = v;
    union { float f; uint32_t u; } pun;
    pun.f = AITimer_fTimer + fCombatThreatLOFExpireTime_uValue_str;
    self->fEndTimeStamp = pun.u;
    *tail |= 1;
}
}   // namespace ns_CombatThreatLOF_Initialize

// @f4 0x1410a7920  game/ai/combat/CombatThreatMap.cpp:470
namespace ns_CombatThreatLOF_CalculateLocationData {
struct TESObjectREFR {
    char pad00[0x1a];
    uint8_t cFormType;           // 0x1a
    char pad1b[0xd0 - 0x1b];
    float px, py, pz;       // 0xd0
};

struct Out { char data[8]; };

uint32_t* Actor_GetRangedWeaponEquipIndex(TESObjectREFR* a, Out* out);
bool Actor_GetCurrentFireLocation(TESObjectREFR* a, uint32_t id, float* out);
float Actor_GetAimHeading(TESObjectREFR* a);
float Actor_GetAimLooking(TESObjectREFR* a);

class CombatThreatLOF {
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Initialize();
    virtual void CheckValid();
    virtual void CheckExpired();
    virtual void CheckDetection();
    virtual void CalculateLocationData(TESObjectREFR* obj);

    char pad08[0x10];
    float pos[3];           // 0x18
    float height;           // 0x24
    float zero;             // 0x28
    float radius;           // 0x2c
};

void CombatThreatLOF::CalculateLocationData(TESObjectREFR* apThreat)
{
    TESObjectREFR* ref = apThreat->cFormType == 0x41 ? apThreat : 0;
    Out tmp;
    float* p = pos;
    if (!Actor_GetCurrentFireLocation(ref, *Actor_GetRangedWeaponEquipIndex(ref, &tmp), p))
    {
        p[0] = ref->px;
        p[1] = ref->py;
        p[2] = ref->pz;
    }
    float r = Actor_GetAimHeading(ref);
    float h = Actor_GetAimLooking(ref);
    radius = r;
    zero = 0.0f;
    height = h;
}
}   // namespace ns_CombatThreatLOF_CalculateLocationData

// @f4 0x1410a79c0  game/ai/combat/CombatThreatMap.cpp:486
namespace ns_CombatThreatMelee_Initialize {
class Actor;
extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" const unsigned int BSUntypedPointerHandle_21_5_hNull;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

typedef BSPointerHandle<Actor> ActorHandle;

class TESObjectREFR {
public:
    Actor* AsActor();

private:
    char beforeFormType[0x1a];
    unsigned char formType;
    char remainingReferenceData[0x110 - 0x1b];
};

class Actor : public TESObjectREFR {
public:
    enum { kFormType = 0x41 };

    ActorHandle GetCachedCombatTarget() const { return combatTarget; }

private:
    char beforeCombatTarget[0x380 - 0x110];
    ActorHandle combatTarget;
};

inline Actor* TESObjectREFR::AsActor()
{
    return formType == Actor::kFormType ? static_cast<Actor*>(this) : 0;
}

class CombatThreatData {
public:
    unsigned int uiThreatType;
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};


class CombatThreat {
public:
    virtual ~CombatThreat();
    virtual unsigned int GetObjectType() const;
    virtual unsigned int GetThreatType() const = 0;
    virtual void SaveGame(BGSSaveGameBuffer* buffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* buffer);

protected:
    virtual void Initialize(const CombatThreatData& arThreatData);

    char beforeTarget[0x58 - sizeof(void*)];
    ActorHandle target;
    float velocity[3];
    float lastUpdateTime;
    float lastVelocityUpdateTime;
};

class CombatThreatMelee : public CombatThreat {
public:
    virtual void Initialize(const CombatThreatData& arThreatData);
};

// src: PC_PDB_2019 0x1410a79c0
void CombatThreatMelee::Initialize(const CombatThreatData& arThreatData)
{
    CombatThreat::Initialize(arThreatData);
    Actor* actor = arThreatData.pThreat->AsActor();
    target = actor && actor != TESObjectREFR_pPlayerRefr ? actor->GetCachedCombatTarget() : ActorHandle();
}
}   // namespace ns_CombatThreatMelee_Initialize

// @f4 0x1410a7a60  game/ai/combat/CombatThreatMap.cpp:517
namespace ns_CombatThreatMap_ctor {
extern void* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern char BSTScatterTableKernel_deadbeef_CombatThreat[];

// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock
{
    BSSpinLock_BSReadWriteLock_ctor() throw();
};

#pragma pack(push, 1)
struct CombatThreatMap
{
    CombatThreatMap* CombatThreatMap_ctor();

    char pad00[0x14];
    uint64_t a14;           // 0x14
    uint32_t ThreatMap_uiLastFree;           // 0x1c
    const void* ThreatMap_pTerminator;      // 0x20
    char pad28[8];
    uint64_t ThreatMap_pTable;           // 0x30
    BSSpinLock_BSReadWriteLock_ctor lock;  // 0x38
    float fLastThreatAddedTimeStamp;            // 0x40
};
#pragma pack(pop)

CombatThreatMap* CombatThreatMap::CombatThreatMap_ctor()
{
    BSTSingletonSDMBase_pinstanceS_CombatThreatMap = this;
    a14 = 0;
    ThreatMap_uiLastFree = 0;
    ThreatMap_pTerminator = BSTScatterTableKernel_deadbeef_CombatThreat;
    ThreatMap_pTable = 0;
    lock.BSSpinLock_BSReadWriteLock_ctor::BSSpinLock_BSReadWriteLock_ctor();
    fLastThreatAddedTimeStamp = -FLT_MAX;
    return this;
}
}   // namespace ns_CombatThreatMap_ctor

// @f4 0x1410a7ab0  game/ai/combat/CombatThreatMap.cpp:521
namespace ns_CombatThreatMap_dtor {
struct CombatThreatMap;

struct CombatThreatMap
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
unsigned __int64 CombatThreatMap_RemoveAllThreats();
unsigned __int64 BSTScatterTableBase_dtor_CombatThreat(void*);

void CombatThreatMap_dtor(CombatThreatMap* apThis)
{
	unsigned __int64 removeAllThreats = CombatThreatMap_RemoveAllThreats();
	unsigned __int64 v0 = removeAllThreats;
	unsigned __int64 k102 = BSTScatterTableBase_dtor_CombatThreat(&apThis->k10);
	unsigned __int64 v1 = k102;
	BSTSingletonSDMBase_pinstanceS_CombatThreatMap = 0;
}
}   // namespace ns_CombatThreatMap_dtor

// @f4 0x1410a7e00  game/ai/combat/CombatThreatMap.cpp:562
namespace ns_CombatThreatMap_RemoveAllThreats {
class CombatThreatMap;
class CombatThreatMap {
public:
    void RemoveAllThreats();
};

void BSTScatterTableKernel_NoOpFunctor_CombatThreat(uint32_t *, uint8_t *);

inline uint32_t decref_17(int64_t * v1, int64_t * v2)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v2 + 8))(v2);
    }
    return count;
}

// src: PC_PDB_2019 0x1410a7e00
void CombatThreatMap::RemoveAllThreats()
{
    uint8_t *self = (uint8_t *)this;
    int64_t *v1;
    int64_t *v2;
    uint32_t *v3;
    int v4;

    v3 = *(uint32_t **)(self + 0x30);
    if (v3 != (uint32_t *)0x0) {
        v4 = *(int *)(self + 0x14);
        while (v4 != 0) {
            v4 = v4 + -1;
            if (*(int64_t *)(v3 + 4) != 0) {
                BSTScatterTableKernel_NoOpFunctor_CombatThreat(v3,(uint8_t *)(v3 + 2));
                v2 = *(int64_t **)(v3 + 2);
                v3[4] = 0;
                v3[5] = 0;
                if (v2 != (int64_t *)0x0) {
                    v1 = v2 + 1;
                    decref_17(v1, v2);
                }
            }
            v3 = v3 + 6;
        }
    }
    else {
        *(uint32_t *)(self + 0x14) = 0;
    }
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(self + 0x14);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(self + 0x14);
    return;
}
}   // namespace ns_CombatThreatMap_RemoveAllThreats

// @f4 0x1410a82a0  game/ai/combat/CombatThreatMap.cpp:652
namespace ns_CombatThreatMap_AddThreat_BGSExplosion {
class TESObjectREFR;
struct BGSExplosion {
  char formState[0x120];
  float damage;
  float innerRadius;
  float outerRadius;
};
class CombatThreatData {
public:
  unsigned id;
  TESObjectREFR *threatRef;
  float damage, radius, startTime, duration, length, angle, height, gravity;
  unsigned flags;
};
extern float CombatFormulas_CalcExplosionDamageDistance(float afExplosionInnerRadius,
                           float afExplosionOuterRadius,
                           float afBaseExplosionDamage, float afActualDamage);
extern unsigned CombatObjectBase_GenerateClassType(const char *apClassName);
extern unsigned CombatThreatExplosion_GetClassType_uiclassType, CombatThreatExplosion_GetClassType_local_static_guard;
extern float fCombatThreatExplosionMinimumDamage_uValue_str, fCombatThreatExplosionMinimumRadius_uValue_str, real_3f800000;
class CombatThreatMap {
public:
  void AddThreat(TESObjectREFR *apRef, BGSExplosion *apExplosion, float afTime);
  void AddThreat(const CombatThreatData &arThreatData);
};
extern void CombatThreatMap_AddThreat_CombatThreatData(CombatThreatMap *, const CombatThreatData &);

// src: PC_PDB_2019 0x1410a82a0
void CombatThreatMap::AddThreat(TESObjectREFR *apRef, BGSExplosion *apExplosion,
                                float afTime) {
  if (apExplosion->damage > fCombatThreatExplosionMinimumDamage_uValue_str) {
    float radius = CombatFormulas_CalcExplosionDamageDistance(apExplosion->innerRadius,
                                 apExplosion->outerRadius, apExplosion->damage,
                                 fCombatThreatExplosionMinimumDamage_uValue_str);
    if (radius > fCombatThreatExplosionMinimumRadius_uValue_str && radius >= 0.0f) {
      float damage = apExplosion->damage;
      if (!(CombatThreatExplosion_GetClassType_local_static_guard & 1)) {
        CombatThreatExplosion_GetClassType_local_static_guard |= 1;
        CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatThreatExplosion");
      }
      CombatThreatData threatData = {CombatThreatExplosion_GetClassType_uiclassType, apRef, damage, radius,
                                     0.0f, afTime, 0.0f, 0.0f,
                                     0.0f, real_3f800000, 0};
      CombatThreatMap_AddThreat_CombatThreatData(this, threatData);
    }
  }
}
}   // namespace ns_CombatThreatMap_AddThreat_BGSExplosion

// @f4 0x1410a83e0  game/ai/combat/CombatThreatMap.cpp:670
namespace ns_CombatThreatMap_AddThreat_TESObjectREFR_float {

// src: PDB 1.10.155
class CombatThreatData
{
public:
    unsigned int uiThreatType;
    TESObjectREFR* pThreat;
    float fDamage;
    float fRadius;
    float fStartTime;
    float fEndTime;
    float fLength;
    float fHeight;
    float fAngle;
    float fGravity;
    unsigned int uiFlags;
};

// src: PDB 1.10.155
class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

// src: PDB 1.10.155
class CombatThreatMap
{
public:
    void AddThreat(TESObjectREFR* apRef, float afRadius, float afDamage, float afTime);

protected:
    void AddThreat(const CombatThreatData& arData);
};

extern float fCombatThreatBufferRadius_uValue_str;
extern unsigned int CombatThreatExplosion_GetClassType_uiclassType;
extern unsigned int CombatThreatExplosion_GetClassType_local_static_guard;
extern const char str_CombatThreatExplosion[];
extern const float real_3f800000;

// src: PC_PDB_2019 0x1410a83e0
void CombatThreatMap::AddThreat(TESObjectREFR* apRef, float afRadius, float afDamage, float afTime)
{
    float fBufferRadius = fCombatThreatBufferRadius_uValue_str;
    unsigned int uiThreatClassType;
    CombatThreatData threatData;

    if ((CombatThreatExplosion_GetClassType_local_static_guard & 1) == 0)
    {
        CombatThreatExplosion_GetClassType_local_static_guard |= 1;
        uiThreatClassType = CombatObjectBase::GenerateClassType(str_CombatThreatExplosion);
        CombatThreatExplosion_GetClassType_uiclassType = uiThreatClassType;
    }
    else
    {
        uiThreatClassType = CombatThreatExplosion_GetClassType_uiclassType;
    }

    threatData.uiThreatType = uiThreatClassType;
    threatData.pThreat = apRef;
    threatData.fDamage = afDamage;
    threatData.fRadius = fBufferRadius + afRadius;
    threatData.fStartTime = 0.0f;
    threatData.fEndTime = afTime;
    threatData.fLength = 0.0f;
    threatData.fHeight = 0.0f;
    threatData.fAngle = 0.0f;
    threatData.fGravity = real_3f800000;
    threatData.uiFlags = 0;

    AddThreat(threatData);
}
}   // namespace ns_CombatThreatMap_AddThreat_TESObjectREFR_float

// @f4 0x1410a84d0  game/ai/combat/CombatThreatMap.cpp:682
namespace ns_CombatThreatMap_AddThreat_Actor {
class Actor;
// src: PC_PDB_2019 0x1410a84d0

extern float real_3f800000;
extern float fCombatThreatMeleeExpireTime_uValue_str;
extern uint32_t CombatThreatMelee_GetClassType_local_static_guard;
extern uint32_t CombatThreatMelee_GetClassType_uiclassType;
extern const char str_CombatThreatMelee[];

struct ThreatInfo
{
    uint32_t type;
    void* actor;
    float value10;
    float value14;
    float value18;
    float value1c;
    float value20;
    float value24;
    float value28;
    float value2c;
    float value30;
};

struct TESForm
{
    virtual void v00(), v01(), v02(), v03(), v04(), v05(), v06(), v07(), v08(), v09();
    virtual void LoadPartial(), v0b(), v0c(), v0d(), v0e(), v0f(), v10(), v11(), v12(), v13();
    virtual void FinishLoadGame(), v15(), v16(), v17(), v18(), v19(), v1a(), v1b(), v1c(), v1d();
    virtual void IsHeadingMarker(), v1f(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27();
    virtual void SetDelete(), v29(), v2a(), v2b(), v2c(), v2d(), v2e(), v2f(), v30(), v31();
    virtual void v32(), v33(), v34(), v35(), v36(), v37(), v38(), v39(), v3a(), v3b();
    virtual void IsParentForm(), v3d(), v3e(), v3f(), v40(), v41(), v42(), v43(), v44(), v45();
    virtual void GetSoundTagComponent(), v47(), v48(), v49(), v4a(), v4b(), v4c(), v4d(), v4e(), v4f();
    virtual void IsMarker(), v51(), v52(), v53(), v54(), v55(), v56();
    virtual void* getTarget();
};

struct Controller
{
    TESForm* unk00;
    void* unk08;
};

struct BGSAttackData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Event;
    float Data_fDamageMult;
    uint32_t Data_fAttackChance;
    uint64_t Data_pAttackSpell;
    uint64_t unk28;
    float Data_fStrikeAngle;
};

struct Context
{
    BGSAttackData* unk00;
};

float CombatFormulas_CalcWeaponDamage(void* actor, void* target, float arg2, float arg3);
float Actor_GetAttackReach(void* actor, Controller* controller);
float Actor_GetForwardLength(void* actor);
float Actor_GetHeight(void* actor);
uint32_t CombatObjectBase_GenerateClassType(const char* name);
void CombatThreatMap_AddThreat_CombatThreatData(void* manager, const ThreatInfo* info);

void CombatThreatMap_AddThreat_Actor(CombatThreatMap* manager, Actor* apActor, Controller* arWeapon,
                   Context* arspAttackData)
{
    float radius = arspAttackData->unk00->Data_fDamageMult;

    void* target = arWeapon->unk08;
    if (!target)
    {
        if (arWeapon->unk00)
            target = arWeapon->unk00->getTarget();
        else
            target = 0;
    }

    float calcWeaponDamage = CombatFormulas_CalcWeaponDamage(apActor, target, real_3f800000, radius);
    float value20 = Actor_GetAttackReach(apActor, arWeapon) + Actor_GetForwardLength(apActor);
    float half = fCombatThreatMeleeExpireTime_uValue_str;
    float value28 = arspAttackData->unk00->Data_fStrikeAngle;

    uint32_t flags = CombatThreatMelee_GetClassType_local_static_guard;
    uint32_t typeId;
    if ((flags & 1) == 0)
    {
        CombatThreatMelee_GetClassType_local_static_guard = flags | 1;
        typeId = CombatObjectBase_GenerateClassType(str_CombatThreatMelee);
        CombatThreatMelee_GetClassType_uiclassType = typeId;
    }
    else
    {
        typeId = CombatThreatMelee_GetClassType_uiclassType;
    }

    float height = Actor_GetHeight(apActor);

    ThreatInfo threatData;
    float zero = 0.0f;
    threatData.value10 = calcWeaponDamage;
    threatData.value18 = half;
    threatData.value1c = half;
    threatData.value20 = value20;
    threatData.value28 = value28;
    threatData.type = typeId;
    threatData.actor = apActor;
    reinterpret_cast<uint64_t&>(threatData.value2c) = 0x3f800000;
    threatData.value14 = zero;
    threatData.value24 = height;

    CombatThreatMap_AddThreat_CombatThreatData(manager, &threatData);
}
}   // namespace ns_CombatThreatMap_AddThreat_Actor

// @f4 0x1410a8630  game/ai/combat/CombatThreatMap.cpp:721
namespace ns_CombatThreatMap_GetThreat {
// Game/AI/Combat/CombatThreatMap.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed) throw();
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const throw()
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool QContainsKeyImpl(const key_type& kKey) const;

    entry_type* FindImpl(const key_type& kKey) const throw();
    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const throw();

public:
    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const throw() { return GetValueImpl(kKey, rValue); }

protected:

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
inline typename BSTScatterTableBase<Traits>::entry_type* BSTScatterTableBase<Traits>::FindImpl(const key_type& kKey) const throw()
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound;
}

template <class Traits>
template <class V>
inline bool BSTScatterTableBase<Traits>::GetValueImpl(const key_type& kKey, V& rValue) const throw()
{
    entry_type* pEntry = FindImpl(kKey);
    if (pEntry)
    {
        rValue = pEntry->kValue;
        return true;
    }
    return false;
}


class CombatObjectBase : public NiRefObject
{
};
struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                     BSTScatterTableDefaultHashPolicy<Key>,
                                                                     BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                     8> >
{
};

class CombatThreat : public CombatObjectBase
{
};

// src: PC_PDB_2019 CombatThreatMap (layout of the fields this function reads)
class CombatThreatMap
{
public:
    CombatThreat* GetThreat(unsigned int aiThreatID);

    void* pSingletonPad;                                                   // +0x00 (BSTSingletonSDM base)
    BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable> ThreatMap;   // +0x08
};

// src: PC_PDB_2019 0x1410a8630
CombatThreat* CombatThreatMap::GetThreat(unsigned int aiThreatID)
{
    NiPointer<CombatThreat> spThreat;
    ThreatMap.GetValue(aiThreatID, spThreat);
    return spThreat;
}
}   // namespace ns_CombatThreatMap_GetThreat

// @f4 0x1410a8980  game/ai/combat/CombatThreatMap.cpp:791
namespace ns_CombatThreatMap_FindThreats_NiPoint3 {
// NiPoint3 zero vector (symbol not bound in the map).
extern const NiPoint3 NiPoint3_ZERO;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahRhs) : uiHandle(ahRhs.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};



class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};


class CombatObject : public NiRefObject
{
};

class CombatThreat : public CombatObject
{
};


class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;   // name is a guess
    void* pData;             // name is a guess
    uint32_t uiCapacity;     // name is a guess
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear()
    {
        if (this->pData) {
            DestructItems(0, size);
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pEntry = static_cast<T*>(this->pData) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i) {
            pEntry->~T();
            ++pEntry;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Shape type id of CombatMathUtilities::Capsule (meaning is a guess; symbol not bound in the map).
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t uiUnknown00;   // meaning unknown
        uint8_t uiShapeType;    // name is a guess
        uint8_t uiUnknown03;    // meaning unknown
    };

    template <class T>
    class ShapeT : public Shape
    {
    public:
        ShapeT()
        {
            uiUnknown00 = 0;
            uiShapeType = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
            uiUnknown03 = 0;
        }
    };

    class LineSegment
    {
    public:
        LineSegment() : Start(NiPoint3_ZERO), Vector(NiPoint3_ZERO), fSquaredLength(0.0f) {}

        NiPoint3 Start;
        NiPoint3 Vector;
        float fSquaredLength;
    };

    class Capsule : public ShapeT<Capsule>
    {
    public:
        Capsule() : fRadius(0.0f) {}

        LineSegment Segment;
        float fRadius;
    };

    void CreateCapsule(Actor* apActor, const NiPoint3& arLocation, Capsule& arCapsule, float afRadius);
}

class CombatThreatMap
{
public:
    float FindThreats(Actor* apActor, const NiPoint3& arLocation, float afStartTime, float afEndTime,
                      BSScrapArray<NiPointer<CombatThreat> >& arThreatArray, const CombatThreat* apIgnoreThreat) const;
    float FindThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                      const CombatMathUtilities::Shape& arShape, float afHealth, float afStartTime, float afEndTime,
                      BSScrapArray<NiPointer<CombatThreat> >& arThreatArray, const CombatThreat* apIgnoreThreat) const;

    // ThreatMap (BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable>) starts at +8; only
    // its two count fields are needed here.
    uint64_t uiUnknown00;        // singleton base; meaning unknown
    uint64_t uiUnknown08;        // ThreatMap, meaning unknown
    uint32_t uiUnknown10;        // ThreatMap, meaning unknown
    uint32_t uiThreatMapSize;    // ThreatMap uiSize (slot count)
    uint32_t uiThreatMapFree;    // ThreatMap uiFree (free slot count)
};

// src: PC_PDB_2019 0x1410a8980
float CombatThreatMap::FindThreats(Actor* apActor, const NiPoint3& arLocation, float afStartTime, float afEndTime,
                                   BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
                                   const CombatThreat* apIgnoreThreat) const
{
    arThreatArray.Clear();
    float fResult = 0.0f;
    if (uiThreatMapSize - uiThreatMapFree != 0) {
        CombatMathUtilities::Capsule actorCapsule;
        CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
        fResult = FindThreats(apActor->GetActorHandle(), actorCapsule, apActor->GetHealth(), afStartTime, afEndTime,
                              arThreatArray, apIgnoreThreat);
    }
    return fResult;
}
}   // namespace ns_CombatThreatMap_FindThreats_NiPoint3

// @f4 0x1410a8b00  game/ai/combat/CombatThreatMap.cpp:815
namespace ns_CombatThreatMap_FindThreats_CombatMathUtilities_Shape {
class CombatThreat : public NiRefObject
{
};


template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

template <int Bits, int Gen>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aOther) : m_handle(aOther.m_handle) {}

    Handle m_handle;
};

class TESObjectREFR
{
public:
    float GetHealth() const;
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t usID;
        uint8_t ucType;
        int8_t Flags;
    };
}

class CombatThreatHashMap
{
public:
    uint64_t tableAllocator;
    uint32_t sentinelPadding;
    uint32_t uiSize;
    uint32_t uiFreeCount;

    uint32_t size() const
    {
        return uiSize - uiFreeCount;
    }
};

class CombatThreatMap
{
public:
    float FindThreats(
        Actor* apActor,
        const CombatMathUtilities::Shape& arShape,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    float FindThreats(
        BSPointerHandle<Actor> ahActor,
        const CombatMathUtilities::Shape& arShape,
        float afHealth,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    uint64_t singletonBase;
    CombatThreatHashMap ThreatMap;
};

// src: PC_PDB_2019 0x1410a8b00
float CombatThreatMap::FindThreats(
    Actor* apActor,
    const CombatMathUtilities::Shape& arShape,
    float afStartTime,
    float afEndTime,
    BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
    const CombatThreat* apIgnoreThreat) const
{
    NiPointer<CombatThreat>* pItems = static_cast<NiPointer<CombatThreat>*>(arThreatArray.data);
    if (pItems)
    {
        uint32_t uiCount = arThreatArray.size;
        for (uint32_t i = 0; i < uiCount; ++i)
        {
            pItems[i].~NiPointer<CombatThreat>();
        }
        arThreatArray.size = 0;
    }
    if (ThreatMap.size() != 0)
    {
        return FindThreats(
            apActor->GetActorHandle(),
            arShape,
            apActor->GetHealth(),
            afStartTime,
            afEndTime,
            arThreatArray,
            apIgnoreThreat);
    }
    return 0.0f;
}
}   // namespace ns_CombatThreatMap_FindThreats_CombatMathUtilities_Shape

// @f4 0x1410a8c00  game/ai/combat/CombatThreatMap.cpp:832
namespace ns_CombatThreatMap_FindThreats_BSPointerHandle {

template <uint32_t IDBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    uint32_t uiHandle;
};


namespace CombatMathUtilities {
    class Shape {
    public:
        uint16_t usID;
        uint8_t ucType;
        char Flags;
    };
}

class CombatThreat {
public:
    virtual ~CombatThreat();
    virtual void DeleteThis();

    volatile long uiRefCount;
    uint32_t uiPad0C;
    uint32_t iThreatID;
    uint32_t hThreatRef;
    float fThreatLocationX;
    float fThreatLocationY;
    float fThreatLocationZ;
    float fThreatAngleX;
    float fThreatAngleY;
    float fThreatAngleZ;
    float fRadius;
    float fDamage;
};

template <class T>
class NiPointer {
public:
    ~NiPointer() {
        T* pObj = m_pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0) {
            pObj->DeleteThis();
        }
    }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear() {
        if (this->data) {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItems[i].~T();
            }
            this->size = 0;
        }
    }

    T* GetData() { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return this->size; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


struct ReadLockGuard {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

struct ThreatMapEntry {
    uint32_t key;
    uint32_t pad04;
    NiPointer<CombatThreat> value;
    ThreatMapEntry* pNext;
};

struct ThreatMapIterator {
    ThreatMapEntry* pCur;
    ThreatMapEntry* pEnd;

    ThreatMapIterator() : pCur(0), pEnd(0) {}

    void Start(ThreatMapEntry* pFirst, ThreatMapEntry* pLast) {
        pCur = pFirst;
        pEnd = pLast;
        bool bSearching = true;
        while (bSearching && pCur < pEnd) {
            if (pCur->pNext != 0) {
                bSearching = false;
            } else {
                ++pCur;
            }
        }
    }

    void operator++() {
        do {
            ++pCur;
        } while (pCur < pEnd && pCur->pNext == 0);
    }
};

struct ThreatMapTable {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint64_t pSentinel;
    uint64_t pad20;
    ThreatMapEntry* pEntries;

    bool HasEntries() const { return (uiSize - uiFreeCount) != 0; }
};

struct FindThreatsLambda {
    const CombatThreat* const* ppIgnoreThreat;
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* phActor;
    const float* pfStartTime;
    const float* pfEndTime;
    const CombatMathUtilities::Shape* pShape;
    BSScrapArray<NiPointer<CombatThreat> >* pThreatArray;
};

int32_t CombatThreatMap_lambda_d01f0cae_operator_call(FindThreatsLambda* pLambda, uint32_t uiKey, const NiPointer<CombatThreat>* pValue);

class CombatThreatMap {
public:
    float FindThreats(
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
        const CombatMathUtilities::Shape& arShape,
        float afHealth,
        float afStartTime,
        float afEndTime,
        BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
        const CombatThreat* apIgnoreThreat) const;

    uint64_t pad00;
    ThreatMapTable ThreatMap;
    mutable BSReadWriteLock Lock;
    float fLastThreatAddedTimeStamp;
};

// src: PC_PDB_2019 0x1410a8c00
float CombatThreatMap::FindThreats(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
    const CombatMathUtilities::Shape& arShape,
    float afHealth,
    float afStartTime,
    float afEndTime,
    BSScrapArray<NiPointer<CombatThreat> >& arThreatArray,
    const CombatThreat* apIgnoreThreat) const
{
    arThreatArray.Clear();

    float fTotalDamage = 0.0f;
    if (ThreatMap.HasEntries()) {
        FindThreatsLambda kFunctor;
        kFunctor.ppIgnoreThreat = &apIgnoreThreat;
        kFunctor.phActor = &ahActor;
        kFunctor.pfStartTime = &afStartTime;
        kFunctor.pfEndTime = &afEndTime;
        kFunctor.pShape = &arShape;
        kFunctor.pThreatArray = &arThreatArray;

        ReadLockGuard kLock;
        kLock.Enter(Lock);

        ThreatMapIterator it;
        ThreatMapEntry* pEntries = ThreatMap.pEntries;
        if (pEntries) {
            it.Start(pEntries, pEntries + ThreatMap.uiSize);
        }
        ThreatMapEntry* pEnd = 0;
        if (pEntries) {
            pEnd = pEntries + ThreatMap.uiSize;
        }
        int32_t eResult = 1;
        for (; it.pCur != pEnd && eResult == 1; ++it) {
            eResult = CombatThreatMap_lambda_d01f0cae_operator_call(&kFunctor, it.pCur->key, &it.pCur->value);
        }

        kLock.Leave();

        uint32_t uiCount = arThreatArray.GetSize();
        if (uiCount) {
            NiPointer<CombatThreat>* pCur = arThreatArray.GetData();
            uint64_t uiRemaining = uiCount;
            do {
                fTotalDamage += pCur->m_pObject->fDamage;
                ++pCur;
            } while (--uiRemaining);
        }
        fTotalDamage /= afHealth;
    }

    return fTotalDamage;
}
}   // namespace ns_CombatThreatMap_FindThreats_BSPointerHandle

// @f4 0x1410a8db0  game/ai/combat/CombatThreatMap.cpp:869
namespace ns_CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat {
class CombatThreat;
// A reference-counted engine object: a vtable, then the count at +0x08.
// src: reasoned name
struct NiRefObject
{
    virtual void Unknown0();  // +0x00
    virtual void Destroy();   // +0x08
    volatile long refCount;   // +0x08
};

struct NiPointer;

// The storage part of a scrap array.  src: reasoned name
struct BSTArrayAllocator
{
    void* m_pAllocator;     // +0x00
    NiPointer* m_pData;     // +0x08
    uint32_t m_uiCapacity;  // +0x10
    uint32_t m_uiUnused14;  // +0x14
};

// A reference-counted pointer whose destructor releases the pointee.
// src: reasoned name
struct NiPointer
{
    NiRefObject* m_pObject;  // +0x00

    ~NiPointer()
    {
        NiRefObject* pObject = m_pObject;
        if (pObject)
        {
            if (_InterlockedDecrement(&pObject->refCount) == 0)
                pObject->Destroy();
        }
    }
};

// An array of reference-counted pointers.  src: reasoned name
struct BSTArray
{
    BSTArrayAllocator m_allocator;  // +0x00
    BSTArrayBase m_base;            // +0x18
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* apBase);
extern "C" void BSScrapArrayAllocator_Deallocate(BSTArray* apArray);
extern "C" float CombatThreatMap_FindThreats_NiPoint3(void* a1, void* a2, void* a3, float a4, float a5, BSTArray* apList, void* a6);

// Default-constructs the array.  src: reasoned name
inline void ArrayInit(BSTArray* apArray)
{
    apArray->m_allocator.m_pAllocator = 0;
    apArray->m_allocator.m_pData = 0;
    apArray->m_allocator.m_uiCapacity = 0;
    BSTArrayBase_ctor(&apArray->m_base);
}

// Releases the array: the elements, the storage and the base.  src: reasoned name
inline void ArrayFini(BSTArray* apArray)
{
    if (apArray->m_allocator.m_pData)
    {
        if (apArray->m_base.size)
        {
            size_t count = apArray->m_base.size;
            NiPointer* pItem = apArray->m_allocator.m_pData;
            do
            {
                pItem->~NiPointer();
                ++pItem;
            } while (--count);
        }
        BSScrapArrayAllocator_Deallocate(apArray);
        apArray->m_base.size = 0;
    }
    BSTArrayBase_dtor(&apArray->m_base);
}

// A local working record holding the temporary array.  src: reasoned name
struct LocalRecord
{
    void* m_pUnknown;  // +0x00
    BSTArray m_list;   // +0x08
};

// Builds a temporary list, queries the scene, and releases the list.
// src: reasoned name
float CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(void* self, void* apActor, void* arLocation, float afStartTime, float afEndTime, void* apIgnoreThreat)
{
    LocalRecord record;
    ArrayInit(&record.m_list);
    float result = CombatThreatMap_FindThreats_NiPoint3(self, apActor, arLocation, afStartTime, afEndTime, &record.m_list, apIgnoreThreat);
    ArrayFini(&record.m_list);
    return result;
}
}   // namespace ns_CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat

// @f4 0x1410a8ea0  game/ai/combat/CombatThreatMap.cpp:882
namespace ns_CombatThreatMap_CalculateThreatScore_CombatMathUtilities {
struct Actor;
struct Shape;
struct CombatThreat;

extern "C" void BSScrapArrayAllocator_Deallocate(void* self);

extern "C" void BSTArrayBase_ctor(void* obj);
extern "C" void BSTArrayBase_dtor(void* obj);

struct ScrapAllocator
{
    void* p0;
    CombatThreat** data;
    unsigned int p2;
};

struct ScrapArray : ScrapAllocator
{
    BSTArrayBase base;
    char padTail[8];
};

struct Wrapper
{
    char pad00[8];
    ScrapArray threats;
};

struct CombatThreatMap
{
    float FindThreats(Actor* actor, const Shape& shape, float a3, float a4, ScrapArray& out, const CombatThreat* threat) const;
    float CalculateThreatScore(Actor* actor, const Shape& shape, float afStartTime, float afEndTime, const CombatThreat* threat);
};

struct CombatThreat
{
    virtual void FUN_v0();
    virtual void FUN_v1();
    long refCount;
};

// src: PC_PDB_2019 0x1410a8ea0
float CombatThreatMap::CalculateThreatScore(Actor* apActor, const Shape& arShape, float afStartTime, float afEndTime, const CombatThreat* apIgnoreThreat)
{
    Wrapper w;
    ScrapArray* threats = &w.threats;
    threats->p0 = nullptr;
    threats->data = nullptr;
    threats->p2 = 0;
    BSTArrayBase_ctor(&threats->base);

    float score = FindThreats(apActor, arShape, afStartTime, afEndTime, *threats, apIgnoreThreat);

    CombatThreat** p = threats->data;
    if (p) {
        unsigned int cnt = threats->base.size;
        if (cnt) {
            unsigned __int64 n = cnt;
            do {
                CombatThreat* t = *p;
                if (t) {
                    if (_InterlockedDecrement(&t->refCount) == 0)
                        t->FUN_v1();
                }
                p = p + 1;
            } while (--n);
        }
        BSScrapArrayAllocator_Deallocate(threats);
        threats->base.size = 0;
    }
    BSTArrayBase_dtor(&threats->base);
    return score;
}
}   // namespace ns_CombatThreatMap_CalculateThreatScore_CombatMathUtilities

// @f4 0x1410a8f90  game/ai/combat/CombatThreatMap.cpp:896
namespace ns_CombatThreatMap_CalculateThreatScore_BSPointerHandle {
// src: PC_PDB_2019 0x1410a8f90

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle& other) { uiHandle = other.uiHandle; }
};


class CombatThreat {
public:
    virtual void unk00();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        T* pObj = m_pObject;
        if (pObj) {
            long c = _InterlockedDecrement(&pObj->m_uiRefCount);
            if (c == 0)
                pObj->DeleteThis();
        }
    }
};

void BSTArrayBase_ctor(BSTArrayBase* array) throw();
void BSTArrayBase_dtor(BSTArrayBase* array) throw();
void BSScrapArrayAllocator_Deallocate(void* allocator) throw();

struct BSScrapArrayAllocator {
    ScrapHeap* pScrapHeap;
    NiPointer<CombatThreat>* pData;
    uint32_t uiCapacity;
};

struct LocalBSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    LocalBSScrapArray() {
        pScrapHeap = 0;
        pData = 0;
        uiCapacity = 0;
        BSTArrayBase_ctor(this);
    }
    ~LocalBSScrapArray() {
        NiPointer<CombatThreat>* p = pData;
        if (p) {
            uint32_t n = size;
            if (n) {
                uint64_t count = n;
                do {
                    p->~NiPointer<CombatThreat>();
                    ++p;
                } while (--count);
            }
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct Shape {
    uint16_t unk00;
    uint8_t flag;
    uint8_t unk03;
    NiPoint3 location;
    float radius;
};

class CombatThreatMap {
public:
    float CalculateThreatScore(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                               const NiPoint3& arLocation, float afRadius, float afHealth,
                               float afStartTime, float afEndTime) const;
};

float CombatThreatMap_FindThreats_BSPointerHandle(const CombatThreatMap* self,
                    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                    const Shape& shape,
                    float afHealth, float afStartTime, float afEndTime,
                    LocalBSScrapArray& threatArray,
                    const CombatThreat* zero) throw();

float CombatThreatMap::CalculateThreatScore(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                                            const NiPoint3& arLocation, float afRadius, float afHealth,
                                            float afStartTime, float afEndTime) const
{
    LocalBSScrapArray threatArray;

    Shape shape;
    shape.flag = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
    shape.location.x = arLocation.x;
    shape.location.y = arLocation.y;
    shape.location.z = arLocation.z;
    shape.radius = afRadius;
    shape.unk00 = 0;
    shape.unk03 = 0;

    return CombatThreatMap_FindThreats_BSPointerHandle(this, ahActor, shape, afHealth, afStartTime, afEndTime, threatArray, 0);
}
}   // namespace ns_CombatThreatMap_CalculateThreatScore_BSPointerHandle

// @f4 0x1410a90d0  game/ai/combat/CombatThreatMap.cpp:908
namespace ns_CombatThreatMap_CheckLocationForThreats {
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct ShapeHeader {
  unsigned short flags;
  unsigned char type, mode;
};
struct QuerySphere : ShapeHeader {
  Point3 center;
  float radius;
  QuerySphere(const Point3 &p, float r) : center(p), radius(r) {
    flags = 0;
    type = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
    mode = 0;
  }
};
struct ThreatShape : ShapeHeader {
  unsigned char geometry[0x9c];
  ThreatShape() { type = 255; }
};
typedef bool (*Overlap)(const ThreatShape &, const QuerySphere &);
extern Overlap **CombatMathUtilities_pCheckIntersectionFunctionArray;
extern float fCombatThreatCheckLocationTime_uValue_str, AITimer_fTimer;
struct ActorHandle {
  unsigned value;
  bool operator==(const ActorHandle &h) const { return value == h.value; }
  bool operator!=(const ActorHandle &h) const { return value != h.value; }
  bool operator!() const { return value == 0; }
};
struct CombatThreat {
  char shapeState[0x48];
  float startTime, endTime;
  unsigned flags;
  ActorHandle source, target;
  bool accepts(const ActorHandle &id) const { return source != id && (!target || target == id); }
  bool CreateCollisionShape(float start, float end, ThreatShape &out) const;
};
struct ThreatWindow {
  const float &first, &last;
  bool overlaps(const CombatThreat &v) const {
    return !(v.startTime - AITimer_fTimer > last) && v.endTime - AITimer_fTimer >= first;
  }
};
struct ThreatEntry {
  unsigned key;
  CombatThreat *value;
  ThreatEntry *next;
};
struct CombatThreatMap;
struct ThreatIterator {
  enum Position { First, End };
  ThreatIterator(const CombatThreatMap &table, Position position);
  ThreatEntry *entry;
  ThreatEntry *limit;

  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  ThreatIterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  ThreatEntry *operator->() const { return entry; }
  bool operator!=(const ThreatIterator &other) const { return entry != other.entry; }
};

struct BSReadWriteLock {
  void BSReadWriteLock_LockForRead();
  void BSReadWriteLock_UnlockRead();
};
struct ThreatReadGuard {
  BSReadWriteLock *lock;
  explicit ThreatReadGuard(BSReadWriteLock &source) : lock(&source) { lock->BSReadWriteLock_LockForRead(); }
  void release() {
    if (lock) {
      lock->BSReadWriteLock_UnlockRead();
      lock = 0;
    }
  }
};
struct CombatThreatMap {
  char managerState[0x10];
  unsigned flags, capacity, freeCount, lastFree;
  ThreatEntry *ThreatMap_pTerminator;
  void *allocator;
  ThreatEntry *ThreatMap_pTable;
  BSReadWriteLock Lock;
  unsigned size() const { return capacity - freeCount; }
};
inline ThreatIterator::ThreatIterator(const CombatThreatMap &t, Position position) : entry(0), limit(0) {
  if (position == First) {
    if (t.ThreatMap_pTable) {
      limit = t.ThreatMap_pTable + t.capacity;
      entry = t.ThreatMap_pTable;
      skip();
    }
  } else {
    entry = t.ThreatMap_pTable ? t.ThreatMap_pTable + t.capacity : 0;
    limit = entry;
  }
}

bool CombatThreatMap_CheckLocationForThreats(CombatThreatMap &map, const ActorHandle &ahActor, const Point3 &arLocation, float afRadius,
                   float afStartTime) {
  bool hit = false;
  if (map.size()) {
    float endTime = fCombatThreatCheckLocationTime_uValue_str + afStartTime;
    ThreatWindow window = {afStartTime, endTime};
    QuerySphere locationShape(arLocation, afRadius);

    ThreatReadGuard guard(map.Lock);
    ThreatIterator it(map, ThreatIterator::First);
    ThreatIterator end(map, ThreatIterator::End);
    enum VisitResult { Stop, Continue };
    VisitResult action = Continue;
    for (; it != end && action == Continue; ++it) {
      const ActorHandle id = ahActor;
      const CombatThreat &threat = *it->value;

      if (threat.accepts(id) && window.overlaps(threat)) {
        const QuerySphere &query = locationShape;
        ThreatShape shape;
        if (threat.CreateCollisionShape(window.first, window.last, shape) &&
            CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][query.type](shape, query))
          hit = true;
      }
      action = hit ? Stop : Continue;
    }
    guard.release();
  }
  return hit;
}
}   // namespace ns_CombatThreatMap_CheckLocationForThreats

// @f4 0x1410a93f0  game/ai/combat/CombatThreatMap.cpp:1019
namespace ns_CombatThreatMap_SaveGame {
struct SaveStream;

void BGSSaveGameBuffer_SaveVariableSizedValue(SaveStream* stream, uint32_t count);

// Writes each table entry to the stream it captures.
struct WriteEntryFunctor
{
    SaveStream** stream;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t unk0C;

    uint32_t size() const { return capacity - free; }
    void BSTScatterTableBase_ForEachImpl_lambda_382bbbf8(WriteEntryFunctor& functor);
};

struct AITimeStamp
{
    void AITimeStamp_SaveGame(SaveStream* stream);
};

struct CombatThreatMap
{
    uint8_t unk00[0x10];
    EntryTable entries;
    uint8_t unk20[0x20];
    AITimeStamp trailing;

    void CombatThreatMap_SaveGame(SaveStream* stream);
};

void CombatThreatMap::CombatThreatMap_SaveGame(SaveStream* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, entries.size());
    WriteEntryFunctor functor = { &apSaveGameBuffer };
    entries.BSTScatterTableBase_ForEachImpl_lambda_382bbbf8(functor);
    trailing.AITimeStamp_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatThreatMap_SaveGame

// @f4 0x1410a9450  game/ai/combat/CombatThreatMap.cpp:1031
namespace ns_CombatThreatMap_LoadGame {
// src: PC_PDB_2019 0x1410a9450

namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}



// src: PC_PDB_2019 (NiRefObject part of CombatObject; vtable slots from the code)
class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019
class CombatThreat : public CombatObject
{
};


// src: symbol map (CombatObjectT<T, Manager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static T* Load(LoadBuffer* apLoadGameBuffer);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    // The release a destructor would do, written out.  src: reasoned name
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value.m_pObject = 0;
            entry->value = arValue.m_pObject;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue.m_pObject;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value.m_pObject = 0;
            free->value = arValue.m_pObject;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value.m_pObject = 0;
            entry->value = arValue.m_pObject;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<uint32_t, NiPointer<CombatThreat>, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, NiPointer<CombatThreat>,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    ThreatTraits;

// src: PC_PDB_2019 (BSTHashMap<unsigned int, NiPointer<CombatThreat>, BSTDefaultScatterTable>)
struct ThreatHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<ThreatTraits> m_table;  // 08
};

// src: PC_PDB_2019 (BSTSingletonSDM base)
class CombatThreatMapBase
{
public:
    void* pad00;
};

// src: PC_PDB_2019
class CombatThreatMap : public CombatThreatMapBase
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    ThreatHashMap ThreatMap;                // 08
    uint64_t Lock;                          // 38 (BSReadWriteLock)
    AITimeStamp fLastThreatAddedTimeStamp;  // 40
};

// src: PC_PDB_2019 0x1410a9450
void CombatThreatMap::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        uint32_t ithreatID;
        NiPointer<CombatThreat> spthreat;
        apLoadGameBuffer->LoadFormID(ithreatID);
        spthreat = static_cast<CombatThreat*>(CombatObjectSaved::Load(apLoadGameBuffer));
        ThreatMap.m_table.SetAt(ithreatID, spthreat);
        spthreat.Release();
    }
    fLastThreatAddedTimeStamp.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatThreatMap_LoadGame

// @f4 0x1410a97d0  game/ai/combat/CombatThreatMap.cpp:962
namespace ns_CombatThreatMap_CalculateExplosionThreatRadius {
float CombatFormulas_CalcExplosionDamageDistance(float, float, float, float);

extern float fCombatThreatExplosionMinimumDamage_uValue_str;
extern float real_bf800000;
extern float fCombatThreatExplosionMinimumRadius_uValue_str;

float CombatThreatMap_CalculateExplosionThreatRadius(uint64_t self, uint64_t apExplosion)
{
    const float value1 = *reinterpret_cast<const float*>(apExplosion + 0x120);
    const float value2 = fCombatThreatExplosionMinimumDamage_uValue_str;
    if (!(value1 > value2)) {
        const float value3 = real_bf800000;
        return value3;
    }
    const float value3 = *reinterpret_cast<const float*>(apExplosion + 0x128);
    const float value4 = *reinterpret_cast<const float*>(apExplosion + 0x124);
    const float callResult1 = CombatFormulas_CalcExplosionDamageDistance(value4, value3, value1, value2);
    const float value6 = fCombatThreatExplosionMinimumRadius_uValue_str;
    if (callResult1 > value6) {
        return callResult1;
    }
    const float value7 = real_bf800000;
    return value7;
}
}   // namespace ns_CombatThreatMap_CalculateExplosionThreatRadius

// @f4 0x1410a9860  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatThreatMap_lambda_1556aa87_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatThreatMap_lambda_1556aa87_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatThreatMap_lambda_1556aa87_operator_call

// @f4 0x1410a98d0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatThreatMap_lambda_f38caf01_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatThreatMap_lambda_f38caf01_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatThreatMap_lambda_f38caf01_operator_call

// @f4 0x1410a9940  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatThreatMap_lambda_37c0ec26_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatThreatMap_lambda_37c0ec26_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatThreatMap_lambda_37c0ec26_operator_call

// @f4 0x1410a99e0  game/ai/combat/CombatThreatMap.cpp:756
namespace ns_CombatThreatMap_lambda_9c04280e_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};


class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


// src: PC_PDB_2019 (Actor: its position at 0xd0)
class Actor
{
public:
    ActorHandle GetActorHandle();

    char cData00[0xd0];
    char kPosition[0xc];   // 0xd0 (NiPoint3)

    const NiPoint3& GetPosition() const { return *reinterpret_cast<const NiPoint3*>(kPosition); }
};

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatThreat: the attacker and target handles at 0x54/0x58, its time window at 0x48/0x4c, the sort key at 0x34)
class CombatThreat
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual bool IsInRange(const NiPoint3& arPosition, float afRadius) const;   // slot 8 (+0x40)

    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(const ActorHandle& arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    bool CheckCollision(const CombatMathUtilities::Shape& arShape, float afStartTime, float afEndTime) const;

    char cData08[0x34 - 0x8];
    float fPriority;          // 0x34
    char cData38[0x48 - 0x38];
    float fStartTime;         // 0x48
    float fEndTime;           // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker;    // 0x54
    ActorHandle hTarget;      // 0x58
};

// src: PC_PDB_2019 (NiPointer: the object)
template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};


// src: PC_PDB_2019 (BSTArray over the scrap allocator: data at 8, size at 0x18)
template <class T, class Allocator>
class BSTArray
{
public:
    bool Insert(unsigned int auiIndex, const T& arItem);

    // Inserts the item at its place in the array sorted by the functor; returns the index, or -1.
    template <class F>
    __forceinline unsigned int InsertSorted(const T& arItem, F& arCompare)
    {
        unsigned int uiIndex = (unsigned int)-1;
        int iLow = 0;
        if (uiSize == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            int iHigh = uiSize - 1;
            while (iLow <= iHigh && uiIndex == (unsigned int)-1)
            {
                const int iMiddle = iLow + ((iHigh - iLow) >> 1);
                const int iResult = arCompare(arItem, (*this)[iMiddle]);
                if (iResult > 0)
                    iLow = iMiddle + 1;
                else if (iResult < 0)
                    iHigh = iMiddle - 1;
                else
                    uiIndex = iMiddle;
            }
            if (uiIndex == (unsigned int)-1)
                uiIndex = iLow;
        }
        if (uiIndex != (unsigned int)-1)
            Insert(uiIndex, arItem);
        return uiIndex;
    }

    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    char cData00[0x8];
    T* pData;                  // 0x08
    char cData10[0x18 - 0x10];
    unsigned int uiSize;       // 0x18
};

// Orders threats by priority, highest first.
struct ThreatPriorityCompare
{
    int operator()(const NiPointer<CombatThreat>& arspA, const NiPointer<CombatThreat>& arspB) const
    {
        return !(arspA->fPriority <= arspB->fPriority) ? -1 : 1;
    }
};

extern float AITimer_fTimer;   // the current combat time

// The lambda in the combat threat map that collects the threats aimed at the actor, sorted by priority.
class lambda_9c04280e47993e33d810220192b6c744
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatThreat* const& rpIgnoredThreat;
    Actor* const& rpActor;
    const float& rfStartTime;
    const float& rfEndTime;
    const float& rfRadius;
    const CombatMathUtilities::Shape& rShape;
    BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& rThreats;
};

// src: PC_PDB_2019 0x1410a99e0
BSContainer::ForEachResult lambda_9c04280e47993e33d810220192b6c744::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    CombatThreat* pThreat = arspThreat.get();
    if (pThreat != rpIgnoredThreat)
    {
        if (pThreat->ThreatensActor(rpActor->GetActorHandle())
            && !(arspThreat->fStartTime - AITimer_fTimer > rfEndTime)
            && arspThreat->fEndTime - AITimer_fTimer >= rfStartTime
            && arspThreat->IsInRange(rpActor->GetPosition(), rfRadius)
            && arspThreat->CheckCollision(rShape, rfStartTime, rfEndTime))
        {
            ThreatPriorityCompare kCompare;
            rThreats.InsertSorted(arspThreat, kCompare);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatThreatMap_lambda_9c04280e_operator_call

// @f4 0x1410a9b90  game/ai/combat/CombatThreatMap.cpp:839
namespace ns_CombatThreatMap_lambda_d01f0cae_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatThreat: the attacker and target handles at 0x54/0x58, its time window at 0x48/0x4c, the sort key at 0x34)
class CombatThreat
{
public:
    bool CheckCollision(const CombatMathUtilities::Shape& arShape, float afStartTime, float afEndTime) const;

    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(ActorHandle arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    char cData00[0x34];
    float fPriority;          // 0x34
    char cData38[0x48 - 0x38];
    float fStartTime;         // 0x48
    float fEndTime;           // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker;    // 0x54
    ActorHandle hTarget;      // 0x58
};

// src: PC_PDB_2019 (NiPointer: the object)
template <class T>
class NiPointer
{
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};


// src: PC_PDB_2019 (BSTArray over the scrap allocator: data at 8, size at 0x18)
template <class T, class Allocator>
class BSTArray
{
public:
    bool Insert(unsigned int auiIndex, const T& arItem);

    // Inserts the item at its place in the array sorted by the functor; returns the index, or -1.
    template <class F>
    __forceinline unsigned int InsertSorted(const T& arItem, F& arCompare)
    {
        unsigned int uiIndex = (unsigned int)-1;
        int iLow = 0;
        if (uiSize == 0)
        {
            uiIndex = iLow;
        }
        else
        {
            int iHigh = uiSize - 1;
            while (iLow <= iHigh && uiIndex == (unsigned int)-1)
            {
                const int iMiddle = iLow + ((iHigh - iLow) >> 1);
                const int iResult = arCompare(arItem, (*this)[iMiddle]);
                if (iResult > 0)
                    iLow = iMiddle + 1;
                else if (iResult < 0)
                    iHigh = iMiddle - 1;
                else
                    uiIndex = iMiddle;
            }
            if (uiIndex == (unsigned int)-1)
                uiIndex = iLow;
        }
        if (uiIndex != (unsigned int)-1)
            Insert(uiIndex, arItem);
        return uiIndex;
    }

    T& operator[](unsigned int auiIndex) { return pData[auiIndex]; }

    char cData00[0x8];
    T* pData;                  // 0x08
    char cData10[0x18 - 0x10];
    unsigned int uiSize;       // 0x18
};

// Orders threats by priority, highest first.
struct ThreatPriorityCompare
{
    int operator()(const NiPointer<CombatThreat>& arspA, const NiPointer<CombatThreat>& arspB) const
    {
        return !(arspA->fPriority <= arspB->fPriority) ? -1 : 1;
    }
};

extern float AITimer_fTimer;   // the current combat time

// The lambda in the combat threat map that collects the threats aimed at the actor in a time window, sorted by priority.
class lambda_d01f0cae6567f8c47dea01d1ea997392
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatThreat* const& rpIgnoredThreat;
    const ActorHandle& rhActor;
    const float& rfStartTime;
    const float& rfEndTime;
    const CombatMathUtilities::Shape& rShape;
    BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>& rThreats;
};

// src: PC_PDB_2019 0x1410a9b90
BSContainer::ForEachResult lambda_d01f0cae6567f8c47dea01d1ea997392::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    CombatThreat* pThreat = arspThreat.get();
    if (pThreat != rpIgnoredThreat
        && pThreat->ThreatensActor(rhActor)
        && !(pThreat->fStartTime - AITimer_fTimer > rfEndTime)
        && pThreat->fEndTime - AITimer_fTimer >= rfStartTime
        && pThreat->CheckCollision(rShape, rfStartTime, rfEndTime))
    {
        ThreatPriorityCompare kCompare;
        rThreats.InsertSorted(arspThreat, kCompare);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatThreatMap_lambda_d01f0cae_operator_call

// @f4 0x1410a9d10  game/ai/combat/CombatThreatMap.cpp:916
namespace ns_CombatThreatMap_lambda_42492db2_operator_call {
namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t uiShapeID;     // inferred
        uint8_t uiShapeType;    // inferred
    };

    class GenericShape
    {
    public:
        union
        {
            Shape header;
            // CreateCollisionShape copies each concrete shape into this 160-byte buffer.
            unsigned char shapeData[160];
        };
    };
}

using CombatMathUtilities::Shape;
using CombatMathUtilities::GenericShape;

typedef bool (*CollisionTest)(const Shape&, const Shape&);
extern CollisionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;
extern float AITimer_fTimer;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// The source and target are serialized as reference handles.
template<unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iHandle(rhs.iHandle) {}
    bool operator!=(const BSUntypedPointerHandle& rhs) const { return iHandle != rhs.iHandle; }
    bool operator==(const BSUntypedPointerHandle& rhs) const { return iHandle == rhs.iHandle; }
    operator bool() const { return iHandle != 0; }
};
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


class AITimeStamp
{
public:
    float fTime;  // inferred
};

class CombatThreat : public NiRefObject
{
public:
    // kLocation, kAngles and fRadius are inferred from CreateCollisionShape; other names unknown.
    unsigned int uiUnknown10;
    unsigned int uiUnknown14;
    NiPoint3 kLocation;
    NiPoint3 kAngles;  // passed to NiMatrix3::FromEulerAnglesZYX
    float fRadius;
    float uiUnknown34;  // meaning unknown
    float uiUnknown38;  // meaning unknown
    float uiUnknown3C;  // meaning unknown
    float uiUnknown40;  // meaning unknown
    float uiUnknown44;  // meaning unknown
    AITimeStamp startTime;
    AITimeStamp endTime;
    unsigned int uiUnknown50;
    BSPointerHandle<Actor> sourceHandle;
    BSPointerHandle<Actor> targetHandle;

protected:
    friend struct lambda_42492db2c56243c15d783fe48a92317a;
    bool CreateCollisionShape(float, float, GenericShape&) const;
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

struct lambda_42492db2c56243c15d783fe48a92317a
{
    // Captures inferred from CheckLocationForThreats.
    const BSPointerHandle<Actor>& actorHandle;
    const float& start;
    const float& end;
    const Shape& query;
    bool& found;

    BSContainer::ForEachResult operator()(const unsigned int& __formal, const NiPointer<CombatThreat>& arspThreat) const;
};

// src: PC_PDB_2019 0x1410a9d10
BSContainer::ForEachResult lambda_42492db2c56243c15d783fe48a92317a::operator()(
    const unsigned int& __formal, const NiPointer<CombatThreat>& arspThreat) const
{
    const BSPointerHandle<Actor> actor = actorHandle;
    const CombatThreat& threat = *arspThreat.m_pObject;
    if (threat.sourceHandle != actor
        && (!threat.targetHandle || threat.targetHandle == actor)
        && !(threat.startTime.fTime - AITimer_fTimer > end)
        && threat.endTime.fTime - AITimer_fTimer >= start)
    {
        const Shape& locationShape = query;
        GenericShape shape;
        shape.header.uiShapeType = 0xff;
        if (threat.CreateCollisionShape(start, end, shape)
            && CombatMathUtilities_pCheckIntersectionFunctionArray[shape.header.uiShapeType][locationShape.uiShapeType](shape.header, locationShape))
            found = true;
    }

    return found ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_CombatThreatMap_lambda_42492db2_operator_call

// @f4 0x1410a9df0  game/ai/combat/CombatThreatMap.cpp:944
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatThreatMap_lambda_6945c082_operator_call {
#define NIPOINT3OPS_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace CombatMathUtilities
{
    class Shape;
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: the handle bits; copied member-wise)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;   // 0x0
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class U>
inline bool operator==(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits == arRhs.iBits;
}

template <class T, class U>
inline bool operator!=(const BSPointerHandle<T, U>& arLhs, const BSPointerHandle<T, U>& arRhs)
{
    return arLhs.iBits != arRhs.iBits;
}

// src: PC_PDB_2019 (CombatObjectBase: the class type in slot 2)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void unresolved_vfunc_1();
    virtual unsigned int GetObjectType() const;   // slot 2 (+0x10)

    static unsigned int GenerateClassType(const char* apName);
};

// src: PC_PDB_2019 (CombatThreat: position 0x18, radius 0x30, time window 0x48/0x4c, attacker/target 0x54/0x58, velocity 0x5c)
class CombatThreat : public CombatObjectBase
{
public:
    // Whether the threat comes from someone else and is aimed at the actor (or at no one in particular).
    bool ThreatensActor(ActorHandle arhActor) const
    {
        return hAttacker != arhActor && (!hTarget.iBits || hTarget == arhActor);
    }

    char cData08[0x18 - 0x8];
    NiPoint3 kPosition;    // 0x18
    char cData24[0x30 - 0x24];
    float fRadius;         // 0x30
    char cData34[0x48 - 0x34];
    float fStartTime;      // 0x48
    float fEndTime;        // 0x4c
    char cData50[0x54 - 0x50];
    ActorHandle hAttacker; // 0x54
    ActorHandle hTarget;   // 0x58
    NiPoint3 kVelocity;    // 0x5c
};

extern unsigned int CombatThreatExplosion_GetClassType_local_static_guard;   // first-use guard of the class type below
extern unsigned int CombatThreatExplosion_GetClassType_uiclassType;   // CombatThreatExplosion's class type

// src: PC_PDB_2019 (CombatThreatExplosion: a threat from an explosion)
class CombatThreatExplosion : public CombatThreat
{
public:
    static unsigned int GetClassType()
    {
        if (!(CombatThreatExplosion_GetClassType_local_static_guard & 1))
        {
            CombatThreatExplosion_GetClassType_local_static_guard |= 1;
            CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatExplosion");
        }
        return CombatThreatExplosion_GetClassType_uiclassType;
    }
};

template <class T>
class NiPointer
{
public:
    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPathingAvoidNode: a sphere to keep away from)
struct BSPathingAvoidNode
{
    NiPoint3 kCenter;   // 0x00
    char cData0C[0x18 - 0xc];
    float fRadius;      // 0x18
    float fCost;        // 0x1c
    int eType;          // 0x20

    void SetSphere(const NiPoint3& arCenter, float afRadius) { eType = 4; fRadius = afRadius; kCenter = arCenter; }
};

// src: PC_PDB_2019 (CombatPathingRequest: the actor's handle at 0x140)
class CombatPathingRequest
{
public:
    void AddAvoidNode(const BSPathingAvoidNode& arNode);   // AddAvoidNode

    char cData00[0x140];
    ActorHandle hActor;   // 0x140
};

extern float AITimer_fTimer;   // the current combat time
extern SettingT<GameSettingCollection> fCombatThreatSetupPathStartTime;
extern SettingT<GameSettingCollection> fCombatThreatSetupPathEndTime;
extern SettingT<GameSettingCollection> fCombatThreatSetupPathAnticipateTime;
extern SettingT<GameSettingCollection> fCombatThreatSetupPathAvoidNodeCost;

// The lambda in the combat threat map that adds an avoid node for each explosion threatening the pathing actor.
class lambda_6945c082a0351eb8eb2746ffe9620434
{
public:
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const;

    CombatPathingRequest* const& rpRequest;
};

// src: PC_PDB_2019 0x1410a9df0
BSContainer::ForEachResult lambda_6945c082a0351eb8eb2746ffe9620434::operator()(unsigned int, const NiPointer<CombatThreat>& arspThreat) const
{
    if (arspThreat->GetObjectType() == CombatThreatExplosion::GetClassType())
    {
        CombatPathingRequest* pRequest = rpRequest;
        CombatThreat* pThreat = arspThreat.get();
        if (pThreat->ThreatensActor(pRequest->hActor)
            && !(pThreat->fStartTime - AITimer_fTimer > fCombatThreatSetupPathEndTime.uValue.f)
            && pThreat->fEndTime - AITimer_fTimer >= fCombatThreatSetupPathStartTime.uValue.f)
        {
            BSPathingAvoidNode kNode;
            kNode.SetSphere(fCombatThreatSetupPathAnticipateTime.uValue.f * pThreat->kVelocity + pThreat->kPosition, arspThreat->fRadius);
            kNode.fCost = fCombatThreatSetupPathAvoidNodeCost.uValue.f;
            pRequest->AddAvoidNode(kNode);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatThreatMap_lambda_6945c082_operator_call
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1410a9f40  game/ai/combat/CombatThreatMap.cpp:1023
namespace ns_CombatThreatMap_lambda_382bbbf8_operator_call {
extern "C" void BGSSaveGameBuffer_SaveFormID(void* self, uint32_t value, uint32_t flags);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* value);

extern "C" int CombatThreatMap_lambda_382bbbf8_operator_call(void** self, uint32_t* ithreatID, void** spthreat)
{
    void* inner = *self;
    BGSSaveGameBuffer_SaveFormID(*static_cast<void**>(inner), *ithreatID, 0);
    CombatObjectT_Save_CombatObject(*static_cast<void**>(*self), *spthreat);
    return BSContainer::Continue;
}
}   // namespace ns_CombatThreatMap_lambda_382bbbf8_operator_call

// @f4 0x1410a9fa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatThreatMap_lambda_29587eb7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatThreatMap_lambda_29587eb7_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatThreatMap_lambda_29587eb7_operator_call

// @f4 0x1410aa020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatThreatMap_lambda_cf2bf8c2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatThreatMap_lambda_cf2bf8c2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatThreatMap_lambda_cf2bf8c2_operator_call

// @f4 0x1410aa0a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatThreatMap_lambda_2f8655f8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatThreatMap_lambda_2f8655f8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatThreatMap_lambda_2f8655f8_operator_call

// @f4 0x1410aa130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatThreatMap_lambda_367007b3_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatThreatMap_lambda_367007b3_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatThreatMap_lambda_367007b3_operator_call

// @f4 0x1410aa180  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatThreatMap_lambda_367007b3_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1410aa200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatThreatMap_lambda_50354582_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatThreatMap_lambda_50354582_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatThreatMap_lambda_50354582_operator_call

// @f4 0x1410aa220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatThreatMap_lambda_50354582_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatThreatMap_lambda_50354582_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatThreatMap_lambda_50354582_helper_func_cdecl

// @f4 0x1410aa250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatThreatMap_lambda_2d00aead_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatThreatMap_lambda_2d00aead_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatThreatMap_lambda_2d00aead_operator_call

// @f4 0x1410aa2a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatThreatMap_lambda_2d00aead_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatThreatMap_lambda_2d00aead_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatThreatMap_lambda_2d00aead_helper_func_cdecl

// @f4 0x1410aa340  game/ai/combat/CombatMathUtilities.h:321
struct Rec { char b[0xa0]; };

Rec* CombatMathUtilities_GenericShape_ctor_SweptShape_Capsule_CombatThreatMap(Rec* dst, const Rec* src) {
    memcpy_s(dst, 0xa0, src, 0x44);
    return dst;
}

// @f4 0x1410aa370  game/ai/combat/CombatMathUtilities.h:321
uint64_t CombatMathUtilities_GenericShape_ctor_SweptShape_Cone_CombatThreatMap(uint64_t self, uint64_t arShape)
{
    static_cast<uint32_t>(memcpy_s(reinterpret_cast<void*>(self), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x48) + 0x58)), reinterpret_cast<const void*>(arShape), static_cast<size_t>(0x48)));
    return self;
}

// @f4 0x1410aa3a0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat {
struct CombatThreat {
    virtual ~CombatThreat();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    CombatThreat* ptr;

    __forceinline ~NiPtr() {
        CombatThreat* p = ptr;
        if (p) {
            long c = _InterlockedDecrement(&p->refCount);
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

    __forceinline NiPtr& operator=(const NiPtr& o) {
        CombatThreat* old = ptr;
        CombatThreat* np = o.ptr;
        if (old != np) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old) {
                long c = _InterlockedDecrement(&old->refCount);
                if (c == 0) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    NiPtr* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x1410aa3a0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat

// @f4 0x1410aa530  game/ai/combat/CombatMathUtilities.h:508
namespace ns_CombatMathUtilities_CreateGenericMovingShape_Capsule {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_Capsule_2), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa530
template <>
GenericShape CreateGenericMovingShape<SweptShape<Capsule>>(
    const SweptShape<Capsule>& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<SweptShape<Capsule>>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CreateGenericMovingShape_Capsule

// @f4 0x1410aa710  game/ai/combat/CombatMathUtilities.h:508
namespace ns_CombatMathUtilities_CreateGenericMovingShape_Cone {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_Cone_2), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa710
template <>
GenericShape CreateGenericMovingShape<SweptShape<Cone>>(
    const SweptShape<Cone>& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<SweptShape<Cone>>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CreateGenericMovingShape_Cone

// @f4 0x1410aa900  game/ai/combat/CombatMathUtilities.h:508
namespace ns_CombatMathUtilities_CreateGenericMovingShape_CombatMathUtilities_Capsule {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_Capsule), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aa900
template <>
GenericShape CreateGenericMovingShape<Capsule>(
    const Capsule& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Capsule>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CreateGenericMovingShape_CombatMathUtilities_Capsule

// @f4 0x1410aaac0  game/ai/combat/CombatMathUtilities.h:508
namespace ns_CombatMathUtilities_CreateGenericMovingShape_CombatMathUtilities_Cone {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_Cone), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aaac0
template <>
GenericShape CreateGenericMovingShape<Cone>(
    const Cone& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Cone>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CreateGenericMovingShape_CombatMathUtilities_Cone

// @f4 0x1410aac80  game/ai/combat/CombatMathUtilities.h:508
namespace ns_CombatMathUtilities_CreateGenericMovingShape_CombatMathUtilities_Sphere {
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class Capsule : public ShapeT<Capsule> {
public:
    NiPoint3 P1;
    NiPoint3 P2;
    float fRadius;
    float fLength;
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans, bool abMoved)
        : ShapeT<SweptShape<T> >(CombatMathUtilities_ShapeT_uiShapeType_Sphere), mShape(arShape), Translation(arTrans) {
        this->bMoved = abMoved;
    }
};

class GenericShape {
public:
    uint8_t data[0xa0];

    template <class T>
    explicit GenericShape(const T& arShape) {
        memcpy_s(data, sizeof(data), &arShape, sizeof(T));
    }
};

template <class T>
GenericShape CreateGenericMovingShape(const T& arShape, const NiPoint3& arTranslation);

// src: PC_PDB_2019 0x1410aac80
template <>
GenericShape CreateGenericMovingShape<Sphere>(
    const Sphere& arShape,
    const NiPoint3& arTranslation) {
    return (arTranslation.SqrLength() > 1e-4f)
        ? GenericShape(SweptShape<Sphere>(arShape, arTranslation, true))
        : GenericShape(arShape);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CreateGenericMovingShape_CombatMathUtilities_Sphere

// @f4 0x1410aae10  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_CombatThreatMap {
void FindFirstGreaterEqualSorted_NiPointer_CombatThreat_SortThreatFunctor_BSScrapArrayAllocator_bool(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_CombatThreatMap(void* arArray, void* arValue, void* arFunctor)
{
	char bignore[8];
	FindFirstGreaterEqualSorted_NiPointer_CombatThreat_SortThreatFunctor_BSScrapArrayAllocator_bool(arArray, arValue, arFunctor, bignore);
}
}   // namespace ns_FindFirstGreaterEqualSorted_CombatThreatMap

// @f4 0x1410aaf50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_382bbbf8 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}



// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void SaveFormID(uint32_t formID, uint32_t flags);
};

// A combat object that can be saved.  src: modding community (Buffout 4 PDB, name)
class CombatObject {
};

// A threat known to a combat group.  src: modding community (Buffout 4 PDB, name)
class CombatThreat : public CombatObject {
};

// The save and load of combat objects.  src: modding community (Buffout 4 PDB, name)
struct CombatObjectSaver {
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A hash table: ids to combat threats.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ThreatTable {
public:
    struct Entry {
        uint32_t key;
        NiPointer<CombatThreat> value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_382bbbf87f95e89384b6439a3acf70c8_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_382bbbf8(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_382bbbf87f95e89384b6439a3acf70c8_: saves each threat with its id (its type has no name in C++).
struct SaveThreats {
    BGSSaveGameBuffer*& buffer;

    BSContainer::ForEachResult operator()(uint32_t& id, NiPointer<CombatThreat>& threat)
    {
        buffer->SaveFormID(id, 0);
        CombatObjectSaver::CombatObjectT_Save_CombatObject(buffer, threat);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void ThreatTable::BSTScatterTableBase_ForEachImpl_lambda_382bbbf8<SaveThreats>(SaveThreats& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_382bbbf8

// @f4 0x1410ab000  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_42492db2 {
// Scatter table entry: 0x18 bytes (key: 4 bytes, value: 8 bytes (NiPointer), pNext: 8 bytes)
// src: PDB 1.10.155
struct ScatterEntry {
    uint32_t Key;
    char pad_4[4];
    __int64 Value;
    ScatterEntry* pNext;
};

// Scatter table base: uiSize at 0x4, pTable at 0x20
// src: PDB 1.10.155
struct ScatterTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    ScatterEntry* pTable;
};

// Forward declaration of the lambda's operator()
int CombatThreatMap_lambda_42492db2_operator_call(__int64 pFunctor, uint32_t key, __int64* pValue);

void BSTScatterTableBase_ForEachImpl_lambda_42492db2(ScatterTable* pTableBase, __int64 aFunctor)
{
    ScatterEntry* pTable = pTableBase->pTable;
    ScatterEntry* pEnd = nullptr;
    ScatterEntry* pCurrent = nullptr;
    ScatterEntry* pScanEnd = nullptr;

    if (pTable != nullptr) {
        pCurrent = pTableBase->pTable;
        pScanEnd = &pTable[pTableBase->uiSize];
        while (pCurrent < pScanEnd ? pCurrent->pNext == nullptr : false)
            ++pCurrent;
    }
    if (pTableBase->pTable != nullptr)
        pEnd = &pTable[pTableBase->uiSize];

    int result = 1;
    while (pCurrent != pEnd) {
        if (result != 1)
            break;
        result = CombatThreatMap_lambda_42492db2_operator_call(aFunctor, pCurrent->Key, &pCurrent->Value);
        do
            ++pCurrent;
        while (pCurrent < pScanEnd && pCurrent->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_42492db2

// @f4 0x1410ab0a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6945c082 {
int CombatThreatMap_lambda_6945c082_operator_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_lambda_6945c082(EntryTable* table, void* aFunctor)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = CombatThreatMap_lambda_6945c082_operator_call(aFunctor, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6945c082

// @f4 0x1410ab140  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9c04280e {
int CombatThreatMap_lambda_9c04280e_operator_call(void* context, uint32_t id, void* value);
struct ListEntry { uint32_t id; uint32_t hint; void* value; void* owner; };
class EntryTable { public:
    uint32_t flag; uint32_t count; uint64_t reserved08; uint64_t reserved10; uint64_t reserved18; ListEntry* entries; };
struct Iter { ListEntry* cur; ListEntry* end;
  bool atEmpty() const { return cur < end && cur->owner == 0; } };
int BSTScatterTableBase_ForEachImpl_lambda_9c04280e(EntryTable* table, void* aFunctor)
{
    ListEntry* it = 0; ListEntry* end = 0;
    if (table->entries) {
        Iter i; i.cur = table->entries; i.end = i.cur + table->count;
        while (i.atEmpty()) ++i.cur;
        it = i.cur; end = i.end;
    }

    ListEntry* stop = 0;
    if (table->entries)
        stop = table->entries + table->count;
    int result = 1;
    while (it != stop) {
        if (result != 1)
            break;
        result = CombatThreatMap_lambda_9c04280e_operator_call(aFunctor, it->id, &it->value);
        do {
            ++it;
        } while (it < end && it->owner == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9c04280e

// @f4 0x1410ab1e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d01f0cae {
// One slot in the threat scatter table.  // src: PDB 1.10.155
struct ThreatTableEntry {
    uint32_t key;                  // Key
    uint32_t unusedKeyPadding;
    void* value;                   // Value (NiPointer<CombatThreat>)
    ThreatTableEntry* pNext;
};

// Header of the threat scatter table.  // src: PDB 1.10.155
struct CombatThreatTable {
    uint32_t unusedHeader0;
    uint32_t uiSize;
    uint64_t unusedHeader8;
    uint64_t unusedHeader10;
    uint64_t unusedHeader18;
    ThreatTableEntry* pTable;
};

// Invokes the caller's functor on one populated slot.
int CombatThreatMap_lambda_d01f0cae_operator_call(void* functor, uint32_t key, void* value);

void BSTScatterTableBase_ForEachImpl_lambda_d01f0cae(CombatThreatTable* table, void* aFunctor) {
    ThreatTableEntry* pTable = table->pTable;
    ThreatTableEntry* last = nullptr;
    ThreatTableEntry* current = nullptr;
    ThreatTableEntry* end = nullptr;
    if (pTable != nullptr) {
        current = table->pTable;
        end = &pTable[table->uiSize];
        while (current < end ? current->pNext == nullptr : false)
            ++current;
    }
    if (table->pTable != nullptr)
        last = &pTable[table->uiSize];
    int keepGoing = 1;
    while (current != last) {
        if (keepGoing != 1)
            break;
        keepGoing = CombatThreatMap_lambda_d01f0cae_operator_call(aFunctor, current->key, &current->value);
        do
            ++current;
        while (current < end && current->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d01f0cae

// @f4 0x1410ab280  game/ai/combat/CombatThreatMap.h:196
namespace ns_CombatThreatMap_ForEachThreat_lambda_42492db2 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_lambda_42492db2(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_lambda_6945c082(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_lambda_9c04280e(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class CombatThreatMap {
public:
    void CombatThreatMap_ForEachThreat_lambda_42492db2(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_lambda_6945c082(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_lambda_9c04280e(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock Lock;     // 38
};

// Visits every entry while holding the read lock.
void CombatThreatMap::CombatThreatMap_ForEachThreat_lambda_42492db2(TableVisitor& arFunctor)
{
    BSAutoReadLock locker(&Lock);
    entries.BSTScatterTableBase_ForEachImpl_lambda_42492db2(arFunctor);
}
}   // namespace ns_CombatThreatMap_ForEachThreat_lambda_42492db2

// @f4 0x1410ab2d0  game/ai/combat/CombatThreatMap.h:196
namespace ns_CombatThreatMap_ForEachThreat_lambda_6945c082 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_lambda_42492db2(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_lambda_6945c082(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_lambda_9c04280e(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class CombatThreatMap {
public:
    void CombatThreatMap_ForEachThreat_lambda_42492db2(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_lambda_6945c082(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_lambda_9c04280e(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock Lock;     // 38
};

// Visits every entry while holding the read lock.
void CombatThreatMap::CombatThreatMap_ForEachThreat_lambda_6945c082(TableVisitor& arFunctor)
{
    BSAutoReadLock locker(&Lock);
    entries.BSTScatterTableBase_ForEachImpl_lambda_6945c082(arFunctor);
}
}   // namespace ns_CombatThreatMap_ForEachThreat_lambda_6945c082

// @f4 0x1410ab320  game/ai/combat/CombatThreatMap.h:196
namespace ns_CombatThreatMap_ForEachThreat_lambda_9c04280e {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead: re-entrant for the thread that holds the write lock
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class TableEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Each calls the visitor on each entry until it asks to stop. The game keeps no unwind state across these
    // calls, so they are declared as not throwing.
    void BSTScatterTableBase_ForEachImpl_lambda_42492db2(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_lambda_6945c082(TableVisitor& visitor) throw();
    void BSTScatterTableBase_ForEachImpl_lambda_9c04280e(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x10 behind a reader/writer lock
// at +0x38 (the same layout as the locked entry list of the 0x140510000 block).
class CombatThreatMap {
public:
    void CombatThreatMap_ForEachThreat_lambda_42492db2(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_lambda_6945c082(TableVisitor& visitor);
    void CombatThreatMap_ForEachThreat_lambda_9c04280e(TableVisitor& visitor);

    char unk00[0x10];
    TableEntryArray entries;  // 10
    char unk28[0x10];
    BSReadWriteLock Lock;     // 38
};

// Visits every entry while holding the read lock.
void CombatThreatMap::CombatThreatMap_ForEachThreat_lambda_9c04280e(TableVisitor& arFunctor)
{
    BSAutoReadLock locker(&Lock);
    entries.BSTScatterTableBase_ForEachImpl_lambda_9c04280e(arFunctor);
}
}   // namespace ns_CombatThreatMap_ForEachThreat_lambda_9c04280e

// @f4 0x1410ab370  game/ai/combat/CombatThreatMap.h:196
namespace ns_CombatThreatMap_ForEachThreat_lambda_d01f0cae {
// A lock taken and released through the two routines.
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for the length of a scope.
struct TableLockGuard {
    TableLockGuard(BSReadWriteLock& target) throw() : lock(&target) { lock->BSReadWriteLock_LockForRead(); }
    ~TableLockGuard() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct Table {
    void BSTScatterTableBase_ForEachImpl_lambda_d01f0cae(void* item) throw();
};

struct CombatThreatMap {
    void CombatThreatMap_ForEachThreat_lambda_d01f0cae(void* item);

    uint64_t unk00;
    uint64_t unk08;
    Table table;
    uint8_t unk11;
    uint16_t unk12;
    uint32_t ThreatMap_uiSize;
    uint64_t unk18;
    uint64_t ThreatMap_pTerminator;
    uint64_t unk28;
    uint64_t ThreatMap_pTable;
    BSReadWriteLock Lock;
};

// Passes the item to the table while holding the table's lock.
void CombatThreatMap::CombatThreatMap_ForEachThreat_lambda_d01f0cae(void* arFunctor)
{
    TableLockGuard guard(Lock);
    table.BSTScatterTableBase_ForEachImpl_lambda_d01f0cae(arFunctor);
}
}   // namespace ns_CombatThreatMap_ForEachThreat_lambda_d01f0cae

// @f4 0x1410ab3c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap {
struct CombatThreat {
    virtual void unk00();
    virtual void Destroy();

    uint32_t m_uiRefCount;
};

struct HashEntry {
    uint32_t key;
    uint32_t unk04;
    CombatThreat* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    HashEntry* end;
    uint64_t unk18;
    HashEntry* buckets;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, CombatThreat** aValue)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[(table->mask - 1) & auiHashValue];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        CombatThreat* incoming = found->value;
        CombatThreat* current = *aValue;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            *aValue = incoming;
            if (current && _InterlockedDecrement((long*)&current->m_uiRefCount) == 0)
                current->Destroy();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap

// @f4 0x1410ab460  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatThreat {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class CombatThreat
{
public:
	virtual ~CombatThreat();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer
{
	CombatThreat* m_object;

	~RefPointer()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry
{
	void* m_key;                        // 00
	RefPointer m_value;       // 08
	HashMapEntry* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_CombatThreat(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_CombatThreat(void (*aFunctor)(HashMapEntry*, RefPointer*), bool abFreeMemory)
{
	if (m_entries)
	{
		HashMapEntry* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				aFunctor(entry, &entry->m_value);
				CombatThreat* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			HashMapEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatThreat

// @f4 0x1410ab530  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatThreat {
struct CombatObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

CombatObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatThreat(void* apLoadGameBuffer, CombatObject** arspCombatObject)
{
	CombatObject* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	CombatObject* pOld = *arspCombatObject;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*arspCombatObject = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatThreat

// @f4 0x1410ab570  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_NoOpPreviousValueFunctor {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint32_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatThreat(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x1410ab570
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatThreat(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_NoOpPreviousValueFunctor

// @f4 0x1410ab740  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_CombatThreat_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatThreat(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_NiPointer_CombatThreat_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatThreat(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_NiPointer_CombatThreat_BSTScatterTableKernel

// @f4 0x1410ab7d0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_CombatThreat {
extern "C" int32_t FindFirstGreaterEqualSorted_NiPointer_CombatThreat_SortThreatFunctor_BSScrapArrayAllocator_bool(void* self, void* param_rdx, void* param_r8, void** out);
extern "C" void BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_Insert(void* self, uint32_t index, void* value);

extern "C" int32_t SortedInsert_CombatThreat(void* arArray, void* arValue, void* arFunctor)
{
    void* local;
    int32_t index = FindFirstGreaterEqualSorted_NiPointer_CombatThreat_SortThreatFunctor_BSScrapArrayAllocator_bool(arArray, arValue, arFunctor, &local);
    if (index != -1) {
        BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_Insert(arArray, (uint32_t)index, arValue);
    }
    return index;
}
}   // namespace ns_SortedInsert_CombatThreat

// @f4 0x1410ab820  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatThreatExplosion_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatThreatExplosion;
extern char AutoRegisterCombatObject_CombatThreatExplosion_vftable;
extern unsigned int CombatThreatExplosion_GetClassType_uiclassType;
extern unsigned int CombatThreatExplosion_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatThreatExplosion_ctor(Registrant* object)
{
    if ((CombatThreatExplosion_GetClassType_local_static_guard & 1) == 0) {
        CombatThreatExplosion_GetClassType_local_static_guard |= 1;
        CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatThreatExplosion");
    }
    unsigned int handle;
    unsigned int id = CombatThreatExplosion_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatThreatExplosion;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatThreatExplosion_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatExplosion_ctor

// @f4 0x1410ab910  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatThreatLOF_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatThreatLOF;
extern char AutoRegisterCombatObject_CombatThreatLOF_vftable;
extern unsigned int CombatThreatLOF_GetClassType_uiclassType;
extern unsigned int CombatThreatLOF_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatThreatLOF_ctor(Registrant* object)
{
    if ((CombatThreatLOF_GetClassType_local_static_guard & 1) == 0) {
        CombatThreatLOF_GetClassType_local_static_guard |= 1;
        CombatThreatLOF_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatThreatLOF");
    }
    unsigned int handle;
    unsigned int id = CombatThreatLOF_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatThreatLOF;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatThreatLOF_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatLOF_ctor

// @f4 0x1410aba00  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatThreatMelee_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatThreatMelee;
extern char AutoRegisterCombatObject_CombatThreatMelee_vftable;
extern unsigned int CombatThreatMelee_GetClassType_uiclassType;
extern unsigned int CombatThreatMelee_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatThreatMelee_ctor(Registrant* object)
{
    if ((CombatThreatMelee_GetClassType_local_static_guard & 1) == 0) {
        CombatThreatMelee_GetClassType_local_static_guard |= 1;
        CombatThreatMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatThreatMelee");
    }
    unsigned int handle;
    unsigned int id = CombatThreatMelee_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatThreatMelee;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatThreatMelee_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatMelee_ctor

// @f4 0x1410abaf0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatThreatProjectile_ctor {
// AutoRegisterCombatObject<CombatThreatProjectile>: registers a combat object
// type with the combat object factory. The registration object becomes the
// creator of its own type, keyed by the type's class type.  src: PDB 1.10.155

extern const char str_CombatThreatProjectile[];  // "CombatThreatProjectile"
extern void* AutoRegisterFactory_vftable_CombatThreatProjectile;         // vtable of the registration base class  src: PDB 1.10.155
extern void* AutoRegisterCombatObject_CombatThreatProjectile_vftable;         // vtable of the registered creator  src: PDB 1.10.155
extern unsigned int CombatThreatProjectile_GetClassType_uiclassType;  // cached class type of CombatThreatProjectile  src: PDB 1.10.155
extern unsigned int CombatThreatProjectile_GetClassType_local_static_guard;  // guard of the cached class type  src: PDB 1.10.155

unsigned int CombatObjectBase_GenerateClassType(const char* name);  // CombatObjectBase::GenerateClassType
void* BSTSingletonImplicit_QInstance_CombatObjectBase();                         // BSTSingletonImplicit<BSTFactoryManager<...> >::QInstance
void BSCRC32_GenerateCRC_2(unsigned int* crc, unsigned int key, unsigned int seed);  // BSCRC32::GenerateCRC

// One entry of the factory's scatter table: key, creator, chain link.  src: PDB 1.10.155
struct FactoryScatterEntry
{
    unsigned int key;
    const void* value;
    FactoryScatterEntry* next;
};

// Hash table of the factory manager: capacity, free count and the entry block.  src: PDB 1.10.155
struct FactoryScatterTable
{
    unsigned int gap0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    unsigned char gap10[0x3008];
    FactoryScatterEntry* entries;
};

// The factory manager; its scatter table sits behind the manager's header.  src: PDB 1.10.155
struct FactoryManager
{
    void* header;
    FactoryScatterTable factories;
};


bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryScatterTable* table, FactoryScatterEntry* entries, unsigned int crc,
                   const unsigned int* key, const void* const* value,
                   NoOpPreviousValueFunctor* keepPreviousValue);  // SetAt
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryScatterTable* table);                  // Rehash

void* AutoRegisterCombatObject_CombatThreatProjectile_ctor(void* self)
{
    NoOpPreviousValueFunctor keepPreviousValue;
    unsigned int key;
    unsigned int crc;
    const void* value;
    unsigned int classType;
    unsigned int hash;
    FactoryManager* manager;
    FactoryScatterTable* table;
    FactoryScatterEntry* entries;

    // Class types are generated once and cached.
    if ((CombatThreatProjectile_GetClassType_local_static_guard & 1) == 0)
    {
        CombatThreatProjectile_GetClassType_local_static_guard |= 1;
        classType = CombatObjectBase_GenerateClassType(str_CombatThreatProjectile);
        CombatThreatProjectile_GetClassType_uiclassType = classType;
    }
    else
    {
        classType = CombatThreatProjectile_GetClassType_uiclassType;
    }

    key = classType;
    value = self;
    *(void**)self = &AutoRegisterFactory_vftable_CombatThreatProjectile;

    manager = (FactoryManager*)BSTSingletonImplicit_QInstance_CombatObjectBase();
    table = &manager->factories;
    BSCRC32_GenerateCRC_2(&crc, classType, 0);
    hash = crc;

    entries = table->entries;
    // Insert the pair, growing the table until a free bucket takes it.
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(table, entries, hash, &key, &value, &keepPreviousValue))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(table);
        entries = table->entries;
    }

    *(void**)self = &AutoRegisterCombatObject_CombatThreatProjectile_vftable;
    return self;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatProjectile_ctor

// @f4 0x1410abbe0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatThreatExplosion {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CombatThreatExplosion[];
extern const void* const AutoRegisterCreator_vftable_CombatThreatExplosion[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CombatThreatExplosion(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CombatThreatExplosion(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatThreatExplosion;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CombatThreatExplosion;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatThreatExplosion

// @f4 0x1410abc30  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatThreatLOF {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatLOF;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatThreatLOF

// @f4 0x1410abc80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatThreatMelee {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatMelee;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatThreatMelee

// @f4 0x1410abcd0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatThreatProjectile {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatProjectile;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatThreatProjectile

// @f4 0x1410abd20  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatThreatExplosion {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_CombatThreatExplosion[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_CombatThreatExplosion(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_CombatThreatExplosion(const Key& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CombatThreatExplosion;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(BSTSingletonImplicit_QInstance_CombatObjectBase()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatThreatExplosion

// @f4 0x1410abd70  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatThreatLOF {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatLOF;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatThreatLOF

// @f4 0x1410abdc0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatThreatMelee {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatMelee;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatThreatMelee

// @f4 0x1410abe10  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatThreatProjectile {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatThreatProjectile;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatThreatProjectile

// @f4 0x1410ac400  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatThreat {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    NiRefObject* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Table
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_CombatThreat(Entry* apEntry, NiRefObject** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_CombatThreat(Table* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_CombatThreat(pEntry, &pEntry->value);
                NiRefObject* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatThreat

// @f4 0x1410ac5d0  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_CombatThreat {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A 32-bit value, a reference-counted pointer at +8 and a pointer-sized value at +0x10; BSTScatterTableEntry_operator_assign_CombatThreat is its copy
// assignment: the first value, the pointer as a counted assignment written out (new reference taken before the old
// one is dropped), then the last value; returns *this.
struct ValuePointerValueac5d0
{
	unsigned int           m_first;   // 00
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_last;    // 10

	ValuePointerValueac5d0& BSTScatterTableEntry_operator_assign_CombatThreat(const ValuePointerValueac5d0& a_source);
};

ValuePointerValueac5d0& ValuePointerValueac5d0::BSTScatterTableEntry_operator_assign_CombatThreat(const ValuePointerValueac5d0& aRhs)
{
	m_first = aRhs.m_first;
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = aRhs.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_last = aRhs.m_last;
	return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_CombatThreat

// @f4 0x1410ac6d0  bscore/BSTScatterTable.h:137
struct RefCountedObject {
    virtual void unk00();
    virtual void unk08();

    long refCount;
};

struct RefHandle {
    RefCountedObject* object;
};

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_CombatThreat(RefHandle** handle, void* unused, RefCountedObject** source)
{
    RefHandle* holder = *handle;
    RefCountedObject* incoming = *source;
    RefCountedObject* current = holder->object;

    if (current != incoming) {
        if (incoming != 0) {
            _InterlockedIncrement(&incoming->refCount);
        }
        holder->object = incoming;
        if (current != 0) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->unk08();
            }
        }
    }
    return true;
}

// @f4 0x1410ac730
namespace ns_AutoRegisterCombatObject_CombatThreatExplosion_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatExplosion@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatExplosion@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatExplosion> : public AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatExplosion>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatExplosion>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatExplosion>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatExplosion_scalar_deleting_dtor

// @f4 0x1410ac780
namespace ns_AutoRegisterCombatObject_CombatThreatLOF_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatLOF@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatLOF@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatLOF> : public AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatLOF>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatLOF>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatLOF>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatLOF_scalar_deleting_dtor

// @f4 0x1410ac7d0
namespace ns_AutoRegisterCombatObject_CombatThreatMelee_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatMelee@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatMelee> : public AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatMelee>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatMelee>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatMelee>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatMelee_scalar_deleting_dtor

// @f4 0x1410ac820
namespace ns_AutoRegisterCombatObject_CombatThreatProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatProjectile@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatThreatProjectile@@@@)
template <>
class AutoRegisterCombatObject<CombatThreatProjectile> : public AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatThreatProjectile>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatThreatProjectile>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatThreatProjectile>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatThreatProjectile_scalar_deleting_dtor

// @f4 0x1410ac870
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatExplosion {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatExplosion@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatExplosion, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatExplosion

// @f4 0x1410ac8c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatLOF {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatLOF@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatLOF, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatLOF

// @f4 0x1410ac910
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatMelee

// @f4 0x1410ac960
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatProjectile {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatThreatProjectile@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatThreatProjectile, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatThreatProjectile

// @f4 0x1410ac9b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatExplosion {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatExplosion

// @f4 0x1410aca00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatLOF {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatLOF

// @f4 0x1410aca50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatMelee

// @f4 0x1410acaa0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatProjectile {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatThreatProjectile

// @f4 0x1410acaf0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatThreatExplosion {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatExplosion;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatExplosion@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatExplosion, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatThreatExplosion

// @f4 0x1410acb40
namespace ns_BSTDerivedCreator_CombatThreatLOF_CombatObjectBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatLOF;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatLOF@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatLOF, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatLOF, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_CombatThreatLOF_CombatObjectBase_scalar_deleting_dtor

// @f4 0x1410acb90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatThreatMelee {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatMelee;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatMelee, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatThreatMelee

// @f4 0x1410acbe0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatThreatProjectile {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatThreatProjectile;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatThreatProjectile@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatThreatProjectile, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatThreatProjectile

// @f4 0x1410acc30
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatThreat(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1410acca0
namespace ns_CombatThreat_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatThreat;

void CombatObjectBase_dtor(CombatThreat* object);  // CombatThreat's destructor

// src: RTTI (slot 0 of CombatThreat's vtable, .?AVCombatThreat@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreat* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatThreat_scalar_deleting_dtor

// @f4 0x1410acd00
namespace ns_CombatThreatExplosion_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatThreatExplosion;

void CombatObjectBase_dtor(CombatThreatExplosion* object);  // CombatThreatExplosion's destructor

// src: RTTI (slot 0 of CombatThreatExplosion's vtable, .?AVCombatThreatExplosion@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatExplosion* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatThreatExplosion_scalar_deleting_dtor

// @f4 0x1410acd60
namespace ns_CombatThreatLOF_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatThreatLOF;

void CombatObjectBase_dtor(CombatThreatLOF* object);  // CombatThreatLOF's destructor

// src: RTTI (slot 0 of CombatThreatLOF's vtable, .?AVCombatThreatLOF@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatLOF* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatThreatLOF_scalar_deleting_dtor

// @f4 0x1410acdc0
namespace ns_CombatThreatMelee_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatThreatMelee;

void CombatObjectBase_dtor(CombatThreatMelee* object);  // CombatThreatMelee's destructor

// src: RTTI (slot 0 of CombatThreatMelee's vtable, .?AVCombatThreatMelee@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatMelee* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatThreatMelee_scalar_deleting_dtor

// @f4 0x1410ace20
namespace ns_CombatThreatProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatThreatProjectile;

void CombatObjectBase_dtor(CombatThreatProjectile* object);  // CombatThreatProjectile's destructor

// src: RTTI (slot 0 of CombatThreatProjectile's vtable, .?AVCombatThreatProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatThreatProjectile* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatThreatProjectile_scalar_deleting_dtor

// @f4 0x1410ace80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatThreat {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatThreat(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatThreat

// @f4 0x1410ad040  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatThreatExplosion_CombatObjectBase_Create {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : hThreatRef_iBits(0), unknown050(0), hTarget_iBits(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t iThreatID;
    uint32_t hThreatRef_iBits;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t hTarget_iBits;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new explosion threat from the pool.
// src: RTTI
class CombatThreatExplosion : public CombatThreat {
public:
    CombatThreatExplosion() {}
    virtual ~CombatThreatExplosion();
};

CombatThreatExplosion* BSTDerivedCreator_CombatThreatExplosion_CombatObjectBase_Create()
{
    return new CombatThreatExplosion();
}
}   // namespace ns_BSTDerivedCreator_CombatThreatExplosion_CombatObjectBase_Create

// @f4 0x1410ad0d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatThreatLOF_CombatObjectBase_Create {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : hThreatRef_iBits(0), unknown050(0), hTarget_iBits(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t iThreatID;
    uint32_t hThreatRef_iBits;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t hTarget_iBits;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatLOF threat from the pool.
// src: RTTI
class CombatThreatLOF : public CombatThreat {
public:
    CombatThreatLOF() {}
    virtual ~CombatThreatLOF();
};

CombatThreatLOF* BSTDerivedCreator_CombatThreatLOF_CombatObjectBase_Create()
{
    return new CombatThreatLOF();
}
}   // namespace ns_BSTDerivedCreator_CombatThreatLOF_CombatObjectBase_Create

// @f4 0x1410ad160  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatThreatMelee_CombatObjectBase_Create {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : hThreatRef_iBits(0), unknown050(0), hTarget_iBits(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t iThreatID;
    uint32_t hThreatRef_iBits;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t hTarget_iBits;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatMelee threat from the pool.
// src: RTTI
class CombatThreatMelee : public CombatThreat {
public:
    CombatThreatMelee() {}
    virtual ~CombatThreatMelee();
};

CombatThreatMelee* BSTDerivedCreator_CombatThreatMelee_CombatObjectBase_Create()
{
    return new CombatThreatMelee();
}
}   // namespace ns_BSTDerivedCreator_CombatThreatMelee_CombatObjectBase_Create

// @f4 0x1410ad1f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatThreatProjectile_CombatObjectBase_Create {
// The pool the combat threats are allocated from, and its init state (2 = ready).  src: reasoned name
struct ThreatPool {
    char unknown000[1];
};
extern ThreatPool MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
// The count of live reference-counted objects.  src: reasoned name
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(ThreatPool* pool, uint32_t* state);
void* MemoryManager_Allocate(ThreatPool* pool, uint64_t size, uint32_t alignment, bool zero);

// src: RTTI; layout: modding community
class NiRefObject {
public:
    NiRefObject() : m_refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t m_refCount;
};

// Two floats that start at the lowest value.  src: reasoned name
struct LowestPair {
    float first;
    float second;
    LowestPair() : first(-3.402823466e+38f), second(-3.402823466e+38f) {}
};

// The common part of a combat threat.  src: RTTI
class CombatThreat : public NiRefObject {
public:
    CombatThreat()
        : hThreatRef_iBits(0), unknown050(0), hTarget_iBits(0)
    {
    }
    virtual ~CombatThreat();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    uint32_t iThreatID;
    uint32_t hThreatRef_iBits;
    char unknown018[0x30];
    LowestPair unknown048;
    void* unknown050;
    uint32_t hTarget_iBits;
    char unknown05c[0xc];
    LowestPair unknown068;
};


// Allocates a new CombatThreatProjectile threat from the pool.
// src: RTTI
class CombatThreatProjectile : public CombatThreat {
public:
    CombatThreatProjectile() {}
    virtual ~CombatThreatProjectile();
};

CombatThreatProjectile* BSTDerivedCreator_CombatThreatProjectile_CombatObjectBase_Create()
{
    return new CombatThreatProjectile();
}
}   // namespace ns_BSTDerivedCreator_CombatThreatProjectile_CombatObjectBase_Create

// @f4 0x1410ad280  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatThreat {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatThreat(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatThreat

// @f4 0x1410ad2c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatThreatExplosion_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad2e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatThreatLOF_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad300  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatThreatMelee_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad320  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatThreatProjectile_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410ad340  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_CombatThreat {
// An intrusively reference-counted object.  src: reasoned name
class CombatThreat
{
public:
    virtual void Unknown00();   // +0x00
    virtual void DeleteThis();  // +0x08

    long m_uiRefCount;   // +0x08
};

// The owner.  src: reasoned name
struct Self
{
    char pad000[8];
    CombatThreat* m_p8;   // 0x08
    void* m_p10;        // 0x10
};

// The iterator handed back.  src: reasoned name
struct Iter
{
    void* m_p0;   // 0x00
    void* m_p8;   // 0x08
};

// The iterated container.  src: reasoned name
struct Obj2
{
    char pad000[0x0c];
    int m_iC;            // 0x0c
    char pad010[0x18];
    void* m_p28;         // 0x28
};

// Releases the held object.
// src: reasoned name
void BSTScatterTableKernel_DestructEntry_CombatThreat(Self* apEntry)
{
    apEntry->m_p10 = NULL;
    CombatThreat* p = apEntry->m_p8;
    if (p != NULL && _InterlockedDecrement(&p->m_uiRefCount) == 0)
        p->DeleteThis();
}

// Hands back the current iterator position.
// src: reasoned name
Iter* GetIter(Obj2* self, Iter* out)
{
    if (self->m_p28 != NULL)
    {
        Iter* p = (Iter*)((char*)self->m_p28 + self->m_iC * 0x18);
        out->m_p0 = p;
        out->m_p8 = p;
    }
    else
    {
        out->m_p0 = NULL;
        out->m_p8 = NULL;
    }
    return out;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatThreat

// @f4 0x1410ad360  bscore/bsthashmap.h:361
namespace ns_BSTHashMapBase_End_CombatThreat {
struct Item
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0xc];
    uint32_t index;
    uint8_t unknown010[0x18];
    Item* unknown028;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTHashMapBase_End_CombatThreat(Object* object, OutputRange* result)
{
    if (object->unknown028 != nullptr)
    {
        Item* item = &object->unknown028[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace ns_BSTHashMapBase_End_CombatThreat

// @f4 0x1410ad390  bscore/BSTScatterTable.h:1354
namespace ns_BSTScatterTableBase_EndImpl_uint_NiPointer_CombatThreat_CombatThreatMap {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_uint_NiPointer_CombatThreat_CombatThreatMap(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_uint_NiPointer_CombatThreat_CombatThreatMap

// @f4 0x1410ad3c0  bscore/BSTScatterTable.h:1340
namespace ns_BSTScatterTableBase_EndImpl_uint_NiPointer_CombatThreat_CombatThreatMap_2 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* BSTScatterTableBase_EndImpl_uint_NiPointer_CombatThreat_CombatThreatMap_2(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;


        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);

        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_uint_NiPointer_CombatThreat_CombatThreatMap_2

// @f4 0x1410ad3f0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_CombatThreat {
// BSTHashMapBase_GetAt_CombatThreat: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_CombatThreat(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_CombatThreat(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_CombatThreat

// @f4 0x1410ad450  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap_2

// @f4 0x1410ad4b0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatThreat {
struct MapEntries;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Hash map keyed by 32-bit values.
struct HashMap32
{
    uint8_t pad00[0x20];
    MapEntries* entries;  // 0x20

    bool BSTScatterTableBase_GetAtImpl_CombatThreat(const uint32_t& key, void* value);
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap(HashMap32* map, MapEntries* entries, uint32_t hash, const uint32_t& key, void* value);

// Hashes the key and runs the table operation with it.
bool HashMap32::BSTScatterTableBase_GetAtImpl_CombatThreat(const uint32_t& aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_CombatThreat_CombatThreatMap(this, entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatThreat

// @f4 0x1410ad500  game/ai/combat/CombatThreatMap.h:126
namespace ns_CombatThreatExplosion_GetClassType {
extern uint32_t CombatThreatExplosion_GetClassType_local_static_guard, CombatThreatExplosion_GetClassType_uiclassType;
extern const char str_CombatThreatExplosion[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatExplosion; caches the registered type ID.
uint32_t CombatThreatExplosion_GetClassType() {
    if (!(CombatThreatExplosion_GetClassType_local_static_guard & 1)) {
        CombatThreatExplosion_GetClassType_local_static_guard |= 1;
        return CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatExplosion);
    }
    return CombatThreatExplosion_GetClassType_uiclassType;
}
}   // namespace ns_CombatThreatExplosion_GetClassType

// @f4 0x1410ad540  game/ai/combat/CombatThreatMap.h:148
namespace ns_CombatThreatLOF_GetClassType {
extern uint32_t CombatThreatLOF_GetClassType_local_static_guard, CombatThreatLOF_GetClassType_uiclassType;
extern const char str_CombatThreatLOF[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatLOF; caches the registered type ID.
uint32_t CombatThreatLOF_GetClassType() {
    if (!(CombatThreatLOF_GetClassType_local_static_guard & 1)) {
        CombatThreatLOF_GetClassType_local_static_guard |= 1;
        return CombatThreatLOF_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatLOF);
    }
    return CombatThreatLOF_GetClassType_uiclassType;
}
}   // namespace ns_CombatThreatLOF_GetClassType

// @f4 0x1410ad580  game/ai/combat/CombatThreatMap.h:159
namespace ns_CombatThreatMelee_GetClassType {
extern uint32_t CombatThreatMelee_GetClassType_local_static_guard, CombatThreatMelee_GetClassType_uiclassType;
extern const char str_CombatThreatMelee[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatMelee; caches the registered type ID.
uint32_t CombatThreatMelee_GetClassType() {
    if (!(CombatThreatMelee_GetClassType_local_static_guard & 1)) {
        CombatThreatMelee_GetClassType_local_static_guard |= 1;
        return CombatThreatMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatMelee);
    }
    return CombatThreatMelee_GetClassType_uiclassType;
}
}   // namespace ns_CombatThreatMelee_GetClassType

// @f4 0x1410ad5c0  game/ai/combat/CombatThreatMap.h:137
namespace ns_CombatThreatProjectile_GetClassType {
extern uint32_t CombatThreatProjectile_GetClassType_local_static_guard, CombatThreatProjectile_GetClassType_uiclassType;
extern const char str_CombatThreatProjectile[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatProjectile; caches the registered type ID.
uint32_t CombatThreatProjectile_GetClassType() {
    if (!(CombatThreatProjectile_GetClassType_local_static_guard & 1)) {
        CombatThreatProjectile_GetClassType_local_static_guard |= 1;
        return CombatThreatProjectile_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatProjectile);
    }
    return CombatThreatProjectile_GetClassType_uiclassType;
}
}   // namespace ns_CombatThreatProjectile_GetClassType

// @f4 0x1410ad600  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatThreat {
// BSTScatterTableEntry<uint, NiPointer<CombatThreat>>: one slot of the hash table.
struct UintNiPointerCombatThreatEntry {
    uint32_t key;
    void* value;
    UintNiPointerCombatThreatEntry* next;
};

// BSTScatterTableKernel for keys uint and values NiPointer<CombatThreat>: the counts of a hash table.
struct UintNiPointerCombatThreatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintNiPointerCombatThreatEntry* GetNewEntry(UintNiPointerCombatThreatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintNiPointerCombatThreatEntry* UintNiPointerCombatThreatEntryKernel::GetNewEntry(UintNiPointerCombatThreatEntry* apTable)
{
    UintNiPointerCombatThreatEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatThreat

// @f4 0x1410ad660  game/ai/combat/CombatThreatMap.h:125
namespace ns_CombatThreatExplosion_GetObjectType {
extern uint32_t CombatThreatExplosion_GetClassType_local_static_guard, CombatThreatExplosion_GetClassType_uiclassType;
extern const char str_CombatThreatExplosion[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatExplosion; caches the registered type ID.
uint32_t CombatThreatExplosion_GetObjectType() {
    if (!(CombatThreatExplosion_GetClassType_local_static_guard & 1)) {
        CombatThreatExplosion_GetClassType_local_static_guard |= 1;
        return CombatThreatExplosion_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatExplosion);
    }
    return CombatThreatExplosion_GetClassType_uiclassType;
}
}   // namespace ns_CombatThreatExplosion_GetObjectType

// @f4 0x1410ad6a0  game/ai/combat/CombatThreatMap.h:147
extern uint32_t CombatThreatLOF_GetClassType_local_static_guard, CombatThreatLOF_GetClassType_uiclassType;
extern const char str_CombatThreatLOF[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatLOF; caches the registered type ID.
uint32_t CombatThreatLOF_GetObjectType() {
    if (!(CombatThreatLOF_GetClassType_local_static_guard & 1)) {
        CombatThreatLOF_GetClassType_local_static_guard |= 1;
        return CombatThreatLOF_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatLOF);
    }
    return CombatThreatLOF_GetClassType_uiclassType;
}

// @f4 0x1410ad6e0  game/ai/combat/CombatThreatMap.h:158
namespace ns_CombatThreatMelee_GetObjectType {
extern uint32_t CombatThreatMelee_GetClassType_local_static_guard, CombatThreatMelee_GetClassType_uiclassType;
extern const char str_CombatThreatMelee[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatMelee; caches the registered type ID.
uint32_t CombatThreatMelee_GetObjectType() {
    if (!(CombatThreatMelee_GetClassType_local_static_guard & 1)) {
        CombatThreatMelee_GetClassType_local_static_guard |= 1;
        return CombatThreatMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatMelee);
    }
    return CombatThreatMelee_GetClassType_uiclassType;
}
}   // namespace ns_CombatThreatMelee_GetObjectType

// @f4 0x1410ad720  game/ai/combat/CombatThreatMap.h:136
namespace ns_CombatThreatProjectile_GetObjectType {
extern uint32_t CombatThreatProjectile_GetClassType_local_static_guard, CombatThreatProjectile_GetClassType_uiclassType;
extern const char str_CombatThreatProjectile[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatThreatProjectile; caches the registered type ID.
uint32_t CombatThreatProjectile_GetObjectType() {
    if (!(CombatThreatProjectile_GetClassType_local_static_guard & 1)) {
        CombatThreatProjectile_GetClassType_local_static_guard |= 1;
        return CombatThreatProjectile_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatThreatProjectile);
    }
    return CombatThreatProjectile_GetClassType_uiclassType;
}
}   // namespace ns_CombatThreatProjectile_GetObjectType

// @f4 0x1410ad8b0  bscore/BSTArray.inl:745
namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_Insert {

// CombatThreat // src: PDB 1.10.155
struct CombatThreat
{
    void* vtable;
    volatile long m_uiRefCount;
};

// NiPointer // src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;
};

struct ScrapArrayAllocatorFunctor
{
    const void* vtable;
    BSScrapArrayAllocator* allocator;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
    bool Insert(uint32_t aiIndex, const T& aValue);
};

extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, BSTArrayBase::IAllocatorFunctor* pFunctor,
                              void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<NiPointer<CombatThreat>,BSScrapArrayAllocator>::Insert // src: PC_PDB_2019 0x1410ad8b0
template <>
bool BSTArray<NiPointer<CombatThreat>, BSScrapArrayAllocator>::Insert(
    uint32_t aiIndex, const NiPointer<CombatThreat>& aValue)
{
    uint32_t uiIndex = aiIndex;
    uint32_t uiAllocSize = this->capacity;
    void* pBuffer = this->data;
    ScrapArrayAllocatorFunctor arFunctor;
    arFunctor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.allocator = this;

    bool result = BSTArrayBase_InsertUninitialized(static_cast<BSTArrayBase*>(this),
                                reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                                pBuffer, uiAllocSize, uiIndex, 8);
    if (result)
    {
        NiPointer<CombatThreat>* pDestination = reinterpret_cast<NiPointer<CombatThreat>*>(this->data) + uiIndex;
        if (pDestination != nullptr)
        {
            pDestination->m_pObject = aValue.m_pObject;
            CombatThreat* pObject = aValue.m_pObject;
            if (pObject != nullptr)
                _InterlockedIncrement(&pObject->m_uiRefCount);
            pDestination->m_pObject = pObject;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSScrapArrayAllocator_Insert

// @f4 0x1410ad930  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_CombatThreat {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_CombatThreat(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x8);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatThreat

// @f4 0x1410ad970  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatThreat {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatThreat()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatThreat

// @f4 0x1410ad980  game/ai/combat/CombatThreatMap.h:65
namespace ns_CombatThreat_QDamage {
struct CombatThreat {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; int f030;
    float fDamage;
    float QDamage();
};

// src: reasoned - float accessor at offset 0x34
float CombatThreat::QDamage()
{
    return fDamage;
}
}   // namespace ns_CombatThreat_QDamage

// @f4 0x1410ad990  game/ai/combat/CombatThreatMap.h:47
namespace ns_CombatThreat_QFlag {
struct CombatThreat {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t Flags;
    bool QFlag(int mask);
};

// True when any bit of the mask is set in the word at 0x50.
bool CombatThreat::QFlag(int aFlags)
{
    return (Flags & aFlags) != 0;
}
}   // namespace ns_CombatThreat_QFlag

// @f4 0x1410ad9a0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int_NiPointer_CombatThreat_QKey(void* value)
{
    return value;
}

// @f4 0x1410ad9b0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_CombatThreat(void* value)
{
    return value;
}

// @f4 0x1410ad9c0  game/ai/combat/CombatThreatMap.h:64
namespace ns_CombatThreat_QRadius {
struct CombatThreat {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028;
    float fRadius;
    float QRadius();
};

// src: reasoned - float accessor at offset 0x30
float CombatThreat::QRadius()
{
    return fRadius;
}
}   // namespace ns_CombatThreat_QRadius

// @f4 0x1410ad9d0  shared/ai/BGSAttackData.h:69
// Stand-in for the object whose float field at 0x30 this getter returns.
struct FloatAt30 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    float unk30;
};

float BGSAttackData_QStrikeAngle(FloatAt30* self)
{
    return self->unk30;
}

// @f4 0x1410ad9e0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatThreat {
extern char BSTScatterTableKernel_deadbeef_CombatThreat;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatThreat() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatThreat() const
{
    return &BSTScatterTableKernel_deadbeef_CombatThreat;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatThreat

// @f4 0x1410ad9f0  game/ai/combat/CombatThreatMap.h:59
namespace ns_CombatThreat_QThreatLinearVelocity {
struct CombatThreat {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t hTarget;
    uint8_t unk5C;
    void* QThreatLinearVelocity();
};

void* CombatThreat::QThreatLinearVelocity() {
    return &unk5C;
}
}   // namespace ns_CombatThreat_QThreatLinearVelocity

// @f4 0x1410ada00  game/ai/combat/CombatThreatMap.h:58
namespace ns_CombatThreat_QThreatLocation {
struct CombatThreat {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    void* QThreatLocation();
};

void* CombatThreat::QThreatLocation() {
    return &unk18;
}
}   // namespace ns_CombatThreat_QThreatLocation

// @f4 0x1410ada10  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatThreat {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CombatThreat(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatThreat

// @f4 0x1410ada20  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CombatThreat {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CombatThreat(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatThreat

// @f4 0x1410ada30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatThreat {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CombatThreat();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatThreat() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatThreat

// @f4 0x1410adb40  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_NiPointer_CombatThreat_BSTScatterTableBase {
void BSTScatterTableBase_RemoveAtImpl_NiPointer_CombatThreat_Iterator(void*, void*);

void* BSTHashMapBase_RemoveAt_NiPointer_CombatThreat_BSTScatterTableBase(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_NiPointer_CombatThreat_Iterator(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_NiPointer_CombatThreat_BSTScatterTableBase

// @f4 0x1410adb60  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_uint_NiPointer_CombatThreat {
// BSTHashMapBase_RemoveAt_uint_NiPointer_CombatThreat: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_uint_NiPointer_CombatThreat(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_uint_NiPointer_CombatThreat(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_uint_NiPointer_CombatThreat

// @f4 0x1410adbc0  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_CombatThreat {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_CombatThreat(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_CombatThreat

// @f4 0x1410adbf0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CombatThreat_Iterator {
void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t key, uint32_t start);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

struct ScatterEntry
{
    uint32_t key;               // 00
    NiRefObject* value;         // 08
    ScatterEntry* next;         // 10

    ScatterEntry& BSTScatterTableEntry_operator_assign_CombatThreat(const ScatterEntry& other);
};

struct ScatterIterator
{
    ScatterIterator(ScatterEntry* e, ScatterEntry* last) : entry(e), end(last) {}

    ScatterEntry* entry;
    ScatterEntry* end;
};

struct ScatterTable
{
    uint32_t unk00;             // 00
    uint32_t capacity;          // 04
    uint32_t free;              // 08
    uint32_t good;              // 0C
    ScatterEntry* sentinel;     // 10
    uint64_t unk18;             // 18
    ScatterEntry* entries;      // 20

    ScatterIterator BSTScatterTableBase_RemoveAtImpl_NiPointer_CombatThreat_Iterator(const ScatterIterator& where);
};

ScatterIterator ScatterTable::BSTScatterTableBase_RemoveAtImpl_NiPointer_CombatThreat_Iterator(const ScatterIterator& aWhere)
{
    ScatterEntry* entry = aWhere.entry;
    if (entry)
    {
        ScatterEntry* next = entry->next;
        if (next)
        {
            ScatterEntry* removed;
            if (next == sentinel)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(hash, entry->key, 0);
                ScatterEntry* previous = &entries[hash & (capacity - 1)];
                if (previous != entry)
                {
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = sentinel;
                }
                removed = entry;
                ++entry;
            }
            else
            {
                entry->BSTScatterTableEntry_operator_assign_CombatThreat(*next);
                removed = next;
                if (removed < entry)
                    ++entry;
            }
            NiRefObject* value = removed->value;
            removed->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0)
                value->DeleteThis();
            ++free;
        }
        bool found = false;
        while (!found && entry < aWhere.end)
        {
            if (entry->next)
                found = true;
            else
                ++entry;
        }
    }
    return ScatterIterator(entry, aWhere.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CombatThreat_Iterator

// @f4 0x1410adcf0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CombatThreat_BSTScatterTableHeapAllocator {
struct Table { uint64_t a,b,c,d; void* entries; };
void BSCRC32_GenerateCRC_2(uint32_t*, uint32_t, uint32_t);
void BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(Table*, void*, uint32_t, uint32_t*, void**);
void BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CombatThreat(Table* table, uint32_t* aKey, void* value) {
 uint32_t hash; BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
 void* copy = value; BSTScatterTableKernel_ConditionalRemoveAt_CombatThreat(table, table->entries, hash, aKey, &copy);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_NiPointer_CombatThreat_BSTScatterTableHeapAllocator

// @f4 0x1410adde0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatThreat(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatThreat(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_BSTScatterTableHeapAllocator

// @f4 0x1410adf30  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatThreat(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_NiPointer_CombatThreat_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NiPointer_CombatThreat_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_CombatThreat(map);
    }
}

// @f4 0x142abb000  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap

// @f4 0x142abb030  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatThreatMap()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abb040  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap

// @f4 0x142abb050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap

// @f4 0x142abb060  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatThreatMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatThreatMap();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatThreatMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatThreatMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatThreatMap

// @f4 0x142abb070  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap

// @f4 0x142abb080  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap

// @f4 0x142abb090  bscore/bscoremath.h:47
extern float DEG_1_CombatThreatMap;
extern float DEG_15_CombatThreatMap;

// Derives one global setting from another at startup.
void init_DEG_15_CombatThreatMap()
{
    DEG_15_CombatThreatMap = DEG_1_CombatThreatMap * 15.0f;
}

// @f4 0x142abb0b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatThreatMap {
extern float DEG_TO_RAD_CombatThreatMap;
extern float DEG_1_CombatThreatMap;

void init_DEG_1_CombatThreatMap()
{
    DEG_1_CombatThreatMap = DEG_TO_RAD_CombatThreatMap;
}
}   // namespace ns_init_DEG_1_CombatThreatMap

// @f4 0x142abb0d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatThreatMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatThreatMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatThreatMap, 0);
}

// @f4 0x142abb140  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatThreatMap {
extern float fHk2BSScaleSC_CombatThreatMap;
extern float fBS2HkScaleSC_CombatThreatMap;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatThreatMap()
{
    fBS2HkScaleSC_CombatThreatMap = 1.0f / fHk2BSScaleSC_CombatThreatMap;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatThreatMap

// @f4 0x142abb160  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatThreatMap {
extern float DEG_15_CombatThreatMap;
extern float fMaxAngleToConsiderForwardC_CombatThreatMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatThreatMap()
{
    fMaxAngleToConsiderForwardC_CombatThreatMap = DEG_15_CombatThreatMap;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatThreatMap

// @f4 0x142abb180  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatThreatMap {
extern float DEG_1_CombatThreatMap;
extern float fSmallAngleS_CombatThreatMap;

void init_Movement_Constants_fSmallAngleS_CombatThreatMap()
{
    fSmallAngleS_CombatThreatMap = DEG_1_CombatThreatMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatThreatMap

// @f4 0x142abb1a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatThreatMap {
extern float DEG_1_CombatThreatMap;
extern float fSmallAngleSpeedS_CombatThreatMap;

void init_Movement_Constants_fSmallAngleSpeedS_CombatThreatMap()
{
    fSmallAngleSpeedS_CombatThreatMap = DEG_1_CombatThreatMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatThreatMap

// @f4 0x142abb1c0  game/ai/combat/CombatThreatMap.cpp:69
namespace ns_init_registerCombatThreatExplosion {
struct GlobalObject;
extern GlobalObject registerCombatThreatExplosion;
void AutoRegisterCombatObject_CombatThreatExplosion_ctor(GlobalObject* object);
void atexit_registerCombatThreatExplosion();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatExplosion()
{
    AutoRegisterCombatObject_CombatThreatExplosion_ctor(&registerCombatThreatExplosion);
    return atexit_atonexit(atexit_registerCombatThreatExplosion);
}
}   // namespace ns_init_registerCombatThreatExplosion

// @f4 0x142abb1e0  game/ai/combat/CombatThreatMap.cpp:71
struct GlobalObject;
extern GlobalObject registerCombatThreatLOF;
void AutoRegisterCombatObject_CombatThreatLOF_ctor(GlobalObject* object);
void atexit_registerCombatThreatLOF();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatLOF()
{
    AutoRegisterCombatObject_CombatThreatLOF_ctor(&registerCombatThreatLOF);
    return atexit_atonexit(atexit_registerCombatThreatLOF);
}

// @f4 0x142abb200  game/ai/combat/CombatThreatMap.cpp:72
namespace ns_init_registerCombatThreatMelee {
struct GlobalObject;
extern GlobalObject registerCombatThreatMelee;
void AutoRegisterCombatObject_CombatThreatMelee_ctor(GlobalObject* object);
void atexit_registerCombatThreatMelee();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatMelee()
{
    AutoRegisterCombatObject_CombatThreatMelee_ctor(&registerCombatThreatMelee);
    return atexit_atonexit(atexit_registerCombatThreatMelee);
}
}   // namespace ns_init_registerCombatThreatMelee

// @f4 0x142abb220  game/ai/combat/CombatThreatMap.cpp:70
namespace ns_init_registerCombatThreatProjectile {
struct GlobalObject;
extern GlobalObject registerCombatThreatProjectile;
void AutoRegisterCombatObject_CombatThreatProjectile_ctor(GlobalObject* object);
void atexit_registerCombatThreatProjectile();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatThreatProjectile()
{
    AutoRegisterCombatObject_CombatThreatProjectile_ctor(&registerCombatThreatProjectile);
    return atexit_atonexit(atexit_registerCombatThreatProjectile);
}
}   // namespace ns_init_registerCombatThreatProjectile

// @f4 0x142abb240  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatThreatMap {
extern float fBS2HkScaleSC_CombatThreatMap;
extern float vBS2HkScaleSC_CombatThreatMap;
extern float vBS2HkScaleSC_m128_f32_1_CombatThreatMap;
extern float vBS2HkScaleSC_m128_f32_2_CombatThreatMap;

void init_bhkConvert_vBS2HkScaleSC_CombatThreatMap()
{
	vBS2HkScaleSC_CombatThreatMap = fBS2HkScaleSC_CombatThreatMap;
	vBS2HkScaleSC_m128_f32_1_CombatThreatMap = fBS2HkScaleSC_CombatThreatMap;
	vBS2HkScaleSC_m128_f32_2_CombatThreatMap = fBS2HkScaleSC_CombatThreatMap;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatThreatMap

// @f4 0x142abb270  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatThreatMap {
extern float fHk2BSScaleSC_CombatThreatMap;
extern float vHk2BSScaleSC_CombatThreatMap;
extern float vHk2BSScaleSC_m128_f32_1_CombatThreatMap;
extern float vHk2BSScaleSC_m128_f32_2_CombatThreatMap;

void init_bhkConvert_vHk2BSScaleSC_CombatThreatMap()
{
	vHk2BSScaleSC_CombatThreatMap = fHk2BSScaleSC_CombatThreatMap;
	vHk2BSScaleSC_m128_f32_1_CombatThreatMap = fHk2BSScaleSC_CombatThreatMap;
	vHk2BSScaleSC_m128_f32_2_CombatThreatMap = fHk2BSScaleSC_CombatThreatMap;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatThreatMap

// @f4 0x142beaf00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatThreatMap

// @f4 0x142beaf60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatThreatMap

// @f4 0x142beaf70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_CombatThreatMap

// @f4 0x142beaf80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatThreatMap()
{
}

// @f4 0x142beaf90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_CombatThreatMap

// @f4 0x142beafa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatThreatMap

// @f4 0x142beaff0
namespace ns_atexit_registerCombatThreatExplosion {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatThreatExplosion;

void atexit_registerCombatThreatExplosion()
{
    registerCombatThreatExplosion = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatThreatExplosion

// @f4 0x142beb000
namespace ns_atexit_registerCombatThreatLOF {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatThreatLOF;

void atexit_registerCombatThreatLOF()
{
    registerCombatThreatLOF = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatThreatLOF

// @f4 0x142beb010
namespace ns_atexit_registerCombatThreatMelee {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatThreatMelee;

void atexit_registerCombatThreatMelee()
{
    registerCombatThreatMelee = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatThreatMelee

// @f4 0x142beb020
namespace ns_atexit_registerCombatThreatProjectile {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatThreatProjectile;

void atexit_registerCombatThreatProjectile()
{
    registerCombatThreatProjectile = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatThreatProjectile
