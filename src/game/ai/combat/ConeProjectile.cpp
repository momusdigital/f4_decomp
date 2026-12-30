// Functions of game/ai/combat/ConeProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "NiPoint3.h"
#include <BSTArray.h>
#include <stdint.h>
#include <math.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <string.h>
#include <cstdlib>
#include <cstring>
#include "shared/HkReferencedObject.h"
#include "shared/ManagedObject.h"
#include "shared/Resource.h"
#include "shared/ResourceSlot.h"
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "hknpCollisionTypes.h"
#include "hkcdRay.h"
#include "shared/hknpQueryFilterData.h"
#include "BSPointerHandle.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ProjectileLaunchData.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/Projectile.h"
#include "types/BGSSoundDescriptorForm.h"
#include "shared/TESObjectWEAP.h"
#include "types/BGSProjectileData.h"
#include "NiAVObject.h"
#include "types/ConeProjectile.h"
#include "types/VATS.h"
#include "types/hknpCollisionQuery.h"

// @f4 0x140fa7660  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ConeProjectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ConeProjectile_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ConeProjectile_lambda_3917b636_operator_call

// @f4 0x140fa76b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ConeProjectile_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ConeProjectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ConeProjectile_lambda_4b841932_operator_call

// @f4 0x140fa7700  game/ai/combat/ConeProjectile.cpp:60
namespace ns_ConeProjectile_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
    struct Event;
}


class TESForm {
public:
    virtual void DummyForm();
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1B[5];
};






class Projectile
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
{
public:
    Projectile();
    uint8_t pad60[0x270 - 0x60];
};

