// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "NiTransform.h"
#include "BSHandleRefObject.h"
#include "NiMatrix3.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <stddef.h>
#include <atomic>
#include <emmintrin.h>
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <cstdint>
#include <new>
#include <utility>
#include "MemoryManager.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSTArrayIterator.h"
#include "shared/CFilter.h"
#include "shared/ChildBounds.h"
#include "shared/ChildCollection.h"
#include "shared/ChildData.h"
#include "shared/ChildListener.h"
#include "shared/ChildShape.h"
#include "shared/Collector.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/DispatchField.h"
#include "shared/DispatchSource.h"
#include "shared/EntryManager.h"
#include "shared/Filter.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/MagicItemTraversalFunctor.h"
#include "shared/ManagedObject.h"
#include "shared/QueryFilterData.h"
#include "shared/ReadWriteLock.h"
#include "shared/RefCounted.h"
#include "shared/Shape.h"
#include "shared/TESEnchantableForm.h"
#include "shared/Vector3.h"
#include "shared/Walker.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hknpShapeKeyPath.h"
#include "fields/Projectile.h"
#include "shared/Output.h"
#include "types/Projectile.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "types/hknpCollisionQueryType.h"

// @f4 0x140fc80e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Projectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Projectile_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Projectile_lambda_3917b636_operator_call

// @f4 0x140fc8130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Projectile_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Projectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Projectile_lambda_4b841932_operator_call

// @f4 0x140fc81b0  game/ai/combat/Projectile.cpp:185
namespace ns_InventoryKill_RegisterSink {
struct Object;
struct Owner;
Owner* InventoryKill_QEventSource(Object* object);
void BSTEventSource_InventoryKill_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InventoryKill_RegisterSink(Object* apSink)
{
    BSTEventSource_InventoryKill_Event_RegisterSink(InventoryKill_QEventSource(apSink), apSink);
}
}   // namespace ns_InventoryKill_RegisterSink

// @f4 0x140fc81e0  game/ai/combat/Projectile.cpp:190
namespace ns_InventoryKill_UnregisterSink {
struct Object;
struct Owner;
Owner* InventoryKill_QEventSource(Object* object);
void BSTEventSource_InventoryKill_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InventoryKill_UnregisterSink(Object* apSink)
{
    BSTEventSource_InventoryKill_Event_UnregisterSink(InventoryKill_QEventSource(apSink), apSink);
}
}   // namespace ns_InventoryKill_UnregisterSink

// @f4 0x140fc8210  game/ai/combat/Projectile.cpp:222
namespace ns_Projectile_ImpactCreation_ctor {
// Minimal stand-ins for engine types not yet modelled in the shared headers.
// src: Havok Content Tools 2012.1.0
struct hkVector4f {
    __m128 v;
};

struct hknpBodyId {
    unsigned int m_id;
};

struct hknpCollisionResult {
    hkVector4f m_position;                       // 0x00
    hkVector4f m_normal;                         // 0x10
    float m_fraction;                            // 0x20
    unsigned char m_pad0[4];                     // 0x24
    struct BodyInfo {
        hknpBodyId m_bodyId;                     // 0x00
        unsigned short m_triggerBodyIndex;       // 0x04
        unsigned short m_pad0;                   // 0x06
        unsigned int m_shapeKey;                 // 0x08
        unsigned int m_collisionFilter;          // 0x0c
        unsigned int m_pad1[2];                  // 0x10
    };
    BodyInfo m_queryBodyInfo;                    // 0x28
    BodyInfo m_hitBodyInfo;                      // 0x40
    int m_queryType;                             // 0x58
    unsigned int m_hitResult;                    // 0x5c
};

struct hknpRayCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpShapeCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();                    // 0x1414b2500
    void releaseReadAccess();                    // 0x1414b2640
    unsigned char m_pad[8];
};

struct hknpBodyTagEntry {
    unsigned char m_pad[0x10];
    bool m_isTrigger;
    unsigned char m_pad2[80 - 0x11];
};

struct hknpMaterialLibrary {
    unsigned char m_pad[0x28];
    hknpBodyTagEntry* m_entries_m_elements_m_data;                // 0x28
};

struct hknpWorld {
    unsigned char m_pad0[0x5c8];
    hknpMaterialLibrary* m_dispatchTable;          // 0x5c8
    unsigned char m_pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class bhkWorld {
public:
    unsigned char m_pad0[0x60];
    hknpWorld* m_pWorld;                         // 0x60
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();                   // 0x1403b49a0
};

class TESObjectREFR {
public:
    unsigned char m_pad0[0xb8];
    TESObjectCELL* pParentCell;                  // 0xb8
};

namespace bhkUtilFunctions {
bool IsRaycastResultBackfaceHit(hknpRayCastQueryResult const& aResult, bhkWorld const& aWorld);    // 0x141d8d220
bool IsShapecastResultBackfaceHit(hknpShapeCastQueryResult const& aResult, bhkWorld const& aWorld); // 0x141d8d5e0
}

extern __m128 vHk2BSScaleSC_Projectile;                     // __m128 vHk2BSScaleSC

struct NiPoint3A {
    __m128 v;
};

namespace Projectile {
struct ImpactCreation {
    NiPoint3A ContactPoint;                      // 0x00
    NiPoint3A ContactNormal;                     // 0x10
    TESObjectREFR* pCollidee;                    // 0x20
    unsigned int CollisionFilter;                // 0x28
    hknpBodyId CollisionBodyId;                  // 0x2c
    unsigned int iCollisionShapeKey;             // 0x30
    volatile bool bSpellCast;                    // 0x34
    bool bBackface;                              // 0x35
    unsigned char bTrigger;                      // 0x36

    ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast);
};
} // namespace Projectile

// src: PC_PDB_2019 0x140fc8210
Projectile::ImpactCreation::ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast)
{
    int bTriggerHit = 0;
    bhkWorld* pWorld;

    pCollidee = apCollidee;
    CollisionFilter = 0;
    bSpellCast = abSpellCast;
    ContactPoint.v = _mm_mul_ps(arResult.m_position.v, vHk2BSScaleSC_Projectile);
    ContactNormal.v = arResult.m_normal.v;

    if (apCollidee != nullptr && apCollidee->pParentCell != nullptr) {
        pWorld = apCollidee->pParentCell->GetHavokWorld();
        if (pWorld != nullptr) {
            hknpWorld* pInternalWorld = pWorld->m_pWorld;
            if (pInternalWorld != nullptr) {
                hknpThreadSafetyCheck& check = pInternalWorld->m_threadSafetyCheck;
                check.acquireReadAccess();
                hknpMaterialLibrary* pTable = pInternalWorld->m_dispatchTable;
                check.releaseReadAccess();
                unsigned short bodyIndex = arResult.m_hitBodyInfo.m_triggerBodyIndex;
                if (pTable->m_entries_m_elements_m_data[bodyIndex].m_isTrigger)
                    bTriggerHit = 1;
            }
        }
    } else {
        pWorld = nullptr;
    }

    bTrigger = bTriggerHit;

    if (pWorld != nullptr) {
        if (arResult.m_queryType == hknpCollisionQueryType::RAY_CAST)
            bBackface = bhkUtilFunctions::IsRaycastResultBackfaceHit(
                reinterpret_cast<hknpRayCastQueryResult const&>(arResult), *pWorld);
        else if (arResult.m_queryType == hknpCollisionQueryType::SHAPE_CAST)
            bBackface = bhkUtilFunctions::IsShapecastResultBackfaceHit(
                reinterpret_cast<hknpShapeCastQueryResult const&>(arResult), *pWorld);
    }

    CollisionFilter = arResult.m_hitBodyInfo.m_collisionFilter;
    iCollisionShapeKey = arResult.m_hitBodyInfo.m_shapeKey;
    CollisionBodyId = arResult.m_hitBodyInfo.m_bodyId;
}
}   // namespace ns_Projectile_ImpactCreation_ctor

// @f4 0x140fc8320  game/ai/combat/Projectile.cpp:4964
namespace ns_Projectile_ImpactData_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bhkCollisionQuery_CancelQuery(uint64_t);

struct ImpactData {
    uint8_t unknown0[40];
    uint64_t field28;
    uint8_t unknown30[16];
    uint64_t field40;
};

void Projectile_ImpactData_dtor(const ImpactData* typed1)
{
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    if (!(value171 == 0xffffffffffffffffULL)) {
        bhkCollisionQuery_CancelQuery((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    }
    const uint64_t value281 = typed1->field40;
    if (!(value281 == 0)) {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue371 != 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<NiRefObject*>(value281)->Invoke();
        }
    }
    const uint64_t value491 = typed1->field28;
    if (!(value491 == 0)) {
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value491)->value));
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value491);
            reinterpret_cast<DispatchInterface_43*>(value491)->Invoke();
        }
    }
}
}   // namespace ns_Projectile_ImpactData_dtor

// @f4 0x140fc8680  game/ai/combat/Projectile.cpp:5017
namespace ns_Projectile_ImpactData_LoadGame {
class BGSLoadFormBuffer;
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ImpactData;

struct ImpactData
{
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
    uint8_t padd[0x13];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x3];
    unsigned char m3c; // +0x3c
    uint8_t pad3d[0xb];
    unsigned char m48; // +0x48
    uint8_t pad49[0x3];
    unsigned char m4c; // +0x4c
    uint8_t pad4d[0x3];
    unsigned char m50; // +0x50
    uint8_t pad51[0x3];
    unsigned char m54; // +0x54
    uint8_t pad55[0x1];
    unsigned char m56; // +0x56
    uint8_t pad57[0x1];
    unsigned char m58; // +0x58
    unsigned char m59; // +0x59
    unsigned char m5a; // +0x5a
    unsigned char m5b; // +0x5b
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSMaterialType_RTTI_Type_Descriptor[];
void* BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void*, void*);
void* TESForm_GetFormByNumericID(int);
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* RTDynamicCast(void*, int, void*, void*, int);

// src: PC_PDB_2019 0x140fc8680
void ImpactData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, this, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->mc, 4 + 8, 4);
    void* result4;
    {
        int tmp;
        tmp = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &tmp);
        result4 = TESForm_GetFormByNumericID(tmp);
    }
    void* result5 = RTDynamicCast(result4, 0, TESForm_RTTI_Type_Descriptor, BGSMaterialType_RTTI_Type_Descriptor, 0);
    this->m30 = result5;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m38, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m58, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m54, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m56, 2, 2);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &this->m20);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m3c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m48, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m59, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m4c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m5a, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m5b, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m50, 4, 4);
}
}   // namespace ns_Projectile_ImpactData_LoadGame

// @f4 0x140fc8b50  game/ai/combat/Projectile.cpp:588
namespace ns_Projectile_WobbleControl_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct TESObjectREFR;

// Handle naming a reference; created through the handle table.
struct ReferenceHandle
{
    uint32_t value;

    ReferenceHandle() {}
    explicit ReferenceHandle(TESObjectREFR* reference);
};

void BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(ReferenceHandle* handle, TESObjectREFR* reference);

// Three-component float vector (NiPoint3 layout).
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

// One tracked point: an id and a position.
struct NiMatrix3
{
    uint32_t id;
    Point3 position;  // 0x04

    void Set(uint32_t newId, float x, float y, float z)
    {
        id = newId;
        position.x = x;
        position.y = y;
        position.z = z;
    }

    NiMatrix3& operator=(const NiMatrix3& other)
    {
        Set(other.id, other.position.x, other.position.y, other.position.z);
        return *this;
    }
};

// The reference's tracked points.
struct TrackedPoints
{
    uint8_t pad00[0x30];
    NiMatrix3 points[3];  // 0x30
};

// Placed reference; slot 140 returns its tracked points, and the handle count sits at 0x28.
struct TESObjectREFR
{
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot076();
    virtual void Slot077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual TrackedPoints* GetTrackedPoints();  // slot 140

    uint8_t pad08[0x20];
    uint32_t handleRefCount;  // 0x28
};

// Creates a handle for the reference; a reference no handle points at gets the invalid handle.
inline ReferenceHandle::ReferenceHandle(TESObjectREFR* reference)
{
    if (reference && (reference->handleRefCount & 0x3ff) == 0)
        value = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(this, reference);
}

class WobbleControl
{
public:
    NiMatrix3 points[3];
    ReferenceHandle reference;  // 0x30
    uint32_t pad34;

    WobbleControl* Projectile_WobbleControl_ctor(TESObjectREFR* source);
};

// Constructor: records a handle to the source and copies its tracked points.
WobbleControl* WobbleControl::Projectile_WobbleControl_ctor(TESObjectREFR* apProjectile)
{
    reference.value = 0;
    pad34 = 0;
    reference = ReferenceHandle(apProjectile);
    TrackedPoints* tracked = apProjectile->GetTrackedPoints();
    if (tracked)
    {
        for (int i = 0; i < 3; ++i)
            points[i] = tracked->points[i];
    }
    return this;
}
}   // namespace ns_Projectile_WobbleControl_ctor

// @f4 0x140fc8c20  game/ai/combat/Projectile.cpp:598
namespace ns_Projectile_WobbleControl_Update {
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMNegateY;
extern const __m128 DirectX_g_XMIdentityR3;
struct RotationMatrix {
    __m128 x, y, z, w;
    static RotationMatrix aroundX(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        __m128 yAxis = _mm_shuffle_ps(c, s, 0xc3);
        matrix.x = DirectX_g_XMIdentityR0;
        matrix.y = yAxis;
        matrix.z = _mm_mul_ps(_mm_shuffle_ps(yAxis, yAxis, 0xd8), DirectX_g_XMNegateY);
        matrix.w = DirectX_g_XMIdentityR3;
        return matrix;
    }
};

struct PackedRow {
    __m128 lanes;
    PackedRow() {}
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct PackedBasis {
    PackedRow x, y, z;
    void set(const RotationMatrix &basis) {
        _mm_store_ps(x.lanes.m128_f32, basis.x);
        _mm_store_ps(y.lanes.m128_f32, basis.y);
        _mm_store_ps(z.lanes.m128_f32, basis.z);
    }
    NiMatrix3 operator*(const NiMatrix3 &base) const {
        NiMatrix3 result;
        PackedRow basex = _mm_load_ps(base.m_pEntry[0].m_pt);
        PackedRow basey = _mm_load_ps(base.m_pEntry[1].m_pt);
        PackedRow basez = _mm_load_ps(base.m_pEntry[2].m_pt);
        PackedRow xx = basex * x.splat<0>();
        _mm_store_ps(result.m_pEntry[0].m_pt, (basey * x.splat<1>() + xx + basez * x.splat<2>()).lanes);
        PackedRow yx = basex * y.splat<0>();
        _mm_store_ps(result.m_pEntry[1].m_pt, (basey * y.splat<1>() + yx + basez * y.splat<2>()).lanes);
        PackedRow zx = basex * z.splat<0>();
        _mm_store_ps(result.m_pEntry[2].m_pt, (zx + basey * z.splat<1>() + basez * z.splat<2>()).lanes);
        return result;
    }
};

static inline void StoreRow(NiPoint4 &dest, const NiPoint4 &row) {
    dest.v.x = row.v.x;
    dest.v.y = row.v.y;
    dest.v.z = row.v.z;
    dest.v.w = row.v.w;
}

static inline void StoreRotation(NiMatrix3 &rotation, const NiMatrix3 &basis) {
    for (int i = 0; i < 3; ++i)
        StoreRow(rotation.m_pEntry[i], basis.m_pEntry[i]);
}

struct ProjectileNode {
    char sceneState[0x30];
    NiTransform m_kLocal;
};
class Projectile;
// The scene node getter is virtual slot 140.
struct ProjectileMethods {
    void *referenceMethods[140];
    ProjectileNode *(*Get3D)(Projectile *);
};
class Projectile {
  public:
    ProjectileMethods *methods;
    char formData[0x18];
    BSHandleRefObject references;
    char projectileState[0x1e8];
    float fPower;
    class WobbleControl;
};
extern float appTimer_fDelta;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> ProjectileHandle;
template <class T> class NiPointer {
  public:
    T *m_pObject;
};
// The resolver writes one pointer. Update releases the acquired reference at the common exit.
extern bool BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(ProjectileHandle &, NiPointer<Projectile> &);
class Projectile::WobbleControl {
  public:
    bool Update();
    NiMatrix3 OriginalRotation;
    ProjectileHandle hProjectile;
    float fElapsedTime;
    bool CalcWobble(float afPower, float &arfWobbleOut) const;
};

// src: PC_PDB_2019 0x140fc8c20
bool Projectile::WobbleControl::Update() {
    NiPointer<Projectile> spprojectile = {0};
    BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(hProjectile, spprojectile);
    bool rotated = false;
    if (spprojectile.m_pObject) {
        Projectile *target = spprojectile.m_pObject;
        fElapsedTime += appTimer_fDelta;
        ProjectileMethods *methods = target->methods;
        float fwobbleX = 0;
        ProjectileNode *node = methods->Get3D(target);
        if (node) {
            if (CalcWobble(target->fPower, fwobbleX)) {
                rotated = true;
                PackedBasis rot;
                rot.set(RotationMatrix::aroundX(-fwobbleX));
                StoreRotation(node->m_kLocal.m_Rotate, rot * OriginalRotation);
            } else {
                rotated = false;
            }
        } else {
            rotated = false;
        }
        target->references.DecRefCount();
    }
    return rotated;
}
}   // namespace ns_Projectile_WobbleControl_Update

// @f4 0x140fc8ed0  game/ai/combat/Projectile.cpp:629
namespace ns_Projectile_WobbleControl_CalcWobble {
extern const float fArrowWobbleDuration_uValue_str;
extern const float fArrowWobbleCurve_uValue_str;
extern const float fArrowWobbleAmplitude_uValue_str;
extern const float fArrowWobblePeriod_uValue_str;
extern const float TWOPI_Projectile;   // 2*pi

class Projectile;
class Projectile {
public:
    class WobbleControl {
    public:
        bool CalcWobble(float afPower, float& arfWobbleOut) const;
        NiMatrix3 OriginalRotation;   // 00
        uint32_t hProjectile;         // 30
        float fElapsedTime;           // 34
        uint64_t unk38;
    };
};

// src: PC_PDB_2019 0x140fc8ed0
bool Projectile::WobbleControl::CalcWobble(float afPower, float& arfWobbleOut) const {
    float fT;
    if (afPower > 0.0f)
        fT = fElapsedTime / (fArrowWobbleDuration_uValue_str * afPower);
    else
        fT = 1.0f;
    float fAmp = (1.0f - fT) / (fArrowWobbleCurve_uValue_str + fT) * (fArrowWobbleAmplitude_uValue_str * afPower) * fArrowWobbleCurve_uValue_str;
    bool bWobble = fAmp > 0.0f;
    arfWobbleOut = bWobble ? sinf(fElapsedTime / fArrowWobblePeriod_uValue_str * TWOPI_Projectile) * fAmp : 0.0f;
    return bWobble;
}
}   // namespace ns_Projectile_WobbleControl_CalcWobble

// @f4 0x140fc9120  game/ai/combat/Projectile.cpp:337
namespace ns_Projectile_Manager_dtor {
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();
void BSTArray_dtor_BSPointerHandleSmartPointer_Projectile(void*) throw();
void BSTEventSource_ProjectileBeginUpdateEvent_dtor(void*) throw();
void BSClonePools_dtor(void*) throw();
void Projectile_FreeCachedCollisionShapes() throw();

extern void* BSTSingletonSDMBase_pinstanceS_BSClonePools;
extern void* BSTSingletonSDMBase_pinstanceS_Projectile;

struct StoredArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct Part {
    unsigned char data[0x18];
    ~Part() throw() { BSTArray_dtor_BSPointerHandleSmartPointer_Projectile(this); }
};

struct Tail {
    unsigned char data[0x10];
    ~Tail() throw() { BSTEventSource_ProjectileBeginUpdateEvent_dtor(this); }
};

struct Manager {
    unsigned char pad[8];
    Part a;               // 0x08
    Part b;               // 0x20
    Part c;               // 0x38
    unsigned char pad50[8];
    StoredArray array;    // 0x58
    Tail tail;            // 0x70

