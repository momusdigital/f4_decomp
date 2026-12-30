// Functions of game/ai/combat/BarrierProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiMatrix3.h"
#include <stdint.h>
#include <stddef.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiAVObject.h"
#include <cstdlib>
#include <cstring>
#include <new>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BaseFormComponent.h"
#include "IAnimationGraphManagerHolder.h"
#include "fields/Projectile.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/bhkWorld.h"
#include "types/NiNode.h"
#include "types/TESWaterForm.h"

// @f4 0x140fa2db0  game/ai/combat/BarrierProjectile.cpp:53
namespace ns_BarrierProjectile_ctor {
// src: PC_PDB_2019 0x140fa2db0
// BarrierProjectile::BarrierProjectile() (Game/AI/Combat/BarrierProjectile.cpp): builds the projectile, clears
// the barrier width and the collision list, and tags the form with the barrier projectile form type.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase



class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;              // 08
    uint32_t formFlags;             // 10
    uint32_t formID;                // 14
    uint16_t inGameFormFlags;       // 18
    uint8_t formType;               // 1A
};


struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}





// src: RTTI (TESObjectREFR base order)
class TESObjectREFR :
    public TESForm,                                          // 00
    public BSHandleRefObject,                                // 20
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,       // 30
    public BSTEventSink<BSAnimationGraphEvent>,              // 38
    public BSTEventSink<BGSInventoryListEvent::Event>,       // 40
    public IAnimationGraphManagerHolder,                     // 48
    public IKeywordFormBase,                                 // 50
    public ActorValueOwner                                   // 58
{
public:
    virtual ~TESObjectREFR();
};

// src: PC_PDB_2019 (Projectile, 0x270 bytes)
class Projectile : public TESObjectREFR
{
public:
    Projectile();
    virtual ~Projectile();

    char unk060[0x270 - 0x60];
};

// src: PC_PDB_2019 (BarrierProjectile)
class BarrierProjectile : public Projectile
{
public:
    struct CollisionData;

    // BSTArray<CollisionData, BSTArrayHeapAllocator>: the allocator part, then the shared base
    struct CollisionDataAllocator : public BSTArrayHeapAllocator
    {
        CollisionDataAllocator() { BSTArrayHeapAllocator_ctor(this); }
    };

    struct CollisionDataArrayBase : public BSTArrayBase
    {
        CollisionDataArrayBase() { BSTArrayBase_ctor(this); }
    };

    struct CollisionDataArray : public CollisionDataAllocator, public CollisionDataArrayBase
    {
    };

    BarrierProjectile();
    virtual ~BarrierProjectile();

    float fWidth;                        // 270
    CollisionDataArray CollisionDataA;   // 278
};

BarrierProjectile::BarrierProjectile() : fWidth(0.0f)
{
    formType = 0x48;   // barrier projectile form type
}
}   // namespace ns_BarrierProjectile_ctor

// @f4 0x140fa2e60  game/ai/combat/BarrierProjectile.cpp:60
namespace ns_BarrierProjectile_ctor_ProjectileLaunchData {
extern void* BarrierProjectile_vftable_TESForm[];    // ??_7BarrierProjectile@@6B@
extern void* BarrierProjectile_vftable_BSHandleRefObject[]; // the vtables of the secondary bases
extern void* BarrierProjectile_vftable_BSActiveGraphIfInactiveEvent[];
extern void* BarrierProjectile_vftable_BSAnimationGraphEvent[];
extern void* BarrierProjectile_vftable_BGSInventoryListEvent[];
extern void* BarrierProjectile_vftable_IAnimationGraphManagerHolder[];
extern void* BarrierProjectile_vftable_IKeywordFormBase[];
extern void* BarrierProjectile_vftable_ActorValueOwner[];
extern float fMagicUnitsPerFoot_uValue_str;   // the scale applied to the strength

void BSTArrayHeapAllocator_ctor(void* allocator); // BSTArrayHeapAllocator constructor
void BSTArrayBase_ctor(void* base);      // BSTArrayBase constructor

// src: RTTI
class BarrierProjectile
{
public:
    BarrierProjectile* BarrierProjectile_ctor(void* data, int32_t strength);
    void               Projectile_ctor_ProjectileLaunchData(void* data); // the Projectile constructor
    void               TESObjectREFR_SetAngleOnReferenceX(float value);