struct ArrWrap {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    ArrWrap() {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

class ConeProjectile : public Projectile {
public:
    ConeProjectile();
    uint64_t unk270;
    uint64_t unk278;
    uint8_t pad280[0x10];
    uint64_t spCollisionShape_m_pntr;
    ArrWrap arr298;
};

ConeProjectile::ConeProjectile()
    : Projectile()
    , unk270(0)
    , unk278(0)
    , spCollisionShape_m_pntr(0)
    , arr298()
{
    formType = 0x47;
}
}   // namespace ns_ConeProjectile_ctor

// @f4 0x140fa77b0  game/ai/combat/ConeProjectile.cpp:67
namespace ns_ConeProjectile_ctor_ProjectileLaunchData {
// src: PC_PDB_2019 0x140fa77b0

struct BSActiveGraphIfInactiveEvent {};
namespace BGSInventoryListEvent { struct Event {}; }


class TESForm
{
public:
    virtual ~TESForm();

private:
    char          m_pad0[0x12];

public:
    unsigned char m_formType;   // +0x1a

private:
    char          m_pad1[5];
};







class Projectile : public TESForm,
                   public BSHandleRefObject,
                   public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                   public BSTEventSink<BSAnimationGraphEvent>,
                   public BSTEventSink<BGSInventoryListEvent::Event>,
                   public IAnimationGraphManagerHolder,
                   public IKeywordFormBase,
                   public ActorValueOwner
{
public:
    Projectile(const ProjectileLaunchData& arLaunchData);

private:
    char m_pad0[624 - 0x60];
};

// The shared header does not declare these two constructors yet; call them by placeholder.
extern "C" void BSTArrayHeapAllocator_ctor(void* pAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
extern "C" void BSTArrayBase_ctor(void* pBase);        // BSTArrayBase::BSTArrayBase

struct BSTArrayOfBodyId
{
    BSTArrayOfBodyId()
    {
        BSTArrayHeapAllocator_ctor(&m_allocator);
        BSTArrayBase_ctor(&m_base);
    }

    BSTArrayHeapAllocator m_allocator;   // +0x00
    BSTArrayBase          m_base;        // +0x10
    char                  m_pad0[4];
};

class hknpSphereShape;
class ConeProjectile : public Projectile
{
public:
    ConeProjectile(const ProjectileLaunchData& arLaunchData);

private:
    int       eImpactResult;                  // +624
    float     fEnvironmentTimer;              // +628
    float     fConeAngleTangent;              // +632
    float     fInitialCollisionSphereRadius;  // +636
    NiPoint3  Origin;                         // +640
    hknpSphereShape*     spCollisionShape;               // +656
    BSTArrayOfBodyId Collisions;              // +664
};

ConeProjectile::ConeProjectile(const ProjectileLaunchData& arLaunchData)
    : Projectile(arLaunchData)
    , eImpactResult(0)
    , fEnvironmentTimer(0.0f)
    , fConeAngleTangent(0.0f)
    , fInitialCollisionSphereRadius(0.0f)
    , spCollisionShape(0)
{
    m_formType = 0x47;

    Origin = arLaunchData.Origin;
}
}   // namespace ns_ConeProjectile_ctor_ProjectileLaunchData

// @f4 0x140fa7890  game/ai/combat/ConeProjectile.cpp:74
namespace ns_ConeProjectile_dtor {
struct ConeProjectile;
struct Object2;

class hknpSphereShape;
struct ConeProjectile
{
    void* m0;
    uint8_t pad8[0x18];
    void* m20;
    uint8_t pad28[0x8];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
    void* m58;
    uint8_t pad60[0x230];
    hknpSphereShape* spCollisionShape;
    unsigned char m298;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
};

extern unsigned char ConeProjectile_vftable_TESForm[];
extern unsigned char ConeProjectile_vftable_BSHandleRefObject[];
extern unsigned char ConeProjectile_vftable_BSActiveGraphIfInactiveEvent[];
extern unsigned char ConeProjectile_vftable_BSAnimationGraphEvent[];
extern unsigned char ConeProjectile_vftable_BGSInventoryListEvent[];
extern unsigned char ConeProjectile_vftable_IAnimationGraphManagerHolder[];
extern unsigned char ConeProjectile_vftable_IKeywordFormBase[];
extern unsigned char ConeProjectile_vftable_ActorValueOwner[];
extern "C" void TESObjectREFR_Predestroy(ConeProjectile*);
extern "C" void Projectile_dtor(void*);
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(Object2*);
extern "C" void BSTArrayHeapAllocator_dtor(Object2*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void ConeProjectile_dtor(ConeProjectile* apArg1)
{
    (&apArg1->m0)[0] = ConeProjectile_vftable_TESForm;
    (&apArg1->m20)[0] = ConeProjectile_vftable_BSHandleRefObject;
    (&apArg1->m30)[0] = ConeProjectile_vftable_BSActiveGraphIfInactiveEvent;
    (&apArg1->m38)[0] = ConeProjectile_vftable_BSAnimationGraphEvent;
    (&apArg1->m40)[0] = ConeProjectile_vftable_BGSInventoryListEvent;
    (&apArg1->m48)[0] = ConeProjectile_vftable_IAnimationGraphManagerHolder;
    (&apArg1->m50)[0] = ConeProjectile_vftable_IKeywordFormBase;
    (&apArg1->m58)[0] = ConeProjectile_vftable_ActorValueOwner;
    TESObjectREFR_Predestroy(apArg1);
    Object2* sub = (Object2*)&apArg1->m298;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        (&sub->m10)[0] = 0;
        if (sub->m0 != 0)
        {
            BSTArrayHeapAllocator_Deallocate(sub);
            (&sub->m10)[0] = 0;
        }
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    if (apArg1->spCollisionShape != 0)
    {
        HkRemoveReference(apArg1->spCollisionShape);
    }
    (&apArg1->spCollisionShape)[0] = 0;
    Projectile_dtor(apArg1);
}
}   // namespace ns_ConeProjectile_dtor

// @f4 0x140fa79b0  game/ai/combat/ConeProjectile.cpp:108
namespace ns_ConeProjectile_Process3D {
typedef uint64_t (*StoredCallback1)();
typedef uint64_t (*StoredCallback2)(uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
extern uint8_t NiNode_ms_RTTI[];

void ConeProjectile_Process3D(int64_t *self)

{

  int64_t *value1;

  int64_t value2;

  value1 = (int64_t *)(*reinterpret_cast<const StoredCallback1*>((*self + 0x460)))();

  if ((value1 != (int64_t *)0x0) && (value2 = (*reinterpret_cast<const StoredCallback2*>((*value1 + 0x10)))((uint64_t)(value1)), value2 != 0)) {

    do {

      if (value2 == reinterpret_cast<uintptr_t>(NiNode_ms_RTTI)) {

        (*reinterpret_cast<const StoredCallback3*>((*value1 + 0x168)))((uint64_t)(value1), (uint64_t)(0));

        return;

      }

      value2 = *(int64_t *)(value2 + 8);

    } while (value2 != 0);

    return;

  }

  return;

}
}   // namespace ns_ConeProjectile_Process3D

// @f4 0x140fa7cd0  game/ai/combat/ConeProjectile.cpp:583
namespace ns_ConeProjectile_SaveGame {
class BGSSaveFormBuffer;

struct NiPoint3
{
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }

    float x, y, z;
};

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
    uint8_t Header[0x10];   // 18
    TESForm* pForm;            // 28
};

// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 17

    uint8_t pad08[0x270 - 0x08];
};

// src: PC_PDB_2019 (ConeProjectile)
class ConeProjectile : public Projectile
{
public:
    // src: PC_PDB_2019 (ConeProjectile::ImpactResult)
    enum ImpactResult
    {
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    ImpactResult eImpactResult;             // 270
    float fEnvironmentTimer;                // 274
    float fConeAngleTangent;                // 278
    float fInitialCollisionSphereRadius;    // 27c
    NiPoint3 Origin;                        // 280
    uint8_t pad28c[0x2b0 - 0x28c];
};

// src: PC_PDB_2019 0x140fa7cd0
void ConeProjectile::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    Projectile::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eImpactResult, 4, 4, 0);
    apSaveGameBuffer->Write(fConeAngleTangent);
    apSaveGameBuffer->Write(fInitialCollisionSphereRadius);
    apSaveGameBuffer->Write(fEnvironmentTimer);
    apSaveGameBuffer->Write(Origin);
}
}   // namespace ns_ConeProjectile_SaveGame

// @f4 0x140fa7e10  game/ai/combat/ConeProjectile.cpp:599
class ConeProjectileLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(ConeProjectileLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes

// src: RTTI (.?AVConeProjectile@@, a Projectile); fields from this function
struct ConeProjectileLoadView {
    uint8_t unk000[0x270];
    uint32_t unk270;      // 270
    uint32_t unk274;      // 274
    uint32_t unk278;      // 278
    uint32_t unk27C;      // 27C
    float unk280[3];      // 280 (three floats read as one 12-byte block of 4-byte elements)
};

void Projectile_LoadGame(ConeProjectileLoadView* projectile, ConeProjectileLoadBuffer* buffer);  // the base projectile's load

// src: RTTI (slot 18 of ConeProjectile's vtable); the function's name is not known. Loads the base projectile, then
// four 4-byte fields (+0x270, +0x278, +0x27C, +0x274) and the 12-byte block at +0x280.
void ConeProjectile_LoadGame(ConeProjectileLoadView* projectile, ConeProjectileLoadBuffer* buffer)
{
    Projectile_LoadGame(projectile, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk270, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk278, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk27C, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &projectile->unk274, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, projectile->unk280, sizeof(projectile->unk280), 4);
}

// @f4 0x140fa7eb0  game/ai/combat/ConeProjectile.cpp:615
void Projectile_InitLoadGame();

void ConeProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}

// @f4 0x140fa7ec0  game/ai/combat/ConeProjectile.cpp:622
void Projectile_FinishLoadGame();

void ConeProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}

// @f4 0x140fa7ed0  game/ai/combat/ConeProjectile.cpp:629
namespace ns_ConeProjectile_Revert {


// The projectile-form data a cone projectile re-reads on revert.  src: PDB 1.10.155
class TESObjectLIGH;
class BGSExplosion;

struct BGSProjectile {
    unsigned char m_base[0xC0];
    BGSProjectileData Data;         // 0xC0
};

// hknpBodyId list of the bodies the cone already touched.
struct CollisionArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Frees the heap block and drops the element count.
    void Release()
    {
        if (data != nullptr) {
            Deallocate();
            size = 0;
        }
    }
};

// A live cone projectile.  src: PDB 1.10.155
class hknpSphereShape;
struct ConeProjectile : Projectile {
    int32_t eImpactResult;                  // 0x270
    float fEnvironmentTimer;                // 0x274
    float fConeAngleTangent;                // 0x278
    float fInitialCollisionSphereRadius;    // 0x27C
    NiPoint3 Origin;                        // 0x280
    hknpSphereShape* spCollisionShape;                 // 0x290
    CollisionArray Collisions;              // 0x298
};

extern float DEG_TO_RAD_ConeProjectile;

void Projectile_Revert(Projectile* projectile, BGSLoadFormBuffer* apLoadGameBuffer);
BGSProjectile* Projectile_GetProjectileBase(Projectile* projectile);
float tanf_2(float angleInDegrees);