    void Projectile_Manager_dtor();
};

void Manager::Projectile_Manager_dtor()
{
    if (BSTSingletonSDMBase_pinstanceS_BSClonePools) {
        BSClonePools_dtor(BSTSingletonSDMBase_pinstanceS_BSClonePools);
        BSTSingletonSDMBase_pinstanceS_BSClonePools = 0;
    }
    Projectile_FreeCachedCollisionShapes();
    tail.~Tail();
    array.~StoredArray();
    c.~Part();
    b.~Part();
    a.~Part();
    BSTSingletonSDMBase_pinstanceS_Projectile = 0;
}
}   // namespace ns_Projectile_Manager_dtor

// @f4 0x140fc91c0  game/ai/combat/Projectile.cpp:345
namespace ns_Projectile_Manager_IsProjectileCellAttached {
struct Object;
struct Projectile;
struct TESObjectCELL;

struct Object
{
	Projectile* p0;
};

struct Projectile
{
	char pad00[0xb8];
	TESObjectCELL* pParentCell;
};

struct TESObjectCELL
{
	char pad00[0x44];
	unsigned char cCellState;
};

unsigned char Projectile_Manager_IsProjectileCellAttached(Object* aspProjectile)
{
	Projectile* v0 = aspProjectile->p0;
	if (v0)
	{
	TESObjectCELL* pb82 = v0->pParentCell;
	if (pb82)
	{
	if (pb82->cCellState == 8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Projectile_Manager_IsProjectileCellAttached

// @f4 0x140fc92f0  game/ai/combat/Projectile.cpp:411
struct Params { float value; float extra; void* p1; void* p2; };
void Projectile_Manager_Update_RunAnimationsParams(void*, Params*);
void Projectile_Manager_Update_float(void* self, float value) {
    Params p;
    p.value = value;
    p.extra = 0.0f;
    p.p1 = 0;
    p.p2 = 0;
    Projectile_Manager_Update_RunAnimationsParams(self, &p);
}

// @f4 0x140fc9700  game/ai/combat/Projectile.cpp:578
namespace ns_Projectile_Manager_AddWobbleControl {
class Projectile;
struct Manager {
    char pad00[0x58];
    char member[1];  // 58
    void AddWobbleControl(Projectile* argument);
};
void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile(void* member, void* argument);

// Calls BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile on the member at +0x58 when an argument is given.
void Manager::AddWobbleControl(Projectile* apProjectile)
{
    if (apProjectile) {
        BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Add_Projectile(member, apProjectile);
    }
}
}   // namespace ns_Projectile_Manager_AddWobbleControl

// @f4 0x140fc9720  game/ai/combat/Projectile.cpp:533
namespace ns_Projectile_Manager_RegisterForProjectileCreated {
struct Manager;

struct Manager
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
    void RegisterForProjectileCreated();
};

void BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink(void*);

void Manager::RegisterForProjectileCreated()
{
    BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink(&m70);
}
}   // namespace ns_Projectile_Manager_RegisterForProjectileCreated

// @f4 0x140fc9730  game/ai/combat/Projectile.cpp:539
namespace ns_Projectile_Manager_UnregisterForProjectileCreated {
struct Manager;

struct Manager
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
    void UnregisterForProjectileCreated();
};

void BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink(void*);

void Manager::UnregisterForProjectileCreated()
{
    BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink(&m70);
}
}   // namespace ns_Projectile_Manager_UnregisterForProjectileCreated

// @f4 0x140fc98a0  game/ai/combat/Projectile.cpp:396
namespace ns_Projectile_Manager_DeleteProjectile {
struct Mgr;
struct Tmp { void* p; };

class TESObjectCELL;
struct Projectile
{
    char pad00[0x14];
    uint32_t iFormID;            // 0x14
    char pad18[0xb8 - 0x18];
    TESObjectCELL* pParentCell;            // 0xb8
};

extern Mgr* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* TaskQueueInterface_pInstance;

bool TESDataHandler_IsFormIDCreated(Mgr* mgr, uint32_t id);
bool TESObjectREFR_GetRefPersists(Projectile* obj);
void TESObjectCELL_RemoveReference(void* child, Projectile* obj);
void TaskQueueInterface_QueueSet3DNull(void* mgr, Projectile* obj);
void* TESObjectREFR_GetHandle(Projectile* obj, Tmp* tmp);
void DeferredDeleter_Add_BSPointerHandle(void* p);

void Projectile_Manager_DeleteProjectile(void* unused, Projectile& obj)
{
    if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, obj.iFormID) && !TESObjectREFR_GetRefPersists(&obj))
    {
        if (obj.pParentCell)
            TESObjectCELL_RemoveReference(obj.pParentCell, &obj);
        TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, &obj);
        Tmp tmp;
        DeferredDeleter_Add_BSPointerHandle(TESObjectREFR_GetHandle(&obj, &tmp));
    }
}
}   // namespace ns_Projectile_Manager_DeleteProjectile

// @f4 0x140fc9910  game/ai/combat/Projectile.cpp:5139
namespace ns_Projectile_KillAllFunctor_operator_call {
void Projectile_Kill(void* ptr);

int32_t Projectile_KillAllFunctor_operator_call(void* unused, const void** aspProjectile)
{
    if (*aspProjectile != nullptr)
        Projectile_Kill(const_cast<void*>(*aspProjectile));
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_KillAllFunctor_operator_call

// @f4 0x140fc9940  game/ai/combat/Projectile.cpp:688
namespace ns_operator_eq_Projectile {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned BSUntypedPointerHandle_21_5_hNull;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool operator_eq_Projectile(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = BSUntypedPointerHandle_21_5_hNull;
        else
            BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == BSUntypedPointerHandle_21_5_hNull) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace ns_operator_eq_Projectile

// @f4 0x140fca200  game/ai/combat/Projectile.cpp:652
namespace ns_Projectile_IsMissileProjectile {
class BarrierProjectile;

bool Projectile_IsMissileProjectile(const BarrierProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsMissileProjectile

// @f4 0x140fca210  game/ai/combat/Projectile.cpp:653
namespace ns_Projectile_IsGrenadeProjectile {
class ArrowProjectile;

bool Projectile_IsGrenadeProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsGrenadeProjectile

// @f4 0x140fca220  game/ai/combat/Projectile.cpp:654
namespace ns_Projectile_IsFlameProjectile {
class ArrowProjectile;

bool Projectile_IsFlameProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsFlameProjectile

// @f4 0x140fca230  game/ai/combat/Projectile.cpp:655
namespace ns_Projectile_IsBeamProjectile {
class ArrowProjectile;

bool Projectile_IsBeamProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsBeamProjectile

// @f4 0x140fca240  game/ai/combat/Projectile.cpp:656
namespace ns_Projectile_IsFogProjectile {
class ArrowProjectile;

bool Projectile_IsFogProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsFogProjectile

// @f4 0x140fca250  game/ai/combat/Projectile.cpp:657
namespace ns_Projectile_IsBarrierProjectile {
class ArrowProjectile;

bool Projectile_IsBarrierProjectile(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsBarrierProjectile

// @f4 0x140fcb600  game/ai/combat/Projectile.cpp:971
namespace ns_Projectile_Kill {
struct Node { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };
struct NiObject { virtual void V0(); virtual void V8(); virtual void V10(); virtual void V18(); virtual Node* Get20(); };

void BSSoundHandle_ClearFollowedObject(void* p);
bool TESObjectREFR_HasAddonFlags(Node* n);
void TESObjectREFR_RemoveMasterParticleAddonNodes(Node* n);
bool TESDataHandler_IsFormIDCreated(void* mgr, uint32_t id);
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct Projectile
{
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
    virtual void Func140(bool b);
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
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual NiObject* Get460();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V580();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void Fin660();
    char pad[0x14 - 8];
    uint32_t iFormID;
    char pad18[0x1b0 - 0x18];
    char sub[0xb0];
    uint64_t uiFlags;
    void Kill();
};

void Projectile::Kill()
{
    bool b = (uiFlags >> 25) & 1;
    if (!b)
    {
        BSSoundHandle_ClearFollowedObject(sub);
        NiObject* inner = Get460();
        if (inner)
        {
            Node* n = inner->Get20();
            if (n && TESObjectREFR_HasAddonFlags(n))
                TESObjectREFR_RemoveMasterParticleAddonNodes(n);
        }
        Func140(true);
        if (!TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, iFormID))
            V580();
        uiFlags |= 0x2000000;
        Fin660();
    }
}
}   // namespace ns_Projectile_Kill

// @f4 0x140fcb6c0  game/ai/combat/Projectile.cpp:992
namespace ns_Projectile_OnKill {
class ArrowProjectile;

// src: RTTI (slot 204 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_OnKill(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_OnKill

// @f4 0x140fcbe90  game/ai/combat/Projectile.cpp:4670
namespace ns_Projectile_MoveHavok {
class ArrowProjectile;

// src: RTTI (slot 171 of ArrowProjectile's vtable, shared with 7 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_MoveHavok(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_MoveHavok

// @f4 0x140fcbea0  game/ai/combat/Projectile.cpp:1800
namespace ns_Projectile_DetachHavok {
struct Projectile;
class bhkNPCollisionObject;

struct Projectile
{
	char pad00[0x170];
	bhkNPCollisionObject* spCollisionObject;
	unsigned __int64 spDroppedRefr;
};

class bhkNPCollisionObject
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
};

void Projectile_DropRef();
void TESObjectREFR_DetachHavok(Projectile*, unsigned __int64);

void Projectile_DetachHavok(Projectile* apThis, unsigned __int64 ap3d)
{
	if (apThis->spCollisionObject)
	{
	if (apThis->spDroppedRefr)
	{
	Projectile_DropRef();
	}
	}
	bhkNPCollisionObject* p1702 = apThis->spCollisionObject;
	if (p1702)
	{
	p1702->V47();
	}
	TESObjectREFR_DetachHavok(apThis, ap3d);
}
}   // namespace ns_Projectile_DetachHavok

// @f4 0x140fcc100  game/ai/combat/Projectile.cpp:659
namespace ns_Projectile_IsProjectile {
class ArrowProjectile;

ArrowProjectile* Projectile_IsProjectile(ArrowProjectile* self)
{
    return self;
}
}   // namespace ns_Projectile_IsProjectile

// @f4 0x140fcc110  game/ai/combat/Projectile.cpp:660
namespace ns_Projectile_IsProjectile_2 {
class ArrowProjectile;

ArrowProjectile* Projectile_IsProjectile_2(ArrowProjectile* self)
{
    return self;
}
}   // namespace ns_Projectile_IsProjectile_2

// @f4 0x140fcc120  game/ai/combat/Projectile.cpp:5326
class ArrowProjectile;

bool Projectile_OnAddCellPerformQueueReference(const ArrowProjectile*)
{
    return false;
}

// @f4 0x140fcc130  game/ai/combat/Projectile.cpp:5320
namespace ns_Projectile_GetAllowPromoteToPersistent {
class ArrowProjectile;

bool Projectile_GetAllowPromoteToPersistent(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_GetAllowPromoteToPersistent

// @f4 0x140fcc140  game/ai/combat/Projectile.cpp:1000
namespace ns_Projectile_HasKeyword {
struct MagicItem
{
    virtual void unknown000();
    virtual bool unknown008(uint32_t value, void* pointer);
};

struct TESObjectREFR
{
    uint8_t unknown000[0x80];
    MagicItem pPendingRegistersA;
};

struct Projectile
{
    uint8_t unknown000[0x178];
    TESObjectREFR* spDroppedRefr;
};

bool Projectile_HasKeyword(Projectile* object, uint32_t apKeyword)
{
    TESObjectREFR* node = object->spDroppedRefr;
    if (node != NULL && node->pPendingRegistersA.unknown008(apKeyword, NULL))
        return true;
    return false;
}
}   // namespace ns_Projectile_HasKeyword

// @f4 0x140fcc180  game/ai/combat/Projectile.cpp:5833
namespace ns_Projectile_GetTESModel {
struct Projectile;
class TESObjectREFR;

struct Projectile
{
	char pad00[0x178];
	TESObjectREFR* spDroppedRefr;
};

class TESObjectREFR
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
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
};

void TESObjectREFR_GetTESModel(Projectile*);

void Projectile_GetTESModel(Projectile* apThis)
{
	TESObjectREFR* p1782 = apThis->spDroppedRefr;
	if (p1782)
	{
	p1782->V144();
	return;
	}
	TESObjectREFR_GetTESModel(apThis);
}
}   // namespace ns_Projectile_GetTESModel

// @f4 0x140fcc1b0  game/ai/combat/Projectile.cpp:1816
namespace ns_Projectile_HavokDetached {
__int64 TESObjectCELL_GetbhkWorld(__int64);
unsigned char bhkWorld_IsBodyAdded(__int64, int);
__int64 bhkNPCollisionObject_GetBody(__int64);
__int64 bhkNPCollisionObject_GetBodyId(__int64, __int64);

unsigned char Projectile_HavokDetached(__int64 obj)
{
    __int64 value;
    __int64 value2;
    __int64 spCollisionObject_m_pObject2;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    value = *(__int64 *)&((fields::Projectile *)obj)->spCollisionObject_m_pObject;
    if (value != 0) {
        if (*(__int64 *)&((fields::Projectile *)obj)->pParentCell != 0) {
            bhkNPCollisionObject_GetBodyId(value, (__int64)&value2);
            if ((int)value2 != 2147483647) {
                spCollisionObject_m_pObject2 = bhkNPCollisionObject_GetBody(*(__int64 *)&((fields::Projectile *)obj)->spCollisionObject_m_pObject);
            } else {
                spCollisionObject_m_pObject2 = 0;
            }
            value4 = TESObjectCELL_GetbhkWorld(*(__int64 *)&((fields::Projectile *)obj)->pParentCell);
            value5 = value4;
            if (spCollisionObject_m_pObject2 != 0) {
                if (value4 != 0) {
                    value4 = bhkWorld_IsBodyAdded(value5, (unsigned int)*(int*)bhkNPCollisionObject_GetBodyId(*(__int64 *)&((fields::Projectile *)obj)->spCollisionObject_m_pObject, (__int64)&value6));
                    if ((unsigned char)value4 == 0) return 1;
                }
                return 0;
            }
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_Projectile_HavokDetached

// @f4 0x140fcc270  game/ai/combat/Projectile.cpp:658
namespace ns_Projectile_Process3D {
class BarrierProjectile;

// src: RTTI (slot 205 of BarrierProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_Process3D(BarrierProjectile* object)
{
}
}   // namespace ns_Projectile_Process3D

// @f4 0x140fcc280  game/ai/combat/Projectile.cpp:5309
namespace ns_Projectile_PostLoad3D {
class NiPoint4
{
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& o)
    {
        x = o.x; y = o.y; z = o.z; w = o.w;
        return *this;
    }
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
    __declspec(noalias) void FromEulerAnglesZXY(float fZ, float fX, float fY);
};

struct NiTransform
{
    NiMatrix3 m_Rotate;
    NiPoint3  m_Translate;
    float     m_fScale;
};

class NiAVObject
{
public:
    uint8_t     pad00[0x30];
    NiTransform m_kLocal;
};

class BGSExplosion;
class TESBoundObject
{
public:
    uint8_t       pad00[0xe8];
    BGSExplosion* pExplosion;
};

struct OBJ_REFR
{
    NiPoint3        Angle;
    uint32_t        pad0C;
    NiPoint3        Location;
    uint32_t        pad1C;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    virtual void Vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Vf005();
    virtual void Vf006();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Vf050();
    virtual void Vf051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Vf076();
    virtual void Vf077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Vf112();
    virtual void Vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;   // 0x460
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Vf161();
    virtual void Vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Vf179();
    virtual void Vf180();
    virtual void Vf181();
    virtual void Vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void Vf198();
    virtual void Vf199();
    virtual void Vf200();
    virtual void Vf201();
    virtual void Vf202();
    virtual void Vf203();
    virtual void Vf204();
    virtual void Vf205();
    virtual void Vf206();
    virtual void Vf207();
    virtual void Vf208();
    virtual void Vf209();
    virtual void Vf210();
    virtual void Vf211();
    virtual void Vf212();
    virtual void Vf213();
    virtual void Vf214();
    virtual void Vf215();
    virtual bool IsExplosionUpdatable() const;   // 0x6c0

    uint8_t  pad08[0xc0 - 8];
    OBJ_REFR data;
};

class Projectile : public TESObjectREFR
{
public:
    void PostLoad3D(NiAVObject* ap3D);

    uint8_t       padE8[0x1c0 - 0xe8];
    BGSExplosion* pExplosion;
};

inline NiPoint3& Assign(NiPoint3& arDst, const NiPoint3& arSrc)
{
    arDst.x = arSrc.x;
    arDst.y = arSrc.y;
    arDst.z = arSrc.z;
    return arDst;
}

// src: PC_PDB_2019 0x140fcc280
void Projectile::PostLoad3D(NiAVObject* ap3D)
{
    if (IsExplosionUpdatable())
        pExplosion = data.pObjectReference->pExplosion;
    NiAVObject* p3D = ap3D ? ap3D : Get3D();
    if (!p3D)
        return;
    p3D->m_kLocal.m_Translate = data.Location;
    NiMatrix3 kRotate;
    kRotate.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
    p3D->m_kLocal.m_Rotate = kRotate;
}
}   // namespace ns_Projectile_PostLoad3D

// @f4 0x140fcd330  game/ai/combat/Projectile.cpp:1857
namespace ns_Projectile_UpdateInstant {
struct Vtable {
    void* pad0[219];
    void (*unk6d8)(void* self);
};

struct Projectile {
    Vtable* vtable;
    uint8_t pad1[0x258];
    uint8_t flag;
    void UpdateInstant();
};

void Projectile::UpdateInstant() {
    if (flag & 1)
        vtable->unk6d8(this);
}
}   // namespace ns_Projectile_UpdateInstant

// @f4 0x140fcd4a0  game/ai/combat/Projectile.cpp:1948
namespace ns_Projectile_Update3D {
class NiCamera;

// Gamebryo's update parameters.  src: PC_PDB_2019 (class key); field names from the modding community
class NiUpdateData {
public:
    NiUpdateData(float afTime, unsigned int auiFlags) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0), uiFadeNodeDepth(0) {}

    float fTime;                          // 0x00
    NiCamera* pCamera;                    // 0x08
    unsigned int uiFlags;                 // 0x10
    unsigned int uiRenderObjects;         // 0x14
    unsigned int uiFadeNodeDepth;         // 0x18
};

// src: PC_PDB_2019 (class key); only what this function needs
class NiAVObject {
public:
    void Update(NiUpdateData& arData);                                                    // 0x141ba3be0
    void UpdateSelected(NiUpdateData& arData);                                            // 0x141ba3c40
};

NiCamera* Main_WorldRootCamera();                                                                // Main::MenuRootCamera

namespace CELLJobs {
    // src: PC_PDB_2019 (class key); only what this function needs
    struct AnimatedRefJobData {
        char acUnknown[0x10];
        unsigned int uiUpdateFlags;       // 0x10
        bool bSelectedOnly;               // 0x14 (reasoned)
    };
}

extern float fCellAppTime;       // the current update time

// src: RTTI; the slots after TESForm's are placeholders up to Get3D (slot 140, +0x460)
class Projectile : public TESForm {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;
    virtual void Update3D(CELLJobs::AnimatedRefJobData& arData);
};

// src: PC_PDB_2019 0x140fcd4a0
void Projectile::Update3D(CELLJobs::AnimatedRefJobData& arData)
{
    NiAVObject* p3D = Get3D();
    if (p3D) {
        if (arData.bSelectedOnly) {
            NiUpdateData updatedata(fCellAppTime, 0x203);
            p3D->UpdateSelected(updatedata);
            arData.uiUpdateFlags = updatedata.uiFlags & 0x30000;
        } else {
            NiUpdateData updatedata(fCellAppTime, 0x201);
            updatedata.pCamera = Main_WorldRootCamera();
            p3D->Update(updatedata);
        }
    }
}
}   // namespace ns_Projectile_Update3D

// @f4 0x140fcd540  game/ai/combat/Projectile.cpp:5839
namespace ns_Projectile_Reset {
    struct Projectile { uint8_t unknown0[0x230]; uint32_t f230; uint8_t unknown234[0x2c]; uint64_t f260;
    void Reset();
};
// Clears the flag bits and resets the limit field.
void Projectile::Reset()
{
    f260 &= 0xfffffffffdfffdffULL;
    f230 = 0x7f7fffff;
}
}   // namespace ns_Projectile_Reset

// @f4 0x140fcd560  game/ai/combat/Projectile.cpp:661
namespace ns_Projectile_IsMine {
class ArrowProjectile;

bool Projectile_IsMine(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_IsMine

// @f4 0x140fcd570  game/ai/combat/Projectile.cpp:1283
void TESObjectREFR_Load();

void Projectile_Load(void)
{
    TESObjectREFR_Load();
    return;
}

// @f4 0x140fcdf10  game/ai/combat/Projectile.cpp:4424
namespace ns_Projectile_InitLoadGame {
struct Projectile;
struct LOADED_REF_DATA;

struct Projectile
{
	char pad00[0xf0];
	LOADED_REF_DATA* pLoadedData;
	char padf8[0xd0];
	unsigned __int64 pSpell;
	char pad1d0[0x8];
	unsigned __int64 pAVEffect;
};

struct LOADED_REF_DATA
{
	char pad00[0x20];
	unsigned short iFlags;
};

unsigned __int64 TESObjectREFR_InitLoadGame(Projectile*);
unsigned __int64 MagicItem_GetAVEffect(unsigned __int64);

void Projectile_InitLoadGame(Projectile* apThis)
{
	LOADED_REF_DATA* pf02 = apThis->pLoadedData;
	if (pf02)
	{
	pf02->iFlags = pf02->iFlags & 0xfffe;
	}
	unsigned __int64 initLoadGame = TESObjectREFR_InitLoadGame(apThis);
	unsigned __int64 u1c82 = apThis->pSpell;
	if (u1c82)
	{
	unsigned __int64 aVEffect = MagicItem_GetAVEffect(u1c82);
	unsigned __int64 v2 = aVEffect;
	apThis->pAVEffect = v2;
	return;
	}
	unsigned __int64 v3 = initLoadGame;
	apThis->pAVEffect = 0;
}
}   // namespace ns_Projectile_InitLoadGame

// @f4 0x140fcdf70  game/ai/combat/Projectile.cpp:4437
namespace ns_Projectile_FinishLoadGame {
class BGSLoadFormBuffer;
struct ImpactData { char pad[0x60]; };
struct Manager;

class Projectile;
void TESObjectREFR_FinishLoadGame(Projectile* self, void* arg);
void Projectile_ImpactData_FinishLoadGame(ImpactData* entry, void* arg);
bool Projectile_Manager_ContainsProjectile(Manager* mgr, Projectile* p);
void Projectile_Manager_Add(Manager* mgr, Projectile* p);
extern Manager* BSTSingletonSDMBase_pinstanceS_Projectile;

class Projectile
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame(BGSLoadFormBuffer* arg);
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v050();
    virtual void v051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v076();
    virtual void v077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void* Slot140();

    char pad08[0x110 - 0x08];
    ImpactData* entries;   // 0x110
    char pad118[8];
    uint32_t count;             // 0x120
    char pad124[0x260 - 0x124];
    uint64_t flags;             // 0x260
    ImpactData* begin() const { return count == 0 ? 0 : entries; }
    ImpactData* end() const { return count == 0 ? 0 : entries + count; }
    bool IsBit16() const { return (flags >> 16) & 1; }
};

void Projectile::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESObjectREFR_FinishLoadGame(this, apLoadGameBuffer);
    ImpactData* it = begin();
    ImpactData* last = end();
    for (; it != last; ++it)
        Projectile_ImpactData_FinishLoadGame(it, apLoadGameBuffer);
    if (!Slot140())
        flags &= ~0x100ull;
    if (!IsBit16()) {
        Manager* mgr = BSTSingletonSDMBase_pinstanceS_Projectile;
        if (!Projectile_Manager_ContainsProjectile(mgr, this))
            Projectile_Manager_Add(mgr, this);
    }
}
}   // namespace ns_Projectile_FinishLoadGame

// @f4 0x140fce280  game/ai/combat/Projectile.cpp:5798
// Projectile_GetProjectileBase: qword field getter at far offset 0xe0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_GetProjectileBase(void* self) { return *(long long*)((char*)self + 0xe0); }

// @f4 0x140fce5e0  game/ai/combat/Projectile.cpp:5554
namespace ns_Projectile_GetTotalDamage {
class TESDamageType;

struct DamageTypeEntry {
    TESDamageType* type;
    uint32_t amount;
    uint32_t unk0c;
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct Iterator {
        T* ptr;
        Iterator(T* p) : ptr(p) {}
        bool operator!=(const Iterator& o) const { return ptr != o.ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        T& operator*() const { return *ptr; }
        T* operator->() const { return ptr; }
    };
    Iterator begin() const { T* p = 0; if (size) p = (T*)data; return Iterator(p); }
    Iterator end() const { T* p = 0; if (size) p = (T*)data + size; return Iterator(p); }
};

struct TBO_InstanceData {
    uint64_t unk00[22];
    LocalBSTArray<DamageTypeEntry>* pDamageTypes;
};

class TESObjectWEAP {
public:
    virtual void unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unk190();
    virtual void unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual TBO_InstanceData* GetBaseInstanceData() const;
};

struct LocalWeaponSource {
    TESObjectWEAP* weapon;
    TBO_InstanceData* instanceData;
};

class Projectile {
public:
    uint64_t unk00[67];
    float fPower;
    uint32_t fSpeedMult;
    uint64_t unk220;
    float fDamage;
    uint32_t fAlpha;
    uint64_t unk230;
    LocalWeaponSource WeaponSource;

    float GetTotalDamage() const;
};

// src: PC_PDB_2019 0x140fce5e0
float Projectile::GetTotalDamage() const
{
    TBO_InstanceData* instanceData = WeaponSource.instanceData;
    float total = fDamage;
    if (!instanceData) {
        TESObjectWEAP* weapon = WeaponSource.weapon;
        if (weapon) {
            instanceData = weapon->GetBaseInstanceData();
        }
    }
    if (instanceData) {
        LocalBSTArray<DamageTypeEntry>* damageTypes = instanceData->pDamageTypes;
        if (damageTypes) {
            LocalBSTArray<DamageTypeEntry>::Iterator it = damageTypes->begin();
            LocalBSTArray<DamageTypeEntry>::Iterator end = damageTypes->end();
            for (; it != end; ++it) {
                total += (float)it->amount;
            }
        }
    }
    return total * fPower;
}
}   // namespace ns_Projectile_GetTotalDamage

// @f4 0x140fce7d0  game/ai/combat/Projectile.cpp:964
namespace ns_Projectile_GetSpeed {
struct ScaleSource
{
    uint8_t unk00[0xc8];
    float scale;
};

struct Projectile
{
    void** vtable;
    uint8_t unk08[0xe0 - 0x08];
    ScaleSource* data_pObjectReference;
    uint8_t unkE8[0x21c - 0xe8];
    float fSpeedMult;
    float GetSpeed();
};

float Projectile::GetSpeed()
{
    float sourceScale = data_pObjectReference->scale;
    typedef float (*GetBaseScaleFn)(Projectile*);
    float baseScale = ((GetBaseScaleFn)vtable[0x6a0 / sizeof(void*)])(this);
    return baseScale * sourceScale * fSpeedMult;
}
}   // namespace ns_Projectile_GetSpeed

// @f4 0x140fce820  game/ai/combat/Projectile.cpp:662
namespace ns_Projectile_GetPowerSpeedMult {
// The speed multiplier a projectile's power gives: a spell's projectile always flies at full speed (1.0), any other
// takes its power.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class MagicItem;

// Private stand-in until include/ has the type; fields after CommonLibF4 Projectiles.h.
// src: RTTI (Projectile)
class Projectile
{
public:
    virtual ~Projectile();
    float GetPowerSpeedMult() const;

    unsigned char unknown008[0x1C0];
    MagicItem* spell;
    unsigned char unknown1D0[0x48];
    float power;
};

float Projectile::GetPowerSpeedMult() const
{
    if (spell)
        return 1.0f;
    return power;
}
}   // namespace ns_Projectile_GetPowerSpeedMult

// @f4 0x140fce850  game/ai/combat/Projectile.cpp:663
extern "C" float real_3f800000;

// src: reasoned - getter for a global float
float Projectile_GetWeaponSpeedMult()
{
    return real_3f800000;
}

// @f4 0x140fce860  game/ai/combat/Projectile.cpp:641
struct RefCountedObject
{
    void* vtable;
    volatile long refCount;
    uint32_t unk0C;

    void* unk168;
    void* next;
};


extern "C" void Projectile_SetCollisionController(RefCountedObject* self, RefCountedObject* target)
{
    RefCountedObject* rax = self;
    RefCountedObject* current = *(RefCountedObject* *)&((fields::Projectile *)self)->spCollisionObject_m_pObject;

    if (current != target)
    {
        if (target != nullptr)
        {
            _InterlockedIncrement(&target->refCount);
        }

        *(RefCountedObject**)((uint8_t*)rax + 0x170) = target;

        if (current != nullptr)
        {
            if (_InterlockedDecrement(&current->refCount) == 0)
            {
                void** vtable_ptr = (void**)current->vtable;
                void* destructor_ptr = vtable_ptr[1];
                ((void (*)(RefCountedObject*))destructor_ptr)(current);
            }
        }
    }
}

// @f4 0x140fce8a0  game/ai/combat/Projectile.cpp:647
// Projectile_QCollisionController: qword field getter at far offset 0x170.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_QCollisionController(void* self) { return *(long long*)((char*)self + 0x170); }

// @f4 0x140fce8b0  game/ai/combat/Projectile.cpp:664
namespace ns_Projectile_SetActorCause {
// Sets the projectile's actor cause: takes a reference to the new cause, stores it and releases the old one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (ActorCause); the reference count is named in our own words
class ActorCause
{
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();   // releases a reference

    unsigned char unknown000[0x14];
    long refCount;   // 014
};

// src: RTTI (Projectile); actorCause after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();
    void SetActorCause(ActorCause* cause);   // Projectile's SetActorCause (src: CommonLibF4 TESObjectREFRs.h, slot 65)

    unsigned char unknown008[0x198];
    ActorCause* actorCause;   // 1A0
};

void Projectile::SetActorCause(ActorCause* apActorCause)
{
    ActorCause* previous = actorCause;
    if (previous != apActorCause)
    {
        if (apActorCause)
            apActorCause->IncRefCount();
        actorCause = apActorCause;
        if (previous)
            previous->DecRefCount();
    }
}
}   // namespace ns_Projectile_SetActorCause

// @f4 0x140fce8e0  game/ai/combat/Projectile.cpp:665
// Projectile_GetActorCause: qword field getter at far offset 0x1a0.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long Projectile_GetActorCause(void* self) { return *(long long*)((char*)self + 0x1a0); }

// @f4 0x140fce8f0  game/ai/combat/Projectile.cpp:4186
namespace ns_Projectile_GetImpactData_TESObjectREFR {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};


class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

class bhkNPCollisionObject;
class BGSMaterialType;
class NiNode;

// src: Gamebryo (NiPointer; only its layout is needed here)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes; GetHandle)
class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();

    char cReferenceData[0x110];
};

// src: PC_PDB_2019 (Projectile, 624 bytes: ImpactsA at 0x110; Projectile::ImpactData, 96 bytes)
class Projectile : public TESObjectREFR
{
public:
    struct ImpactData
    {
        NiPoint3 kLocation;                       // 0x00
        NiPoint3 kNormal;                         // 0x0c
        uint64_t hImpactDecalQuery;               // 0x18 bhkCollisionQueryResultHandle
        ObjectRefHandle hCollidee;                // 0x20
        NiPointer<bhkNPCollisionObject> spColObj; // 0x28
        BGSMaterialType* pMaterialType;           // 0x30
        int eDamageLimb;                          // 0x38 BGSBodyPartDefs::LIMB_ENUM
        int eCollisionLayer;                      // 0x3c COL_LAYER
        NiPointer<NiNode> spClosestBone;          // 0x40
        int eResultOverride;                      // 0x48 ImpactResult
        float fDecalSize;                         // 0x4c
        unsigned int iCollisionShapeKey;          // 0x50
        char cImpactData[0x60 - 0x54];
    };

    ImpactData* GetImpactData(TESObjectREFR* apRef);

    BSTArray<ImpactData> ImpactsA;   // 0x110
};

// The impact recorded against a reference (the one this projectile hit), or null.
// src: PC_PDB_2019 0x140fce8f0
Projectile::ImpactData* Projectile::GetImpactData(TESObjectREFR* apRef)
{
    const ObjectRefHandle hRef = apRef ? ObjectRefHandle(apRef->GetHandle()) : BSUntypedPointerHandle_21_5_hNull;
    const BSTArray<ImpactData>& rImpacts = ImpactsA;
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < rImpacts.GetSize() && uiIndex == (uint32_t)-1; ++i)
    {
        if (rImpacts[i].hCollidee == hRef)
            uiIndex = i;
    }
    return uiIndex != (uint32_t)-1 ? &ImpactsA[uiIndex] : 0;
}
}   // namespace ns_Projectile_GetImpactData_TESObjectREFR

// @f4 0x140fce990  game/ai/combat/Projectile.cpp:5364
namespace ns_Projectile_GetStopMainSoundAfterImpact {
class BarrierProjectile;

bool Projectile_GetStopMainSoundAfterImpact(const BarrierProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_GetStopMainSoundAfterImpact

// @f4 0x140fce9a0  game/ai/combat/Projectile.cpp:4143
namespace ns_Projectile_AttachLight {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiAVObject;
class BSLight;
template <class T> class NiPointer;

class NiLight
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

class TESObjectREFR;

class TESObjectLIGH
{
public:
    NiLight* GenDynamic(TESObjectREFR* apRefr, NiAVObject* apNode, bool abA, bool abB, bool abC, NiPointer<BSLight>* apOut, float afFade, bool abD);
};

class TESBoundObject
{
public:
    char pad00[0xd0];
    TESObjectLIGH* pLight;          // 0xd0
};

class TESObjectREFR
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual NiAVObject* Get3D();    // 0x460

    bool IsDeleted() const { return (flags >> 5) & 1; }

    char pad08[8];
    uint32_t flags;                 // 0x10
};

class Projectile : public TESObjectREFR
{
public:
    void AttachLight();

    char pad18[0xe0 - 0x18];
    TESBoundObject* pBaseObject;    // 0xe0
    char padE8[0x198 - 0xe8];
    NiLight* spLight;               // 0x198
};

// src: PC_PDB_2019 0x140fce9a0
void Projectile::AttachLight()
{
    if (Get3D())
    {
        TESObjectLIGH* light = pBaseObject->pLight;
        if (light && !IsDeleted())
        {
            NiLight* newLight = light->GenDynamic(this, Get3D(), true, false, false, 0, 0.0f, false);
            NiLight* old = spLight;
            if (old != newLight)
            {
                if (newLight)
                    _InterlockedIncrement(&newLight->refCount);
                spLight = newLight;
                if (old && AtomicDecrement(&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
    }
}
}   // namespace ns_Projectile_AttachLight

// @f4 0x140fceab0  game/ai/combat/Projectile.cpp:4155
uint64_t ShadowSceneNode_RemoveLight_NiLight(uint64_t, uint64_t);
class DispatchInterface_46 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSShaderManager_St;

void Projectile_DetachLight(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x198);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = BSShaderManager_St;
    ShadowSceneNode_RemoveLight_NiLight(value2, value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x198);
    if (value4 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 0x198) = 0;
    const uint32_t atomicValue6 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue6 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_46*>(value4)->Invoke();
    return;
}

// @f4 0x140fceb10  game/ai/combat/Projectile.cpp:5096
// Stand-in for the flag-bearing object with virtual dispatch at slot 0x668.
class FlagOwner {
public:
    virtual void vm000();
    virtual void vm001();
    virtual void vm002();
    virtual void vm003();
    virtual void vm004();
    virtual void vm005();
    virtual void vm006();
    virtual void vm007();
    virtual void vm008();
    virtual void vm009();
    virtual void vm010();
    virtual void vm011();
    virtual void vm012();
    virtual void vm013();
    virtual void vm014();
    virtual void vm015();
    virtual void vm016();
    virtual void vm017();
    virtual void vm018();
    virtual void vm019();
    virtual void vm020();
    virtual void vm021();
    virtual void vm022();
    virtual void vm023();
    virtual void vm024();
    virtual void vm025();
    virtual void vm026();
    virtual void vm027();
    virtual void vm028();
    virtual void vm029();
    virtual void vm030();
    virtual void vm031();
    virtual void vm032();
    virtual void vm033();
    virtual void vm034();
    virtual void vm035();
    virtual void vm036();
    virtual void vm037();
    virtual void vm038();
    virtual void vm039();
    virtual void vm040();
    virtual void vm041();
    virtual void vm042();
    virtual void vm043();
    virtual void vm044();
    virtual void vm045();
    virtual void vm046();
    virtual void vm047();
    virtual void vm048();
    virtual void vm049();
    virtual void vm050();
    virtual void vm051();
    virtual void vm052();
    virtual void vm053();
    virtual void vm054();
    virtual void vm055();
    virtual void vm056();
    virtual void vm057();
    virtual void vm058();
    virtual void vm059();
    virtual void vm060();
    virtual void vm061();
    virtual void vm062();
    virtual void vm063();
    virtual void vm064();
    virtual void vm065();
    virtual void vm066();
    virtual void vm067();
    virtual void vm068();
    virtual void vm069();
    virtual void vm070();
    virtual void vm071();
    virtual void vm072();
    virtual void vm073();
    virtual void vm074();
    virtual void vm075();
    virtual void vm076();
    virtual void vm077();
    virtual void vm078();
    virtual void vm079();
    virtual void vm080();
    virtual void vm081();
    virtual void vm082();
    virtual void vm083();
    virtual void vm084();
    virtual void vm085();
    virtual void vm086();
    virtual void vm087();
    virtual void vm088();
    virtual void vm089();
    virtual void vm090();
    virtual void vm091();
    virtual void vm092();
    virtual void vm093();
    virtual void vm094();
    virtual void vm095();
    virtual void vm096();
    virtual void vm097();
    virtual void vm098();
    virtual void vm099();
    virtual void vm100();
    virtual void vm101();
    virtual void vm102();
    virtual void vm103();
    virtual void vm104();
    virtual void vm105();
    virtual void vm106();
    virtual void vm107();
    virtual void vm108();
    virtual void vm109();
    virtual void vm110();
    virtual void vm111();
    virtual void vm112();
    virtual void vm113();
    virtual void vm114();
    virtual void vm115();
    virtual void vm116();
    virtual void vm117();
    virtual void vm118();
    virtual void vm119();
    virtual void vm120();
    virtual void vm121();
    virtual void vm122();
    virtual void vm123();
    virtual void vm124();
    virtual void vm125();
    virtual void vm126();
    virtual void vm127();
    virtual void vm128();
    virtual void vm129();
    virtual void vm130();
    virtual void vm131();
    virtual void vm132();
    virtual void vm133();
    virtual void vm134();
    virtual void vm135();
    virtual void vm136();
    virtual void vm137();
    virtual void vm138();
    virtual void vm139();
    virtual void vm140();
    virtual void vm141();
    virtual void vm142();
    virtual void vm143();
    virtual void vm144();
    virtual void vm145();
    virtual void vm146();
    virtual void vm147();
    virtual void vm148();
    virtual void vm149();
    virtual void vm150();
    virtual void vm151();
    virtual void vm152();
    virtual void vm153();
    virtual void vm154();
    virtual void vm155();
    virtual void vm156();
    virtual void vm157();
    virtual void vm158();
    virtual void vm159();
    virtual void vm160();
    virtual void vm161();
    virtual void vm162();
    virtual void vm163();
    virtual void vm164();
    virtual void vm165();
    virtual void vm166();
    virtual void vm167();
    virtual void vm168();
    virtual void vm169();
    virtual void vm170();
    virtual void vm171();
    virtual void vm172();
    virtual void vm173();
    virtual void vm174();
    virtual void vm175();
    virtual void vm176();
    virtual void vm177();
    virtual void vm178();
    virtual void vm179();
    virtual void vm180();
    virtual void vm181();
    virtual void vm182();
    virtual void vm183();
    virtual void vm184();
    virtual void vm185();
    virtual void vm186();
    virtual void vm187();
    virtual void vm188();
    virtual void vm189();
    virtual void vm190();
    virtual void vm191();
    virtual void vm192();
    virtual void vm193();
    virtual void vm194();
    virtual void vm195();
    virtual void vm196();
    virtual void vm197();
    virtual void vm198();
    virtual void vm199();
    virtual void vm200();
    virtual void vm201();
    virtual void vm202();
    virtual void vm203();
    virtual void vm204();
    virtual void vm205();
    unsigned char reserved[600];
    unsigned long long flags;
};

// Clears the flag bit tested by the low-byte nibble and forwards through the virtual slot.
void Projectile_TurnOffTracer(FlagOwner* self)
{
    unsigned long long f = self->flags;
    unsigned char c = static_cast<unsigned char>(f >> 4);
    if ((c & 1) != 0) {
        self->flags = f & ~0x10ULL;
        self->vm205();
    }
}

// @f4 0x140fceb40  game/ai/combat/Projectile.cpp:5107
namespace ns_Projectile_TurnOffParticles {
struct NiNode;

struct Projectile
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual NiNode* unk460();
    void TurnOffParticles(bool flag);
};

struct NiNode
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual NiNode* unk20();
};

bool TESObjectREFR_HasAddonFlags(NiNode* object);
void TESObjectREFR_DetachAddonNodes(NiNode* object);
void TESObjectREFR_RemoveMasterParticleAddonNodes(NiNode* object);

void Projectile::TurnOffParticles(bool abDetach)
{
    NiNode* outer = unk460();
    if (outer)
    {
        NiNode* inner = outer->unk20();
        if (inner && TESObjectREFR_HasAddonFlags(inner))
        {
            if (abDetach)
                TESObjectREFR_DetachAddonNodes(inner);
            else
                TESObjectREFR_RemoveMasterParticleAddonNodes(inner);
        }
    }
}
}   // namespace ns_Projectile_TurnOffParticles

// @f4 0x140fcebb0  game/ai/combat/Projectile.cpp:666
namespace ns_Projectile_ReportHavokDeactivation {
class ArrowProjectile;

// src: RTTI (slot 214 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_ReportHavokDeactivation(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_ReportHavokDeactivation

// @f4 0x140fcebc0  game/ai/combat/Projectile.cpp:4226
namespace ns_Projectile_TurnOff {
class Actor;
struct Data {
	uint8_t unk00[0xc0];
	uint32_t flags; // c0
	uint8_t unkc4[0x4c];
	void* target;   // 110
};

struct Projectile {
	uint8_t unk000[0xd0];
	uint8_t unkd0[0x10];
	Data* data_pObjectReference; // e0
	uint8_t unke8[0xd0];
	uint8_t unk1b8[0xa8];
	uint64_t uiFlags;       // 260
};

extern void* TESObjectREFR_pPlayerRefr;

void BSSoundHandle_Stop(void* member);
void BGSAudio_PlayOneShot_BGSSoundDescriptorForm(void* target, uint32_t a, void* b, uint32_t c);
void TESObjectREFR_SetOwner(Projectile* object, uint32_t arg);
void MineDisarmed_NotifyOfMineDisarmed();

bool Projectile_TurnOff(Projectile* self, Actor* apActionActor, bool abSilent)
{
	uint8_t deathBit = (uint8_t)(self->data_pObjectReference->flags >> 5);
	uint8_t stateBit = (uint8_t)(self->uiFlags >> 9);
	if ((deathBit & 1) && !(stateBit & 1)) {
		BSSoundHandle_Stop(self->unk1b8);
		if (!abSilent) {
			void* target = self->data_pObjectReference->target;
			if (target)
				BGSAudio_PlayOneShot_BGSSoundDescriptorForm(target, 0, self->unkd0, 0);
		}
		self->uiFlags |= 0x200;
		TESObjectREFR_SetOwner(self, 0);
		if (apActionActor && apActionActor == TESObjectREFR_pPlayerRefr)
			MineDisarmed_NotifyOfMineDisarmed();
		return true;
	}
	return false;
}
}   // namespace ns_Projectile_TurnOff

// @f4 0x140fcec90  game/ai/combat/Projectile.cpp:5147


extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;

bool TESDataHandler_IsFormIDCreated(void* registry, int index);

bool Projectile::IsEditorCreated() const
{
    return !TESDataHandler_IsFormIDCreated((void*)BSTSingletonSDMBase_pinstanceS_TESDataHandler, *(int *)&(this)->iFormID);
}


// @f4 0x140fcecc0  game/ai/combat/Projectile.cpp:5153
namespace ns_Projectile_IsPermanent {
// True when the projectile's form ID is not one the data handler hands out for temporary forms.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESDataHandler;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;                  // TESDataHandler::singleton (src: CommonLibF4 TESDataHandler.h, id 711558)

class TESDataHandler
{
public:
    static TESDataHandler* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_TESDataHandler; }   // src: CommonLibF4 TESDataHandler.h
    bool TESDataHandler_IsFormIDCreated(uint32_t formID);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    bool IsPermanent() const;

    unsigned char unknown000[0x14];
    uint32_t formID;                     // src: CommonLibF4 TESForms.h
};

bool Projectile::IsPermanent() const
{
    return !TESDataHandler::GetSingleton()->TESDataHandler_IsFormIDCreated(formID);
}
}   // namespace ns_Projectile_IsPermanent

// @f4 0x140fcecf0  game/ai/combat/Projectile.cpp:4201
namespace ns_Projectile_GetConeEndpoints {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3 operator*(float afScale) const { return NiPoint3(x * afScale, y * afScale, z * afScale); }
    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    float x, y, z;
};

extern const float TWOPI_Projectile;

class Projectile {
public:
    static void GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset);
};

// src: PC_PDB_2019 0x140fcecf0
void Projectile::GetConeEndpoints(NiPoint3* apPoints, int aiNumPoints, const NiPoint3& arOrigin, float afHeading, float afLooking, float afSpread, float afRange, float afAngleOffset) {
    for (int i = 0; i < aiNumPoints; ++i) {
        float fStep = 1.0f / aiNumPoints;
        float fAngle = i * fStep * TWOPI_Projectile + afAngleOffset;
        float fPitch = sinf(fAngle) * afSpread + afLooking;
        float fYaw = cosf(fAngle) * afSpread + afHeading;
        float fCosPitch = cosf(fPitch);
        NiPoint3 kDirection(sinf(fYaw) * fCosPitch, cosf(fYaw) * fCosPitch, -sinf(fPitch));
        NiPoint3 kPoint = kDirection * afRange + arOrigin;
        apPoints[i].x = kPoint.x;
        apPoints[i].y = kPoint.y;
        apPoints[i].z = kPoint.z;
    }
}
}   // namespace ns_Projectile_GetConeEndpoints

// @f4 0x140fceec0  game/ai/combat/Projectile.cpp:4846
namespace ns_Projectile_GetGravity {
// The projectile's gravity: 1 when bit 17 of its base object's flags is set, otherwise the base object's gravity.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// BGSProjectileData after CommonLibF4 TESBoundObjects.h, with a bit test of our own.
struct BGSProjectileData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;   // 00
    float gravity;    // 04
};

// src: RTTI (TESBoundObject)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};

// src: RTTI (BGSProjectile); data after CommonLibF4 TESBoundObjects.h
class BGSProjectile : public TESBoundObject
{
public:
    unsigned char unknown008[0xB8];
    BGSProjectileData data;   // 0C0
};

// src: RTTI (TESObjectREFR); data.objectReference after CommonLibF4 TESObjectREFRs.h (OBJ_REFR at +0xC0)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    unsigned char unknown008[0xD8];
    TESBoundObject* objectReference;   // 0E0 (data.objectReference)
};

// src: RTTI (Projectile)
class Projectile : public TESObjectREFR
{
public:
    float GetGravity() const;   // Projectile's GetGravity (src: CommonLibF4 Projectiles.h, slot D9)
};

float Projectile::GetGravity() const
{
    BGSProjectile* projectile = static_cast<BGSProjectile*>(objectReference);
    if (projectile->data.IsFlagSet(17))
        return 1.0f;
    return projectile->data.gravity;
}
}   // namespace ns_Projectile_GetGravity

// @f4 0x140fceef0  game/ai/combat/Projectile.cpp:4504
namespace ns_Projectile_PickSceneGraph_bhkPickData {
struct bhkPickData;

struct VisitContext {
    bool* force;
    bhkPickData* node;
    bool* changed;
};

struct NodeList;
void BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(NodeList* list, VisitContext* context);
void bhkPickData_SortAllCollectorHits(bhkPickData* node);

struct bhkPickData {
    bool Projectile_PickSceneGraph(NodeList* list, bool force, bool update);
};

// Visits the list with this node; updates afterwards when asked. Returns whether anything changed.
bool bhkPickData::Projectile_PickSceneGraph(NodeList* apObject, bool abIgnoreHead, bool update) {
    bool changed = false;
    VisitContext context = { &abIgnoreHead, this, &changed };
    BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(apObject, &context);
    if (update) {
        bhkPickData_SortAllCollectorHits(this);
    }
    return changed;
}
}   // namespace ns_Projectile_PickSceneGraph_bhkPickData

// @f4 0x140fcf5a0  game/ai/combat/Projectile.cpp:4758
namespace ns_Projectile_FindBlastNodes {
// src: PC_PDB_2019 0x140fcf5a0


struct NiPoint3 {
	float x, y, z;
	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o)
	{
		x = o.x;
		y = o.y;
		z = o.z;
		return *this;
	}
};


struct NiRTTI {
	const char* m_pcName;
	const NiRTTI* m_pkBaseRTTI;
};

class NiAVObject;
class NiNode;

template <class T>
class NiPointer {
public:
	T* m_pObject;
};

template <class T>
class NiTObjectArray {
public:
	void* __vftable;
	T* m_pBase;
	unsigned short m_usAlloced;
	unsigned short m_usSize;
	unsigned short m_usGrowDelta;
	unsigned short _pad;
};

class NiObject {
public:
	virtual void* DeleteThis(unsigned int);
	virtual void Unk01();
	virtual const NiRTTI* GetRTTI() const;
	virtual void Unk03();
	virtual NiNode* IsNode();
};

class NiObjectNET : public NiObject {
public:
	char _pad08[40 - 8];
};

class NiAVObject : public NiObjectNET {
public:
	NiNode* m_pkParent;
	NiTransform m_kLocal;
	NiTransform m_kWorld;
	char _pad_rest[288 - 176];
};

class NiNode : public NiAVObject {
public:
	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
	char _pad[320 - 312];
};

extern const NiRTTI BSBlastNode_ms_RTTI;

class Projectile {
public:
	bool FindBlastNodes(NiAVObject* apRoot, NiPoint3& arBlastPosition);
};

bool Projectile::FindBlastNodes(NiAVObject* apRoot, NiPoint3& arBlastPosition)
{
	if (!apRoot) {
		return false;
	}

	bool bblastNodeFound = false;
	const NiRTTI* pk = apRoot->GetRTTI();
	while (pk) {
		if (pk == &BSBlastNode_ms_RTTI) {
			bblastNodeFound = true;
			arBlastPosition.x = apRoot->m_kWorld.m_Translate.x;
			arBlastPosition.y = apRoot->m_kWorld.m_Translate.y;
			arBlastPosition.z = apRoot->m_kWorld.m_Translate.z;
			break;
		}
		pk = pk->m_pkBaseRTTI;
	}

	NiNode* pnode = apRoot->IsNode();
	if (pnode) {
		for (unsigned int i = 0; !bblastNodeFound && i < pnode->m_kChildren.m_usSize; ++i) {
			NiAVObject* pChild = pnode->m_kChildren.m_pBase[i].m_pObject;
			bblastNodeFound |= FindBlastNodes(pChild, arBlastPosition);
		}
	}

	return bblastNodeFound;
}
}   // namespace ns_Projectile_FindBlastNodes

// @f4 0x140fcf7e0  game/ai/combat/Projectile.cpp:4261
namespace ns_Projectile_CleanUpPointersOnDisable {
extern unsigned tls_index;  // _tls_index  // src: PDB 1.10.155
extern unsigned BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle::hNull.iBits

// Thread-local marker at .tls + 0x9c0.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

void Projectile_RemoveImpacts(void* self);  // Projectile::RemoveImpacts  // src: PDB 1.10.155
void ActorCause_DecRefCount(void* cause);  // ActorCause::DecRefCount  // src: PDB 1.10.155

// src: PDB 1.10.155
class ActorCause;
struct Projectile
{
    char pad0[0x1a0];
    ActorCause* actorCause;       // 0x1a0
    unsigned shooter;       // 0x1a8
    unsigned desiredTarget; // 0x1ac
};

// Saves the thread-local marker on entry; the caller restores it when done.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x6a; }
};

// Projectile::CleanUpPointersOnDisable  // src: PDB 1.10.155
void Projectile_CleanUpPointersOnDisable(Projectile* self)
{
    Marker marker;

    Projectile_RemoveImpacts(self);

    void* cause = self->actorCause;
    if (cause)
    {
        self->actorCause = nullptr;
        ActorCause_DecRefCount(cause);
    }

    self->desiredTarget = BSUntypedPointerHandle_21_5_hNull;
    etMemContextS = marker.saved;
}
}   // namespace ns_Projectile_CleanUpPointersOnDisable

// @f4 0x140fd0840  game/ai/combat/Projectile.cpp:667
namespace ns_Projectile_GetMagicCaster {
void Projectile_DetermineMagicCaster();

void Projectile_GetMagicCaster(void)
{
    Projectile_DetermineMagicCaster();
    return;
}
}   // namespace ns_Projectile_GetMagicCaster

// @f4 0x140fd0a10  game/ai/combat/Projectile.cpp:4800
namespace ns_Projectile_GetPosition {
extern "C" void* bhkNPCollisionObject_GetBody(void* self);
extern "C" __m128 vHk2BSScaleSC_Projectile;

class bhkNPCollisionObject;
struct Projectile {
    uint8_t unk00[0x170];
    bhkNPCollisionObject* spCollisionObject;
};

extern "C" void Projectile_GetPosition(Projectile* self, __m128* aptLoc)
{
    void* p = self->spCollisionObject;
    if (p != nullptr) {
        void* r = bhkNPCollisionObject_GetBody(p);
        if (r != nullptr) {
            void* ptr1702 = bhkNPCollisionObject_GetBody(self->spCollisionObject);
            __m128 v = _mm_load_ps(reinterpret_cast<const float*>(reinterpret_cast<uint8_t*>(ptr1702) + 0x30));
            v = _mm_mul_ps(v, vHk2BSScaleSC_Projectile);
            _mm_store_ps(reinterpret_cast<float*>(aptLoc), v);
        }
    }
}
}   // namespace ns_Projectile_GetPosition

// @f4 0x140fd0a70  game/ai/combat/Projectile.cpp:4839
void TESObjectREFR_SetAngleOnReferenceZ();

void Projectile_SetHeading(void)
{
    TESObjectREFR_SetAngleOnReferenceZ();
    return;
}

// @f4 0x140fd0c20  game/ai/combat/Projectile.cpp:4811
class DispatchInterface_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bhkWorld_EnableCollision(uint64_t, uint32_t, uint8_t, uint32_t);
uint64_t bhkWorld_SetMotion(uint64_t, uint32_t, uint8_t, uint32_t, uint8_t);

uint64_t Projectile_HandleNew3D(uint64_t self, uint64_t ap3D)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x170);
    reinterpret_cast<DispatchInterface_13*>(value1)->Invoke();
    bhkWorld_EnableCollision(ap3D, 0, 1, 0);
    const uint64_t callResult3 = bhkWorld_SetMotion(ap3D, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x2), 1, 0, 1);
    return callResult3;
}

// @f4 0x140fd0c70  game/ai/combat/Projectile.cpp:668
class FlameProjectile;

bool Projectile_GetKillOnCollision(const FlameProjectile*)
{
    return true;
}

// @f4 0x140fd0c80  game/ai/combat/Projectile.cpp:669
class BarrierProjectile;

bool Projectile_ShouldBeLimited(const BarrierProjectile*)
{
    return false;
}

// @f4 0x140fd0c90  game/ai/combat/Projectile.cpp:670
namespace ns_Projectile_TargetsWholeBody {
class ArrowProjectile;

bool Projectile_TargetsWholeBody(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_TargetsWholeBody

// @f4 0x140fd0ca0  game/ai/combat/Projectile.cpp:671
namespace ns_Projectile_GetAllowMovement {
struct Projectile;

struct Projectile
{
	char pad00[0x120];
	unsigned int ImpactsA_iSize;
	char pad124[0x13c];
	unsigned __int64 uiFlags;
};

unsigned char Projectile_GetAllowMovement(const Projectile* apThis)
{
	unsigned int u1202 = apThis->ImpactsA_iSize;
	if (u1202)
	{
	unsigned __int64 v1 = apThis->uiFlags >> 0x26;
	if (!((unsigned char)(v1) & 1) || u1202 >= 3)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_Projectile_GetAllowMovement

// @f4 0x140fd0cd0  game/ai/combat/Projectile.cpp:675
namespace ns_Projectile_ShouldBeRemoved {
class TESObjectCELL;
struct Projectile
{
    bool Projectile_ShouldBeRemoved();

    uint8_t  unk000[0xb8];
    TESObjectCELL*    pParentCell; // 0xb8
    uint8_t  unkC0[0x60];
    uint32_t ImpactsA_iSize; // 0x120
    uint8_t  unk124[0x13c];
    uint64_t uiFlags; // 0x260
};

bool Projectile::Projectile_ShouldBeRemoved()
{
    uint64_t f;
    return !pParentCell || ((f = uiFlags, (uint8_t)(f >> 25) & 1) && (!ImpactsA_iSize || ((uint8_t)(f >> 22) & 1)));
}
}   // namespace ns_Projectile_ShouldBeRemoved

// @f4 0x140fd0d10  game/ai/combat/Projectile.cpp:4898
// src: REASONED copies the observed fields in order.
void CopyDword18CTo0And190To4And194To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[99];
    dest[1] = src[100];
    dest[2] = src[101];
}

// @f4 0x140fd0d40  game/ai/combat/Projectile.cpp:4902
namespace ns_Projectile_CalcVelocityVector {
extern "C" float cosf_2(float x);
extern "C" float sinf_2(float x);
extern "C" const __m128 xmm_80000000800000008000000080000000;

struct Projectile {
    uint8_t unk00[0xc0];
    float data_Angle_x;
    uint8_t unk_c4[4];
    float data_Angle_z;
    uint8_t unk_cc[0xc0];
    float Velocity_x;
    float Velocity_y;
    float Velocity_z;
    uint8_t unk_198[0x84];
    float fSpeedMult;
};

extern "C" void Projectile_CalcVelocityVector(Projectile* self)
{
    float* p = *reinterpret_cast<float**>(reinterpret_cast<uint8_t*>(self) + 0xe0);
    float f6 = p[0x32];
    void** vtbl = *reinterpret_cast<void***>(self);
    float v = reinterpret_cast<float(*)(void*)>(vtbl[0xd4])(self);
    __m128 x8 = _mm_load_ss(&self->data_Angle_x);
    x8 = _mm_xor_ps(x8, xmm_80000000800000008000000080000000);
    float x9 = v * f6;
    x9 = x9 * self->fSpeedMult;
    float c = cosf_2(_mm_cvtss_f32(x8));
    float f6b = self->data_Angle_z;
    float x7 = c * x9;
    float s = sinf_2(f6b);
    self->Velocity_x = s * x7;
    float c2 = cosf_2(f6b);
    self->Velocity_y = c2 * x7;
    float s2 = sinf_2(_mm_cvtss_f32(x8));
    self->Velocity_z = s2 * x9;
}
}   // namespace ns_Projectile_CalcVelocityVector

// @f4 0x140fd1d60  game/ai/combat/Projectile.cpp:2402
namespace ns_Projectile_GetMaterialAtImpact_hknpCollisionResult {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSMaterialType;
class Projectile;
class TESObjectREFR;
class NiPoint3;
class NiNode;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = 0
};
}

struct hknpCollisionResult {
    uint8_t unknown000[0x40];
    uint32_t m_hitBodyInfo_m_bodyId_m_value;
    uint8_t unknown044[0x4];
    uint32_t m_hitBodyInfo_m_shapeKey_m_storage;
    uint32_t m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage;
};

BGSMaterialType* Projectile_GetMaterialAtImpact_CFilter(
    Projectile* projectile,
    TESObjectREFR* target,
    const NiPoint3& point,
    uint32_t firstValue,
    uint32_t secondValue,
    uint32_t thirdValue,
    NiNode* node,
    BGSBodyPartDefs::LIMB_ENUM limb);

BGSMaterialType* Projectile_GetMaterialAtImpact_hknpCollisionResult(
    Projectile* projectile,
    TESObjectREFR* apTargetRef,
    const NiPoint3& arHitLocation,
    const hknpCollisionResult& arResult,
    NiNode* apClosestBone,
    BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb)
{
    uint32_t thirdValue = arResult.m_hitBodyInfo_m_shapeKey_m_storage;
    return Projectile_GetMaterialAtImpact_CFilter(
        projectile,
        apTargetRef,
        arHitLocation,
        arResult.m_hitBodyInfo_m_shapeCollisionFilterInfo_m_storage,
        arResult.m_hitBodyInfo_m_bodyId_m_value,
        thirdValue,
        apClosestBone,
        aeDamagedLimb);
}
}   // namespace ns_Projectile_GetMaterialAtImpact_hknpCollisionResult

// @f4 0x140fd1da0  game/ai/combat/Projectile.cpp:2416
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_GetMaterialAtImpact_CFilter {
#define NIPOINT3_SPECIAL_MEMBERS

class BGSMaterialType;
class NiNode;
class bhkWorld;
class hknpShape;

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
    };
}

// src: Havok SDK (hknpBodyId)
struct hknpBodyId
{
    int m_serialAndIndex;
};

// src: Havok SDK (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds a read check of the world for its scope.
class hknpReadLock
{
public:
    explicit hknpReadLock(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadLock() { rCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& rCheck;
};

// src: Havok SDK (hknpBody, 0x90 bytes)
class hknpBody
{
public:
    char cData00[0x48];
    const hknpShape* m_shape;   // 0x48
    char cData50[0x90 - 0x50];
};

// src: Havok SDK (hknpWorld)
class hknpWorld
{
public:
    char cData00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char cData28[0x690 - 0x28];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (bhkWorld: the game's wrapper of the Havok world)
class bhkWorld
{
public:
    char cData00[0x60];
    hknpWorld* pWorld;   // 0x60
};

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int aShapeKey);
}

// src: PC_PDB_2019 (BGSMaterialType)
class BGSMaterialType
{
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int auiID);
};

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

// The form type of a placed actor (ACHR).  src: modding community
const unsigned char kFormTypeActor = 0x41;

// src: PC_PDB_2019 (TESObjectREFR; private copy of the fields used here)
class TESObjectREFR
{
public:
    char cData00[0x1a];
    unsigned char cFormType;        // 0x1a
    char cData1B[0xb8 - 0x1b];
    TESObjectCELL* parentCell;      // 0xb8
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    NiNode* GetClosestBone(NiPoint3& arPoint, const NiPoint3& arFrom);
    BGSBodyPartDefs::LIMB_ENUM GetDamageLocation(NiNode* apBone);
    BGSMaterialType* GetBloodImpactMaterial(BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);
};

// src: PC_PDB_2019 (Projectile)
class Projectile : public TESObjectREFR
{
public:
    BGSMaterialType* GetMaterialAtImpact(TESObjectREFR* apTargetRef, const NiPoint3& arHitLocation, CFilter aCollisionFilter,
        hknpBodyId aBodyId, unsigned int aShapeKey, NiNode* apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);

    char cDataC0[0x180 - 0xc0];
    NiPoint3 MovementDirection;     // 0x180
};

// src: PC_PDB_2019 0x140fd1da0
BGSMaterialType* Projectile::GetMaterialAtImpact(TESObjectREFR* apTargetRef, const NiPoint3& arHitLocation, CFilter aCollisionFilter,
    hknpBodyId aBodyId, unsigned int aShapeKey, NiNode* apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb)
{
    BGSMaterialType* pMaterial = 0;
    bhkWorld* pWorld = 0;
    if (apTargetRef)
    {
        Actor* pActor = apTargetRef->cFormType == kFormTypeActor ? static_cast<Actor*>(apTargetRef) : 0;
        if (pActor)
        {
            if (aeDamagedLimb == BGSBodyPartDefs::LIMB_NONE)
            {
                NiPoint3 loc(arHitLocation.x, arHitLocation.y, arHitLocation.z);
                NiNode* pBone = apClosestBone;
                if (!pBone)
                    pBone = pActor->GetClosestBone(loc, MovementDirection);
                if (pBone)
                    pMaterial = pActor->GetBloodImpactMaterial(pActor->GetDamageLocation(pBone));
            }
            else
            {
                pMaterial = pActor->GetBloodImpactMaterial(aeDamagedLimb);
            }
            if (pMaterial)
                return pMaterial;
        }
        if (apTargetRef->parentCell)
            pWorld = apTargetRef->parentCell->GetHavokWorld();
    }
    if (!pWorld && parentCell)
        pWorld = parentCell->GetHavokWorld();
    if (pWorld)
    {
        hknpWorld* pHavokWorld = pWorld->pWorld;
        if (pHavokWorld)
        {
            const hknpBody* pBody;
            {
                hknpReadLock kLock(pHavokWorld->m_threadSafetyCheck);
                pBody = &pHavokWorld->m_bodies[aBodyId.m_serialAndIndex];
            }
            return BGSMaterialType::GetMaterialFromID(bhkUtilFunctions::GetMaterialForShape(pBody->m_shape, aShapeKey));
        }
    }
    return pMaterial;
}
}   // namespace ns_Projectile_GetMaterialAtImpact_CFilter
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140fd2230  game/ai/combat/Projectile.cpp:1683
namespace ns_Projectile_GetCollisionFilter {
extern "C" uint32_t BGSProjectile_GetCollisionLayer(void* self);

class TESBoundObject;
struct Projectile {
    uint8_t unk00[0xe0];
    TESBoundObject* data_pObjectReference;
};

extern "C" void Projectile_GetCollisionFilter(Projectile* self, uint32_t* arFilter)
{
    *arFilter = 0;
    uint32_t v = BGSProjectile_GetCollisionLayer(self->data_pObjectReference);
    *arFilter = (*arFilter & 0xffffff80U) | (v & 0x7fU);
    void** vtable = *reinterpret_cast<void***>(self);
    typedef uint32_t (__fastcall *Fn)(Projectile*);
    uint32_t r = reinterpret_cast<Fn>(vtable[0xe0])(self);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(arFilter) + 2) = 0;
    *arFilter |= r << 16;
}
}   // namespace ns_Projectile_GetCollisionFilter

// @f4 0x140fd2290  game/ai/combat/Projectile.cpp:5803
namespace ns_Projectile_GetCollisionLayer {
// Projectile_GetCollisionLayer: passes the call on to the object held at +0xE0.
// src: reasoned (name unknown)
struct TESBoundObject {
    uint64_t unk00;  // 00

    void BGSProjectile_GetCollisionLayer();
};

struct Projectile {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t mLock;  // 60
    uint64_t pSinksA_pBuffer;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t pPendingRegistersA_pBuffer;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t pPendingUnregistersA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t pParentCell;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    TESBoundObject* inner;  // E0

    void Projectile_GetCollisionLayer();
};

void Projectile::Projectile_GetCollisionLayer()
{
    inner->BGSProjectile_GetCollisionLayer();
}
}   // namespace ns_Projectile_GetCollisionLayer

// @f4 0x140fd24e0  game/ai/combat/Projectile.cpp:2016
namespace ns_Projectile_Move_float {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
    float x, y, z;
};

inline NiPoint3 operator*(const NiPoint3& v, float s) { return NiPoint3(v.x * s, v.y * s, v.z * s); }

class Projectile
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void v76();
    virtual void v77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void v112();
    virtual void v113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void v139();
    virtual void v140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void v161();
    virtual void v162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetVelocity(NiPoint3& arVelocity);   // slot 172

    void Move(float afDeltaTime);
    void Move(const NiPoint3& arDeltaMove);
    bool ApplyGravity(const NiPoint3& arDeltaMove, float afDeltaTime);

    char pad08[0x258];
    uint64_t uiFlags;               // 0x260
};

// src: PC_PDB_2019 0x140fd24e0
void Projectile::Move(float afDeltaTime)
{
    if (afDeltaTime > 0.0f)
    {
        bool noFlag = !((uiFlags >> 32) & 1);
        NiPoint3 velocity;
        GetVelocity(velocity);
        NiPoint3 rdeltaMove = velocity * afDeltaTime;
        ApplyGravity(rdeltaMove, afDeltaTime);
        if (noFlag)
            uiFlags |= 0x100000000ULL;
        Move(rdeltaMove);
    }
}
}   // namespace ns_Projectile_Move_float

// @f4 0x140fd25a0  game/ai/combat/Projectile.cpp:2043
namespace ns_Projectile_Move_NiPoint3 {
// src: PC_PDB_2019 0x140fd25a0 (function name, parameter name)
// src: PDB 1.10.155 (class, base, member, method, parameter, local and function names, layouts)

// src: PDB 1.10.155 (members, the default constructor and the sum with their parameters); a private stand-in until
// include/ has it
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (the union's array member, SetXMVector and its parameter, with the body of the game's own copy
// 0x14000b180); the union's other member is not used here
class NiPoint4
{
public:
    void SetXMVector(const __m128& arVector) { _mm_store_ps(m_pt, arVector); }

    union
    {
        float m_pt[4];
        uint8_t unknown000[0x10];
    };
};

// src: PDB 1.10.155 (member, SetXMCol and its parameters, with the body of the game's own copy 0x14000b170)
class NiMatrix3
{
public:
    void SetXMCol(unsigned int auiIndex, const __m128& arRow) { m_pEntry[auiIndex].SetXMVector(arRow); }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, the default constructor, QTranslateScale and SetTranslateScale with its parameter, with
// the bodies of the game's own copies 0x14001f640, 0x14000b060 and 0x14000b160: the translation and the scale are read
// and written as one vector); a private stand-in until include/ has it
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(const __m128& aXM) { _mm_store_ps(&m_Translate.x, aXM); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// vHk2BSScaleSC (src: PDB 1.10.155): the Havok-to-game scale as a vector, a header's file-static variable that each
// unit holds a copy of; this unit's copy, which the shared map does not name
extern __m128 vHk2BSScaleSC_Projectile;

// src: PDB 1.10.155 (the function and its parameter names), with the body of the game's own copy 0x140243b30: the
// Havok rotation's columns are the matrix's rows without their fourth lane, and the translation is scaled to game
// units while the transform keeps its scale in the fourth lane
inline NiTransform& HK2NI(NiTransform& arNiTran, const hkTransformf& arhkTran)
{
    arNiTran.m_Rotate.SetXMCol(0, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(0).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(1, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(1).m_quad, DirectX::g_XMMask3));
    arNiTran.m_Rotate.SetXMCol(2, DirectX::XMVectorAndInt(arhkTran.getRotation().getColumn(2).m_quad, DirectX::g_XMMask3));
    arNiTran.SetTranslateScale(
        DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(arNiTran.QTranslateScale(), DirectX::g_XMMaskW),
                               DirectX::XMVectorMultiply(arhkTran.getTranslation().m_quad, vHk2BSScaleSC_Projectile)));
    return arNiTran;
}

// src: PDB 1.10.155 (member); hknp's headers are not in the Havok 2014.1.0 SDK; a private stand-in until include/ has
// it
class hknpBody
{
public:
    hkTransformf m_transform;

private:
    uint8_t unknown040[0x50];
};

// src: PDB 1.10.155 (GetBody); a private stand-in until include/ has it
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
};

// src: PDB 1.10.155 (member, the conversion and the member access)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base, member, both Move overloads and their parameters); a private stand-in until include/ has it
class Projectile : public TESObjectREFR
{
public:
    void Move(const NiPoint3& arDeltaMove);
    void Move(const NiPoint3& arFrom, const NiPoint3& arTo);

private:
    uint8_t unknown110[0x60];
    NiPointer<bhkNPCollisionObject> spCollisionObject;
};

// Moves the projectile by the given offset from where its collision body is now.
void Projectile::Move(const NiPoint3& arDeltaMove)
{
    if (spCollisionObject)
    {
        NiTransform transform;
        HK2NI(transform, spCollisionObject->GetBody()->m_transform);
        NiPoint3 ptfrom = transform.m_Translate;
        NiPoint3 ptto = ptfrom + arDeltaMove;
        Move(ptfrom, ptto);
    }
}
}   // namespace ns_Projectile_Move_NiPoint3

// @f4 0x140fd2f30  game/ai/combat/Projectile.cpp:3801
namespace ns_Projectile_CombatHit {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long references;

    void Release()
    {
        if (!(_InterlockedDecrement(&references) & 0x3ff))
            DeleteThis();
    }
};

struct Reference;
struct Event;
struct Projectile;

struct ReferenceDispatch
{
    void (*referenceOperations[0x7a0 / sizeof(void*)])();
    bool (*acceptsEvent)(Reference*, Event*);
    void (*actorOperations[(0x7f0 - 0x7a8) / sizeof(void*)])();
    bool (*canPerformAction)(Reference*);
};

struct Reference
{
    ReferenceDispatch* dispatch;
    uint8_t formState[0x12];
    uint8_t type;
    NiRefObject handle;
};

struct Actor : Reference {};

struct Projectile
{
    uint8_t actionState[0x1a8];
    uint32_t hShooter;
    uint8_t eventState[0xa4];
    uint32_t EquipIndex;
    uint32_t eventArguments[3];
    uint64_t flags : 32;
    void CombatHit(Event* event);
};

struct ReferencePointer
{
    Reference* object;

    void Release()
    {
        if (object)
            object->handle.Release();
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t& handle, Reference*& result);
void Actor_CombatHit(Actor* actor, Event* event, uint32_t eventId, Projectile* action);

void Projectile::CombatHit(Event* apCollidee)
{
    uint32_t target = hShooter;
    ReferencePointer spshooter = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(target, spshooter.object);
    ReferencePointer reference = spshooter;
    if (reference.object) {
        Actor* actor = reference.object->type == 0x41 ? static_cast<Actor*>(reference.object) : 0;
        if (actor && actor->dispatch->acceptsEvent(actor, apCollidee) &&
            (!(static_cast<uint8_t>(flags >> 19) & 1) ||
             actor->dispatch->canPerformAction(actor))) {
            Actor_CombatHit(actor, apCollidee, EquipIndex, this);
        }
    }
    reference.Release();
}
}   // namespace ns_Projectile_CombatHit

// @f4 0x140fd2ff0  game/ai/combat/Projectile.cpp:1486
namespace ns_Projectile_Do3DLoaded {
struct GlobalSettings
{
    uint8_t pObject[0x360];
    uint32_t flags360;
};

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct TBO_InstanceData
{
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* reference;
};

struct TESForm
{
    uint8_t pObject[0xc0];
    uint32_t flagsC0;
    uint8_t unkc4[0x1c];
    float floatE0;
    uint32_t unkE4;
    uint8_t unke8[8];
    void* unkF0;
    uint8_t unkF8[0x20];
    void* unk118;
};

struct NiAVObject
{
    void** vtable;
    uint8_t unk08[0x98];
    NiPoint3 positionA0;
    uint8_t unka8[0x5c];
    uint64_t flags108;
    uint8_t unk110[0x90];
    float float1a0;
    float float1a4;
    uint8_t hShooter_iBits[0xc];
    float float1b4;
};

struct CasterObject
{
    void** vtable;
    uint8_t unk08[0x98];
    NiPoint3 positionA0;
};

struct MagicCaster
{
    void** vtable;
};

struct ProjectileFlags
{
    uint64_t low : 8;
    uint64_t bit8 : 1;
    uint64_t middle : 33;
    uint64_t bit42 : 1;
    uint64_t high : 21;
};

class TESObjectCELL;
struct Projectile
{
    void Do3DLoaded();
    void** vtable;
    uint8_t unk08[8];
    uint32_t flags10;
    uint8_t unk14[0xa4];
    TESObjectCELL* queuedReference;
    uint8_t unkc0[0x10];
    float positionX;
    float positionY;
    float positionZ;
    TESForm* form;
    uint8_t unke8[0xc0];
    uint32_t hShooter_iBits;
    uint8_t unk1ac[4];
    uint8_t unk1b0[0x80];
    uint32_t fExplosionTimer;
    uint8_t unk234[4];
    BGSObjectInstance object238;
    uint8_t unk248[0x18];
    union
    {
        uint64_t flags260;
        ProjectileFlags flagBits260;
    };
};

struct NiUpdateData
{
    float fTime;
    uint64_t pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
};

extern GlobalSettings* pSaveLoadGame;
extern void* tes_2;
extern float fCellAppTime;
extern uint32_t hPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* object, void* form, void* data);
void BGSObjectInstance_operator_assign(BGSObjectInstance* destination, const BGSObjectInstance* source);
bool BGSDestructibleObjectForm_IsDestructible(TESForm* form);
void TESForm_SetDestructible(Projectile* self, bool destructible);
void TESForm_SetInitialized(unsigned int* value, bool set);
void Projectile_Init3D(Projectile* self);
void Projectile_AttachLight(Projectile* self);
void TES_AttachModel(void* cell, void* refr, void* queued, void* unused, bool flag, void* model);
MagicCaster* Projectile_DetermineMagicCaster(Projectile* self);
void TESObjectREFR_SetLocationOnReference(Projectile* self, const NiPoint3& position);
void Projectile_Sync3DWithReference(Projectile* self, bool flag, int mode, void* model);
void NiAVObject_UpdateSelected(void* node, const NiUpdateData& args);
void Projectile_SpawnMuzzleFlash(Projectile* self);
void Projectile_TestProjectileInTriggerZone(Projectile* self);
void Projectile_AimProjectile(Projectile* self);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* context, const NiPoint3* position);
void SetupActiveSound(void* state, void* source, float value);
void BSSoundHandle_SetObjectToFollow(void* state, void* model);
void BSSoundHandle_Play(void* state);
void Projectile_CalcVelocityVector(Projectile* self);
void CombatThreatMap_AddThreat_Projectile(void* manager, Projectile* self);

inline bool Bit2(uint32_t f) { return (f >> 2) & 1; }
inline bool Bit64(uint64_t f, int n) { return (f >> n) & 1; }
typedef void (*VoidFn)(void*);
typedef bool (*BoolFn)(void*);
typedef void* (*PtrFn)(void*);

// src: PC_PDB_2019 0x140fd2ff0 (Game/Ai/Combat/Projectile.cpp)
void Projectile::Do3DLoaded()
{
    bool special = ((static_cast<uint8_t>(pSaveLoadGame->flags360 >> 1) & 1) != 0)
                || ((static_cast<uint8_t>(this->flags10 >> 0x15) & 1) != 0);

    if (this->object238.pObject == 0)
    {
        BGSObjectInstance instance;
        BGSObjectInstance_ctor_TESForm(&instance, this->form->unk118, 0);
        BGSObjectInstance_operator_assign(&this->object238, &instance);
        TBO_InstanceData* reference = (&instance)[0].reference;
        if (reference)
        {
            if (_InterlockedDecrement(&reference->uiRefCount) == 0)
                reference->Release(1);
        }
    }

    if (BGSDestructibleObjectForm_IsDestructible(this->form))
        TESForm_SetDestructible(this, true);
    TESForm_SetInitialized(reinterpret_cast<unsigned int*>(this), true);

    this->flagBits260.bit8 = 1;
    this->flagBits260.bit42 = 0;
    Projectile_Init3D(this);

    reinterpret_cast<VoidFn>(this->vtable[0x428 / 8])(this);
    NiAVObject* model = static_cast<NiAVObject*>(
        reinterpret_cast<PtrFn>(this->vtable[0x460 / 8])(this));

    if (model)
    {
        if ((static_cast<uint8_t>(model->flags108 >> 0xe) & 1) != 0)
        {
            NiAVObject* effect = static_cast<NiAVObject*>(
                reinterpret_cast<PtrFn>(model->vtable[0x30 / 8])(model));
            if (effect)
            {
                effect->float1b4 = 1.0f;
                effect->float1a4 = 1.0f;
                effect->float1a0 = 1.0f;
                (&effect->flags108)[0] |= 0x2000000000ULL;
            }
        }
    }

    Projectile_AttachLight(this);

    if (!Bit64(this->flags260, 1))
    {
        TES_AttachModel(tes_2, this, this->queuedReference, 0, false, model);
        reinterpret_cast<VoidFn>(this->vtable[0x740 / 8])(this);
        reinterpret_cast<VoidFn>(this->vtable[0x668 / 8])(this);
    }

    float zero = 0.0f;

    if (model)
    {
        MagicCaster* caster = Projectile_DetermineMagicCaster(this);
        if (caster)
        {
            uint64_t casterFlags = this->flags260;
            uint8_t bit28 = static_cast<uint8_t>(casterFlags >> 0x1c);
            uint8_t bit29 = static_cast<uint8_t>(casterFlags >> 0x1d);
            if ((bit28 & 1) == 0 && (bit29 & 1) == 0)
            {
                if (!reinterpret_cast<BoolFn>(this->vtable[0x638 / 8])(this))
                {
                    CasterObject* casterObject = static_cast<CasterObject*>(
                        reinterpret_cast<PtrFn>(caster->vtable[0x78 / 8])(caster));
                    if (casterObject)
                    {
                        NiPoint3* point = &casterObject->positionA0;
                        float dx = point->x - this->positionX;
                        float dy = point->y - this->positionY;
                        float dz = point->z - this->positionZ;
                        float distanceSquared = dy * dy + dx * dx + dz * dz;
                        if (distanceSquared > zero)
                        {
                            TESObjectREFR_SetLocationOnReference(this, *point);
                            Projectile_Sync3DWithReference(this, true, 0, model);
                        }
                    }
                }
            }
        }

        NiUpdateData UpdateData;
        UpdateData.fTime = fCellAppTime;
        UpdateData.pCamera = 0;
        UpdateData.unk10 = 0x201;
        UpdateData.FadeNodeDepth = 0;
        NiAVObject_UpdateSelected(model, UpdateData);
    }

    if (!special)
        Projectile_SpawnMuzzleFlash(this);

    TESForm* form = this->form;
    if (!Bit2(form->flagsC0) || form->floatE0 <= zero )
        this->fExplosionTimer = form->unkE4;

    if (!special)
    {
        Projectile_TestProjectileInTriggerZone(this);
        if (this->hShooter_iBits == hPlayer_2 && ((static_cast<uint8_t>(this->flags260 >> 0x15) & 1) != 0))
            Projectile_AimProjectile(this);
        reinterpret_cast<VoidFn>(this->vtable[0x738 / 8])(this);
        if (this->flags260 & 1)
            reinterpret_cast<VoidFn>(this->vtable[0x6d8 / 8])(this);
    }

    void* child = this->form->unkF0;
    if (child)
    {
        if (reinterpret_cast<BoolFn>(this->vtable[0x630 / 8])(this)
         || reinterpret_cast<BoolFn>(this->vtable[0x638 / 8])(this))
        {
            if ((static_cast<uint8_t>(this->flags260 >> 0x16) & 1) == 0
             || !reinterpret_cast<BoolFn>(this->vtable[0x6a8 / 8])(this))
            {
                float value = zero;
                if (model)
                {
                    void* context = BSAudioManager_QInstance();
                    value = BSAudioManager_GetListenerDistance(context, &model->positionA0);
                }
                SetupActiveSound(&this->unk1b0, child, value);
                BSSoundHandle_SetObjectToFollow(&this->unk1b0, model);
                BSSoundHandle_Play(&this->unk1b0);
            }
        }
    }

    Projectile_CalcVelocityVector(this);
    return CombatThreatMap_AddThreat_Projectile(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, this);
}
}   // namespace ns_Projectile_Do3DLoaded

// @f4 0x140fd33e0  game/ai/combat/Projectile.cpp:1411
namespace ns_Projectile_InitializeImpl {
class BarrierProjectile;

// src: RTTI (slot 226 of BarrierProjectile's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_InitializeImpl(BarrierProjectile* object)
{
}
}   // namespace ns_Projectile_InitializeImpl

// @f4 0x140fd33f0  game/ai/combat/Projectile.cpp:852
namespace ns_Projectile_InitializeFromLaunch {
class TESObjectREFR;

// src: PC_PDB_2019 CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiValue;
};

template <class T, class Storage>
class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;


// src: RTTI
class EffectSetting;
// src: RTTI
class TESBoundObject;
// src: RTTI
class TESAmmo;
class ProjectileLaunchData;

// src: RTTI
class MagicItem {
public:
    EffectSetting* GetAVEffect();
};

// src: reasoned from the weapon projectile-count lookup
struct RangedData {
    std::aligned_storage<0x2c, 4>::type firingParameters;
    unsigned char cNumProjectiles;
};

// src: RTTI
class TESFileArray;
class TESForm {
public:
    virtual void UnmappedVirtual000();