    void**  vtable;        // 0x000
    uint8_t unk008[0x12];
    uint8_t formType;      // 0x01A
    uint8_t unk01B[5];
    void**  vtable20;      // 0x020
    uint64_t unk028;
    void**  vtable30;      // 0x030
    void**  vtable38;      // 0x038
    void**  vtable40;      // 0x040
    void**  vtable48;      // 0x048
    void**  vtable50;      // 0x050
    void**  vtable58;      // 0x058
    uint8_t unk060[0x210];
    float   strength;      // 0x270
    uint32_t unk274;
    uint8_t collisionBlock[0x10]; // 0x278
    uint8_t collisionSize[0x10];  // 0x288
};

// Constructor: the projectile part, this class's vtables, the scaled strength, the empty collision array, form
// type 0x48.
BarrierProjectile* BarrierProjectile::BarrierProjectile_ctor(void* arLaunchData, int32_t aiArea)
{
    Projectile_ctor_ProjectileLaunchData(arLaunchData);
    vtable = BarrierProjectile_vftable_TESForm;
    vtable20 = BarrierProjectile_vftable_BSHandleRefObject;
    vtable30 = BarrierProjectile_vftable_BSActiveGraphIfInactiveEvent;
    vtable38 = BarrierProjectile_vftable_BSAnimationGraphEvent;
    vtable40 = BarrierProjectile_vftable_BGSInventoryListEvent;
    vtable48 = BarrierProjectile_vftable_IAnimationGraphManagerHolder;
    vtable50 = BarrierProjectile_vftable_IKeywordFormBase;
    vtable58 = BarrierProjectile_vftable_ActorValueOwner;
    strength = (float)aiArea * fMagicUnitsPerFoot_uValue_str;
    BSTArrayHeapAllocator_ctor(collisionBlock);
    BSTArrayBase_ctor(collisionSize);
    formType = 0x48;
    TESObjectREFR_SetAngleOnReferenceX(0.0f);
    return this;
}
}   // namespace ns_BarrierProjectile_ctor_ProjectileLaunchData

// @f4 0x140fa3310  game/ai/combat/BarrierProjectile.cpp:212
namespace ns_BarrierProjectile_InitHavok {


struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    NiTransform() : m_fScale(1.0f) {}
};


struct TESObjectCELL
{
    bhkWorld* GetHavokWorld();
};

struct NiAVObject
{
    virtual void niav_slot00() {}
    virtual void niav_slot01() {}
    virtual void niav_slot02() {}
    virtual void niav_slot03() {}
    virtual NiNode* IsNode() { return 0; }
};

struct HavokExtraData
{
    void* vtable;
    uint64_t refCountAndName;
    void* nextExtra;
    uint32_t flags;
};

struct LOADED_REF_DATA
{
    void* handleListHead;
    NiAVObject* spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    uint16_t iFlags;
    int16_t iUnderwaterCount;
};

struct InitHavokTagCreator
{
    InitHavokTagCreator() {}
};

extern "C" HavokExtraData* NiObjectNET_GetOrCreateExtraData_lambda_5aabf553(NiAVObject* obj, const void* tag, const InitHavokTagCreator& creator);
extern "C" uint8_t BSXFlags_TagS[];