// ConeProjectile::Revert  // src: PDB 1.10.155
void ConeProjectile_Revert(ConeProjectile* this_, BGSLoadFormBuffer* apLoadGameBuffer)
{
    Projectile_Revert(this_, apLoadGameBuffer);

    this_->eImpactResult = ::ConeProjectile::IR_NONE;
    this_->fEnvironmentTimer = 0.0f;
    this_->fConeAngleTangent = 0.0f;
    this_->fInitialCollisionSphereRadius = 0.0f;

    this_->Collisions.Release();

    BGSProjectile* projectileBase = Projectile_GetProjectileBase(this_);
    float coneAngleTangent = 0.0f;

    if (projectileBase->Data.fConeSpread > 0.0f)
        coneAngleTangent = tanf_2(projectileBase->Data.fConeSpread * DEG_TO_RAD_ConeProjectile);

    this_->fConeAngleTangent = coneAngleTangent;
    this_->fInitialCollisionSphereRadius = projectileBase->Data.fCollisionRadius;
}
}   // namespace ns_ConeProjectile_Revert

// @f4 0x140fa7f70  game/ai/combat/ConeProjectile.cpp:80
namespace ns_ConeProjectile_GetKillOnCollision {
class ConeProjectile;

bool ConeProjectile_GetKillOnCollision(const ConeProjectile*)
{
    return false;
}
}   // namespace ns_ConeProjectile_GetKillOnCollision

// @f4 0x140fa7f80  game/ai/combat/ConeProjectile.cpp:124
namespace ns_ConeProjectile_GetCollisionShape {
// src: PC_PDB_2019 0x140fa7f80 (Game/AI/Combat/ConeProjectile.cpp)

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

extern const float fBS2HkScaleSC_ConeProjectile;   // fBS2HkScale


extern const hkVector4f g_vectorfConstants_2_m128_f32_0;   // the zero vector (sphere centre)



class hknpSphereShape : public hknpShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, float radius) throw();
};


// src: PC_PDB_2019 (ConeProjectile, reduced to the fields used here)
class ConeProjectile
{
public:
    virtual hknpShape* GetCollisionShape() throw();

    float GetInitialCollisionSphereRadius() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x27c);
    }

    hkRefPtr<hknpSphereShape>& CollisionShape()
    {
        return *reinterpret_cast<hkRefPtr<hknpSphereShape>*>(reinterpret_cast<char*>(this) + 0x290);
    }
};

hknpShape* ConeProjectile::GetCollisionShape() throw()
{
    MemoryContextScope memoryContext(0x37);
    if (!CollisionShape().val())
    {
        CollisionShape().setAndDontIncrementRefCount(
            hknpSphereShape::createSphereShape(g_vectorfConstants_2_m128_f32_0, fBS2HkScaleSC_ConeProjectile * GetInitialCollisionSphereRadius()));
    }
    return CollisionShape().val();
}
}   // namespace ns_ConeProjectile_GetCollisionShape

// @f4 0x140fa8070  game/ai/combat/ConeProjectile.cpp:212
struct Object;
struct FlagsA
{
    unsigned char value; // +0x0
};
struct Flags16
{
    uint16_t value; // +0x0
};

extern "C" unsigned char Projectile_IsValidImpact(void*, int, void*, int);
extern "C" int Projectile_AddImpact(void*, Object*);

unsigned int ConeProjectile_AddImpact(__int64 self, __int64 arCData)
{
    unsigned int v1003;
    __int64 v1004;
    unsigned int v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1028;
    FlagsA* flags1;
    Flags16* flags2;

    v1003 = (unsigned int)(*(int*)((char*)((__int64)(arCData)) + 44));
    v1004 = (__int64)((__int64)(arCData));
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(arCData)) + 40));
    v1006 = (__int64)((__int64)(self));
    v1007 = (__int64)((__int64)(self));
    v1008 = (__int64)(*(__int64*)((char*)(v1004) + 32));
    if (Projectile_IsValidImpact((void*)v1008, (int)v1005, (void*)v1007, (int)v1003) != 0)
    {
        v1028 = (unsigned int)Projectile_AddImpact((void*)v1006, (Object*)v1004);
        if (v1028 == (unsigned int)-1) goto LocalL;
        if (*(int*)(v1006 + 288) == 0) goto LocalL;
        flags1 = (FlagsA*)(v1006 + 608);
        flags2 = (Flags16*)(v1006 + 608);
        if ((flags1->value & 1) == 0) goto LocalL;
        if (((unsigned char)(flags2->value >> 1) & 1) != 0) goto LocalL;
        *(int*)(v1006 + 624) = 0;
        return v1028;
    }
    v1028 = (unsigned int)-1;
LocalL:
    return v1028;
}