    enum { kActorReference = 0x41 }; // src: modding community
    TESFileArray* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    unsigned char cFormType;
};

// src: RTTI
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetHandleRefCount() const { return GetRefCount() & 0x3ff; }
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004(); virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009(); virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014(); virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019(); virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024(); virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029(); virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034(); virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039(); virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044(); virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049(); virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054(); virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059(); virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064(); virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069(); virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074(); virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079(); virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084(); virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086(); virtual void UnmappedVirtual087(); virtual void UnmappedVirtual088(); virtual void UnmappedVirtual089(); virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091(); virtual void UnmappedVirtual092(); virtual void UnmappedVirtual093(); virtual void UnmappedVirtual094(); virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096(); virtual void UnmappedVirtual097(); virtual void UnmappedVirtual098(); virtual void UnmappedVirtual099(); virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101(); virtual void UnmappedVirtual102(); virtual void UnmappedVirtual103(); virtual void UnmappedVirtual104(); virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106(); virtual void UnmappedVirtual107(); virtual void UnmappedVirtual108(); virtual void UnmappedVirtual109(); virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111(); virtual void UnmappedVirtual112(); virtual void UnmappedVirtual113(); virtual void UnmappedVirtual114(); virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116(); virtual void UnmappedVirtual117(); virtual void UnmappedVirtual118(); virtual void UnmappedVirtual119(); virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121(); virtual void UnmappedVirtual122(); virtual void UnmappedVirtual123(); virtual void UnmappedVirtual124(); virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126(); virtual void UnmappedVirtual127(); virtual void UnmappedVirtual128(); virtual void UnmappedVirtual129(); virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131(); virtual void UnmappedVirtual132(); virtual void UnmappedVirtual133(); virtual void UnmappedVirtual134(); virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136(); virtual void UnmappedVirtual137(); virtual void UnmappedVirtual138(); virtual void UnmappedVirtual139(); virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141(); virtual void UnmappedVirtual142(); virtual void UnmappedVirtual143(); virtual void UnmappedVirtual144(); virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146(); virtual void UnmappedVirtual147(); virtual void UnmappedVirtual148(); virtual void UnmappedVirtual149(); virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151(); virtual void UnmappedVirtual152(); virtual void UnmappedVirtual153(); virtual void UnmappedVirtual154(); virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156(); virtual void UnmappedVirtual157(); virtual void UnmappedVirtual158(); virtual void UnmappedVirtual159(); virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161(); virtual void UnmappedVirtual162(); virtual void UnmappedVirtual163(); virtual void UnmappedVirtual164(); virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166(); virtual void UnmappedVirtual167(); virtual void UnmappedVirtual168(); virtual void UnmappedVirtual169();
    virtual void SetObjectReference(TESBoundObject* apObject); // src: PC_PDB_2019 0x14040bd40