struct TESObjectREFR
{
    uint64_t formField08;
    uint64_t formField10;
    uint64_t formField18;
    uint64_t formField20;
    uint64_t formField28;
    uint64_t formField30;
    uint64_t formField38;
    uint64_t formField40;
    uint64_t formField48;
    uint64_t formField50;
    uint64_t formField58;
    uint64_t formField60;
    uint64_t formField68;
    uint64_t formField70;
    uint64_t formField78;
    uint64_t formField80;
    uint64_t formField88;
    uint64_t formField90;
    uint64_t formField98;
    uint64_t formFieldA0;
    uint64_t formFieldA8;
    uint64_t formFieldB0;
    TESObjectCELL* pParentCell;
    uint64_t refFieldC0;
    uint64_t refFieldC8;
    uint64_t refFieldD0;
    uint64_t refFieldD8;
    uint64_t refFieldE0;
    uint64_t refFieldE8;
    LOADED_REF_DATA* pLoadedData;

    NiMatrix3& GetOrientation(NiMatrix3& out) const;

    virtual void vslot_000() {}
    virtual void vslot_001() {}
    virtual void vslot_002() {}
    virtual void vslot_003() {}
    virtual void vslot_004() {}
    virtual void vslot_005() {}
    virtual void vslot_006() {}
    virtual void vslot_007() {}
    virtual void vslot_008() {}
    virtual void vslot_009() {}
    virtual void vslot_010() {}
    virtual void vslot_011() {}
    virtual void vslot_012() {}
    virtual void vslot_013() {}
    virtual void vslot_014() {}
    virtual void vslot_015() {}
    virtual void vslot_016() {}
    virtual void vslot_017() {}
    virtual void vslot_018() {}
    virtual void vslot_019() {}
    virtual void vslot_020() {}
    virtual void vslot_021() {}
    virtual void vslot_022() {}
    virtual void vslot_023() {}
    virtual void vslot_024() {}
    virtual void vslot_025() {}
    virtual void vslot_026() {}
    virtual void vslot_027() {}
    virtual void vslot_028() {}
    virtual void vslot_029() {}
    virtual void vslot_030() {}
    virtual void vslot_031() {}
    virtual void vslot_032() {}
    virtual void vslot_033() {}
    virtual void vslot_034() {}
    virtual void vslot_035() {}
    virtual void vslot_036() {}
    virtual void vslot_037() {}
    virtual void vslot_038() {}
    virtual void vslot_039() {}
    virtual void vslot_040() {}
    virtual void vslot_041() {}
    virtual void vslot_042() {}
    virtual void vslot_043() {}
    virtual void vslot_044() {}
    virtual void vslot_045() {}
    virtual void vslot_046() {}
    virtual void vslot_047() {}
    virtual void vslot_048() {}
    virtual void vslot_049() {}
    virtual void vslot_050() {}
    virtual void vslot_051() {}
    virtual void vslot_052() {}
    virtual void vslot_053() {}
    virtual void vslot_054() {}
    virtual void vslot_055() {}
    virtual void vslot_056() {}
    virtual void vslot_057() {}
    virtual void vslot_058() {}
    virtual void vslot_059() {}
    virtual void vslot_060() {}
    virtual void vslot_061() {}
    virtual void vslot_062() {}
    virtual void vslot_063() {}
    virtual void vslot_064() {}
    virtual void vslot_065() {}
    virtual void vslot_066() {}
    virtual void vslot_067() {}
    virtual void vslot_068() {}
    virtual void vslot_069() {}
    virtual void vslot_070() {}
    virtual void vslot_071() {}
    virtual void vslot_072() {}
    virtual void vslot_073() {}
    virtual void vslot_074() {}
    virtual void vslot_075() {}
    virtual void vslot_076() {}
    virtual void vslot_077() {}
    virtual void vslot_078() {}
    virtual void vslot_079() {}
    virtual void vslot_080() {}
    virtual void vslot_081() {}
    virtual void vslot_082() {}
    virtual void vslot_083() {}
    virtual void vslot_084() {}
    virtual void vslot_085() {}
    virtual void vslot_086() {}
    virtual void vslot_087() {}
    virtual void vslot_088() {}
    virtual void vslot_089() {}
    virtual void vslot_090() {}
    virtual void vslot_091() {}
    virtual void vslot_092() {}
    virtual void vslot_093() {}
    virtual void vslot_094() {}
    virtual void vslot_095() {}
    virtual void vslot_096() {}
    virtual void vslot_097() {}
    virtual void vslot_098() {}
    virtual void vslot_099() {}
    virtual void vslot_100() {}
    virtual void vslot_101() {}
    virtual void vslot_102() {}
    virtual void vslot_103() {}
    virtual void vslot_104() {}
    virtual void vslot_105() {}
    virtual void vslot_106() {}
    virtual void vslot_107() {}
    virtual void vslot_108() {}
    virtual void vslot_109() {}
    virtual void vslot_110() {}
    virtual void vslot_111() {}
    virtual void vslot_112() {}
    virtual void vslot_113() {}
    virtual void vslot_114() {}
    virtual void vslot_115() {}
    virtual void vslot_116() {}
    virtual void vslot_117() {}
    virtual void vslot_118() {}
    virtual void vslot_119() {}
    virtual void vslot_120() {}
    virtual void vslot_121() {}
    virtual void vslot_122() {}
    virtual void vslot_123() {}
    virtual void vslot_124() {}
    virtual void vslot_125() {}
    virtual void vslot_126() {}
    virtual void vslot_127() {}
    virtual void vslot_128() {}
    virtual void vslot_129() {}
    virtual void vslot_130() {}
    virtual void vslot_131() {}
    virtual void vslot_132() {}
    virtual void InitHavok() {}
    virtual void vslot_134() {}
    virtual void vslot_135() {}
    virtual void vslot_136() {}
    virtual void vslot_137() {}
    virtual void vslot_138() {}
    virtual void vslot_139() {}
    virtual NiAVObject* Get3D() { return 0; }
};