// @f4 0x140fa89a0  game/ai/combat/ConeProjectile.cpp:85
namespace ns_ConeProjectile_Handle3DLoaded {
class BGSProjectile
{
public:
    uint8_t pad000[0xc0];
    uint32_t iFlags;            // 0xc0
    float fGravity;             // 0xc4
    uint8_t pad0c8[0x120 - 0xc8];
    float fConeSpread;          // 0x120
    float fCollisionRadius;     // 0x124

    bool IgnoresGravity() const { return ((iFlags >> 17) & 1) != 0; }
    float GetGravity() const { if (IgnoresGravity()) return real_3f800000; return fGravity; }
    bool GetFlag1() const { return (iFlags & 1) != 0; }
    static const float real_3f800000;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern const float DEG_TO_RAD_ConeProjectile;

class Projectile
{
public:
    virtual ~Projectile();
    BGSProjectile* GetProjectileBase() const;
    void SetFlag(uint64_t uiFlag, bool bSet) { if (bSet) uiFlags |= uiFlag; else uiFlags &= ~uiFlag; }
protected:
    virtual void Handle3DLoaded();
public:
    uint8_t pad008[0x260 - 8];
    uint64_t uiFlags;           // 0x260
    bool bArtRequested;         // 0x268
    bool bAnimationsLoaded;     // 0x269
};


class hknpSphereShape;
class ConeProjectile : public Projectile
{
protected:
    virtual void Handle3DLoaded();
public:
    int eImpactResult;                      // 0x270
    float fEnvironmentTimer;                // 0x274
    float fConeAngleTangent;                // 0x278
    float fInitialCollisionSphereRadius;    // 0x27c
    float Origin[4];                        // 0x280
    hknpSphereShape* spCollisionShape;                 // 0x290
    struct Arr : BSTArrayHeapAllocator, BSTArrayBase {
        void Clear() { if (data) { Deallocate(); size = 0; } }
    } Collisions;                           // 0x298
};

// src: PC_PDB_2019 0x140fa89a0
void ConeProjectile::Handle3DLoaded()
{
    bool bAim;
    if (BSTSingletonSDMBase_pinstanceS_VATS->eMode == 1)
        bAim = false;
    else
        bAim = GetProjectileBase()->GetFlag1();
    bool bGravity = GetProjectileBase()->GetGravity() > 0.0f;
    SetFlag(1, bAim);
    SetFlag(8, bAim);
    SetFlag(0x20, bAim);
    SetFlag(2, bAim);
    SetFlag(0x40, bGravity && !bAim);
    SetFlag(0x8000, !bAim);
    SetFlag(0x2000, bAim);
    uiFlags |= 0x800000;

    BGSProjectile* pBase = GetProjectileBase();
    float fTan = 0.0f;
    if (pBase->fConeSpread > 0.0f)
        fTan = tanf(pBase->fConeSpread * DEG_TO_RAD_ConeProjectile);
    fConeAngleTangent = fTan;
    fInitialCollisionSphereRadius = pBase->fCollisionRadius;
    Collisions.Clear();
}
}   // namespace ns_ConeProjectile_Handle3DLoaded

// @f4 0x140fa8f40  game/ai/combat/ConeProjectile.cpp:237
#pragma push_macro("g_vectorfConstants")
namespace ns_ConeProjectile_DoPick {
#define g_vectorfConstants g_vectorfConstants_2
typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> hknpMaterialId;


class hknpCollisionFilter;
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult &) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult *getHits() const = 0;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() throw() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    void addHit(const hknpCollisionResult &);
    bool hasHit() const;
    int getNumHits() const;
    const hknpCollisionResult *getHits() const;
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpBSWorld;
class bhkPickData {
public:
    class NiAVObject *GetNiAVObject(const hknpRayCastQueryResult &arResult) const throw();
    void SetCollector(hknpCollisionQueryCollector *apCollector) {
        pnpCollector = apCollector; eCollectorType = 0;
    }

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};
class bhkWorld {
public:
    bool PickObject(bhkPickData &arPickData) throw();
};
class BSHandleRefObject : public NiRefObject {
public:
    void DecRef() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    static TESObjectREFR *FindReferenceFor3D(NiAVObject *apAVObjectIn) throw();
};
template <class T> struct NiPointer {
    T *m_pObject;
    NiPointer(T *object = 0) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRef(); }
};
template <unsigned IndexBits, unsigned AgeBits> struct BSUntypedPointerHandle {
    unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ObjectRefHandle &handle, NiPointer<TESObjectREFR> &spSmartPointerOut) throw();