    void SetLocationOnReference(const NiPoint3& arLocation);
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceY(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);

    std::aligned_storage<0xe0, 8>::type referenceFields;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apReference);
};
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

inline ReferenceHandle GetProjectileShooterHandle(TESObjectREFR* apReference)
{
    if (apReference && apReference->GetHandleRefCount() == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apReference);
}

// src: RTTI
class Actor : public TESObjectREFR {
public:
    virtual void UnmappedVirtual171(); virtual void UnmappedVirtual172(); virtual void UnmappedVirtual173(); virtual void UnmappedVirtual174(); virtual void UnmappedVirtual175();
    virtual void UnmappedVirtual176(); virtual void UnmappedVirtual177(); virtual void UnmappedVirtual178(); virtual void UnmappedVirtual179(); virtual void UnmappedVirtual180();
    virtual void UnmappedVirtual181(); virtual void UnmappedVirtual182(); virtual void UnmappedVirtual183(); virtual void UnmappedVirtual184(); virtual void UnmappedVirtual185();
    virtual void UnmappedVirtual186(); virtual void UnmappedVirtual187(); virtual void UnmappedVirtual188(); virtual void UnmappedVirtual189(); virtual void UnmappedVirtual190();
    virtual void UnmappedVirtual191(); virtual void UnmappedVirtual192(); virtual void UnmappedVirtual193(); virtual void UnmappedVirtual194(); virtual void UnmappedVirtual195();
    virtual void UnmappedVirtual196(); virtual void UnmappedVirtual197(); virtual void UnmappedVirtual198(); virtual void UnmappedVirtual199(); virtual void UnmappedVirtual200();
    virtual void UnmappedVirtual201(); virtual void UnmappedVirtual202(); virtual void UnmappedVirtual203(); virtual void UnmappedVirtual204(); virtual void UnmappedVirtual205();
    virtual void UnmappedVirtual206(); virtual void UnmappedVirtual207(); virtual void UnmappedVirtual208(); virtual void UnmappedVirtual209(); virtual void UnmappedVirtual210();
    virtual void UnmappedVirtual211(); virtual void UnmappedVirtual212(); virtual void UnmappedVirtual213(); virtual void UnmappedVirtual214(); virtual void UnmappedVirtual215();
    virtual void UnmappedVirtual216(); virtual void UnmappedVirtual217(); virtual void UnmappedVirtual218(); virtual void UnmappedVirtual219(); virtual void UnmappedVirtual220();
    virtual void UnmappedVirtual221(); virtual void UnmappedVirtual222(); virtual void UnmappedVirtual223(); virtual void UnmappedVirtual224(); virtual void UnmappedVirtual225();
    virtual void UnmappedVirtual226(); virtual void UnmappedVirtual227(); virtual void UnmappedVirtual228(); virtual void UnmappedVirtual229(); virtual void UnmappedVirtual230();
    virtual void UnmappedVirtual231(); virtual void UnmappedVirtual232(); virtual void UnmappedVirtual233(); virtual void UnmappedVirtual234(); virtual void UnmappedVirtual235();
    virtual void UnmappedVirtual236(); virtual void UnmappedVirtual237(); virtual void UnmappedVirtual238(); virtual void UnmappedVirtual239(); virtual void UnmappedVirtual240();
    virtual void UnmappedVirtual241(); virtual void UnmappedVirtual242(); virtual void UnmappedVirtual243(); virtual void UnmappedVirtual244(); virtual void UnmappedVirtual245();
    virtual void UnmappedVirtual246(); virtual void UnmappedVirtual247(); virtual void UnmappedVirtual248(); virtual void UnmappedVirtual249(); virtual void UnmappedVirtual250();
    virtual void UnmappedVirtual251(); virtual void UnmappedVirtual252(); virtual void UnmappedVirtual253();
    virtual bool IsInCombat() const; // src: reasoned from the launch flag condition

    float GetCurrentWeaponHealthPct(BGSEquipIndex aEquipIndex) const;
};

// src: RTTI
class TESObjectWEAP {
public:
    struct InstanceData {
        std::aligned_storage<0x98, 8>::type instanceProperties;
        RangedData* pRangedData;
    };
    virtual void UnmappedVirtual000(); virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005(); virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010(); virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015(); virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020(); virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025(); virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030(); virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035(); virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040(); virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045(); virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050(); virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055(); virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060(); virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065(); virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070(); virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075(); virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080(); virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085(); virtual void UnmappedVirtual086();
    virtual InstanceData* GetBaseInstanceData(); // src: reasoned from the weapon instance fallback

    std::aligned_storage<0x228, 8>::type weaponProperties;
    RangedData* pRangedData;
};

// src: PC_PDB_2019
class BGSObjectInstance {
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    TESObjectWEAP* pObject;
    TESObjectWEAP::InstanceData* pInstanceData;
};

// src: PC_PDB_2019
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatFormulas {
public:
    static float CalcWeaponDamage(const TESForm* apActor, const TESObjectWEAP::InstanceData* apData,
        const TESAmmo* apAmmo, float afCondition, float afMult);
};

// src: RTTI and range access during initialization
class BGSProjectile {
public:
    std::aligned_storage<0xcc, 4>::type projectileProperties;
    float fRange;
};

class CombatController;
class TESObjectCELL;
class AlchemyItem;

namespace MagicSystem {
enum CastingSource : int; // src: PC_PDB_2019
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int; // src: PC_PDB_2019
}

// src: PC_PDB_2019
class ProjectileLaunchData {
public:
    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    AlchemyItem* pPoison;
    int iArea;
    float fPower;
    float fScale;
    float fConeOfFireRadiusMult;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bUseOrigin;
    bool bDeferInitialization;
    bool bTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};

extern const unsigned char TESObjectWEAP_ucDefaultNumProjectiles;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TESAmmo* AmmoJunkJet_DO_pForm;

class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;


// src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: PC_PDB_2019
class Projectile : public TESObjectREFR {
public:
    struct ImpactData;
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    NiTransform kFollowOffset;
    bhkNPCollisionObject* spCollisionObject;
    TESObjectREFR* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiLight* spLight;
    ActorCause* spActorCause;
    ReferenceHandle hShooter;
    ReferenceHandle hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    QueuedFile* spProjectileDBFiles;
    void* hMuzzleFlashDBHandle;
    NiNode* spMuzzleFlashArt;
    BSMagicShaderParticles* pParticles;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    NiAVObject* spTargetLimbObj;
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    // src: reasoned from the conditions that set these flags
    enum Flag : unsigned __int64 {
        kNonPlayerCombatShooter = 0x80000,
        kUseOrigin = 0x20000000
    };
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;

protected:
    void InitializeFromLaunch(const ProjectileLaunchData& arData);
    TESBoundObject* HandleAmmoRefLaunch(const ProjectileLaunchData& arData);
};