class BarrierProjectile : public TESObjectREFR
{
public:
    virtual void InitHavok();
};

// src: PC_PDB_2019 0x140fa3310
void BarrierProjectile::InitHavok()
{
    bhkWorld* world;
    if (pParentCell != 0)
        world = pParentCell->GetHavokWorld();
    else
        world = 0;

    NiNode* node = Get3D()->IsNode();
    if (world != 0 && node != 0)
    {
        NiTransform trn;
        GetOrientation(trn.m_Rotate);
        trn.m_fScale = 1.0f;
        HavokExtraData* extra = NiObjectNET_GetOrCreateExtraData_lambda_5aabf553(Get3D(), BSXFlags_TagS, InitHavokTagCreator());
        extra->flags |= 2;
    }

    if (pLoadedData != 0)
        pLoadedData->iFlags |= 1;
}
}   // namespace ns_BarrierProjectile_InitHavok

// @f4 0x140fa33c0  game/ai/combat/BarrierProjectile.cpp:290
namespace ns_BarrierProjectile_ProcessImpacts {
// Processes the barrier's impacts through the projectile's version, then Projectile_RemoveImpacts, and clears bit 0x400000 of
// the flags; returns the projectile's result.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile), flags after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();

    bool Projectile_ProcessImpacts();   // Projectile::ProcessImpacts (src: CommonLibF4 Projectiles.h, slot D0)
    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (BarrierProjectile; Projectile first)
class BarrierProjectile : public Projectile
{
public:
    bool ProcessImpacts();   // src: CommonLibF4 Projectiles.h (Projectile slot D0; vtable from the f4decomp symbol map)
    void Projectile_RemoveImpacts();
};

bool BarrierProjectile::ProcessImpacts()
{
    bool result = Projectile_ProcessImpacts();
    Projectile_RemoveImpacts();
    flags &= ~0x400000ull;
    return result;
}
}   // namespace ns_BarrierProjectile_ProcessImpacts