class Projectile : public TESObjectREFR {
public:
    char projectileData[0x1a8 - sizeof(TESObjectREFR)];
    ObjectRefHandle hShooter;
};
class ConeProjectile : public Projectile {
    bool DoPick(TESObjectREFR *apCollidee, bhkWorld *apWorld, bhkPickData &arPickData);
};

// src: PC_PDB_2019 0x140fa8f40
bool ConeProjectile::DoPick(TESObjectREFR *apCollidee, bhkWorld *apWorld, bhkPickData &arPickData) {
    hknpAllHitsCollector collector;
    arPickData.SetCollector(&collector);
    apWorld->PickObject(arPickData);
    NiPointer<TESObjectREFR> spshooter;
    ObjectRefHandle handle = hShooter;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spshooter);
    int otherHits = 0;
    for (int i = 0; i < collector.m_hits.getSize(); ++i) {
        const hknpRayCastQueryResult &hit = static_cast<const hknpRayCastQueryResult &>(collector.m_hits[i]);
        NiAVObject *object = arPickData.GetNiAVObject(hit);
        if (object) {
            NiPointer<TESObjectREFR> reference(TESObjectREFR::FindReferenceFor3D(object));
            if (reference.m_pObject && reference.m_pObject != spshooter.m_pObject &&
                reference.m_pObject != apCollidee) ++otherHits;
        }
    }
    arPickData.SetCollector(0);
    return otherHits == 0;
}
}   // namespace ns_ConeProjectile_DoPick
#pragma pop_macro("g_vectorfConstants")

// @f4 0x140fa9590  game/ai/combat/ConeProjectile.cpp:646
namespace ns_ConeProjectile_InitializeCollisionRadiusData {
extern "C" void* Projectile_GetProjectileBase(void* self);
extern "C" float tanf_2(float x);
extern "C" float DEG_TO_RAD_ConeProjectile;

struct ConeProjectile {
    uint8_t unk00[0x278];
    float fConeAngleTangent;
    uint32_t fInitialCollisionSphereRadius;
};

struct LocalCls {
    uint8_t unk00[0x120];
    float f120;
    uint32_t u124;
};

extern "C" void ConeProjectile_InitializeCollisionRadiusData(ConeProjectile* self)
{
    LocalCls* p = static_cast<LocalCls*>(Projectile_GetProjectileBase(self));
    float v = 0.0f;
    if (p->f120 > 0.0f) {
        v = tanf_2(p->f120 * DEG_TO_RAD_ConeProjectile);
    }
    self->fConeAngleTangent = v;
    self->fInitialCollisionSphereRadius = p->u124;
}
}   // namespace ns_ConeProjectile_InitializeCollisionRadiusData

// @f4 0x140fa9600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ConeProjectile_lambda_9669accf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ConeProjectile_lambda_9669accf_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ConeProjectile_lambda_9669accf_operator_call

// @f4 0x140fa9680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ConeProjectile_lambda_bb934852_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ConeProjectile_lambda_bb934852_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ConeProjectile_lambda_bb934852_operator_call

// @f4 0x140fa9710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ConeProjectile_lambda_188b4273_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ConeProjectile_lambda_188b4273_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ConeProjectile_lambda_188b4273_operator_call

// @f4 0x140fa9760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ConeProjectile_lambda_188b4273_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ConeProjectile_lambda_188b4273_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ConeProjectile_lambda_188b4273_helper_func_cdecl

// @f4 0x140fa97e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ConeProjectile_lambda_5f30a274_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ConeProjectile_lambda_5f30a274_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ConeProjectile_lambda_5f30a274_operator_call

// @f4 0x140fa9800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ConeProjectile_lambda_5f30a274_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool ConeProjectile_lambda_5f30a274_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ConeProjectile_lambda_5f30a274_helper_func_cdecl