// src: reasoned from the weapon and instance data used to select ranged data
struct WeaponDataView {
    WeaponDataView(const BGSObjectInstance& arWeapon)
        : pInstanceData(arWeapon.pInstanceData), pObject(arWeapon.pObject) {}
    const TESObjectWEAP::InstanceData* pInstanceData;
    const TESObjectWEAP* pObject;
};

// src: reasoned from the instance override and base-weapon fallback
inline unsigned char GetWeaponProjectileCount(const TESObjectWEAP::InstanceData* instance,
                                               const TESObjectWEAP* weapon)
{
    unsigned char count = TESObjectWEAP_ucDefaultNumProjectiles;
    if (instance) {
        const RangedData* overrideData = instance->pRangedData;
        if (overrideData) {
            return overrideData->cNumProjectiles;
        }
    }
    const RangedData* baseData = weapon->pRangedData;
    if (baseData) {
        count = baseData->cNumProjectiles;
    }
    return count;
}

// src: PC_PDB_2019 0x140fd33f0
void Projectile::InitializeFromLaunch(const ProjectileLaunchData& arData)
{
    Actor* actor = 0;
    if (arData.pShooter && arData.pShooter->cFormType == TESForm::kActorReference) {
        actor = static_cast<Actor*>(arData.pShooter);
    }
    SetLocationOnReference(arData.Origin);
    SetAngleOnReferenceZ(arData.fZAngle);
    SetAngleOnReferenceX(arData.fXAngle);
    SetAngleOnReferenceY(arData.fYAngle);
    fRange = arData.pProjectileBase ? arData.pProjectileBase->fRange : 0.0f;
    fPower = arData.fPower;
    if (pSpell) {
        pAVEffect = pSpell->GetAVEffect();
    }
    hShooter = GetProjectileShooterHandle(arData.pShooter);
    SetObjectReference(reinterpret_cast<TESBoundObject*>(arData.pProjectileBase));
    if (arData.FromWeapon.pObject) {
        WeaponSource = arData.FromWeapon;
        pAmmoSource = arData.pFromAmmo;
        EquipIndex = arData.EquipIndex;
        float condition = actor ? actor->GetCurrentWeaponHealthPct(arData.EquipIndex) : 1.0f;
        TESObjectWEAP::InstanceData* instance = WeaponSource.pInstanceData ? WeaponSource.pInstanceData
            : WeaponSource.pObject ? WeaponSource.pObject->GetBaseInstanceData() : 0;
        float damage = CombatFormulas::CalcWeaponDamage(actor, instance, arData.pFromAmmo, condition, 1.0f);
        // Q14: Take the ranged-data view before storing the damage.
        WeaponDataView weapon(WeaponSource);
        fDamage = damage;
        unsigned char count = GetWeaponProjectileCount(weapon.pInstanceData, weapon.pObject);
        if (count > 1) {
            fPower /= count;
        }
    }
    kFollowOffset.MakeIdentity();
    if (actor && actor->IsInCombat() && actor != TESObjectREFR_pPlayerRefr) {
        uiFlags |= kNonPlayerCombatShooter;
    }
    if (arData.bUseOrigin) {
        uiFlags |= kUseOrigin;
    } else {
        uiFlags &= ~static_cast<unsigned __int64>(kUseOrigin);
    }
    eTargetLimb = arData.eTargetLimb;
    if (arData.pShooter && arData.pShooter == TESObjectREFR_pPlayerRefr && arData.pFromAmmo && arData.pFromAmmo == AmmoJunkJet_DO_pForm) {
        HandleAmmoRefLaunch(arData);
    }
}
}   // namespace ns_Projectile_InitializeFromLaunch

// @f4 0x140fd3a10  game/ai/combat/Projectile.cpp:5809
namespace ns_Projectile_Relaunch {
class ArrowProjectile;

// src: RTTI (slot 227 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_Relaunch(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_Relaunch

// @f4 0x140fd3a20  game/ai/combat/Projectile.cpp:5814
namespace ns_Projectile_DropRef {
struct Tag {};
struct Projectile;
struct NiRefObject;
struct Object4;
struct Object5;

struct Projectile
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0xf];
    unsigned char md0; // +0xd0
    uint8_t padd1[0xa7];
    TESObjectREFR* spDroppedRefr; // +0x178
    uint8_t pad180[0x28];
    unsigned char m1a8; // +0x1a8
    void DropRef(Tag);
};


struct NiRefObject
{
    virtual void unk0();
    virtual void* unk8();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectREFR_SetAngleOnReference(void*, void*);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_Enable(void*, unsigned char);
void* TESObjectREFR_SetOwner(void*, void*);

// src: PC_PDB_2019 0x140fd3a20
void Projectile::DropRef(Tag)
{
    void* spshooter;
    if (spDroppedRefr != 0)
    {
        TESObjectREFR_Enable(spDroppedRefr, 1);
        TESObjectREFR_SetLocationOnReference(spDroppedRefr, &md0);
        TESObjectREFR_SetAngleOnReference(spDroppedRefr, &mc0);
        TESObjectREFR* value4 = spDroppedRefr;
        spDroppedRefr->iFormFlags |= 0x8000000;
        spshooter = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&m1a8, &spshooter);
        void* value8 = spshooter;
        if (spshooter != 0)
        {
            void* value6 = spshooter;
            TESObjectREFR_SetOwner(spDroppedRefr, spshooter);
            value8 = value6;
        }
        Object4* value12 = (Object4*)value8;
        TESObjectREFR* value9 = spDroppedRefr;
        if (value9 != 0)
        {
            spDroppedRefr = 0;
            NiRefObject* sub = (NiRefObject*)((char*)value9 + 0x20);
            long result6 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result6 - 1) & 0x3ff) == 0)
            {
                sub->unk8();
            }
            value12 = (Object4*)spshooter;
        }
        int value16 = -1;
        if (value12 != 0)
        {
            Object5* sub2 = (Object5*)&value12->m20;
            long result8 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result8) & 0x3ff) == 0)
            {
                sub2->unk8();
            }
            value16 = result8;
        }
    }
}
}   // namespace ns_Projectile_DropRef

// @f4 0x140fd5200  game/ai/combat/Projectile.cpp:5360
namespace ns_Projectile_OnEnterTrigger {
class ArrowProjectile;

// src: RTTI (slot 230 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void Projectile_OnEnterTrigger(ArrowProjectile* object)
{
}
}   // namespace ns_Projectile_OnEnterTrigger

// @f4 0x140fd5210  game/ai/combat/Projectile.cpp:1830
namespace ns_Projectile_AddInitialVelocity {
struct TESDataHandler {
};
extern "C" bool TESDataHandler_IsFormIDCreated(TESDataHandler* handler, unsigned int formID);
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct NiUpdateData {
    float fTime;
    char pad0[4];
    char pCamera[20];
};

struct NiAVObject {
    void** vftable;
    char pad0[0x80 - 8];
    NiPoint3 worldAxis;  // 0x80
    char pad1[0x100];
};

struct Projectile {
    void** vftable;
    char pad0[0x14 - 8];
    unsigned int iFormID;  // 0x14
    char pad1[0x260 - 0x18];
    unsigned __int64 uiFlags;  // 0x260
    char pad2[0x40];
    void AddInitialVelocity();  // src: PC_PDB_2019 0x140fd5210
    bool TestFlag(unsigned int bit) const {
        return ((uiFlags >> bit) & 1) != 0;
    }
};
extern "C" float Projectile_GetSpeed(Projectile* self);

extern "C" bool bhkWorld_Enable(NiAVObject* obj, bool first, bool second, bool third);
extern "C" void bhkUtilFunctions_AddVelocity_NiPoint3(NiAVObject* obj, const NiPoint3& velocity, bool first);

typedef NiAVObject* (*FnGet3D)(Projectile*);
typedef void (*FnUpdateWorld)(NiAVObject*, NiUpdateData*);
typedef void (*FnAddChange)(Projectile*, unsigned int);

void Projectile::AddInitialVelocity()
{
    if (!TestFlag(3) && TestFlag(2)
        && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, iFormID))
    {
        NiAVObject* obj = ((FnGet3D)vftable[0x460 / 8])(this);
        if (obj != nullptr)
        {
            bhkWorld_Enable(obj, false, true, true);

            NiUpdateData UpdateData;
            memset(&UpdateData.pCamera, 0, 20);
            UpdateData.fTime = 0.0f;
            ((FnUpdateWorld)obj->vftable[0x1a0 / 8])(obj, &UpdateData);

            bhkWorld_Enable(obj, true, true, true);

            NiPoint3 velocity;
            float y = obj->worldAxis.y;
            velocity.x = obj->worldAxis.x;
            float z = obj->worldAxis.z;
            velocity.y = y;
            velocity.z = z;

            float speed = Projectile_GetSpeed(this);
            velocity.x = velocity.x * speed;
            velocity.y = velocity.y * speed;
            velocity.z = velocity.z * speed;

            bhkUtilFunctions_AddVelocity_NiPoint3(obj, velocity, true);
            ((FnAddChange)vftable[0x68 / 8])(this, 4);
        }
    }
}
}   // namespace ns_Projectile_AddInitialVelocity

// @f4 0x140fd5350  game/ai/combat/Projectile.cpp:4275
// The object the vector is stored in.  src: reasoned name
struct VectorOwner {
    char pad00[0x180];
    Vector3 direction;  // +0x180
    char pad18c[0xc8];
    float f254;         // +0x254
    float f258;         // +0x258
};

float NiPoint3_UnitizeGetLength(Vector3* vector);

// Stores the vector, its length, and optionally accumulates the length.  src: reasoned name
void Projectile_SetMovementDelta(VectorOwner* self, const Vector3* vector, bool accumulate)
{
    Vector3* direction = &self->direction;
    direction->x = vector->x;
    direction->y = vector->y;
    direction->z = vector->z;

    float length = NiPoint3_UnitizeGetLength(&self->direction);
    self->f258 = length;

    if (accumulate) {
        length += self->f254;
        self->f254 = length;
    }
}

// @f4 0x140fd60b0  game/ai/combat/Projectile.cpp:3780
namespace ns_Projectile_SpawnMuzzleFlash {
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, void** out);
extern "C" bool Actor_IsKnockedOut(void* self);
extern "C" void MuzzleFlash_SpawnMuzzleFlash(void* self, void* owner);

class NiNode;
struct Projectile {
    uint8_t unk00[0x1a8];
    uint32_t hShooter;
    uint8_t unk_1ac[0x44];
    NiNode* spMuzzleFlashArt;
};

extern "C" void Projectile_SpawnMuzzleFlash(Projectile* self)
{
    if (self->spMuzzleFlashArt == nullptr) {
        return;
    }

    uint32_t handle = self->hShooter;
    void* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spref);
    void* ptr = spref;
    if (ptr != nullptr) {
        void* rdi = nullptr;
        if (*(reinterpret_cast<uint8_t*>(ptr) + 0x1a) == 0x41) {
            rdi = ptr;
        }
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(ptr, 0);
        if (!r) {
            if (rdi == nullptr || !Actor_IsKnockedOut(rdi)) {
                MuzzleFlash_SpawnMuzzleFlash(ptr, self);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
    }
}
}   // namespace ns_Projectile_SpawnMuzzleFlash

// @f4 0x140fd75f0  game/ai/combat/Projectile.cpp:1466
namespace ns_Projectile_Check3DLoaded {
// Reports whether the object's sound handle is still valid.  src: traced callee
extern "C" bool Projectile_GetProjectileArtReady(void* pObject);
// Reports whether the object may play its sound.  src: traced callee
extern "C" bool Projectile_GetMuzzleFlashReady(void* pObject);
// Reports whether the attached object is ready.  src: traced callee
extern "C" bool BSMagicShaderParticles_QReady(void* pObject);
// Reports whether the object may start its sound.  src: traced callee
extern "C" bool TES_IsCellLoaded(void* pManager, void* pObject, bool bFlag);
// Starts the object's sound.  src: traced callee
extern "C" void TaskQueueInterface_QueueProjectile3DLoaded(void* pManager, void* pObject);

// The sound manager.  src: data in the executable
extern "C" void* tes_2;
// The sound starter.  src: data in the executable
extern "C" void* TaskQueueInterface_pInstance;

// The object that owns the sound state.  src: reasoned name
class TESObjectCELL;
class TESBoundObject;
class BSMagicShaderParticles;
struct Projectile {
    uint8_t m_pad00[0x10];
    uint32_t iFormFlags;        // +0x10
    uint8_t m_pad14[0xa4];
    TESObjectCELL* pParentCell;           // +0xb8
    uint8_t m_padC0[0x20];
    TESBoundObject* data_pObjectReference;           // +0xe0
    uint8_t m_padE8[0x110];
    BSMagicShaderParticles* pParticles;          // +0x1f8
    uint8_t m_pad200[0x60];
    uint64_t uiFlags;       // +0x260
    bool Check3DLoaded();
};

// Tells whether the object's sound should start now.  src: reasoned name
bool Projectile::Check3DLoaded()
{
    uint8_t bit8 = (uint8_t)(uiFlags >> 8) & 1;
    if (bit8 != 0)
        return true;

    uint8_t bit0b = (uint8_t)(iFormFlags >> 0xb) & 1;
    if (bit0b != 0)
        return false;

    if (data_pObjectReference == NULL)
        return false;

    if (!Projectile_GetProjectileArtReady(this))
        return false;

    if (!Projectile_GetMuzzleFlashReady(this))
        return false;

    if (pParticles != NULL && !BSMagicShaderParticles_QReady(pParticles))
        return false;

    if (!TES_IsCellLoaded(tes_2, pParentCell, true))
        return false;

    uint8_t bit2a = (uint8_t)(uiFlags >> 0x2a) & 1;
    if (bit2a != 0)
        return false;

    TaskQueueInterface_QueueProjectile3DLoaded(TaskQueueInterface_pInstance, this);
    uiFlags |= 0x40000000000;

    return false;
}
}   // namespace ns_Projectile_Check3DLoaded

// @f4 0x140fd76b0  game/ai/combat/Projectile.cpp:1417
namespace ns_Projectile_GetProjectileArtReady {
class NiAVObject;
class QueuedFile;

class Projectile
{
public:
    virtual void Vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Vf005();
    virtual void Vf006();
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
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Vf050();
    virtual void Vf051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Vf076();
    virtual void Vf077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Vf112();
    virtual void Vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual NiAVObject* Load3D(bool abArg);
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;
    uint8_t pad008[0x1e0 - 8];
    QueuedFile* spProjectileDBFiles;
    uint8_t pad1e8[0x268 - 0x1e8];
    bool bArtRequested;
    bool bAnimationsLoaded;
    uint8_t pad26a[6];
protected:
    bool GetProjectileArtReady();
private:
    void RequestArt();
};

// src: PC_PDB_2019 0x140fd76b0
bool Projectile::GetProjectileArtReady()
{
    bool bReady = (!spProjectileDBFiles && bArtRequested) || Get3D();
    if (!bReady)
    {
        if (!bArtRequested)
            RequestArt();
        else if (spProjectileDBFiles && bAnimationsLoaded && Load3D(false))
            bReady = true;
    }
    return bReady;
}
}   // namespace ns_Projectile_GetProjectileArtReady

// @f4 0x140fd7750  game/ai/combat/Projectile.cpp:1440
namespace ns_Projectile_HasMuzzleFlash {
struct Name { int BSFixedString_QLength(); };
struct Data { char pad[0xc0]; unsigned int flags; char pad2[0x94]; Name name; };
struct Projectile {
    char pad[0xe0]; Data* data;
    bool Projectile_HasMuzzleFlash();
};
bool Projectile::Projectile_HasMuzzleFlash() {
    Data* d = data;
    return (static_cast<unsigned char>(d->flags >> 3) & 1) && d->name.BSFixedString_QLength() != 0;
}
}   // namespace ns_Projectile_HasMuzzleFlash

// @f4 0x140fd7790  game/ai/combat/Projectile.cpp:1447
namespace ns_Projectile_GetMuzzleFlashReady {
// src: PC_PDB_2019 0x140fd7790 (declaration types; members are read and written at byte offsets)

uint32_t BSFixedString_QLength(uint8_t*);
uint8_t* NiObject_Clone(uint8_t*);

struct Vol_c_uint32_t
{
    uint8_t pad0[0xc];
    uint32_t volatile f;
};

bool Projectile_GetMuzzleFlashReady(uint8_t* self)
{
    uint8_t* v0;
    uint64_t t0;
    uint32_t length;
    uint64_t t2;
    uint64_t t3;
    uint8_t* clone;
    uint64_t t5;
    int32_t interlockedExchangeAdd;
    t0 = *(uint64_t *)&((fields::Projectile *)self)->data_pObjectReference;
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0xc0) >> (uint8_t)0x3) & (uint8_t)0x1) != (uint8_t)0x0)) {
        length = BSFixedString_QLength((uint8_t*)(t0 + (uint64_t)0x158));
        if ((length != 0)) {
            if ((*(uint64_t *)&((fields::Projectile *)self)->hMuzzleFlashDBHandle_pEntry != (uint64_t)0)) {
                if ((*(uint64_t *)&((fields::Projectile *)self)->spMuzzleFlashArt_m_pObject == (uint64_t)0)) {
                    uint32_t tt = ((Vol_c_uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t *)&((fields::Projectile *)self)->hMuzzleFlashDBHandle_pEntry))->f & 0x70000000;
                    if (((tt - 0x30000000) & 0xefffffff) == 0) {
                        t2 = *(uint64_t *)&((fields::Projectile *)self)->hMuzzleFlashDBHandle_pEntry;
                        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x20);
                        clone = NiObject_Clone((uint8_t*)t3);
                        t5 = *(uint64_t *)&((fields::Projectile *)self)->spMuzzleFlashArt_m_pObject;
                        if ((t5 != (uint64_t)clone)) {
                            if (((uint64_t)clone != (uint64_t)0)) {
                                _InterlockedIncrement((long*)(clone + 0x8));
                                v0 = clone;
                            } else {
                                v0 = 0;
                            }
                            *(uint64_t *)&((fields::Projectile *)self)->spMuzzleFlashArt_m_pObject = (uint64_t)v0;
                            if ((t5 != (uint64_t)0)) {
                                interlockedExchangeAdd = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t5 + 0x8), -1);
                                if ((((uint32_t)interlockedExchangeAdd - 1) == 0)) {
                                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5) + 0x8))(t5);
                                }
                            }
                        }
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}
}   // namespace ns_Projectile_GetMuzzleFlashReady