// @f4 0x140fa3400  game/ai/combat/BarrierProjectile.cpp:96
namespace ns_BarrierProjectile_UpdateImpl {
// Updates a barrier projectile: once its age reaches the lifetime its base projectile form gives, it is killed.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESObjectREFRs.h, Projectiles.h and
// TESBoundObjects.h.
// src: RTTI (TESBoundObject)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

struct BGSProjectileData
{
    unsigned char unknown00[0x68];
    float lifetime;
};

// src: RTTI (BGSProjectile)
class BGSProjectile : public TESBoundObject
{
public:
    unsigned char unknown008[0xB8];
    BGSProjectileData data;
};

struct OBJ_REFR
{
    unsigned char unknown00[0x20];
    TESBoundObject* objectReference;
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_Kill();   // ends the projectile (Skyrim SE counterpart: Projectile::Kill, skyrim_decomp)

    unsigned char unknown000[0xC0];
    OBJ_REFR data;
    unsigned char unknown0E8[0x13C];
    float age;
};

// src: RTTI (BarrierProjectile)
class BarrierProjectile : public Projectile
{
public:
    void BarrierProjectile_UpdateImpl(float delta);
};

void BarrierProjectile::BarrierProjectile_UpdateImpl(float delta)
{
    BGSProjectile* base = static_cast<BGSProjectile*>(data.objectReference);
    if (!(base->data.lifetime > age))
        Projectile_Kill();
}
}   // namespace ns_BarrierProjectile_UpdateImpl

// @f4 0x140fa3430  game/ai/combat/BarrierProjectile.cpp:104
namespace ns_BarrierProjectile_SaveGame {
// Growable byte buffer used when saving.
struct BGSSaveFormBuffer
{
    void* unk00;
    uint8_t* Buffer;      // 0x08
    uint32_t iBufferSize;  // 0x10
    uint32_t iBufferPosition;      // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t newCapacity);

struct BarrierProjectile
{
    uint8_t unk000[0x270];
    float barrierValue;  // 0x270

    void BarrierProjectile_SaveGame(BGSSaveFormBuffer* buffer);
};

void Projectile_SaveGame(BarrierProjectile* projectile, BGSSaveFormBuffer* buffer);

// Saves the base projectile data, then appends the barrier value.
void BarrierProjectile::BarrierProjectile_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    Projectile_SaveGame(this, apSaveGameBuffer);
    float value = barrierValue;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + sizeof(float);
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_BarrierProjectile_SaveGame

// @f4 0x140fa3490  game/ai/combat/BarrierProjectile.cpp:113
namespace ns_BarrierProjectile_LoadGame {
// Loads a barrier projectile from a save: the projectile's own state, then its width.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer
{
public:
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_LoadGame(BGSLoadFormBuffer* buffer);   // Projectile::LoadGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (BarrierProjectile); width after CommonLibF4 Projectiles.h.
class BarrierProjectile : public Projectile
{
public:
    void BarrierProjectile_LoadGame(BGSLoadFormBuffer* buffer);

    float width;
};

void BarrierProjectile::BarrierProjectile_LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Projectile::Projectile_LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&width, sizeof(width), sizeof(width));
}
}   // namespace ns_BarrierProjectile_LoadGame

// @f4 0x140fa34d0  game/ai/combat/BarrierProjectile.cpp:122
void Projectile_InitLoadGame();

void BarrierProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}

// @f4 0x140fa34e0  game/ai/combat/BarrierProjectile.cpp:129
void Projectile_FinishLoadGame();

void BarrierProjectile_FinishLoadGame(void)
{
    Projectile_FinishLoadGame();
    return;
}

// @f4 0x140fa34f0  game/ai/combat/BarrierProjectile.cpp:136
namespace ns_BarrierProjectile_Revert {
// Reverts a barrier projectile: the projectile's own revert, then its width goes back to zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_Revert(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (BarrierProjectile); width after CommonLibF4 Projectiles.h.
class BarrierProjectile : public Projectile
{
public:
    void BarrierProjectile_Revert(BGSLoadFormBuffer* buffer);

    float width;
};

void BarrierProjectile::BarrierProjectile_Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Projectile::Projectile_Revert(apLoadGameBuffer);
    width = 0.0f;
}
}   // namespace ns_BarrierProjectile_Revert