// @f4 0x140fa9870  bscore/bstarrayalg.h:197
namespace ns_Find_hknpBodyId_ArrayEqualFunctor {
// Array of 32-bit values: heap block followed by the element count.
struct UInt32Array : BSTArrayHeapAllocator, BSTArrayBase {
};

// src: reasoned name (BSTArray<uint32_t>::Find: index of the first matching item at or after startIndex, or -1)
int UInt32Array_Find(UInt32Array* arArray, const uint32_t& arValue, uint32_t aiStartIndex)
{
    int index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<uint32_t*>(arArray->data)[i] == arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_hknpBodyId_ArrayEqualFunctor

// @f4 0x140fa98c0  bscore/bstarrayalg.h:215
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140fa9914
namespace ns_ConeProjectile_vector_deleting_dtor {
struct ConeProjectilePrimaryBase {
    virtual ~ConeProjectilePrimaryBase();
    char pad[0x18];
};

struct ConeProjectileSecondaryBase {
    virtual ~ConeProjectileSecondaryBase();
};

class ConeProjectile : public ConeProjectilePrimaryBase, public ConeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fa9914
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ConeProjectile>();
}   // namespace ns_ConeProjectile_vector_deleting_dtor

// @f4 0x140fa9920
namespace ns_ConeProjectile_vector_deleting_dtor_2 {
struct ConeProjectilePrimaryBase {
    virtual ~ConeProjectilePrimaryBase();
    char pad[0x28];
};

struct ConeProjectileSecondaryBase {
    virtual ~ConeProjectileSecondaryBase();
};

class ConeProjectile : public ConeProjectilePrimaryBase, public ConeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fa9920
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ConeProjectile>();
}   // namespace ns_ConeProjectile_vector_deleting_dtor_2

// @f4 0x140fa992c
namespace ns_ConeProjectile_vector_deleting_dtor_3 {
// src: reasoned from the TESObjectREFR subobjects preceding the animation sink.
// Only the animation sink needs a separate virtual base interface here.
class ProjectilePrefix : public TESForm
{
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
};

// src: PC_PDB_2019 0x140fa992c
class Projectile : public ProjectilePrefix, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    Projectile();
    virtual ~Projectile();
};

// src: RTTI ConeProjectile, animation event sink destructor
class ConeProjectile : public Projectile
{
public:
    ConeProjectile();
    virtual ~ConeProjectile();
};

// The animation event sink dispatches destruction through an adjusting thunk.
ConeProjectile::ConeProjectile()
{
}
}   // namespace ns_ConeProjectile_vector_deleting_dtor_3

// @f4 0x140fa9938
namespace ns_ConeProjectile_vector_deleting_dtor_4 {
struct ConeProjectilePrimaryBase {
    virtual ~ConeProjectilePrimaryBase();
    char pad[0x38];
};

struct ConeProjectileSecondaryBase {
    virtual ~ConeProjectileSecondaryBase();
};

class ConeProjectile : public ConeProjectilePrimaryBase, public ConeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fa9938
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ConeProjectile>();
}   // namespace ns_ConeProjectile_vector_deleting_dtor_4

// @f4 0x140fa9944
// src: Reasoned from the TESObjectREFR base order.
// Only the animation graph interface needs independent virtual dispatch here.
// The preceding handle and event sinks occupy their usual positions.
class ProjectileFormPrefix : public TESForm
{
public:
    virtual ~ProjectileFormPrefix();

    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
};



// src: RTTI ConeProjectile, animation graph destructor override
ConeProjectile::~ConeProjectile()
{
}

// @f4 0x140fa9950
namespace ns_ConeProjectile_vector_deleting_dtor_6 {
struct ConeProjectilePrimaryBase {
    virtual ~ConeProjectilePrimaryBase();
    char pad[0x48];
};

struct ConeProjectileSecondaryBase {
    virtual ~ConeProjectileSecondaryBase();
};

class ConeProjectile : public ConeProjectilePrimaryBase, public ConeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fa9950
    virtual ~ConeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<ConeProjectile>();
}   // namespace ns_ConeProjectile_vector_deleting_dtor_6

// @f4 0x140fa995c
namespace ns_ConeProjectile_vector_deleting_dtor_7 {

// src: RTTI ConeProjectile, ActorValueOwner destructor thunk
class ConeProjectile : public Projectile, public ActorValueOwner
{
public:
    virtual ~ConeProjectile();
};

ConeProjectile::~ConeProjectile()
{
}
}   // namespace ns_ConeProjectile_vector_deleting_dtor_7

// @f4 0x140fa9970
namespace ns_ConeProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ConeProjectile;

void ConeProjectile_dtor(ConeProjectile* object);  // ConeProjectile's destructor

// src: RTTI (slot 0 of ConeProjectile's vtable, .?AVConeProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ConeProjectile* object, unsigned int flags)
{
    ConeProjectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_ConeProjectile_scalar_deleting_dtor

// @f4 0x140fa99d0  bscore/BSTArray.inl:602
namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_Add_ConeProjectile {
// hknpBodyId
struct HknpBodyId {
    HknpBodyId(const HknpBodyId& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};

// BSTArray<hknpBodyId, BSTArrayHeapAllocator>
struct HknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(HknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t HknpBodyIdArray::Add(HknpBodyId&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpBodyId));
    new (&static_cast<HknpBodyId*>(data)[index]) HknpBodyId(amValue);
    return index;
}
}   // namespace ns_BSTArray_hknpBodyId_BSTArrayHeapAllocator_Add_ConeProjectile

// @f4 0x142ab4a90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile

// @f4 0x142ab4ac0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ConeProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab4ad0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ConeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ConeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ConeProjectile);
}

// @f4 0x142ab4ae0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ConeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ConeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ConeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ConeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ConeProjectile

// @f4 0x142ab4af0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile

// @f4 0x142ab4b00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile

// @f4 0x142ab4b10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile

// @f4 0x142ab4b20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ConeProjectile {
extern float DEG_1_ConeProjectile;
extern float DEG_15_ConeProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_ConeProjectile()
{
    DEG_15_ConeProjectile = DEG_1_ConeProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_ConeProjectile

// @f4 0x142ab4b40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ConeProjectile {
extern float DEG_TO_RAD_ConeProjectile;
extern float DEG_1_ConeProjectile;

void init_DEG_1_ConeProjectile()
{
    DEG_1_ConeProjectile = DEG_TO_RAD_ConeProjectile;
}
}   // namespace ns_init_DEG_1_ConeProjectile

// @f4 0x142ab4b60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ConeProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ConeProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ConeProjectile, 0);
}