// @f4 0x140fd7840  game/ai/combat/Projectile.cpp:5410
namespace ns_Projectile_ShouldUseDesiredTarget {
class ArrowProjectile;

bool Projectile_ShouldUseDesiredTarget(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_ShouldUseDesiredTarget

// @f4 0x140fd7ad0  game/ai/combat/Projectile.cpp:1364
struct Record { unsigned char unknown[0x269]; bool enabled; };

void Projectile_AnimationsLoadedCallback(Record* self)
{
    if (self)
        self->enabled = true;
}

// @f4 0x140fd7af0  game/ai/combat/Projectile.cpp:5334
namespace ns_HealthDamageFunctor_operator_call {
extern "C" {
bool EffectItem_IsHostile(const void*);
void* BSTSingletonImplicit_ActorValue_QInstance();
bool EffectSetting_CheckConditions(void*, void*, void*);
float EffectItem_GetMagnitude(const void*);
}

struct ActorValueSingleton {
    uint8_t pad0[0xd8];
    void* healthAV;
};

class ActorValueInfo;
struct EffectSetting {
    uint8_t pad0[0x70];
    uint32_t flags70;
    uint8_t pad74[0x58];
    float weightCC;
    uint8_t padD0[8];
    ActorValueInfo* primaryAV;
    uint8_t padE0[0x18];
    ActorValueInfo* secondaryAV;
    bool IsDetrimental() const { return (flags70 >> 2) & 1; }
};

struct EffectItem {
    uint8_t pad0[0x10];
    EffectSetting* setting;
};

struct DamageVisitor {
    uint64_t pad0;
    float total;
    uint32_t padC;
    void* target;
    void* caster;
};

extern "C" int32_t HealthDamageFunctor_operator_call(DamageVisitor* self, EffectItem* apItem) {
    if (EffectItem_IsHostile(apItem)) {
        EffectSetting* es = apItem->setting;
        if (es->IsDetrimental()) {
            void* av = es->primaryAV;
            if (((ActorValueSingleton*)BSTSingletonImplicit_ActorValue_QInstance())->healthAV == av &&
                EffectSetting_CheckConditions(apItem->setting, self->caster, self->target)) {
                float cur1 = self->total;
                self->total = EffectItem_GetMagnitude(apItem) + cur1;
            }
            void* av2 = apItem->setting->secondaryAV;
            if (((ActorValueSingleton*)BSTSingletonImplicit_ActorValue_QInstance())->healthAV == av2 &&
                EffectSetting_CheckConditions(apItem->setting, self->caster, self->target)) {
                float cur = self->total;
                EffectSetting* es2 = apItem->setting;
                float weight = es2->secondaryAV ? es2->weightCC : 0.0f;
                self->total = EffectItem_GetMagnitude(apItem) * weight + cur;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_HealthDamageFunctor_operator_call

// @f4 0x140fd7c40  game/ai/AIProcess.h:1380
namespace ns_Projectile_lambda_32d8f282_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Projectile_lambda_32d8f282_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_32d8f282_operator_call

// @f4 0x140fd7c70  game/ai/AIProcess.h:1395
namespace ns_Projectile_lambda_2837d0a9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int Projectile_lambda_2837d0a9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_2837d0a9_operator_call

// @f4 0x140fd7cd0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:450
namespace ns_hknpClosestPointFuncs_convexVsConvex_Projectile {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    hkRefCountedProperties* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}

struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140fd7cd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_Projectile

// @f4 0x140fd8730  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:588
namespace ns_hknpClosestPointFuncs_externMeshVsShape_Projectile {
class hknpCollisionQueryCollector;
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct hknpShapeKeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// The query being run (0x38 bytes).
class hknpCollisionFilter;
class hknpShape;
class hknpBody;
struct hknpClosestPointsQuery
{
    hknpCollisionFilter* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    hknpBody* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
class hkTransformf;
class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    hknpBody* unk00;                // 0x00
    hknpShape* unk08;                // 0x08
    hknpShape* unk10;                // 0x10
    hknpShapeKeyPath path;     // 0x18
    hkTransformf* unk20;                // 0x20
    hknpShapeKeyMask* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, hknpClosestPointsQuery* query, hknpShapeQueryInfo* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_Projectile(Walker* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                   const Filter* targetShape, void* targetShapeFilterData, void* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    Shape* shape = (Shape*)query.shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData triangleVertices;
        children->GetChild(i, &triangleVertices);
        ChildShape* child = queryContext->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &triangleVertices, &bounds.lower, &bounds.upper);
        child->filterInfo = targetShape->filterInfo;

        hknpShapeQueryInfo triangleShapeInfo(queryShapeInfo);
        triangleShapeInfo.path.Append(i, shape->keyBits);

        hknpClosestPointsQuery childQuery = query;
        childQuery.shape = child;

        if (queryContext->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            queryContext->listener->OnChild(childKey, 4, queryShapeInfo.unk00, queryShapeInfo.unk08, shape, triangleShapeInfo.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext->dispatcher, queryContext, &childQuery, &triangleShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_Projectile

// @f4 0x140fd8970  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:635
namespace ns_hknpClosestPointFuncs_compoundVsShape_Projectile {
class hknpCollisionQueryCollector;
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransformf {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransformf& a, const hkTransformf& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct hknpClosestPointsQuery {
    uint64_t m_filter;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t m_body;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void overrideInitialFilterData();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_Projectile(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const void* targetShapeFilterData, const void* targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)query.m_shape;
    for (hknpStaticCompoundShape::Iterator iter(*shape); iter.isValid(); iter.next()) {
        const hknpShapeInstance& instance = shape->m_instances[iter.getIndex()];

        hkTransformf queryChildToTarget;
        queryChildToTarget.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransformf queryChildToWorld;
        SetMul(queryChildToWorld, *queryShapeInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceShapeInfo = queryShapeInfo;
        instanceShapeInfo.m_shapeKeyPath.appendSubKey(iter.getIndex(), shape->m_numShapeKeyBits);
        instanceShapeInfo.m_shapeToWorld = &queryChildToWorld;
        instanceShapeInfo.m_shapeAabb = 0;
        instanceShapeInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceShapeInfo.m_shapeIsScaled = 1;
            instanceShapeInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceShapeInfo.m_shapeScale.m_quad = scale;
            instanceShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        hknpClosestPointsQuery childQuery = query;
        childQuery.m_shape = childShape;
        if (queryContext->m_shapeTagCodec)
            queryContext->m_shapeTagCodec->decode(instance.m_shapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape, shape,
                instanceShapeInfo.m_shapeKeyPath.m_key, childShape, &childQuery.m_filterData);

        queryContext->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(queryContext, childQuery, instanceShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
            queryChildToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_Projectile

// @f4 0x140fd8cb0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:694
namespace ns_hknpClosestPointFuncs_compoundVsCompound_Projectile {
struct hknpCollisionQueryContext;
void hknpClosestPointFuncs_getClosestPointsFlipped_Projectile(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_Projectile(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_Projectile(hknpCollisionQueryContext* queryContext, DispatchSource* query, void* queryShapeInfo, DispatchField* targetShape, uint64_t targetShapeFilterData, uint64_t targetShapeInfo, uint64_t queryToTarget, bool queryAndTargetSwapped, uint64_t collector)
{
    if (query->unknown020->unknown012 > targetShape->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_Projectile(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    else
        hknpClosestPointFuncs_compoundVsShape_Projectile(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_Projectile

// @f4 0x140fd8d20  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:785
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_Projectile {
#define HK_DISABLE_MATH_CONSTRUCTORS

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(e, *&hkMath_hkSse_floatHalf);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*&hkMath_hkSse_floatThree, ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());
        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f b0; b0.setMul(curBToA.getColumn<0>(), queryVerts[0].getComponent<0>());
    hkVector4f b1; b1.setMul(curBToA.getColumn<1>(), queryVerts[0].getComponent<1>());
    hkVector4f b2; b2.setMul(curBToA.getColumn<2>(), queryVerts[0].getComponent<2>());
    hkVector4f p;
    p.setAdd(b0, b1);
    p.add(b2);
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            const __m128 sc = _mm_load_ps(reinterpret_cast<const float*>(&info.m_scale));
            const hkcdVertex cur = *src;
            hkVector4f v;
            v.m_quad = _mm_mul_ps(sc, cur.m_quad);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, cur);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x140fd8d20
void hknpCastShapeFuncs_castShapeConvex_Projectile(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = queryToTarget;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput result;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, result);
            hkSimdFloat32 dist;
            dist.setSub(result.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(result.m_closestPointOnA, result.m_normalInA, radB);
            hitNormal.setNeg<4>(result.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot3(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(queryToTarget.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_Projectile
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x140fd98f0  game/ai/combat/Projectile.cpp:178
namespace ns_InventoryKill_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S19_Projectile;
extern EventSource evtSource_Projectile;
void atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* InventoryKill_QEventSource()
{
	if (!(S19_Projectile & 1))
	{
		S19_Projectile |= 1;
		evtSource_Projectile.kLock.owningThread = 0;
		evtSource_Projectile.kLock.lockCount = 0;
		(void)evtSource_Projectile.kLock;
		InitArray(&evtSource_Projectile.kSinks);
		InitArray(&evtSource_Projectile.kPendingRegister);
		InitArray(&evtSource_Projectile.kPendingUnregister);
		evtSource_Projectile.ucNotifying = 0;
		atexit_atonexit(atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_Projectile;
}
}   // namespace ns_InventoryKill_QEventSource

// @f4 0x140fd9990  game/ai/combat/Projectile.cpp:195
namespace ns_InventoryKill_NotifyOfInventoryKill {
uint64_t InventoryKill_QEventSource();
void BSTEventSource_InventoryKill_Event_Notify(uint64_t object, uint64_t* values);

void InventoryKill_NotifyOfInventoryKill(uint64_t apTarget, uint64_t apPlacer, uint64_t apProjectile)
{
    uint64_t values[3] = { apTarget, apPlacer, apProjectile };
    uint64_t object = InventoryKill_QEventSource();
    BSTEventSource_InventoryKill_Event_Notify(object, values);
}
}   // namespace ns_InventoryKill_NotifyOfInventoryKill

// @f4 0x140fd99c0  game/ai/combat/Projectile.cpp:207
namespace ns_SetupActiveSound {
struct AudioSource;
struct BSISoundDescriptor {
    uint64_t unk00;
};
struct AudioEmitterBase {
    uint8_t unk00[0x20];
};
struct AudioEmitter : public AudioEmitterBase, public BSISoundDescriptor {
};

struct AudioManager;
AudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(AudioManager* manager, AudioSource* source, BSISoundDescriptor* listener, float volume, uint32_t flags, void* callback);
bool BSSoundHandle_IsValid(AudioSource* source);

// Plays the source for the emitter unless it is muted.
void SetupActiveSound(AudioSource* arHandle, AudioEmitter* arSound, float afDistance) {
    if (BSSoundHandle_IsValid(arHandle)) {
        return;
    }
    BSISoundDescriptor* listener = arSound;
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), arHandle, listener, afDistance, 0x10, 0);
}
}   // namespace ns_SetupActiveSound

// @f4 0x140fd9a30  game/ai/combat/Projectile.cpp:267
namespace ns_UpdateJob {
extern "C" void* CELLJobs_GetJobData();
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void Projectile_Update(void* a, void* b);

extern "C" void UpdateJob()
{
    void* rax = CELLJobs_GetJobData();
    void* rdi = rax;
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(reinterpret_cast<uint8_t*>(rax) + 8, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        Projectile_Update(rbx, rdi);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_UpdateJob

// @f4 0x140fd9aa0  game/ai/combat/Projectile.cpp:286
namespace ns_DoUpdate_Projectile {
struct NiRefObject {
    int m_uiRefCount;
    virtual void v0();
    virtual void Destroy();
};

struct RefHolder {
    NiRefObject* ref;
    void* unknown[3];       // remaining fields of the 0x20-byte result record
};
struct Param {
    uint32_t pad0;
    float scale;
    void* first;
    void* second;
};

class TESObjectREFR {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void* GetContext();
    void DoUpdate_Projectile(Param* p);
};

void* TESObjectREFR_GetHandle(TESObjectREFR* owner, void** tmp) throw();
int CELLJobs_AddJobData(float f, void* a, void* b, bool flag) throw();
void CELLJobs_AnimatedRefJobData_ctor(RefHolder* out, float f, void* a, void* b, bool flag) throw();
void Projectile_Update(TESObjectREFR* self, RefHolder* ref) throw();
void BSJobs_JobList_AddJob(void* target, void* fn, int arg, void* extra) throw();
void UpdateJob();
void CELLJobs_PostRenderUpdateJob();

void TESObjectREFR::DoUpdate_Projectile(Param* p)
{
    if (p->first) {
        void* ctx = GetContext();
        void* tmp;
        void* a = TESObjectREFR_GetHandle(this, &tmp);
        int id = CELLJobs_AddJobData(p->scale, a, ctx, true);
        BSJobs_JobList_AddJob(p->first, UpdateJob, id, 0);
        BSJobs_JobList_AddJob(p->second, CELLJobs_PostRenderUpdateJob, id, 0);
    } else {
        void* ctx = GetContext();
        void* tmp;
        void* a = TESObjectREFR_GetHandle(this, &tmp);
        RefHolder data;
        CELLJobs_AnimatedRefJobData_ctor(&data, p->scale, a, ctx, false);
        Projectile_Update(this, &data);
        NiRefObject* r = data.ref;
        if (r) {
            if (_InterlockedDecrement((long*)&r->m_uiRefCount) == 0) r->Destroy();
        }
    }
}
}   // namespace ns_DoUpdate_Projectile

// @f4 0x140fd9ba0  game/ai/combat/Projectile.cpp:435
namespace ns_Projectile_lambda_18394d3d_operator_call {
class HandleManager;

struct ProjectileCheckLoadedLambda;

class TESObjectCELL;
class Projectile {
public:
    uint64_t vtablePtr;
    uint64_t headerData;
    uint32_t formFlags;
    uint32_t pad14;
    uint64_t fields18[20];
    TESObjectCELL* parentCell;
    uint64_t fieldsC0[12];
    uint32_t someState;
    uint32_t pad124;
    uint64_t fields128[39];
    uint64_t projectileFlags;

protected:
    bool Check3DLoaded();
    friend struct ProjectileCheckLoadedLambda;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {};

template <class Interface>
class BSPointerHandleSmartPointer {
public:
    Projectile* pObject;
};

template <class T, class Allocator>
class BSTArray {
public:
    unsigned int Add(const T& item);
};

class ProjectileBeginUpdateEvent {
public:
    Projectile* pProjectile;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& ev);
};

struct ProjectileManager {
    uint64_t header;
    BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >, BSTArrayHeapAllocator> activeProjectiles;
    uint64_t middleFields[12];
    BSTEventSource<ProjectileBeginUpdateEvent> beginUpdateSource;
};

struct ProjectileCheckLoadedLambda {
    ProjectileManager* pManager;

    uint32_t operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9ba0
uint32_t ProjectileCheckLoadedLambda::operator()(const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& arProjectile, bool& arRemove) const {
    arRemove = true;
    Projectile* proj = arProjectile.pObject;
    if (proj) {
        if (((uint8_t)(proj->formFlags >> 21) & 1) == 0 && proj->Check3DLoaded()) {
            pManager->activeProjectiles.Add(arProjectile);
            ProjectileBeginUpdateEvent ev;
            ev.pProjectile = arProjectile.pObject;
            pManager->beginUpdateSource.Notify(ev);
        } else {
            Projectile* p = arProjectile.pObject;
            if (p->parentCell) {
                uint64_t flags = p->projectileFlags;
                if (((uint8_t)(flags >> 25) & 1) == 0 || (p->someState != 0 && ((uint8_t)(flags >> 22) & 1) == 0)) {
                    arRemove = false;
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_Projectile_lambda_18394d3d_operator_call

// @f4 0x140fd9c70  game/ai/combat/Projectile.cpp:459
namespace ns_Projectile_lambda_d5e3f59c_operator_call {
// A live projectile, as far as the update predicate looks at it.
struct LocalProjectile
{
    char pad00[0xb8];
    void* pParentCell;              // 0xb8  // src: PDB 1.10.155
    char padc0[0x120 - 0xc0];
    int impactsSize;                // 0x120  // src: PDB 1.10.155 (ImpactsA.iSize)
    char pad124[0x260 - 0x124];
    unsigned long long uiFlags;     // 0x260  // src: PDB 1.10.155
};

struct ProjectileManager
{
    void* firstField;
};

// src: PDB 1.10.155 `anonymous namespace'::DoUpdate
void DoUpdate_Projectile(LocalProjectile* projectile, void* params);
// src: PDB 1.10.155 Projectile::Manager::DeleteProjectile
void Projectile_Manager_DeleteProjectile(ProjectileManager* manager, LocalProjectile* projectile);

// The functor run over the active projectiles; it keeps the manager that owns
// them and the parameters of the animation update.
// src: PC_PDB_2019 0x140fd9c70
struct Lambda
{
    ProjectileManager* manager;   // 0x00
    void* params;                           // 0x08

    int operator()(LocalProjectile** arProjectile, bool* arRemove) const;
};

int Lambda::operator()(LocalProjectile** arProjectile, bool* arRemove) const
{
    LocalProjectile* projectile = *arProjectile;

    if (!projectile)
    {
        *arRemove = true;
        return 1;
    }
    // A projectile in a cell is updated unless it is being torn down; a
    // projectile that already hit something updates only while it has impacts
    // left.
    if (projectile->pParentCell
        && (((unsigned char)(projectile->uiFlags >> 25) & 1) == 0
            || (projectile->impactsSize != 0
                && ((unsigned char)(projectile->uiFlags >> 22) & 1) == 0)))
    {
        DoUpdate_Projectile(projectile, this->params);
        return 1;
    }
    Projectile_Manager_DeleteProjectile(this->manager, projectile);
    *arRemove = true;
    return 1;
}
}   // namespace ns_Projectile_lambda_d5e3f59c_operator_call

// @f4 0x140fd9d10  game/ai/combat/Projectile.cpp:481
namespace ns_Projectile_lambda_8640bcf2_operator_call {
// addr: 0x140fd9d10
// src: public symbol name, PC_PDB_2019 0x140fd9d10

extern "C" {
void Projectile_Manager_DeleteProjectile(void* manager, void* projectile);
void Projectile_Kill(void* projectile);
void DoUpdate_Projectile(void* projectile, void* context);
void BSTArray_Add_Projectile(void* array, void* element);
void BSTArray_Remove_BSPointerHandleSmartPointer(void* array, unsigned int index, unsigned int count);
extern unsigned int iProjectileMaxRefCount_uValue_str;
}

struct ProjectileVTable {
    char pad[0x6e8];
    bool (*isAvailable)(void* self);
};

struct RefObjVTable {
    char pad[8];
    void (*release)(void* self);
};

struct RefObj {
    RefObjVTable* vtable;           // 0x00
    unsigned int count;             // 0x08
};

union ProjectileFlags {
    unsigned long long value;
    struct {
        unsigned long long unused0 : 22;
        unsigned long long bit22 : 1;
        unsigned long long unused23 : 2;
        unsigned long long bit25 : 1;
        unsigned long long unused26 : 38;
    } bits;
};

class TESObjectCELL;
struct Projectile {
    ProjectileVTable* vtable;       // 0x000
    char pad0[0x18];                // 0x008
    RefObj ref;                     // 0x020
    char pad1[0x88];                // 0x028
    TESObjectCELL* pParentCell;                 // 0x0b8
    char pad2[0x60];                // 0x0c0
    unsigned int ImpactsA_iSize;         // 0x120
    char pad3[0x13c];               // 0x124
    ProjectileFlags flags;          // 0x260
};

struct Manager {
    char pad0[0x20];
    void** arrayData;               // 0x20
    char pad1[0x8];                 // 0x28
    unsigned int arraySize;         // 0x30
};

struct LambdaCtx {
    Manager* manager;               // 0x00
    void* context;                  // 0x08
};

// src: public symbol name, PC_PDB_2019 0x140fd9d10
int Projectile_lambda_8640bcf2_operator_call(LambdaCtx* self, Projectile** arProjectile, bool* arRemove)
{
    Manager* mgr = self->manager;
    Projectile* projectile = *arProjectile;
    if (projectile) {
        if (!projectile->pParentCell ||
            (((unsigned char)(projectile->flags.value >> 25) & 1) && (projectile->ImpactsA_iSize == 0 || ((unsigned char)(projectile->flags.value >> 22) & 1)))) {
            Projectile_Manager_DeleteProjectile(mgr, projectile);
            *arRemove = true;
        } else if (projectile->vtable->isAvailable(projectile)) {
            BSTArray_Add_Projectile(&self->manager->arrayData, arProjectile);
            if (self->manager->arraySize > iProjectileMaxRefCount_uValue_str) {
                Projectile* front = (Projectile*)self->manager->arrayData[0];
                if (front) {
                    _InterlockedIncrement((long*)&front->ref.count);
                    Projectile_Kill(front);
                    BSTArray_Remove_BSPointerHandleSmartPointer(&self->manager->arrayData, 0, 1);
                    RefObj* ref = &front->ref;
                    long previous = _InterlockedExchangeAdd((long*)&ref->count, -1);
                    if (((previous - 1) & 0x3ff) == 0) {
                        ref->vtable->release(ref);
                    }
                }
            }
            *arRemove = true;
        } else {
            DoUpdate_Projectile(*arProjectile, self->context);
        }
    } else {
        *arRemove = true;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_8640bcf2_operator_call

// @f4 0x140fd9e20  game/ai/combat/Projectile.cpp:524
namespace ns_Projectile_lambda_e7cf0c67_operator_call {
class NegatedResultSource;
bool Projectile_WobbleControl_Update(NegatedResultSource* source);   // the check

// src: the function's name is not known. Stores the inverse of Projectile_WobbleControl_Update(second argument) through the third and
// returns 1.
uint32_t Projectile_lambda_e7cf0c67_operator_call(void* owner, NegatedResultSource* arWobble, bool* abRemove)
{
    *abRemove = !Projectile_WobbleControl_Update(arWobble);
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_e7cf0c67_operator_call

// @f4 0x140fd9e50  game/ai/combat/Projectile.cpp:528
namespace ns_Projectile_lambda_e7cf0c67_helper_func_cdecl {
class NegatedResultSource;
bool Projectile_WobbleControl_Update(NegatedResultSource* source, bool* result);   // the check

// src: the function's name is not known. Stores the inverse of Projectile_WobbleControl_Update through the second argument and returns 1.
uint32_t Projectile_lambda_e7cf0c67_helper_func_cdecl(NegatedResultSource* arWobble, bool* abRemove)
{
    *abRemove = !Projectile_WobbleControl_Update(arWobble, abRemove);
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_e7cf0c67_helper_func_cdecl

// @f4 0x140fd9f60  game/ai/combat/Projectile.cpp:555
namespace ns_Projectile_lambda_b505f105_operator_call {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct Block64 {
    uint64_t m_q0;
    uint64_t m_q1;
    uint64_t m_q2;
    uint64_t m_q3;
    uint64_t m_q4;
    uint64_t m_q5;
    uint64_t m_q6;
    uint64_t m_q7;
};

struct ProjectileRemoveLambda;

class TESObjectCELL;
class Projectile {
public:
    class Manager {
    private:
        friend struct ProjectileRemoveLambda;
        void DeleteProjectile(Projectile& arProjectile);
    };

    Block64 m_blk0;
    Block64 m_blk1;
    uint64_t m_field80;
    uint64_t m_field88;
    uint64_t m_field90;
    uint64_t m_field98;
    uint64_t m_fieldA0;
    uint64_t m_fieldA8;
    uint64_t m_fieldB0;
    TESObjectCELL* pParentCell;
    Block64 m_blk2;
    uint64_t m_field100;
    uint64_t m_field108;
    uint64_t m_field110;
    uint64_t m_field118;
    uint32_t uiShooterHandle;
    uint32_t m_field124;
    uint64_t m_field128;
    uint64_t m_field130;
    uint64_t m_field138;
    Block64 m_blk3;
    Block64 m_blk4;
    Block64 m_blk5;
    Block64 m_blk6;
    uint64_t m_field240;
    uint64_t m_field248;
    uint64_t m_field250;
    uint64_t m_field258;
    uint64_t uiFlags;

    bool HasFlag25() const {
        return (static_cast<uint8_t>(uiFlags >> 25) & 1) != 0;
    }

    bool HasFlag22() const {
        return (static_cast<uint8_t>(uiFlags >> 22) & 1) != 0;
    }

    bool ShouldDelete() const {
        return !pParentCell || (HasFlag25() && (!uiShooterHandle || HasFlag22()));
    }
};

template <class T>
struct NiPointer {
    T* m_pObject;

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

struct ProjectileRemoveLambda {
    Projectile::Manager* pManager;

    BSContainer::ForEachResult Projectile_lambda_b505f105_operator_call(NiPointer<Projectile>& arProjectile, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140fd9f60
BSContainer::ForEachResult ProjectileRemoveLambda::Projectile_lambda_b505f105_operator_call(NiPointer<Projectile>& arProjectile, bool& arRemove) const {
    arRemove = (arProjectile == 0);
    if (arProjectile) {
        arRemove = arProjectile->ShouldDelete();
        if (arRemove) {
            pManager->DeleteProjectile(*arProjectile);
        }
    } else {
        arRemove = true;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_Projectile_lambda_b505f105_operator_call

// @f4 0x140fda010  game/ai/combat/Projectile.cpp:912
namespace ns_Projectile_lambda_e1a4d50e_operator_call {
extern "C" void BSTArray_unsigned_int_BSScrapArrayAllocator_Add(void* self, void* arg);

struct Projectile_lambda_e1a4d50e_operator_call_Struct {
    uint32_t* unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" int Projectile_lambda_e1a4d50e_operator_call(Projectile_lambda_e1a4d50e_operator_call_Struct* self, void** arInvItem)
{
    void* p = *arInvItem;
    if (p != nullptr) {
        uint8_t value = *(reinterpret_cast<uint8_t*>(p) + 0x1A);
        if (value == *self->unk00) {
            BSTArray_unsigned_int_BSScrapArrayAllocator_Add(reinterpret_cast<void*>(self->unk08), reinterpret_cast<void*>(self->unk10));
        }
    }
    ++*reinterpret_cast<uint32_t*>(self->unk10);
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_e1a4d50e_operator_call

// @f4 0x140fda060  game/ai/combat/Projectile.cpp:2168
namespace ns_Projectile_lambda_f0055337_operator_call {
struct EnchantmentItem;
struct Object2;
struct Object3;
struct Actor;
struct MagicCaster;

struct EnchantmentItem
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual int vf105();
    virtual void vf106();
    virtual int vf107();
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    Actor* m0; // +0x0
};

struct Actor
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual MagicCaster* vf124(int);
};

struct MagicCaster
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int, void*, float, unsigned char, float, __int64);
};


int Projectile_lambda_f0055337_operator_call(Object2* apArg1, EnchantmentItem* apEnch)
{
    if (apEnch != 0)
    {
        int result = apEnch->vf105();
        if (result == 1)
        {
            int result2 = apEnch->vf107();
            if (result2 == 1)
            {
                MagicCaster* result3 = apArg1->m0->m0->vf124(3);
                result3->vf2(apEnch, 0, apArg1->m0->m0, 1.0f, 0, 0.0f, 0);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_f0055337_operator_call

// @f4 0x140fda120  game/ai/combat/Projectile.cpp:3014
namespace ns_Projectile_lambda_00d81bc3_operator_call {
// Callee from the shared symbol map; result is unused by this function.
void TESObjectREFR_QuickRelease_MagicItem(void* a, void* b, void* c, int d);

// Stand-in vtable layout for the object passed as the second argument.
// Unknown slots are declared by name at their byte offsets.  src: vtable offsets
struct ObjectVTable {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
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
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    void* unk300;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    int (*fn348)(void*);   // 0x348
    void* unk350;          // 0x350
    int (*fn358)(void*);   // 0x358
};

struct Object {
    ObjectVTable* vtable;  // 0x0
};

struct Pair {
    void** first;   // 0x0, dereferenced for the call
    void** second;  // 0x8, dereferenced for the call
};

// Returns 1 when the object satisfies both virtual checks.
int Projectile_lambda_00d81bc3_operator_call(Pair* self, Object* apEnch)
{
    if (apEnch != 0) {
        if (apEnch->vtable->fn348(apEnch) == 1) {
            if (apEnch->vtable->fn358(apEnch) == 1) {
                TESObjectREFR_QuickRelease_MagicItem(*self->first, apEnch, *self->second, 0);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_00d81bc3_operator_call

// @f4 0x140fda190  game/ai/combat/Projectile.cpp:3175
namespace ns_NodeHasGeometry {
void BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(void* apThis, bool** appResult);

bool NodeHasGeometry(void* apObject)
{
	bool res = false;
	bool* pResult = &res;
	BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(apObject, &pResult);
	return res;
}
}   // namespace ns_NodeHasGeometry

// @f4 0x140fda240  game/ai/combat/Projectile.cpp:3382
namespace ns_Projectile_lambda_cbc23d4a_operator_call {
class NiAVObject;
class BGSDecalGroup;

class NiAVObject {
public:
    virtual ~NiAVObject() throw();
    virtual void DeleteThis() throw();
    volatile long lRefCount;
};

class IntrusiveObjectPtr {
public:
    IntrusiveObjectPtr& operator=(NiAVObject* apObject) throw();
    void Reset() throw()
    {
        NiAVObject* pOld = m_pObject;
        if (pOld) {
            m_pObject = 0;
            if (_InterlockedDecrement(&pOld->lRefCount) == 0)
                pOld->DeleteThis();
        }
    }
    NiAVObject* m_pObject;
};

class DECAL_CREATION_DATA {
public:
    uint8_t pad00[0x68];
    IntrusiveObjectPtr spNode;
    uint8_t pad70[0xe0 - 0x70];
    bool bFlag;
};

class BGSDecalManager {
public:
    void AddDecal(DECAL_CREATION_DATA& arData, bool abFlag, BGSDecalGroup* apGroup) throw();
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apNode) throw();
    bool IsBodyStatic() const throw();
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

struct GeometryProbe {
    bool* pFound;
};

void BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(NiAVObject* apNode, GeometryProbe& arProbe) throw();

struct DecalLambda {
    bhkNPCollisionObject** ppCollision;
    NiAVObject** ppRoot;
    bool* pbRootHasGeometry;
    bool* pbKeepStatic;
    bool* pbDoneDynamic;
    DECAL_CREATION_DATA* pData;
    bool* pbFlag;
    BGSDecalGroup** ppGroup;
    bool* pbDoneStatic;
};

// src: PC_PDB_2019 0x140fda240
int Projectile_lambda_cbc23d4a_operator_call(DecalLambda* self, NiAVObject* apNode) throw()
{
    int iResult = 0;
    bool bDynamic = false;
    *self->ppCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apNode);
    if (*self->ppCollision) {
        bool bHasGeometry;
        if (apNode == *self->ppRoot) {
            bHasGeometry = *self->pbRootHasGeometry;
        } else {
            bool bFound = false;
            GeometryProbe kProbe;
            kProbe.pFound = &bFound;
            BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(apNode, kProbe);
            bHasGeometry = bFound;
        }

        if (bHasGeometry) {
            if ((*self->ppCollision)->IsBodyStatic() && !*self->pbKeepStatic)
                bDynamic = false;
            else
                bDynamic = true;

            if (!*self->pbDoneDynamic && bDynamic) {
                self->pData->spNode = apNode;
                self->pData->bFlag = true;
                BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
                *self->pbDoneDynamic = true;
            } else if (!*self->pbDoneStatic && !bDynamic) {
                *self->pbDoneStatic = true;
                self->pData->spNode.Reset();
                self->pData->bFlag = false;
                BSTSingletonSDMBase_pinstanceS_BGSDecalManager->AddDecal(*self->pData, *self->pbFlag, (BGSDecalGroup*)*self->ppGroup);
            }
        } else {
            iResult = 2;
        }

        if (*self->pbDoneStatic && *self->pbDoneDynamic)
            iResult = 1;
        else if (*self->pbDoneDynamic) {
            bool bDoneDynamic = *self->pbDoneDynamic;
            if (bDoneDynamic && bDynamic)
                iResult = 2;
        }
    }
    return iResult;
}
}   // namespace ns_Projectile_lambda_cbc23d4a_operator_call

// @f4 0x140fda970  game/ai/combat/Projectile.cpp:5055
namespace ns_Projectile_lambda_198dabe5_operator_call {
struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    void* unk00;
    uint16_t* unk08;
    RefCounted** unk10;
};

extern "C" uint32_t Projectile_lambda_198dabe5_operator_call(Cls* self, RefCounted* apColObj)
{
    uint16_t* counter = self->unk08;
    void* head = self->unk00;
    uint16_t val = *counter;
    if (*reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(head) + 0x56) == val) {
        RefCounted** slot = self->unk10;
        RefCounted* old = *slot;
        if (old != apColObj) {
            if (apColObj != nullptr) {
                _InterlockedIncrement(&apColObj->refCount);
            }
            *slot = apColObj;
            if (old != nullptr) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(old);
                    reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(old);
                }
            }
        }
    }
    ++*self->unk08;
    return BSVisit::Continue;
}
}   // namespace ns_Projectile_lambda_198dabe5_operator_call

// @f4 0x140fdaa20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Projectile_lambda_123b9b57_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool Projectile_lambda_123b9b57_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_Projectile_lambda_123b9b57_operator_call

// @f4 0x140fdaaa0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool Projectile_lambda_1960066f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140fdab20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Projectile_lambda_802bcb61_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool Projectile_lambda_802bcb61_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_Projectile_lambda_802bcb61_operator_call

// @f4 0x140fdabb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Projectile_lambda_52b130d0_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Projectile_lambda_52b130d0_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Projectile_lambda_52b130d0_operator_call

// @f4 0x140fdac00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Projectile_lambda_52b130d0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Projectile_lambda_52b130d0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Projectile_lambda_52b130d0_helper_func_cdecl

// @f4 0x140fdac80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Projectile_lambda_f4504bd4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Projectile_lambda_f4504bd4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Projectile_lambda_f4504bd4_operator_call

// @f4 0x140fdaca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Projectile_lambda_f4504bd4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool Projectile_lambda_f4504bd4_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Projectile_lambda_f4504bd4_helper_func_cdecl

// @f4 0x140fdacf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Projectile_lambda_3c86ea2e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Projectile_lambda_3c86ea2e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Projectile_lambda_3c86ea2e_operator_call

// @f4 0x140fdad40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Projectile_lambda_3c86ea2e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Projectile_lambda_3c86ea2e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Projectile_lambda_3c86ea2e_helper_func_cdecl

// @f4 0x140fdae00  game/ai/AIProcess.h:1441
namespace ns_Projectile_lambda_cf24051f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int Projectile_lambda_cf24051f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_cf24051f_operator_call

// @f4 0x140fdae40  game/ai/AIProcess.h:1453
namespace ns_Projectile_lambda_f60ee4b5_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Projectile_lambda_f60ee4b5_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_f60ee4b5_operator_call

// @f4 0x140fdae80  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_Projectile_lambda_b4aa06fd_operator_call {
void BSTArray_unsigned_int_BSScrapArrayAllocator_Add(void* list, uint32_t* index);

// The part of a form this visitor reads.
struct StackVisitForm {
    uint8_t header[0x1a];
    uint8_t formType;
};

// The part of the stack's extra data this visitor writes.
struct StackVisitCountData {
    uint8_t header[0x20];
    uint32_t count;
};

// An inventory stack: its count and its object.
struct StackVisitEntry {
    uint32_t count;
    StackVisitForm* object;
};

// The object currently being visited and the data that receives its count.
struct StackVisitTarget {
    StackVisitForm* object;
    StackVisitCountData* countData;
};

// What the visitor adds matching objects to.
struct StackVisitOutput {
    uint32_t* formType;
    void* list;
    uint32_t* index;
};

struct StackVisitor {
    StackVisitTarget* target;
    StackVisitOutput* output;
};

// src: reasoned name: per-stack callback that records a stack's object and count and collects objects of one form type
uint32_t StackVisitorVisit(StackVisitor* visitor, StackVisitEntry* apContObj)
{
    if (apContObj) {
        StackVisitTarget* target = visitor->target;
        uint32_t count = apContObj->count;
        target->object = apContObj->object;
        StackVisitCountData* countData = target->countData;
        if (countData) {
            countData->count = count < 1 ? 1 : count;
        }
        StackVisitOutput* output = visitor->output;
        StackVisitForm* object = visitor->target->object;
        if (object && object->formType == *output->formType) {
            BSTArray_unsigned_int_BSScrapArrayAllocator_Add(output->list, output->index);
        }
        ++*output->index;
    }
    return BSContainer::Continue;
}
}   // namespace ns_Projectile_lambda_b4aa06fd_operator_call

// @f4 0x140fdaf30  game/ai/AIProcess.h:1441
namespace ns_Projectile_lambda_05db31bb_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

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

uint32_t Projectile_lambda_05db31bb_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Projectile_lambda_05db31bb_operator_call

// @f4 0x140fdaf60  bscore/BSTArray.inl:629
extern void BSTArray_ConstructItems_WobbleControl(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize40(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x40);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_WobbleControl(fields, index, 1, value);
    }
    return index;
}

// @f4 0x140fdafd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_BSPointerHandle {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(uint32_t* a1, uint64_t* a2);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_BSPointerHandle(void* pThis, uint32_t* aP0) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 8);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != static_cast<uint32_t>(-1)) {
        uint32_t tmp = *aP0;
        uint64_t* elem = *reinterpret_cast<uint64_t**>(pThis) + idx;
        if (elem) {
            *elem = 0;
            BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(&tmp, elem);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_BSPointerHandle

// @f4 0x140fdb710  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_WobbleControl {
struct Elem {
    uint64_t words[8];
};

extern "C" bool Projectile_WobbleControl_Update(Elem* item);

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    Elem* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter {
    Elem* ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140fdb710
void Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    (void)aFunctor;
    Elem* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        bool removeItem = !Projectile_WobbleControl_Update(it);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_WobbleControl

// @f4 0x140fdba20  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPointerHandleSmartPointer_Projectile {
void BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(void* context, void** slot);

struct SlotTable
{
    void** items;
};

void BSTArray_ConstructItems_BSPointerHandleSmartPointer(SlotTable* table, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** slot = &table->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot)
        {
            *slot = 0;
            BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(aP0, slot);
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSPointerHandleSmartPointer_Projectile

// @f4 0x140fdba90  bscore/bstarrayalg.h:197
namespace ns_Find_InventoryKill_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_InventoryKill_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_InventoryKill_Event_ArrayEqualFunctor

// @f4 0x140fdbae0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_InventoryKill_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_InventoryKill_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_InventoryKill_Event

// @f4 0x140fdbb30  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ProjectileBeginUpdateEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140fdbb80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ProjectileBeginUpdateEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ProjectileBeginUpdateEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ProjectileBeginUpdateEvent

// @f4 0x140fdbbd0  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandleSmartPointer_Projectile {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_BSPointerHandleSmartPointer_Projectile(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_BSPointerHandleSmartPointer_Projectile

// @f4 0x140fdbc20  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt20Stride60FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 24 + 8] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x140fdbc70  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3 {
// addr: 0x140fdbc70
// src: public symbol name, PC_PDB_2019 0x140fdbc70
// BSTArray of enchantments, ForEach with the lambda that releases every
// enchantment of the matching casting type and delivery on the reference.

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class MagicItem;
class TESBoundObject;

class TESObjectREFR
{
public:
    void TESObjectREFR_QuickRelease_MagicItem(MagicItem* apItem, TESObjectREFR* apOther, TESBoundObject* apBound);
};

class EnchantmentItem
{
public:
    virtual void Unk_000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void Unk_005(); virtual void Unk_006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void Unk_032(); virtual void Unk_033();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void IsBoundAnimObject(); virtual void GetWaterType();
    virtual void IsAutoCalc(); virtual void SetAutoCalc(); virtual void Unk_04E(); virtual void UnClone3D();
    virtual void IsMarker(); virtual void IsOcclusionMarker(); virtual void Unk_052(); virtual void IncRef();
    virtual void DecRef(); virtual void LoadGraphics(); virtual void CreateInstanceData(); virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible(); virtual void SetAttachedMarkersVisible(); virtual void QSupportsCountPerInstance(); virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType(); virtual void GetSoundForTag(); virtual void Unk_05E(); virtual void Unk_05F();
    virtual void GetActivateText(); virtual void CalculateDoFavor(); virtual void HandleRemoveItemFromContainer(); virtual void OnRemove3D();
    virtual void OnCheckModels(); virtual void OnCopyReference(); virtual void OnFinishScale(); virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int GetCastingType() const;
    virtual void SetDelivery();
    virtual int GetDelivery() const;
};

struct QuickReleaseLambda
{
    TESObjectREFR** m_ppRef;
    TESObjectREFR** m_ppOther;

    BSContainer::ForEachResult operator()(EnchantmentItem* apItem) const
    {
        if (apItem && apItem->GetCastingType() == 1 && apItem->GetDelivery() == 1)
            (*m_ppRef)->TESObjectREFR_QuickRelease_MagicItem((MagicItem*)apItem, *m_ppOther, 0);
        return BSContainer::kContinue;
    }
};

struct EnchantmentIterator
{
    EnchantmentItem** m_pCurrent;

    EnchantmentIterator(EnchantmentItem** apCurrent) : m_pCurrent(apCurrent) {}
    bool operator!=(const EnchantmentIterator& arOther) const { return m_pCurrent != arOther.m_pCurrent; }
    EnchantmentIterator& operator++() { ++m_pCurrent; return *this; }
    EnchantmentItem*& operator*() const { return *m_pCurrent; }
};

struct EnchantmentArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EnchantmentIterator begin() const
    {
        EnchantmentItem** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem**)allocator.data;
        return EnchantmentIterator(pResult);
    }

    EnchantmentIterator end() const
    {
        EnchantmentItem** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem**)allocator.data + base.size;
        return EnchantmentIterator(pResult);
    }

    BSContainer::ForEachResult BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(const QuickReleaseLambda& arFunctor) const;
};

BSContainer::ForEachResult EnchantmentArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(const QuickReleaseLambda& functor) const
{
    EnchantmentIterator kIter = begin();
    EnchantmentIterator kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (functor(*kIter) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3

// @f4 0x140fdbd10  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESBoundObject;

// The base of every form.  src: RTTI (TESForm), modding community (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An item of an inventory.  src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
struct Unknown_InventoryItem {
    TESForm* pObject;
    void* pStackData;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray<uint32_t>.
struct Unknown_IndexArray {
    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            uint32_t* slot = static_cast<uint32_t*>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The lambda's captures, all by reference: the form type looked for, the indices found and the running index.
struct Unknown_Lambda {
    const uint32_t* formType;
    Unknown_IndexArray* indices;
    uint32_t* index;
};

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140fdbd10
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator<Unknown_InventoryItem> begin()
    {
        Unknown_InventoryItem* first = nullptr;
        if (size) {
            first = static_cast<Unknown_InventoryItem*>(data);
        }
        return Unknown_Iterator<Unknown_InventoryItem>(first);
    }
    Unknown_Iterator<Unknown_InventoryItem> end()
    {
        Unknown_InventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_InventoryItem*>(data) + size;
        }
        return Unknown_Iterator<Unknown_InventoryItem>(last);
    }

    // BSTArray<BGSInventoryItem>::ForEach<lambda>  src: PC_PDB_2019 0x140fdbd10
    Unknown_Result BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(const Unknown_Lambda& functor);
};

// Collects the index of every item whose form has the type looked for.
Unknown_Result Unknown_Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(const Unknown_Lambda& functor)
{
    for (auto& item : *this) {
        if (item.pObject && item.pObject->formType == *functor.formType) {
            functor.indices->Add(*functor.index);
        }
        ++*functor.index;
    }
    return kContinue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e

// @f4 0x140fdbdf0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_e1a4d50e {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_e1a4d50e(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_e1a4d50e(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e1a4d50e

// @f4 0x140fdbe40  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337 {
struct Item;
struct Context;

uint32_t Projectile_lambda_f0055337_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = Projectile_lambda_f0055337_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337

// @f4 0x140fdbeb0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_b4aa06fd {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A form; its type sits at 0x1a.  src: PC_PDB_2019 (TESForm layout)
class TESFileArray;
class TESForm {
public:
    void* vtable;
    TESFileArray* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSScrapArray of indices.
struct Unknown_Indices {
    void Add(const uint32_t& value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(value);
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The data shared by a stack of items.  src: PC_PDB_2019 (BGSInventoryItem::Stack layout)
struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    void* spNextStack;
    void* spExtra;
    uint32_t uiCount;
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    Stack* pStackData;
};

// One entry of a container.  src: PC_PDB_2019 (ContainerObject layout)
class ContainerItemExtra;
class ContainerObject {
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// What the inner visit captures: the form type looked for, the array collecting the indices and the running index.
struct Unknown_Match {
    const uint32_t& formType;
    Unknown_Indices& indices;
    uint32_t& index;
};

// Records the index of the item when its object has the form type; counts the item either way.
inline void Visit(const BGSInventoryItem& item, Unknown_Match& match)
{
    if (item.pObject && item.pObject->cFormType == match.formType) {
        match.indices.Add(match.index);
    }
    ++match.index;
}

// What the visit captures: the item to fill and the inner visit.
struct Unknown_Visit {
    BGSInventoryItem& item;
    Unknown_Match& match;
};

// The objects of a container.  src: PC_PDB_2019 (TESContainer layout)
class TESContainer {
public:
    BSContainer::ForEachResult ForEachContainerObject(const Unknown_Visit& arFunc);

    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits every container entry: fills the item with the entry's object and count (at least 1) and records the
// index of each entry whose object has the form type.  src: PC_PDB_2019 0x140fdbeb0
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const Unknown_Visit& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            uint32_t count = object->i_count;
            BGSInventoryItem& item = arFunc.item;
            item.pObject = object->pObj;
            if (item.pStackData) {
                if (count < 1) {
                    count = 1;
                }
                item.pStackData->uiCount = count;
            }
            Visit(arFunc.item, arFunc.match);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b4aa06fd

// @f4 0x140fdc030  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_00d81bc3 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern void TESObjectREFR_QuickRelease_MagicItem(uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_00d81bc3(uint64_t apForm,int64_t apExtra,int64_t *apData,uint64_t *arFunc)
{
  int value1;
  int64_t rTDynamicCast;
  int64_t value3;
  int64_t *value4;

  rTDynamicCast = (int64_t)__RTDynamicCast((void *)(apForm), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESEnchantableForm_RTTI_Type_Descriptor), (int)(0));
  if (rTDynamicCast == 0) {
    return;
  }
  if (((apData != (int64_t *)0x0) ||
      ((apExtra != 0 && (apData = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(apExtra)), apData != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*apData + 0x38)))((uint64_t)(apData)), value3 != 0)) {
    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3((uint64_t)(value3), (uint64_t)(arFunc));
  }
  value4 = *(int64_t **)(rTDynamicCast + 8);
  if (value4 == (int64_t *)0x0) {
    if (apExtra == 0) {
      return;
    }
    value4 = (int64_t *)ExtraDataList_GetEnchantment((uint64_t)(apExtra));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 1) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 1)) {
    TESObjectREFR_QuickRelease_MagicItem((uint64_t)(*(uint64_t *)*arFunc), (uint64_t)(value4), (uint64_t)(*(uint64_t *)arFunc[1]), (uint64_t)(0));
  }
  return;
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_00d81bc3

// @f4 0x140fdc120  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_f0055337 {
struct TBO_InstanceData {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct ExtraDataList {};

TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* owner);
void* ExtraDataList_GetEnchantment(ExtraDataList* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337(void* target, Output* output);
void Projectile_lambda_f0055337_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_f0055337(TESForm* apForm, ExtraDataList* apExtra, TBO_InstanceData* apData, Output* arFunc)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(apForm);
    if (enchantable) {
        if (!apData && apExtra) {
            apData = ExtraDataList_GetInstanceData(apExtra);
        }
        if (apData) {
            void* target = apData->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337(target, arFunc);
            }
        }
        void* value = enchantable->field_08;
        if (!value && apExtra) {
            value = ExtraDataList_GetEnchantment(apExtra);
        }
        Projectile_lambda_f0055337_operator_call(arFunc, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_f0055337

// @f4 0x140fdc1d0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker
{
    ReadLocker(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct Table
{
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(void* item) throw(); // adds the item
};

struct BGSInventoryList
{
    uint8_t                   unk00[0x58];
    Table           DataA; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock RWLock;  // 0x78
};

// A queued request for an actor without a process.
struct Request
{
    void* source; // 0x00
    void* item;   // 0x08
};

struct Queue
{
    void TESContainer_ForEachContainerObject_lambda_b4aa06fd(Request* request); // queues the request
};

Queue* TESObjectREFR_HasContainer(); // the queue, if it exists
void*            BGSInventoryItem_GetScratchItem(); // the current source

struct Actor
{
    void TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e(void* item, bool immediateOnly);

    uint8_t            unk00[0xF8];
    BGSInventoryList* process; // 0xF8
};

// Adds the item to the actor's process, or queues it when the actor has none (unless only immediate adds are wanted).
void Actor::TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e(void* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* p = process;
    if (p)
    {
        ReadLocker locker(&p->RWLock);
        p->DataA.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(arFunctor);
        return;
    }
    if (!abSkipIfOriginalContainer)
    {
        Queue* queue = TESObjectREFR_HasContainer();
        if (queue)
        {
            Request request;
            request.source = BGSInventoryItem_GetScratchItem();
            request.item = arFunctor;
            queue->TESContainer_ForEachContainerObject_lambda_b4aa06fd(&request);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e

// @f4 0x140fdc2b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_InventoryKill_Event_ArrayEqualFunctor {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_InventoryKill(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_InventoryKill_Event_ArrayEqualFunctor

// @f4 0x140fdc310  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_InventoryKill_Event {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInventoryKill_EventPtrArray& arArray, BSTEventSinkInventoryKill_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryKill_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_InventoryKill_Event

// @f4 0x140fdc370  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ProjectileBeginUpdateEvent_ArrayEqualFunctor {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTEventSink<ProjectileBeginUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkProjectileBeginUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkProjectileBeginUpdateEvent* a, const BSTEventSinkProjectileBeginUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& arArray, BSTEventSinkProjectileBeginUpdateEvent*& arValue, BSTEventSinkProjectileBeginUpdateEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ProjectileBeginUpdateEvent_ArrayEqualFunctor

// @f4 0x140fdc3d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ProjectileBeginUpdateEvent {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& arArray, BSTEventSinkProjectileBeginUpdateEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ProjectileBeginUpdateEvent

// @f4 0x140fdc430  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_ArrayEqualFunctor {
// Private type for IsInArray_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_ArrayEqualFunctor (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    int found = -1;

    for (unsigned int i = 0; i < arArray->count; ++i) {
        if (found != -1) {
            break;
        }
        if (arArray->items[i] == *arValue) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_ArrayEqualFunctor

// @f4 0x140fdc490  bscore/bstarrayalg.h:310
struct SceneObject;

struct ObjectArray
{
    SceneObject** objects;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

bool IsInArray_Projectile(const ObjectArray* array, SceneObject* const& object)
{
    const uint32_t count = array->count;
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (array->objects[index] == object)
            found = index;
    }
    return found != uint32_t(-1);
}

// @f4 0x140fdc4f0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSExplosion {
// src: RTTI
class BGSExplosion : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSExplosion; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSExplosion(Reader* reader, BGSExplosion** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSExplosion

// @f4 0x140fdc550  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMaterialType {
// src: RTTI
class BGSMaterialType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMaterialType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSMaterialType(Reader* reader, BGSMaterialType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSMaterialType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMaterialType

// @f4 0x140fdc5b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe {
struct Node;
struct Leaf;

class NiAVObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf* unk40();
};

struct Node {
    uint8_t field00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor {
    uint8_t* flag;
};

int BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(NiAVObject* apAVObject, Visitor* visitor)
{
    int result = 0;
    if (apAVObject)
    {
        if (apAVObject->unk40() != 0)
        {
            *visitor->flag = 1;
            result = 1;
        }
        else
        {
            Node* node = apAVObject->unk20();
            if (node != 0)
            {
                uint32_t count = node->count;
                uint32_t index = 0;
                while (index < count)
                {
                    if (result == 1)
                        break;
                    NiAVObject* child = node->children[index];
                    result = BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(child, visitor);
                    ++index;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe

// @f4 0x140fdc670  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Projectile_lambda_198dabe5_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Projectile_lambda_198dabe5_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5

// @f4 0x140fdc750  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int Projectile_lambda_3951ba7e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = Projectile_lambda_3951ba7e_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e

// @f4 0x140fdc830  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_515f4878 {
struct Target { uint8_t pad00[0x28]; void* match; uint8_t pad30[0x24]; uint16_t cur; uint16_t found; };

struct NiNode;
struct NiCollisionObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* Check();

};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    uint8_t pad08[0xf8];
    NiCollisionObject* colObj;
};
struct NiNode : public NiAVObject {
    uint8_t pad108[0x20];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    Target* tgt;
    uint32_t operator()(NiCollisionObject* c) const {
        if (c == tgt->match) {
            tgt->found = tgt->cur;
        }
        ++tgt->cur;
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140fdc830
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        NiCollisionObject* col = apAVObject->colObj;
        if (col && col->Check()) {
            res = visitor(col);
        }
        NiNode* node = apAVObject->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject* child = node->children[i];
                res = Traverse(child, visitor);
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_515f4878

// @f4 0x140fdc900  bsmain/bsnodevisitation.h:92
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a {
// BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a: walks a scene graph depth first. Each node is handed to Projectile_lambda_cbc23d4a_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t Projectile_lambda_cbc23d4a_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a(NiAVObject* ap3D, Visitor* visitor)
{
    uint32_t result = 0;
    if (ap3D)
    {
        NiNode* node = ap3D->IsNode();
        if (node)
        {
            result = Projectile_lambda_cbc23d4a_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a

// @f4 0x140fdc9c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Projectile {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_Projectile(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_Projectile(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_Projectile(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Projectile

// @f4 0x140fdcb40  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140fdcb60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ProjectileBeginUpdateEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ProjectileBeginUpdateEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ProjectileBeginUpdateEvent

// @f4 0x140fdcb80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPointerHandleSmartPointer_Projectile {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSPointerHandleSmartPointer_Projectile(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSPointerHandleSmartPointer_Projectile

// @f4 0x140fdcba0  bscore/BSTArray.inl:43
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_ctor

// @f4 0x140fdcbc0  bscore/BSTArray.inl:43
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_ctor

// @f4 0x140fdcc80  bscore/bstevent.h:126
namespace ns_BSTEventSource_InventoryKill_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCC80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCC80();
};

// Starts unlocked with empty lists.
LockedLists140FDCC80::LockedLists140FDCC80() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_ctor

// @f4 0x140fdccf0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCCF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCCF0();
};

// Starts unlocked with empty lists.
LockedLists140FDCCF0::LockedLists140FDCCF0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_ctor

// @f4 0x140fdcee0  Havok/physics/physics/collide/query/hknpCollisionQuery.inl:224
namespace ns_hknpShapeCastQuery_ctor_hknpBody {
struct hknpShape;

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

class hknpBody
{
public:
    hkTransformf m_transform;               // 00
    uint32_t m_flags;                       // 40
    uint32_t m_collisionFilterInfo;         // 44
    const hknpShape* m_shape;               // 48
    uint64_t m_aabbLow;                     // 50 (hkAabb16, first half)
    uint64_t m_aabbHigh;                    // 58 (hkAabb16, second half)
    uint32_t m_id;                          // 60
    uint32_t m_nextAttachedBodyId;          // 64
    uint32_t m_motionId;                    // 68
    uint32_t m_broadPhaseId;                // 6c
    uint16_t m_materialId;                  // 70
    uint8_t m_qualityId;                    // 72
    uint8_t m_timAngle;                     // 73
    uint16_t m_maxTimDistance;              // 74
    uint16_t m_maxContactDistance;          // 76
    uint32_t m_indexIntoActiveListOrDeactivatedIslandId; // 78
    uint16_t m_radiusOfComCenteredBoundingSphere; // 7c
    uint8_t m_spuFlags;                     // 7e
    uint8_t m_shapeSizeDiv16;               // 7f
    uint64_t m_motionToBodyRotation;        // 80
    uint64_t m_userData;                    // 88
};

class hknpCollisionQuery
{
public:
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        m_materialId = 0xffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;                   // meaning unknown
    uint16_t m_materialId;                  // 08 (guess: filter data, copied from hknpBody)
    uint32_t m_collisionFilterInfo;         // 0c (guess: filter data, copied from hknpBody)
    uint64_t m_userData;                    // 10 (guess: filter data, copied from hknpBody)
    uint8_t ucUnknown18;                    // meaning unknown
    const hknpShape* m_shape;               // 20
    uint64_t uiUnknown28;                   // meaning unknown
};

class hknpShapeCastQuery : public hknpCollisionQuery
{
public:
    hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end);

    hkcdRay m_ray;                          // 30
    float m_accuracy;                       // 60
    float m_startTolerance;                 // 64
    float m_hitTolerance;                   // 68
    const hknpBody* m_body;                 // 70
};

// src: PC_PDB_2019 0x140fdcee0
hknpShapeCastQuery::hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
    m_shape = body.m_shape;
    m_body = &body;
    m_accuracy = 0.001f;
    m_startTolerance = 0.0f;
    m_hitTolerance = 0.0f;

    hkVector4f direction;
    direction.setSub(end, body.m_transform.getTranslation());
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_ray.m_direction = direction;
    m_ray.m_invDirection = inverse;
    m_ray.m_origin = body.m_transform.getTranslation();
}
}   // namespace ns_hknpShapeCastQuery_ctor_hknpBody

// @f4 0x140fdcfd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryKill_EventPtrArray::BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140fdd010  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ProjectileBeginUpdateEvent {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ProjectileBeginUpdateEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::BSTArray_dtor_ProjectileBeginUpdateEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ProjectileBeginUpdateEvent

// @f4 0x140fdd050  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPointerHandleSmartPointer_Projectile {
// src: reasoned name unknown; kept as the placeholder.

// The handle reference count of a projectile.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct Projectile {
    uint8_t unk00[0x20];
    NiRefObject HandleRefs;
};

// A counted reference to a projectile.
struct ProjectilePointer {
    Projectile* pObject;

    ~ProjectilePointer()
    {
        if (pObject)
            pObject->HandleRefs.DecRefCount();
    }
};

void BSTArrayBase_dtor(BSTArrayBase* apArray);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// An array of projectile references.
struct ProjectileArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSPointerHandleSmartPointer_Projectile();
};

// Releases every reference, frees the block and destroys the bases.
void ProjectileArray::BSTArray_dtor_BSPointerHandleSmartPointer_Projectile()
{
    ProjectilePointer* pItems = static_cast<ProjectilePointer*>(data);
    if (pItems) {
        if (size) {
            for (size_t i = size; i; --i, ++pItems)
                pItems->~ProjectilePointer();
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSPointerHandleSmartPointer_Projectile

// @f4 0x140fdd0d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_dtor {
// An intrusively reference-counted object; slot 1 is the deleting virtual.
// src: reasoned name
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    long m_uiRefCount;  // +0x08
};

// One stored element of the array.  src: reasoned name
struct StoredElement {
    intptr_t key;         // +0x00
    char pad08[8];
    NiRefObject* first;    // +0x10
    char pad18[0x10];
    NiRefObject* second;   // +0x28
    char pad30[0x30];
};

// The array that owns the elements.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    uint32_t size;                    // +0x10
    uint32_t pad14;
};

// Destroys the element's payload.  src: reasoned name
extern "C" void bhkCollisionQuery_CancelQuery(StoredElement* element);

// Rewinds the array's element count.  src: BSTArray
extern "C" void BSTArrayBase_dtor(uint32_t* size);

// Destroys the allocator part.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Releases every stored element and frees the array's block.  src: reasoned name
void BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_dtor(ElementArray* self)
{
    if (self->allocator.data != NULL)
    {
        uint32_t count = self->size;
        if (count != 0)
        {
            StoredElement* element = reinterpret_cast<StoredElement*>(
                static_cast<char*>(self->allocator.data) + 0x18);

            size_t remaining = count;
            do
            {
                if (element->key != -1)
                    bhkCollisionQuery_CancelQuery(element);

                NiRefObject* second = element->second;
                if (second != NULL)
                {
                    long refs = _InterlockedDecrement(&second->m_uiRefCount);
                    if (refs == 0)
                        second->DeleteThis();
                }

                NiRefObject* first = element->first;
                if (first != NULL)
                {
                    long refs = _InterlockedDecrement(&first->m_uiRefCount);
                    if (refs == 0)
                        first->DeleteThis();
                }

                element = reinterpret_cast<StoredElement*>(
                    reinterpret_cast<char*>(element) + 0x60);
            } while (--remaining);
        }

        self->allocator.Deallocate();
        self->size = 0;
    }

    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(&self->allocator);
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_dtor

// @f4 0x140fdd170  bscore/BSTArray.inl:155
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor {
struct Projectile_WobbleControl;  // Projectile::WobbleControl
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Projectile_WobbleControlArray::BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_dtor

// @f4 0x140fdd210
namespace ns_BSTEventSource_InventoryKill_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_InventoryKill_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_dtor

// @f4 0x140fdd2b0
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ProjectileBeginUpdateEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_dtor

// @f4 0x140fdd5b0  game/ai/combat/Projectile.cpp:2876
namespace ns_ApplyTypedDamageFunctor_operator_call {
extern "C" float EffectItem_GetMagnitude(void* self);
extern "C" void TESObjectREFR_DamageObject_BGSDamageType(void* self, void* a, float f, int c);

struct Cls {
    uint8_t unk00[0x10];
    void* f10;
};

struct Cls_arg {
    uint8_t unk00[0x10];
    uint8_t* f10;
};

extern "C" int ApplyTypedDamageFunctor_operator_call(Cls* self, Cls_arg* apItem)
{
    if (apItem != nullptr) {
        uint8_t* p = apItem->f10;
        if (*reinterpret_cast<int*>(p + 0xd0) == 0x2d) {
            void* rbx = *reinterpret_cast<void**>(p + 0x78);
            float f = EffectItem_GetMagnitude(apItem);
            TESObjectREFR_DamageObject_BGSDamageType(self->f10, rbx, f, 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ApplyTypedDamageFunctor_operator_call

// @f4 0x140fdd680
namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Projectile {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct Projectile {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    Projectile* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* BSPointerHandleSmartPointer_scalar_deleting_dtor_Projectile(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    Projectile* obj = self->ptr;
    if (obj != nullptr) {
        Projectile* base = reinterpret_cast<Projectile*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_Projectile

// @f4 0x140fdd700
namespace ns_ApplyTypedDamageFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVApplyTypedDamageFunctor@?A0x3b4f66ec@@; in an anonymous namespace in the original)
class ApplyTypedDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~ApplyTypedDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ApplyTypedDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ApplyTypedDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->ApplyTypedDamageFunctor::~ApplyTypedDamageFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_ApplyTypedDamageFunctor_scalar_deleting_dtor

// @f4 0x140fdd750
namespace ns_BSClonePools_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSClonePools_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSClonePools_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSClonePools_dtor(apArg1, apArg2);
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
}   // namespace ns_BSClonePools_scalar_deleting_dtor

// @f4 0x140fdd7b0
namespace ns_HealthDamageFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVHealthDamageFunctor@@)
class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
    virtual ~HealthDamageFunctor() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of HealthDamageFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* HealthDamageFunctor::ScalarDeletingDestructor(unsigned int flags)
{
    this->HealthDamageFunctor::~HealthDamageFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_HealthDamageFunctor_scalar_deleting_dtor

// @f4 0x140fdd800
namespace ns_Projectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Projectile;

void Projectile_dtor(Projectile* object);  // Projectile's destructor

// src: RTTI (slot 0 of Projectile's vtable, .?AVProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(Projectile* object, unsigned int flags)
{
    Projectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_Projectile_scalar_deleting_dtor

// @f4 0x140fdd860  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkInventoryKill_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::Add(BSTEventSinkInventoryKill_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkInventoryKill_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkInventoryKill_Event**>(data)[index]) BSTEventSinkInventoryKill_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Add

// @f4 0x140fdd8c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ProjectileBeginUpdateEvent {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkProjectileBeginUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::Add(BSTEventSinkProjectileBeginUpdateEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(data)[index]) BSTEventSinkProjectileBeginUpdateEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ProjectileBeginUpdateEvent

// @f4 0x140fdd920  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_Projectile {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_Add_Projectile(RefArray* array, RefObject* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = aValue;
            RefObject* object = aValue;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Projectile

// @f4 0x140fdd990  bscore/BSTArray.inl:616
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern void BSTArray_ConstructDefaultItems_Projectile(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultHeapEntryOfSize60(uint8_t* fields) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x8);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x60);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_Projectile(fields, index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_Add

// @f4 0x140fdd9f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InventoryKill {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInventoryKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInventoryKill_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_InventoryKill

// @f4 0x140fdda30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ProjectileBeginUpdateEvent {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkProjectileBeginUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ProjectileBeginUpdateEvent

// @f4 0x140fdda70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSPointerHandleSmartPointer_Projectile {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>, BSTArrayHeapAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPointerHandleSmartPointer_Projectile

// @f4 0x140fddab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_AddUninitialized {
struct Projectile_ImpactData;  // Projectile::ImpactData

// BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>
struct Projectile_ImpactDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_ImpactDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(Projectile::ImpactData) */);
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140fddaf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_AddUninitialized {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Projectile_WobbleControlArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(Projectile::WobbleControl) */);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140fddb30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInventoryKill_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140fddb60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ProjectileBeginUpdateEvent {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ProjectileBeginUpdateEvent

// @f4 0x140fddb90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPointerHandleSmartPointer_Projectile {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, NiRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_Clear_Projectile(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray::BSTArray_Clear_Projectile(bool abFreeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (abFreeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace ns_BSTArray_Clear_BSPointerHandleSmartPointer_Projectile

// @f4 0x140fddc20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Clear {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Projectile_WobbleControlArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Clear

// @f4 0x140fddc50  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_Projectile {
extern "C" const float NiPoint3_ZERO;
extern "C" const float NiPoint3_ZERO_y;
extern "C" const float NiPoint3_ZERO_z;
extern "C" const uint32_t BSUntypedPointerHandle_21_5_hNull;

namespace bst_cdi {
struct Vec3 {
    float x, y, z;
    __forceinline Vec3() : x(NiPoint3_ZERO), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
};
struct HandleVal {
    uint32_t v;
    __forceinline HandleVal() : v(BSUntypedPointerHandle_21_5_hNull) {}
};
struct Elem {
    Vec3 v00;
    Vec3 v0c;
    uint64_t f18;
    HandleVal f20;
    uint32_t f24;
    uint64_t f28;
    uint64_t f30;
    uint32_t f38;
    uint32_t f3c;
    uint64_t f40;
    uint64_t f48;
    uint32_t f50;
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    __forceinline Elem()
        : f18(static_cast<uint64_t>(-1))
        , f20()
        , f28(0)
        , f30(0)
        , f38(0xffffffffu)
        , f3c(0)
        , f40(0)
        , f48(0)
        , f50(0xffffffffu)
        , f54(0)
        , f58(0) {}
};
struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
} // namespace bst_cdi

extern "C" void BSTArray_ConstructDefaultItems_Projectile(bst_cdi::Arr* self, uint32_t aiStartIndex, uint32_t aiCount) {
    using namespace bst_cdi;
    Elem* p = static_cast<Elem*>(self->alloc.data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++p) {
        if (p) {
            ::new (p) Elem();
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_Projectile

// @f4 0x140fddd10  game/ai/combat/Projectile.h:376
namespace ns_Projectile_Manager_ContainsProjectile {
class Projectile;
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }

    // The index of the first element equal to the item, or 0xFFFFFFFF.
    uint32_t Find(void* const& item)
    {
        uint32_t result = 0xFFFFFFFF;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && result == 0xFFFFFFFF; ++i) {
            if ((*this)[i] == item) {
                result = i;
            }
        }
        return result;
    }
};

// Three lists of the same kind of item.
struct Manager {
    bool Projectile_Manager_ContainsProjectile(Projectile* item);

    uint64_t unk00;
    PointerArray first;
    PointerArray second;
    PointerArray third;
};

// Whether the item is in any of the three lists.
bool Manager::Projectile_Manager_ContainsProjectile(Projectile* apProjectile)
{
    return first.Find(apProjectile) != 0xFFFFFFFF || second.Find(apProjectile) != 0xFFFFFFFF || third.Find(apProjectile) != 0xFFFFFFFF;
}
}   // namespace ns_Projectile_Manager_ContainsProjectile

// @f4 0x140fdddc0  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Create {
extern uint8_t BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
void* BSClonePools_ctor(void*);

void* BSTSingletonSDMOpStaticBuffer_BSClonePools_Create(void) {
    return BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Create

// @f4 0x140fdddd0  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Destroy {
void BSClonePools_dtor();

void BSTSingletonSDMOpStaticBuffer_BSClonePools_Destroy(void)
{
    BSClonePools_dtor();
    return;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BSClonePools_Destroy

// @f4 0x140fddde0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_InventoryKill {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_InventoryKill()
{
}
}   // namespace ns_BSTArray_DestructItems_InventoryKill

// @f4 0x140fdddf0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ProjectileBeginUpdateEvent()
{
}

// @f4 0x140fdde00  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_Projectile {
// BSTArray_DestructItems_Projectile: destroys a_count reference pointers starting at a_first (dropping each
// reference).

struct NiRefObject
{
    virtual void Unk_00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct RangeReference
{
    unsigned char pad00[0x20];
    NiRefObject handleRef;
};

struct ReferencePtrArray
{
    void BSTArray_DestructItems_Projectile(unsigned int a_first, unsigned int a_count);

    RangeReference** data;
};

void ReferencePtrArray::BSTArray_DestructItems_Projectile(unsigned int aiStartIndex, unsigned int aiCount)
{
    RangeReference** entry = &data[aiStartIndex];
    for (unsigned int i = 0; i < aiCount; ++i, ++entry) {
        RangeReference* reference = *entry;
        if (reference) {
            NiRefObject* ref = &reference->handleRef;
            if (((_InterlockedExchangeAdd(&ref->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_Projectile

// @f4 0x140fddf50  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSClonePools;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
Singleton* BSClonePools_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSClonePools)
        BSTSingletonSDMBase_pinstanceS_BSClonePools = BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140fddf80  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSClonePools {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BSClonePools;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
Singleton* BSClonePools_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BSClonePools()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSClonePools)
        BSTSingletonSDMBase_pinstanceS_BSClonePools = BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSClonePools

// @f4 0x140fddfb0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSClonePools;

void BSClonePools_dtor(void* object);

// Releases BSTSingletonSDMBase_pinstanceS_BSClonePools through BSClonePools_dtor and clears it.
void BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSClonePools)
    {
        BSClonePools_dtor(BSTSingletonSDMBase_pinstanceS_BSClonePools);
        BSTSingletonSDMBase_pinstanceS_BSClonePools = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSClonePools_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140fddfe0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSClonePools {
extern void* BSTSingletonSDMBase_pinstanceS_BSClonePools;
void BSClonePools_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSClonePools()
{
    if (BSTSingletonSDMBase_pinstanceS_BSClonePools != 0)
    {
        BSClonePools_dtor(BSTSingletonSDMBase_pinstanceS_BSClonePools);
        BSTSingletonSDMBase_pinstanceS_BSClonePools = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSClonePools

// @f4 0x140fde010  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_InventoryKill {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInventoryKill_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkInventoryKill_Event*));
}
}   // namespace ns_BSTArray_MoveItems_InventoryKill

// @f4 0x140fde040  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ProjectileBeginUpdateEvent {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkProjectileBeginUpdateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkProjectileBeginUpdateEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ProjectileBeginUpdateEvent

// @f4 0x140fde070  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSPointerHandleSmartPointer {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>, BSTArrayHeapAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceProjectileHandleManagerArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile,HandleManager>>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSPointerHandleSmartPointer

// @f4 0x140fde0a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_MoveItems {
struct Projectile_WobbleControl;  // Projectile::WobbleControl

// BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>
struct Projectile_WobbleControlArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Projectile_WobbleControlArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 64  /* sizeof(Projectile::WobbleControl) */);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_MoveItems

// @f4 0x140fde0d0  bscore/bstevent.h:207
namespace ns_BSTEventSource_InventoryKill_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_InventoryKill_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_InventoryKill_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_Notify

// @f4 0x140fde3d0  bscore/bstevent.h:207
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ProjectileBeginUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ProjectileBeginUpdateEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_Notify

// @f4 0x140fde780  bscore/bstevent.h:131
namespace ns_BSTEventSource_InventoryKill_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_RegisterSink

// @f4 0x140fde930  bscore/bstevent.h:131
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_RegisterSink

// @f4 0x140fdeae0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_BSPointerHandleSmartPointer {
struct NiRefObject {
    virtual void V0();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Ref {
    uint8_t unk00[0x20];
    NiRefObject inner;
};

struct Arr {
    Ref** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140fdeae0
void BSTArray_Remove_BSPointerHandleSmartPointer(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        Ref** it = arr->data;
        if (it) {
            if (size) {
                size_t i = size;
                do {
                    Ref* p = *it;
                    if (p) {
                        NiRefObject* r = &p->inner;
                        if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                            r->DeleteThis();
                        }
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Ref** it = arr->data + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            Ref* p = *it;
            if (p) {
                NiRefObject* r = &p->inner;
                if (((_InterlockedExchangeAdd(&r->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                    r->DeleteThis();
                }
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
    arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, moveCount, sizeof(Ref*));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_BSPointerHandleSmartPointer

// @f4 0x140fdebe0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Remove {
// A dynamic array of 64-byte elements: the heap block followed by the element count.
struct LargeArray : BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

// Removes count elements starting at first, shifting the rest down.
void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Remove(LargeArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == array->base.size)
    {
        if (array->data != 0)
            array->base.size = 0;
    }
    else
    {
        array->base.MoveItems(array->data, aiIndex, aiIndex + aiHowMany,
                              array->base.size - aiIndex - aiHowMany, 0x40);
        array->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_Remove

// @f4 0x140fdec40  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_BSPointerHandleSmartPointer {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_Remove_BSPointerHandleSmartPointer(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveAt_BSPointerHandleSmartPointer(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveAt_BSPointerHandleSmartPointer(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove_BSPointerHandleSmartPointer(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveAt_BSPointerHandleSmartPointer

// @f4 0x140fdecb0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveAt {
namespace Projectile {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class WobbleControl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
}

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
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140fdecb0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<Projectile::WobbleControl> BSTArray<Projectile::WobbleControl, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<Projectile::WobbleControl>);
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140fded50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_InventoryKill {
void BSTArray_RemoveFast_InventoryKill(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_InventoryKill

// @f4 0x140fdedb0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ProjectileBeginUpdateEvent {
void BSTArray_RemoveFast_ProjectileBeginUpdateEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ProjectileBeginUpdateEvent

// @f4 0x140fdee10  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_Projectile {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_uint(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_Projectile(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_Projectile(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_uint(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_Projectile

// @f4 0x140fdee80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_uint {
// BSTArray_RemoveFast_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_uint: removes a run of counted reference pointers from an array without keeping the order: each pointer
// in the run is destroyed (releasing its reference), the gap is filled from the end of the array (as many elements
// as the run has, or the tail after it when that is shorter), and the size drops by the run's length. References keep
// their BSHandleRefObject part at +0x20 (CommonLibF4 TESObjectREFRs.h: the count in the low 10 bits). The array uses
// include/BSTArray.h; the pointer and the reference are private stand-ins in own words.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

// A pointer that holds one reference to a reference object.
class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

struct ReferencePointerArray
{
    void BSTArray_RemoveFast_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_uint(uint32_t index, uint32_t count);

    ReferencePointer* data() { return static_cast<ReferencePointer*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ReferencePointerArray::BSTArray_RemoveFast_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = base.size - aiIndex - aiHowMany;
    uint32_t moveCount = tail < aiHowMany ? tail : aiHowMany;
    ReferencePointer* elements = data() + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i)
        elements[i].~ReferencePointer();
    base.MoveItems(allocator.data, aiIndex, base.size - moveCount, moveCount, sizeof(ReferencePointer));
    base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_Projectile_HandleManager_uint

// @f4 0x140fdef40  bscore/BSTArray.inl:1121
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
typedef std::aligned_storage<0x40, 8>::type ArrayEntry;

struct ArrayIterator {
    ArrayEntry* entry;

    explicit ArrayIterator(ArrayEntry* value) : entry(value) {}
    ArrayIterator(const ArrayIterator& other) : entry(other.entry) {}
};

struct EntryArray {
    ArrayEntry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t IndexOf(ArrayIterator position)
    {
        return static_cast<uint32_t>(position.entry - entries);
    }

    ArrayIterator BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const ArrayIterator& position);
};

void BSTArrayBase_MoveItems(uint32_t* count, ArrayEntry* entries, uint32_t destination,
    uint32_t source, uint32_t moveCount, uint32_t elementSize);

ArrayIterator EntryArray::BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(const ArrayIterator& aWhere)
{
    const uint32_t index = IndexOf(aWhere);
    const uint32_t removed = 1;
    const uint32_t trailingCount = count - index - removed;
    const uint32_t moveCount = trailingCount < removed ? trailingCount : removed;
    BSTArrayBase_MoveItems(&count, entries, index, count - moveCount, moveCount, sizeof(ArrayEntry));
    if (!--count)
        return ArrayIterator(0);
    return ArrayIterator(entries + index);
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140fdefd0  bscore/BSTArray.inl:1146
void BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 64);
    array->elements.size -= count;
}

// @f4 0x140fdf040  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSPointerHandleSmartPointer {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSPointerHandleSmartPointer(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSPointerHandleSmartPointer(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSPointerHandleSmartPointer

// @f4 0x140fdf0f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize {
// A collision query result handle; -1 means "no query".  // src: CommonLibF4
struct bhkCollisionQueryResultHandle
{
    unsigned __int64 data;  // 0x00
};

// An object held by a refcounted pointer: vtable, refcount at 0x08.  // src: CommonLibF4
class NiRefObject
{
public:
    virtual void Unk00();       // 0x00
    virtual void DeleteThis();  // 0x08, frees the object once the last reference is gone

    long m_uiRefCount;              // 0x08
};

// BSTArray<T, Allocator>: the allocator's block, then the element count.  // src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);
};

namespace Projectile
{
    // One impact recorded by a projectile.  // src: CommonLibF4
    struct ImpactData
    {
        float location[3];                               // 0x00
        float normal[3];                                 // 0x0C
        bhkCollisionQueryResultHandle impactDecalQuery;  // 0x18
        unsigned int collidee;                           // 0x20
        NiRefObject* collisionObject;                   // 0x28
        void* materialType;                              // 0x30
        int damageLimb;                                  // 0x38
        int collisionLayer;                              // 0x3C
        NiRefObject* closestBone;                       // 0x40
        int resultOverride;                              // 0x48
        float decalSize;                                 // 0x4C
        unsigned int collisionShapeKey;                  // 0x50
        short targetWorldObjectCount;                    // 0x54
        short targetWorldObjectIndex;                    // 0x56
        bool processed;                                  // 0x58
        bool spellCast;                                  // 0x59
        bool effectSpawned;                              // 0x5A
        bool backface;                                   // 0x5B
    };
}

// What Projectile::ImpactData releases when it is destroyed, seen from its collision query handle:
// the handle itself, then the two refcounted pointers. One element is 0x60 bytes.
// src: CommonLibF4
struct ImpactDataRelease
{
    bhkCollisionQueryResultHandle impactDecalQuery;  // ImpactData + 0x18
    unsigned int collidee;                           // ImpactData + 0x20
    unsigned int pad0C;                              // ImpactData + 0x24
    NiRefObject* collisionObject;                   // ImpactData + 0x28
    unsigned __int64 pad18[2];                        // ImpactData + 0x30
    NiRefObject* closestBone;                       // ImpactData + 0x40
    unsigned __int64 pad30[6];                        // ImpactData + 0x48
};

// BSTArrayHeapAllocator::Allocate  // src: PC_PDB_2019
extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, unsigned int count, unsigned int itemSize);

// BSTArrayHeapAllocator::Reallocate  // src: PC_PDB_2019
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, unsigned int minCount, unsigned int frontCount,
                              unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PC_PDB_2019
extern "C" void BSTArray_ConstructDefaultItems_Projectile(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>::DestructItems  // src: PC_PDB_2019
extern "C" void BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_DestructItems(BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>* array,
                              unsigned int startIndex, unsigned int count);

// bhkCollisionQuery::CancelQuery  // src: PC_PDB_2019
extern "C" void bhkCollisionQuery_CancelQuery(bhkCollisionQueryResultHandle* handle);

// src: PC_PDB_2019 0x140fdf0f0
template <>
bool BSTArray<Projectile::ImpactData, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    BSTArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                ImpactDataRelease* release = reinterpret_cast<ImpactDataRelease*>(
                    &static_cast<Projectile::ImpactData*>(array->data)->impactDecalQuery);
                __int64 remaining = existingSize;
                do
                {
                    if (release->impactDecalQuery.data != 0xFFFFFFFFFFFFFFFFui64)
                        bhkCollisionQuery_CancelQuery(&release->impactDecalQuery);

                    NiRefObject* closestBone = release->closestBone;
                    if (closestBone != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&closestBone->m_uiRefCount);
                        if (newRefCount == 0)
                            closestBone->DeleteThis();
                    }

                    NiRefObject* collisionObject = release->collisionObject;
                    if (collisionObject != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&collisionObject->m_uiRefCount);
                        if (newRefCount == 0)
                            collisionObject->DeleteThis();
                    }

                    ++release;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = BSTArrayHeapAllocator_Allocate(array, aiNewSize, capacity + 0x60);
                else
                    allocated = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, current, 0, 0, 0x60);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                BSTArray_ConstructDefaultItems_Projectile(array, current, aiNewSize - current);
            }
            else if (aiNewSize < current)
            {
                BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_DestructItems(array, aiNewSize, current - aiNewSize);
            }
            else
            {
                BSTArray_ConstructDefaultItems_Projectile(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_SetSize

// @f4 0x140fdf230  bscore/bstevent.h:166
namespace ns_BSTEventSource_InventoryKill_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_InventoryKill(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_InventoryKill_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_InventoryKill(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_UnregisterSink

// @f4 0x140fdf3d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ProjectileBeginUpdateEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_ProjectileBeginUpdateEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_UnregisterSink

// @f4 0x142ab5b80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile

// @f4 0x142ab5bb0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Projectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab5bc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile

// @f4 0x142ab5bd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile

// @f4 0x142ab5be0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile

// @f4 0x142ab5bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile

// @f4 0x142ab5c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile

// @f4 0x142ab5c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile

// @f4 0x142ab5d70  game/ai/combat/Projectile.cpp:165
void atexit_atonexit(void (*)());
void atexit_Projectile_spAtLargeCachedShapeS();

void init_Projectile_spAtLargeCachedShapeS()
{
    atexit_atonexit(atexit_Projectile_spAtLargeCachedShapeS);
}

// @f4 0x142ab5d80  game/ai/combat/Projectile.cpp:162
namespace ns_init_Projectile_spPreCachedShape1S {
void atexit_atonexit(void (*)());
void atexit_Projectile_spPreCachedShape1S();

void init_Projectile_spPreCachedShape1S()
{
    atexit_atonexit(atexit_Projectile_spPreCachedShape1S);
}
}   // namespace ns_init_Projectile_spPreCachedShape1S

// @f4 0x142ab5d90  game/ai/combat/Projectile.cpp:163
namespace ns_init_Projectile_spPreCachedShape2S {
void atexit_atonexit(void (*)());
void atexit_Projectile_spPreCachedShape2S();

void init_Projectile_spPreCachedShape2S()
{
    atexit_atonexit(atexit_Projectile_spPreCachedShape2S);
}
}   // namespace ns_init_Projectile_spPreCachedShape2S

// @f4 0x142ab5da0  game/ai/combat/Projectile.cpp:164
namespace ns_init_Projectile_spPreCachedShape3S {
void atexit_atonexit(void (*)());
void atexit_Projectile_spPreCachedShape3S();

void init_Projectile_spPreCachedShape3S()
{
    atexit_atonexit(atexit_Projectile_spPreCachedShape3S);
}
}   // namespace ns_init_Projectile_spPreCachedShape3S

// @f4 0x142ab5db0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Projectile {
extern float DEG_1_Projectile;
extern float DEG_15_Projectile;

// Derives one global setting from another at startup.
void init_DEG_15_Projectile()
{
    DEG_15_Projectile = DEG_1_Projectile * 15.0f;
}
}   // namespace ns_init_DEG_15_Projectile

// @f4 0x142ab5dd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Projectile {
extern float DEG_TO_RAD_Projectile;
extern float DEG_1_Projectile;

void init_DEG_1_Projectile()
{
    DEG_1_Projectile = DEG_TO_RAD_Projectile;
}
}   // namespace ns_init_DEG_1_Projectile

// @f4 0x142ab5df0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_Projectile {
extern float DEG_1_Projectile;
extern float DEG_360_Projectile;

// Derives one global setting from another at startup.
void init_DEG_360_Projectile()
{
    DEG_360_Projectile = DEG_1_Projectile * 360.0f;
}
}   // namespace ns_init_DEG_360_Projectile

// @f4 0x142ab5e10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Projectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Projectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Projectile, 0);
}

// @f4 0x142ab5e20  game/ai/combat/Projectile.cpp:216
namespace ns_init_ProjectilePowerStr {
class BSFixedString;

extern BSFixedString ProjectilePowerStr;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_ProjectilePowerStr();

// src: The initializer's string literal supplies the name.
void InitializeIProjectilePowerFixedString()
{
    BSFixedString_ctor_char(&ProjectilePowerStr, "iProjectilePower");
    atexit_atonexit(atexit_ProjectilePowerStr);
}
}   // namespace ns_init_ProjectilePowerStr

// @f4 0x142ab5e50  game/ai/combat/Projectile.cpp:217
namespace ns_init_ProjectilePowerStrFloat {
class BSFixedString;

extern BSFixedString ProjectilePowerStrFloat;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_ProjectilePowerStrFloat();

// src: The initializer's string literal supplies the name.
void InitializeFProjectilePowerFixedString()
{
    BSFixedString_ctor_char(&ProjectilePowerStrFloat, "fProjectilePower");
    atexit_atonexit(atexit_ProjectilePowerStrFloat);
}
}   // namespace ns_init_ProjectilePowerStrFloat

// @f4 0x142ab5f40  game/ai/combat/Projectile.cpp:213
namespace ns_init_cImpactDecalMaxResults {
struct RegistrationEntry;

struct Registry
{
    virtual void Reset();
    virtual void Register(const RegistrationEntry* entry);
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_INISettingCollection_pCollection;
extern RegistrationEntry cImpactDecalMaxResults;

void SettingT_INISettingCollection_InitCollection();
void atexit_cImpactDecalMaxResults();
int atexit_atonexit(void (*cleanup)());

struct AllocationContext
{
    int32_t* active;
    int32_t previous;

    void Enter(int32_t selected)
    {
        active = &etMemContextS;
        previous = etMemContextS;
        etMemContextS = selected;
    }

    void Leave()
    {
        *active = previous;
    }
};

void init_cImpactDecalMaxResults()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&cImpactDecalMaxResults);
    context.Leave();
    atexit_atonexit(atexit_cImpactDecalMaxResults);
}
}   // namespace ns_init_cImpactDecalMaxResults

// @f4 0x142ab5fa0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Projectile {
extern float fHk2BSScaleSC_Projectile;
extern float fBS2HkScaleSC_Projectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Projectile()
{
    fBS2HkScaleSC_Projectile = 1.0f / fHk2BSScaleSC_Projectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Projectile

// @f4 0x142ab5fc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Projectile {
extern float DEG_15_Projectile;
extern float fMaxAngleToConsiderForwardC_Projectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Projectile()
{
    fMaxAngleToConsiderForwardC_Projectile = DEG_15_Projectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Projectile

// @f4 0x142ab5fe0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile {
extern float DEG_15_Projectile;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile = DEG_15_Projectile;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Projectile

// @f4 0x142ab61c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Projectile {
extern float DEG_1_Projectile;
extern float fSmallAngleS_Projectile;

void init_Movement_Constants_fSmallAngleS_Projectile()
{
    fSmallAngleS_Projectile = DEG_1_Projectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Projectile

// @f4 0x142ab61e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Projectile {
extern float DEG_1_Projectile;
extern float fSmallAngleSpeedS_Projectile;

void init_Movement_Constants_fSmallAngleSpeedS_Projectile()
{
    fSmallAngleSpeedS_Projectile = DEG_1_Projectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Projectile

// @f4 0x142ab6200  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Projectile {
extern float fBS2HkScaleSC_Projectile;
extern float vBS2HkScaleSC_Projectile;
extern float vBS2HkScaleSC_m128_f32_1_Projectile;
extern float vBS2HkScaleSC_m128_f32_2_Projectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Projectile()
{
    vBS2HkScaleSC_Projectile = fBS2HkScaleSC_Projectile;
    vBS2HkScaleSC_m128_f32_1_Projectile = fBS2HkScaleSC_Projectile;
    vBS2HkScaleSC_m128_f32_2_Projectile = fBS2HkScaleSC_Projectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Projectile

// @f4 0x142ab6230  bshavok/bhkconvert.h:55
extern const float fHk2BSScaleSC_Projectile;
extern float vHk2BSScaleSC_Projectile[3];

// Fills a static three-float vector with the same value in every component.
void init_bhkConvert_vHk2BSScaleSC_Projectile()
{
    vHk2BSScaleSC_Projectile[0] = fHk2BSScaleSC_Projectile;
    vHk2BSScaleSC_Projectile[1] = fHk2BSScaleSC_Projectile;
    vHk2BSScaleSC_Projectile[2] = fHk2BSScaleSC_Projectile;
}

// @f4 0x142be8bb0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Projectile

// @f4 0x142be8c10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Projectile

// @f4 0x142be8c20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Projectile

// @f4 0x142be8c30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Projectile

// @f4 0x142be8c40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Projectile

// @f4 0x142be8c50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Projectile

// @f4 0x142be8c60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Projectile

// @f4 0x142be8c70
namespace ns_atexit_Projectile_fMostCommonRadius1S {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* Projectile_fMostCommonRadius1S;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius1:Combat" (the key of the setting at Projectile_fMostCommonRadius1S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius1_Combat()
{
	Projectile_fMostCommonRadius1S = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius1S));
	Setting_dtor(&Projectile_fMostCommonRadius1S);
}
}   // namespace ns_atexit_Projectile_fMostCommonRadius1S

// @f4 0x142be8cb0
namespace ns_atexit_Projectile_fMostCommonRadius2S {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* Projectile_fMostCommonRadius2S;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius2:Combat" (the key of the setting at Projectile_fMostCommonRadius2S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius2_Combat()
{
	Projectile_fMostCommonRadius2S = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius2S));
	Setting_dtor(&Projectile_fMostCommonRadius2S);
}
}   // namespace ns_atexit_Projectile_fMostCommonRadius2S

// @f4 0x142be8cf0
namespace ns_atexit_Projectile_fMostCommonRadius3S {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* Projectile_fMostCommonRadius3S;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMostCommonProjectileCollisionRadius3:Combat" (the key of the setting at Projectile_fMostCommonRadius3S)
void DestroyINISetting_fMostCommonProjectileCollisionRadius3_Combat()
{
	Projectile_fMostCommonRadius3S = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&Projectile_fMostCommonRadius3S));
	Setting_dtor(&Projectile_fMostCommonRadius3S);
}
}   // namespace ns_atexit_Projectile_fMostCommonRadius3S

// @f4 0x142be8d30
namespace ns_atexit_Projectile_spAtLargeCachedShapeS {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* Projectile_spAtLargeCachedShapeS;

// Releases the reference held at 0x145ad6f30 and clears it.
void atexit_Projectile_spAtLargeCachedShapeS()
{
    if (Projectile_spAtLargeCachedShapeS) {
        Projectile_spAtLargeCachedShapeS->RemoveReference();
    }
    Projectile_spAtLargeCachedShapeS = 0;
}
}   // namespace ns_atexit_Projectile_spAtLargeCachedShapeS

// @f4 0x142be8d90
namespace ns_atexit_Projectile_spPreCachedShape1S {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* Projectile_spPreCachedShape1S;

// Releases the reference held at 0x145ad6f18 and clears it.
void atexit_Projectile_spPreCachedShape1S()
{
    if (Projectile_spPreCachedShape1S) {
        Projectile_spPreCachedShape1S->RemoveReference();
    }
    Projectile_spPreCachedShape1S = 0;
}
}   // namespace ns_atexit_Projectile_spPreCachedShape1S

// @f4 0x142be8df0
namespace ns_atexit_Projectile_spPreCachedShape2S {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* Projectile_spPreCachedShape2S;

// Releases the reference held at 0x145ad6f20 and clears it.
void atexit_Projectile_spPreCachedShape2S()
{
    if (Projectile_spPreCachedShape2S) {
        Projectile_spPreCachedShape2S->RemoveReference();
    }
    Projectile_spPreCachedShape2S = 0;
}
}   // namespace ns_atexit_Projectile_spPreCachedShape2S

// @f4 0x142be8e50
namespace ns_atexit_Projectile_spPreCachedShape3S {
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern hkReferencedObject* Projectile_spPreCachedShape3S;

// Releases the reference held at 0x145ad6f28 and clears it.
void atexit_Projectile_spPreCachedShape3S()
{
    if (Projectile_spPreCachedShape3S) {
        Projectile_spPreCachedShape3S->RemoveReference();
    }
    Projectile_spPreCachedShape3S = 0;
}
}   // namespace ns_atexit_Projectile_spPreCachedShape3S

// @f4 0x142be8eb0
namespace ns_atexit_ProjectilePowerStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ProjectilePowerStr;
void BSFixedString_dtor(void *object);

void atexit_ProjectilePowerStr() { BSFixedString_dtor(&ProjectilePowerStr); }
}   // namespace ns_atexit_ProjectilePowerStr

// @f4 0x142be8ec0
namespace ns_atexit_ProjectilePowerStrFloat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ProjectilePowerStrFloat;
void BSFixedString_dtor(void *object);

void atexit_ProjectilePowerStrFloat() { BSFixedString_dtor(&ProjectilePowerStrFloat); }
}   // namespace ns_atexit_ProjectilePowerStrFloat

// @f4 0x142be8f50
namespace ns_atexit_cImpactDecalMaxResults {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* cImpactDecalMaxResults;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "cImpactDecalMaxResults:Combat" (the key of the setting at cImpactDecalMaxResults)
void DestroyINISetting_cImpactDecalMaxResults_Combat()
{
	cImpactDecalMaxResults = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&cImpactDecalMaxResults));
	Setting_dtor(&cImpactDecalMaxResults);
}
}   // namespace ns_atexit_cImpactDecalMaxResults

// @f4 0x142be8f90
namespace ns_atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_InventoryKill(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Projectile;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Projectile;
extern ElementArray evtSource_pSinksA_pBuffer_Projectile;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_InventoryKill(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Projectile);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Projectile);
    DestroyArray(&evtSource_pSinksA_pBuffer_Projectile);
}
}   // namespace ns_atexit_InventoryKill_anonymous_namespace_QEventSource_evtSource