// @f4 0x140fa36a0  game/ai/combat/BarrierProjectile.cpp:88
namespace ns_BarrierProjectile_GetKillOnCollision {
class BarrierProjectile;

bool BarrierProjectile_GetKillOnCollision(const BarrierProjectile*)
{
    return false;
}
}   // namespace ns_BarrierProjectile_GetKillOnCollision

// @f4 0x140fa36b0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BarrierProjectile_lambda_bf1ddc14_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140fa36c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarrierProjectile_lambda_bf1ddc14_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BarrierProjectile_lambda_bf1ddc14_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BarrierProjectile_lambda_bf1ddc14_operator_call

// @f4 0x140fa3740  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarrierProjectile_lambda_2d5b3189_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BarrierProjectile_lambda_2d5b3189_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BarrierProjectile_lambda_2d5b3189_operator_call

// @f4 0x140fa37c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarrierProjectile_lambda_e274d757_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BarrierProjectile_lambda_e274d757_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BarrierProjectile_lambda_e274d757_operator_call

// @f4 0x140fa3850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarrierProjectile_lambda_7dc08893_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarrierProjectile_lambda_7dc08893_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BarrierProjectile_lambda_7dc08893_operator_call

// @f4 0x140fa38a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarrierProjectile_lambda_7dc08893_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarrierProjectile_lambda_7dc08893_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BarrierProjectile_lambda_7dc08893_helper_func_cdecl

// @f4 0x140fa3920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarrierProjectile_lambda_5fdb248f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BarrierProjectile_lambda_5fdb248f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BarrierProjectile_lambda_5fdb248f_operator_call

// @f4 0x140fa3940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarrierProjectile_lambda_5fdb248f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BarrierProjectile_lambda_5fdb248f_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BarrierProjectile_lambda_5fdb248f_helper_func_cdecl

// @f4 0x140fa39b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarrierProjectile_lambda_044d2bae_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarrierProjectile_lambda_044d2bae_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BarrierProjectile_lambda_044d2bae_operator_call

// @f4 0x140fa3a00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarrierProjectile_lambda_044d2bae_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarrierProjectile_lambda_044d2bae_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BarrierProjectile_lambda_044d2bae_helper_func_cdecl

// @f4 0x140fa3a60  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BarrierProjectile_lambda_5aabf553_operator_call {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* BarrierProjectile_lambda_5aabf553_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BarrierProjectile_lambda_5aabf553_operator_call

// @f4 0x140fa3ac0  gamebryo/corelibs/nimain/NiObjectNET.h:127
namespace ns_BarrierProjectile_lambda_5aabf553_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* BarrierProjectile_lambda_5aabf553_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BarrierProjectile_lambda_5aabf553_helper_func_cdecl