// @f4 0x142ab4b70  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ConeProjectile;
extern float fBS2HkScaleSC_ConeProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_ConeProjectile()
{
    fBS2HkScaleSC_ConeProjectile = 1.0f / fHk2BSScaleSC_ConeProjectile;
}

// @f4 0x142ab4b90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ConeProjectile {
extern float DEG_15_ConeProjectile;
extern float fMaxAngleToConsiderForwardC_ConeProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ConeProjectile()
{
    fMaxAngleToConsiderForwardC_ConeProjectile = DEG_15_ConeProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ConeProjectile

// @f4 0x142ab4bb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ConeProjectile {
extern float DEG_1_ConeProjectile;
extern float fSmallAngleS_ConeProjectile;

void init_Movement_Constants_fSmallAngleS_ConeProjectile()
{
    fSmallAngleS_ConeProjectile = DEG_1_ConeProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ConeProjectile

// @f4 0x142ab4bd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ConeProjectile {
extern float DEG_1_ConeProjectile;
extern float fSmallAngleSpeedS_ConeProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_ConeProjectile()
{
    fSmallAngleSpeedS_ConeProjectile = DEG_1_ConeProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ConeProjectile

// @f4 0x142ab4bf0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ConeProjectile {
extern float fBS2HkScaleSC_ConeProjectile;
extern float vBS2HkScaleSC_ConeProjectile;
extern float vBS2HkScaleSC_m128_f32_1_ConeProjectile;
extern float vBS2HkScaleSC_m128_f32_2_ConeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_ConeProjectile()
{
    vBS2HkScaleSC_ConeProjectile = fBS2HkScaleSC_ConeProjectile;
    vBS2HkScaleSC_m128_f32_1_ConeProjectile = fBS2HkScaleSC_ConeProjectile;
    vBS2HkScaleSC_m128_f32_2_ConeProjectile = fBS2HkScaleSC_ConeProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ConeProjectile

// @f4 0x142ab4c20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ConeProjectile {
extern float fHk2BSScaleSC_ConeProjectile;
extern float vHk2BSScaleSC_ConeProjectile;
extern float vHk2BSScaleSC_m128_f32_1_ConeProjectile;
extern float vHk2BSScaleSC_m128_f32_2_ConeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_ConeProjectile()
{
    vHk2BSScaleSC_ConeProjectile = fHk2BSScaleSC_ConeProjectile;
    vHk2BSScaleSC_m128_f32_1_ConeProjectile = fHk2BSScaleSC_ConeProjectile;
    vHk2BSScaleSC_m128_f32_2_ConeProjectile = fHk2BSScaleSC_ConeProjectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ConeProjectile

// @f4 0x142be84b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile {
extern ResourceSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && ((_InterlockedExchangeAdd(&resource->referenceFlags, -1) - 1) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ConeProjectile

// @f4 0x142be8510
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ConeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ConeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ConeProjectile

// @f4 0x142be8520
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ConeProjectile()
{
}

// @f4 0x142be8530
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ConeProjectile

// @f4 0x142be8540
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ConeProjectile

// @f4 0x142be8550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ConeProjectile