// @f4 0x140fa3bf0  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_5aabf553 {
struct SubMap_140fa3bf0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140fa3bf0* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap_140fa3bf0* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_5aabf553(SubMap_140fa3bf0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr_140fa3bf0() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock_140fa3bf0 {
    void* lock;
    AutoWriteLock_140fa3bf0(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock_140fa3bf0() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag_140fa3bf0 {
    uint32_t prev;
    AutoTag_140fa3bf0(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag_140fa3bf0() { etMemContextS = prev; }
};

struct Handler_140fa3bf0 {
    uint64_t unk00[4];
    SubMap_140fa3bf0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_140fa3bf0::Dispatch(void* arKey, void* arFunc) {
    AutoTag_140fa3bf0 tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr_140fa3bf0(), sizeof(SubMap_140fa3bf0), 0, false);
        SubMap_140fa3bf0* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_140fa3bf0 guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr_140fa3bf0(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_5aabf553(subMap, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_5aabf553

// @f4 0x140fa3d30  bscore/BSTArray.inl:43
namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_ctor

// @f4 0x140fa3d50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_dtor

// @f4 0x140fa3de4
namespace ns_BarrierProjectile_vector_deleting_dtor {
// src: RTTI BarrierProjectile, ActorValueOwner secondary virtual table
// src: PC_PDB_2019 0x140fa3de4
// The suggested QLifetime name conflicts with the deleting destructor target.
// Q14: Model the deleting destructor slot explicitly in both interfaces.
// The primary view ends where the ActorValueOwner subobject begins.
class ProjectilePrimaryView : public TESForm
{
public:
    virtual void* BarrierProjectile_scalar_deleting_dtor(unsigned int flags);
    BSHandleRefObject handle;
    BSTEventSink<BSActiveGraphIfInactiveEvent> activeGraphSink;
    BSTEventSink<BSAnimationGraphEvent> animationSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    IAnimationGraphManagerHolder graphHolder;
    IKeywordFormBase keywords;
};

class ActorValueOwnerDeletionSlot
{
public:
    virtual void* BarrierProjectile_scalar_deleting_dtor(unsigned int flags) = 0;
};

template<class Secondary>
class BarrierProjectileDeletionView : public ProjectilePrimaryView, public Secondary
{
public:
    BarrierProjectileDeletionView() {}
    virtual void* BarrierProjectile_scalar_deleting_dtor(unsigned int flags);
};

template BarrierProjectileDeletionView<ActorValueOwnerDeletionSlot>::BarrierProjectileDeletionView();
}   // namespace ns_BarrierProjectile_vector_deleting_dtor

// @f4 0x140fa3df0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BarrierProjectile;

void BarrierProjectile_dtor(BarrierProjectile* object);  // BarrierProjectile's destructor

// src: RTTI (slot 0 of BarrierProjectile's vtable, .?AVBarrierProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BarrierProjectile* object, unsigned int flags)
{
    BarrierProjectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}

// @f4 0x140fa3e50
namespace ns_Projectile_ImpactData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Projectile_ImpactData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Projectile_ImpactData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Projectile_ImpactData_dtor(apArg1, apArg2);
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
}   // namespace ns_Projectile_ImpactData_scalar_deleting_dtor

// @f4 0x140fa3eb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_Clear {
struct BarrierProjectile_CollisionData;  // BarrierProjectile::CollisionData

// BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>
struct BarrierProjectile_CollisionDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BarrierProjectile_CollisionDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_Clear

// @f4 0x140fa3ee0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_Clear {
extern "C" void Projectile_ImpactData_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                Projectile_ImpactData_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_Clear

// @f4 0x140fa3f60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_DestructItems {
// Projectile::ImpactData (96 bytes)
struct Projectile_ImpactData {
    // Projectile::ImpactData::~ImpactData  // src: modding community (Buffout 4 PDB)
    void Projectile_ImpactData_dtor();

    uint8_t bytes[96];
};

// BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>
struct Projectile_ImpactDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void Projectile_ImpactDataArray::DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Projectile_ImpactData* item = &static_cast<Projectile_ImpactData*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->Projectile_ImpactData_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140fa3fa0  game/ai/combat/Projectile.h:762
namespace ns_Projectile_Handle3DLoaded {
class BarrierProjectile;

// src: RTTI (slot 232 of BarrierProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_Handle3DLoaded(BarrierProjectile* object)
{
}
}   // namespace ns_Projectile_Handle3DLoaded

// @f4 0x140fa3fb0  game/ai/combat/BarrierProjectile.cpp:82
namespace ns_BarrierProjectile_IsBarrierProjectile {
class BarrierProjectile;

bool BarrierProjectile_IsBarrierProjectile(const BarrierProjectile*)
{
    return true;
}
}   // namespace ns_BarrierProjectile_IsBarrierProjectile

// @f4 0x140fa3fc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_MoveItems {
struct BarrierProjectile_CollisionData;  // BarrierProjectile::CollisionData

// BSTArray<BarrierProjectile::CollisionData, BSTArrayHeapAllocator>
struct BarrierProjectile_CollisionDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BarrierProjectile_CollisionDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BarrierProjectile::CollisionData) */);
}
}   // namespace ns_BSTArray_BarrierProjectile_CollisionData_BSTArrayHeapAllocator_MoveItems

// @f4 0x140fa4000  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BarrierProjectile(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140fa4060  game/ai/combat/Projectile.h:640
namespace ns_Projectile_RemoveImpacts {
void Projectile_ImpactData_dtor(uint64_t);

void Projectile_RemoveImpacts(int64_t self)

{

  int64_t value1;

  uint64_t value2;

  value1 = *(int64_t *)&((fields::Projectile *)self)->ImpactsA_pBuffer;

  if (value1 != 0) {

    if (((fields::Projectile *)self)->ImpactsA_iSize != 0) {

      value2 = (uint64_t)((fields::Projectile *)self)->ImpactsA_iSize;

      do {

        Projectile_ImpactData_dtor((uint64_t)(value1));

        value1 = value1 + 0x60;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    ((fields::Projectile *)self)->ImpactsA_iSize = 0;

  }

  *(uint64_t *)&((fields::Projectile *)self)->uiFlags = *(uint64_t *)&((fields::Projectile *)self)->uiFlags & 0xffffff7fffbfffff;

  return;

}
}   // namespace ns_Projectile_RemoveImpacts

// @f4 0x142ab4750  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile

// @f4 0x142ab4780  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BarrierProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab4790  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarrierProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarrierProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarrierProjectile);
}

// @f4 0x142ab47a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile

// @f4 0x142ab47b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile

// @f4 0x142ab47c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile

// @f4 0x142ab47d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile

// @f4 0x142ab47e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BarrierProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BarrierProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BarrierProjectile, 0);
}

// @f4 0x142ab47f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BarrierProjectile {
extern float fHk2BSScaleSC_BarrierProjectile;
extern float fBS2HkScaleSC_BarrierProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BarrierProjectile()
{
    fBS2HkScaleSC_BarrierProjectile = 1.0f / fHk2BSScaleSC_BarrierProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BarrierProjectile

// @f4 0x142ab4810  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BarrierProjectile {
extern float fBS2HkScaleSC_BarrierProjectile;
extern float vBS2HkScaleSC_BarrierProjectile;
extern float vBS2HkScaleSC_m128_f32_1_BarrierProjectile;
extern float vBS2HkScaleSC_m128_f32_2_BarrierProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BarrierProjectile()
{
    vBS2HkScaleSC_BarrierProjectile = fBS2HkScaleSC_BarrierProjectile;
    vBS2HkScaleSC_m128_f32_1_BarrierProjectile = fBS2HkScaleSC_BarrierProjectile;
    vBS2HkScaleSC_m128_f32_2_BarrierProjectile = fBS2HkScaleSC_BarrierProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BarrierProjectile

// @f4 0x142ab4840  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BarrierProjectile;
extern float vHk2BSScaleSC_BarrierProjectile;
extern float vHk2BSScaleSC_m128_f32_1_BarrierProjectile;
extern float vHk2BSScaleSC_m128_f32_2_BarrierProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BarrierProjectile()
{
    vHk2BSScaleSC_BarrierProjectile = fHk2BSScaleSC_BarrierProjectile;
    vHk2BSScaleSC_m128_f32_1_BarrierProjectile = fHk2BSScaleSC_BarrierProjectile;
    vHk2BSScaleSC_m128_f32_2_BarrierProjectile = fHk2BSScaleSC_BarrierProjectile;
}

// @f4 0x142be8300
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarrierProjectile

// @f4 0x142be8360
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarrierProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarrierProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarrierProjectile

// @f4 0x142be8370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BarrierProjectile

// @f4 0x142be8380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarrierProjectile

// @f4 0x142be8390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BarrierProjectile

// @f4 0x142be83a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BarrierProjectile
