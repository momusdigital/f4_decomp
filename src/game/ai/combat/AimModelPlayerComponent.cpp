// Functions of game/ai/combat/AimModelPlayerComponent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include <stdint.h>
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Point3.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefCounted.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "NiPointer.h"
#include "types/PlayerCamera.h"
#include "types/bhkCollisionQueryResultHandle.h"
#include "NiPoint2.h"
#include "enums/BSContainer.h"

// @f4 0x140843ce0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AimModelPlayerComponent_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AimModelPlayerComponent_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AimModelPlayerComponent_lambda_3917b636_operator_call

// @f4 0x140843d30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModelPlayerComponent_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AimModelPlayerComponent_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_AimModelPlayerComponent_lambda_4b841932_operator_call

// @f4 0x140843d80  game/ai/combat/AimModelPlayerComponent.cpp:176
namespace ns_AimModelPlayerComponent_ctor {

// The per-actor aim model a player component owns; its own constructor builds it, so this unit only lays the block
// out.  src: reasoned name (the aim state the component's update walks entry by entry).
struct ActorTargetCollector {
    uint64_t unk00;
    uint64_t Actors_ExtendedBuffer_Core_Buffer;
    uint64_t unk10;
    uint64_t unk18;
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
};

// The aim offsets every component starts with.
extern NiPoint2 NiPoint2_ZERO;

// Builds the aim model that begins at the given address.
void AimModelPlayerComponent_ActorTargetCollector_ctor(ActorTargetCollector* aimModel);

// src: RTTI (class key AimModelPlayerComponent; its vtable holds the destroy, update and offset-add entries)
class AimModelPlayerComponent {
public:
    virtual void Destroy(bool freeMemory);
    virtual void Update(float delta);
    virtual void AddAimOffset(float* offset);

    AimModelPlayerComponent(void* owner);

    void* owner;              // 0x008, the actor that owns this component
    ActorTargetCollector aimModel;    // 0x010
    uint64_t unk90;           // 0x090
    uint64_t unk98;           // 0x098
    uint64_t unkA0;           // 0x0a0
    uint64_t unkA8;           // 0x0a8
    uint64_t unkB0;           // 0x0b0
    uint64_t unkB8;           // 0x0b8
    uint64_t unkC0;           // 0x0c0
    uint64_t unkC8;           // 0x0c8
    uint64_t unkD0;           // 0x0d0
    uint64_t unkD8;           // 0x0d8
    Actor* target;             // 0x0e0, the actor aimed at, released when tracking ends
    NiPoint2 aimOffset;      // 0x0e8, accumulated aim drift
    float aimTime;            // 0x0f0, how long the current target has been tracked
    bool tracking;            // 0x0f4
};

AimModelPlayerComponent::AimModelPlayerComponent(void* owner) : owner(owner)
{
    AimModelPlayerComponent_ActorTargetCollector_ctor(&aimModel);
    target = 0;
    aimOffset = NiPoint2_ZERO;
    aimTime = 0.0f;
    tracking = false;
}
}   // namespace ns_AimModelPlayerComponent_ctor

// @f4 0x1408447b0  game/ai/combat/AimModelPlayerComponent.cpp:350
namespace ns_AimModelPlayerComponent_ApplyAimAdjust {
extern uint64_t NiPoint2_ZERO;

struct AimModelPlayerComponent
{
    char pad00[0xe8];
    float SnapAimAdjustRad_x;
    float SnapAimAdjustRad_y;
};

void AimModelPlayerComponent_ApplyAimAdjust(AimModelPlayerComponent* state, Point3* arRecoilEulerRad)
{
    arRecoilEulerRad->x = arRecoilEulerRad->x + state->SnapAimAdjustRad_x;
    arRecoilEulerRad->y = state->SnapAimAdjustRad_y + arRecoilEulerRad->y;
    *(uint64_t*)&state->SnapAimAdjustRad_x = NiPoint2_ZERO;
}
}   // namespace ns_AimModelPlayerComponent_ApplyAimAdjust

// @f4 0x1408447f0  game/ai/combat/AimModelPlayerComponent.cpp:180
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x10];
    float value;  // 10
};

// src: reasoned name. Compares the two records by their float at +0x10 (1, -1 or 0).
int32_t AimModelPlayerComponent_ActorTargetDistComparator(const Record* first, const Record* second)
{
    float a = first->value;
    float b = second->value;
    int32_t result = 0;
    if (b > a) {
        result = -1;
    }
    if (a > b) {
        result = 1;
    }
    return result;
}

// @f4 0x140844820  game/ai/combat/AimModelPlayerComponent.cpp:76
namespace ns_AimModelPlayerComponent_ActorTargetCollector_ctor {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

uint64_t AimModelPlayerComponent_ActorTargetCollector_ctor(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint32_t*>(self) = 0x80000000u;
    BSTArrayBase_ctor((self + 0x68));
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable);
    localState1.value2 = self;
    BSTArrayBase_InitialReserve(self + 0x68, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(0x18) - 0x14), 0x18);
    const float value6 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(self + 0x70) = value6;
    const float value8 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>(self + 0x74) = value8;
    const float value10 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>(self + 0x78) = value10;
    const float value12 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(self + 0x80) = value12;
    const float value14 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>(self + 0x84) = value14;
    const float value16 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>(self + 0x88) = value16;
    return self;
}
}   // namespace ns_AimModelPlayerComponent_ActorTargetCollector_ctor

// @f4 0x140844ec0  game/ai/AIProcess.h:1380
namespace ns_AimModelPlayerComponent_lambda_b984267f_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t AimModelPlayerComponent_lambda_b984267f_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_AimModelPlayerComponent_lambda_b984267f_operator_call

// @f4 0x140844ef0  game/ai/AIProcess.h:1395
namespace ns_AimModelPlayerComponent_lambda_a700f3b2_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t AimModelPlayerComponent_lambda_a700f3b2_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return BSContainer::Continue;
}
}   // namespace ns_AimModelPlayerComponent_lambda_a700f3b2_operator_call

// @f4 0x140844f10  game/ai/combat/AimModelPlayerComponent.cpp:42

class CameraNode
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();
    volatile long references;
    char unknown0c[0x94];
    float x;                    // 0xa0
    float y;                    // 0xa4
    float z;                    // 0xa8
};

struct ZeroVector
{
    char unknown[0xd0];
    __m128 value;               // 0xd0
};

struct Position
{
    __m128 value;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ZeroVector* pPlayer_2;

bool TESCamera_GetCameraRoot(PlayerCamera*, CameraNode**) throw();

struct NodeRef
{
    NodeRef() throw() : node(0) {}
    ~NodeRef() throw()
    {
        CameraNode* n = node;
        if (n && _InterlockedDecrement(&n->references) == 0)
            n->DeleteThis();
    }
    CameraNode* node;
};

void GetPlayerAimPos(Position* out, void* unused1)
{
    NodeRef ref;
    TESCamera_GetCameraRoot(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &ref.node);
    CameraNode* node = ref.node;
    if (node)
    {
        float* p = (float*)out;
        p[0] = node->x;
        p[1] = node->y;
        p[2] = node->z;
    }
    else
        out->value = pPlayer_2->value;
}

// @f4 0x140845060  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AimModelPlayerComponent_lambda_e5abba99_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AimModelPlayerComponent_lambda_e5abba99_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AimModelPlayerComponent_lambda_e5abba99_operator_call

// @f4 0x1408450e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AimModelPlayerComponent_lambda_eb5dec8d_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AimModelPlayerComponent_lambda_eb5dec8d_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AimModelPlayerComponent_lambda_eb5dec8d_operator_call

// @f4 0x140845190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModelPlayerComponent_lambda_391b65b3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool AimModelPlayerComponent_lambda_391b65b3_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AimModelPlayerComponent_lambda_391b65b3_operator_call

// @f4 0x1408451b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool AimModelPlayerComponent_lambda_391b65b3_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140845200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModelPlayerComponent_lambda_71fb27bf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AimModelPlayerComponent_lambda_71fb27bf_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AimModelPlayerComponent_lambda_71fb27bf_operator_call

// @f4 0x140845250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AimModelPlayerComponent_lambda_71fb27bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AimModelPlayerComponent_lambda_71fb27bf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AimModelPlayerComponent_lambda_71fb27bf_helper_func_cdecl

// @f4 0x140845310  game/ai/AIProcess.h:1441
namespace ns_AimModelPlayerComponent_lambda_2791e64a_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int AimModelPlayerComponent_lambda_2791e64a_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_AimModelPlayerComponent_lambda_2791e64a_operator_call

// @f4 0x140845350  game/ai/AIProcess.h:1453
namespace ns_AimModelPlayerComponent_lambda_d550d0e2_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t AimModelPlayerComponent_lambda_d550d0e2_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return BSContainer::Continue;
}
}   // namespace ns_AimModelPlayerComponent_lambda_d550d0e2_operator_call

// @f4 0x140845390  game/ai/AIProcess.h:1441
namespace ns_AimModelPlayerComponent_lambda_b2197b2a_operator_call {
// Appends one equipped weapon to a BSTArray<EquippedWeapon, BSScrapArrayAllocator>.
extern void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* pArray, const void* pWeapon);

// Form type byte stored at the head of the captured form.  // src: reasoned
struct FormTypeRef {
    unsigned char cFormType; // 0x00
};


// Equipped weapon handed to the filter.  // src: PDB 1.10.155
struct EquippedWeapon {
    TESForm* pObject;        // 0x00
};

// Weapon array held by the item's instance data.  // src: reasoned
struct WeaponArrayHolder {
    void* pWeapons;          // 0x00
};

// Instance-data slot that owns the weapon array holder.  // src: reasoned
struct InstanceDataSlot {
    WeaponArrayHolder* pHolder; // 0x00
};

// State the filter captures: the item's form type byte and its instance data.  // src: reasoned
struct WeaponFilterCapture {
    const FormTypeRef* pFormType;        // 0x00
    const InstanceDataSlot* pInstance;   // 0x08
};

// EquippedItem::FilterWeaponsByType::__l::operator()  // src: reasoned
int AimModelPlayerComponent_lambda_b2197b2a_operator_call(const WeaponFilterCapture* apCapture, const EquippedWeapon* arEquippedItem)
{
    if (arEquippedItem->pObject->cFormType == apCapture->pFormType->cFormType) {
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apCapture->pInstance->pHolder->pWeapons, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_AimModelPlayerComponent_lambda_b2197b2a_operator_call

// @f4 0x140845430  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_AimModelPlayerComponent {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        if (usesInlineStorage) {
            return storage.inlineData;
        }
        return storage.heapData;
    }

private:
    uint32_t capacity : 31;
    uint32_t usesInlineStorage : 1;

    union {
        void* heapData;
        uint8_t inlineData[InlineBytes];
    } storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }

    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

class AimModelPlayerComponent {
public:
    class ActorTarget {
    public:
        uint64_t spActor;
        uint64_t hCollisionQuery;
        float fAimDeviation;
        bool bOcclusionChecked;
        bool bOccluded;
        uint16_t pad16;
    };
};

// src: PC_PDB_2019 0x140845430
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         Functor& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<
    AimModelPlayerComponent::ActorTarget,
    int(const AimModelPlayerComponent::ActorTarget&, const AimModelPlayerComponent::ActorTarget&),
    BSTSmallArrayHeapAllocator<96>,
    AimModelPlayerComponent::ActorTarget>(
    const BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96> >& arArray,
    const AimModelPlayerComponent::ActorTarget& arValue,
    int (&arFunctor)(const AimModelPlayerComponent::ActorTarget&, const AimModelPlayerComponent::ActorTarget&)) {
    uint32_t uiFound = 0xFFFFFFFFu;
    int32_t iLow = 0;
    uint32_t uiSize = arArray.QSize();
    if (uiSize == 0) {
        uiFound = 0;
    } else {
        int32_t iHigh = static_cast<int32_t>(uiSize) - 1;
        while (iLow <= iHigh && uiFound == 0xFFFFFFFFu) {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                uiFound = static_cast<uint32_t>(iMid);
            }
        }
        if (uiFound == 0xFFFFFFFFu) {
            uiFound = static_cast<uint32_t>(iLow);
        }
    }
    return uiFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_AimModelPlayerComponent

// @f4 0x1408454e0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_AimModelPlayerComponent_ActorTarget_int_BSTSmallArrayHeapAllocator_96_bool {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        return (uiCapacity & 0x80000000u) ? &kData : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

// Inner fields of the two handle types are guessed; only the ActorTarget offsets (24-byte element) are known.
template <class T> class BSPointerHandleSmartPointer {
public:
    uint32_t uiHandle;
};

namespace AimModelPlayerComponent {
class ActorTarget {
public:
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spActor;
    bhkCollisionQueryResultHandle hCollisionQuery;
    float fAimDeviation;
    bool bOcclusionChecked;
    bool bOccluded;
};
}

// src: PC_PDB_2019 0x1408454e0
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison > 0)
                low = mid + 1;
            else if (comparison < 0)
                high = mid - 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

typedef AimModelPlayerComponent::ActorTarget ActorTarget;
typedef int ActorTargetCompare(const ActorTarget&, const ActorTarget&);

template unsigned int FindFirstGreaterEqualSorted<ActorTarget, ActorTargetCompare, BSTSmallArrayHeapAllocator<96>,
    ActorTarget>(const BSTArray<ActorTarget, BSTSmallArrayHeapAllocator<96> >&, const ActorTarget&,
    ActorTargetCompare&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_AimModelPlayerComponent_ActorTarget_int_BSTSmallArrayHeapAllocator_96_bool

// @f4 0x140845590  game/ai/ProcessLists.h:413
struct ProcessLists
{
    uint8_t unknown000[0x40];
    uint32_t* HighActorHandleArray_pBuffer;
    uint8_t unknown048[0x8];
    uint32_t HighActorHandleArray_iSize;
    void ForHighProcessArray(void* destination);
};

bool AimModelPlayerComponent_ActorTargetCollector_operator_call(void* destination, uint32_t* element, uint32_t* items);

void ProcessLists::ForHighProcessArray(void* destination)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < HighActorHandleArray_iSize && keepGoing; ++index)
        keepGoing = AimModelPlayerComponent_ActorTargetCollector_operator_call(destination, &HighActorHandleArray_pBuffer[index], HighActorHandleArray_pBuffer);
}

// @f4 0x1408455e0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_AimModelPlayerComponent {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_AimModelPlayerComponent(const SortedArray* entries, const ArrayEntry& entry, EntryCompare compare);
extern void BSTArray_Insert_AimModelPlayerComponent(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_AimModelPlayerComponent(SortedArray* arArray, const ArrayEntry& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_AimModelPlayerComponent(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_Insert_AimModelPlayerComponent(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_AimModelPlayerComponent

// @f4 0x140845620  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_AimModelPlayerComponent {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable;

struct BSTArray_ctor_AimModelPlayerComponent_Struct {
    uint32_t unk00;
    uint32_t pad04;
    uint64_t unk08[12];
    BSTArrayBase array;
};

extern "C" BSTArray_ctor_AimModelPlayerComponent_Struct* BSTArray_ctor_AimModelPlayerComponent(BSTArray_ctor_AimModelPlayerComponent_Struct* self, uint32_t aiReserveSize)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, aiReserveSize, 0x18);
    return self;
}
}   // namespace ns_BSTArray_ctor_AimModelPlayerComponent

// @f4 0x1408456a0  bscore/BSTSmallArray.inl:141
namespace ns_BSTSmallArray_AimModelPlayerComponent_ActorTarget_4_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable;

struct BSTArray_ctor_AimModelPlayerComponent_Struct {
    uint32_t unk00;
    uint32_t pad04;
    uint64_t unk08[12];
    BSTArrayBase array;
};

extern "C" BSTArray_ctor_AimModelPlayerComponent_Struct* BSTSmallArray_AimModelPlayerComponent_ActorTarget_4_ctor(BSTArray_ctor_AimModelPlayerComponent_Struct* self, uint32_t auiReserveSize)
{
    self->unk00 = 0x80000000U;
    BSTArrayBase_ctor(&self->array);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, auiReserveSize, 0x18);
    return self;
}
}   // namespace ns_BSTSmallArray_AimModelPlayerComponent_ActorTarget_4_ctor

// @f4 0x1408457a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AimModelPlayerComponent {
struct NiRefObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct WorldObject {
    unsigned char objectState[0x20];
    NiRefObject handle;
};

struct TrackedEntry {
    WorldObject* object;
    void* context;
    uint64_t trackingState;

    void Release()
    {
        WorldObject* retained = object;
        if (retained)
            retained->handle.Release();
    }
};

struct InlineStorage {
    uint32_t capacityFlags;
    union {
        TrackedEntry* allocated;
        TrackedEntry embedded[4];
    };

    TrackedEntry* Data()
    {
        return (capacityFlags >> 31) ? embedded : allocated;
    }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineStorage* storage);
void BSTArrayBase_dtor(uint32_t* size);

struct TrackedArray {
    InlineStorage storage;
    uint32_t count;

    void BSTArray_dtor_AimModelPlayerComponent();
};

void TrackedArray::BSTArray_dtor_AimModelPlayerComponent()
{
    if (storage.Data())
    {
        const uint32_t size = count;
        TrackedEntry* entry = storage.Data();
        if (size)
        {
            size_t remaining = size;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(&storage);
        count = 0;
    }
    return BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_AimModelPlayerComponent

// @f4 0x1408458a0
namespace ns_AimModelPlayerComponent_dtor {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct Actor {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: reasoned name. An object with a member at +0x10 and a reference at +0xe0.
struct AimModelPlayerComponent {
    char unk00[0x10];
    char member[8];                    // 10
    char unk18[0xc8];
    Actor* spSnapTarget;  // E0
};

void BSTArray_dtor_AimModelPlayerComponent(void* member);           // the member's destructor
void AimModel_Component_dtor(AimModelPlayerComponent* object);  // the base part's destructor

// src: reasoned name (a destructor, written out). Drops the reference, destroys the member, then the base part.
void AimModelPlayerComponent_dtor(AimModelPlayerComponent* object)
{
    if (object->spSnapTarget) {
        NiRefObject* ref = &object->spSnapTarget->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
    BSTArray_dtor_AimModelPlayerComponent(object->member);
    AimModel_Component_dtor(object);
}
}   // namespace ns_AimModelPlayerComponent_dtor

// @f4 0x140845940
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_96 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_96(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_96

// @f4 0x140845990
namespace ns_AimModelPlayerComponent_ActorTarget_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct Actor {
    void** vtable;
    volatile long refCount;
};

struct ActorTarget {
    Actor* ptr;
};

extern "C" ActorTarget* AimModelPlayerComponent_ActorTarget_scalar_deleting_dtor(ActorTarget* self, int flags)
{
    Actor* obj = self->ptr;
    if (obj != nullptr) {
        Actor* base = reinterpret_cast<Actor*>(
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
}   // namespace ns_AimModelPlayerComponent_ActorTarget_scalar_deleting_dtor

// @f4 0x140845a10
namespace ns_AimModelPlayerComponent_scalar_deleting_dtor {
struct AimModelPlayerComponent;
struct Actor;
struct NiRefObject;

struct AimModelPlayerComponent
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xcf];
    Actor* spSnapTarget; // +0xe0
};

struct Actor
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* AimModel_Component_dtor(void*);
void* BSTArray_dtor_AimModelPlayerComponent(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* AimModelPlayerComponent_scalar_deleting_dtor(AimModelPlayerComponent* apArg1, int apArg2)
{
    if (apArg1->spSnapTarget != 0)
    {
        NiRefObject* sub = (NiRefObject*)&apArg1->spSnapTarget->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis(apArg2);
        }
    }
    BSTArray_dtor_AimModelPlayerComponent(&apArg1->m10);
    AimModel_Component_dtor(apArg1);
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
}   // namespace ns_AimModelPlayerComponent_scalar_deleting_dtor

// @f4 0x140845aa0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 96); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Allocate

// @f4 0x140845ab0  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_96_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_96_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x60);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_96_Allocate

// @f4 0x140845ac0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AimModelPlayerComponent {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x58];
    uint32_t count;
};

extern "C" void BSTArray_Clear_AimModelPlayerComponent(Cls* self, uint8_t abFreeMemory)
{
    uint32_t eax = self->flags >> 0x1f;
    void** rbx = &self->data;
    void* rcx;
    if (eax != 0) {
        rcx = rbx;
    } else {
        rcx = *rbx;
    }
    if (rcx == nullptr) {
        return;
    }
    uint32_t ecx = self->count;
    if (eax == 0) {
        rbx = static_cast<void**>(*rbx);
    }
    if (ecx != 0) {
        uint64_t rdi = ecx;
        do {
            void* p = *rbx;
            if (p != nullptr) {
                RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(p) + 0x20);
                long old = _InterlockedExchangeAdd(&rc->refCount, -1);
                long val = old - 1;
                if ((val & 0x3ff) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
                }
            }
            rbx += 3;
            --rdi;
        } while (rdi != 0);
    }
    if (abFreeMemory != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    }
    self->count = 0;
}
}   // namespace ns_BSTArray_Clear_AimModelPlayerComponent

// @f4 0x140845b60  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Deallocate {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Deallocate

// @f4 0x140845b70  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_96_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_96_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_96_Deallocate

// @f4 0x140845b80  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_AimModelPlayerComponent {

class AimModelPlayerComponent {
public:
    class ActorTarget {
        NiPointer<Actor> target;
        unsigned char targetState[16];
    };
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>
    : public BSTSmallArrayHeapAllocator<96>, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140845b80
void BSTArray<AimModelPlayerComponent::ActorTarget, BSTSmallArrayHeapAllocator<96>>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef AimModelPlayerComponent::ActorTarget Item;
    void* data = (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    Item* item = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        item[i].~Item();
}
}   // namespace ns_BSTArray_DestructItems_AimModelPlayerComponent

// @f4 0x140845c10  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_AimModelPlayerComponent {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts60 {
    BSTSmallArrayHeapAllocator<0x60> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x18
// bytes through the small-array allocator's functor.
void BSTArray_InitialReserve_AimModelPlayerComponent(SmallArrayParts60* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60>>(&array->allocator), aiReserveSize, 0x18);
}
}   // namespace ns_BSTArray_InitialReserve_AimModelPlayerComponent

// @f4 0x140845c50  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_AimModelPlayerComponent {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct Actor
{
    char pad00[0x28];
    volatile long refCount;     // 0x28
};

struct ActorTarget
{
    ActorTarget(const ActorTarget& other)
    {
        shared = other.shared;
        Actor* p = other.shared;
        if (p)
            _InterlockedIncrement(&p->refCount);
        shared = p;
        second = other.second;
        third = other.third;
        flagA = other.flagA;
        flagB = other.flagB;
    }

    Actor* shared;   // 0x00
    void* second;               // 0x08
    uint32_t third;             // 0x10
    uint8_t flagA;              // 0x14
    uint8_t flagB;              // 0x15
};

struct ElementArray : public BSTSmallArrayHeapAllocator<0x60>
{
    BSTArrayBase base;          // 0x68

    bool BSTArray_Insert_AimModelPlayerComponent(uint32_t index, const ActorTarget* element);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ElementArray::BSTArray_Insert_AimModelPlayerComponent(uint32_t aiIndex, const ActorTarget* aValue)
{
    uint32_t capacity = GetCapacity();
    void* data = GetData();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > functor(this);
    bool ok = BSTArrayBase_InsertUninitialized(&base, &functor, data, capacity, aiIndex, sizeof(ActorTarget));
    if (ok)
    {
        ActorTarget* slot = &((ActorTarget*)GetData())[aiIndex];
        if (slot)
            new (slot) ActorTarget(*aValue);
    }
    return ok;
}
}   // namespace ns_BSTArray_Insert_AimModelPlayerComponent

// @f4 0x140845d30  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_AimModelPlayerComponent {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTSmallArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current items (inline or on the heap) and capacity with the allocator functor.
void BSTArray_InsertUninitialized_AimModelPlayerComponent(SmallArray60* array, uint32_t aiIndex)
{
    uint32_t flags = array->capacityAndFlag;
    uint32_t capacity = flags & 0x7fffffff;
    void* data = (flags & 0x80000000) ? array->inlineData : array->heapData;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60> > allocator(array);
    BSTArrayBase_InsertUninitialized(array, allocator, data, capacity, aiIndex, 0x18);
}
}   // namespace ns_BSTArray_InsertUninitialized_AimModelPlayerComponent

// @f4 0x140845e00  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x60-byte elements.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Reallocate(BlockStoreOwner* owner, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x60);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_96_Reallocate

// @f4 0x140845e30  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_96_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x60-byte elements.
void BSTSmallArrayHeapAllocator_96_Reallocate(BlockStore* store, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x60);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_96_Reallocate

// @f4 0x140845e60  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_AimModelPlayerComponent {
struct Cls {
    uint32_t flags;
    uint8_t unk04[0x4];
    void* data;
    uint8_t unk10[0x58];
    uint32_t count;
};

struct Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" void BSTArray_RemoveLast_AimModelPlayerComponent(Cls* self)
{
    uint32_t idx = self->count - 1;
    void** table;
    if (self->flags & 0x80000000U) {
        table = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        table = static_cast<void**>(self->data);
    }
    uint64_t slot = static_cast<uint64_t>(idx) * 3;
    Ref* obj = static_cast<Ref*>(table[slot]);
    if (obj != nullptr) {
        obj = reinterpret_cast<Ref*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&obj->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vt = static_cast<void**>(obj->vtable);
            reinterpret_cast<void(*)(Ref*)>(vt[1])(obj);
        }
    }
    --self->count;
}
}   // namespace ns_BSTArray_RemoveLast_AimModelPlayerComponent

// @f4 0x142a70ad0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModelPlayerComponent();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModelPlayerComponent() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AimModelPlayerComponent);
}

// @f4 0x142a70b00  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AimModelPlayerComponent()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a70b10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent

// @f4 0x142a70b20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent

// @f4 0x142a70b30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent

// @f4 0x142a70b40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent

// @f4 0x142a70b50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent

// @f4 0x142a70b60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModelPlayerComponent {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModelPlayerComponent();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModelPlayerComponent()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModelPlayerComponent);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModelPlayerComponent

// @f4 0x142a70b70  bscore/bscoremath.h:47
extern float DEG_1_AimModelPlayerComponent;
extern float real_41700000;
extern float DEG_15_AimModelPlayerComponent;

void init_DEG_15_AimModelPlayerComponent()
{
	DEG_15_AimModelPlayerComponent = real_41700000 * DEG_1_AimModelPlayerComponent;
}

// @f4 0x142a70b90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AimModelPlayerComponent {
extern float DEG_TO_RAD_AimModelPlayerComponent;
extern float DEG_1_AimModelPlayerComponent;

void init_DEG_1_AimModelPlayerComponent()
{
    DEG_1_AimModelPlayerComponent = DEG_TO_RAD_AimModelPlayerComponent;
}
}   // namespace ns_init_DEG_1_AimModelPlayerComponent

// @f4 0x142a70bb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AimModelPlayerComponent[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AimModelPlayerComponent()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AimModelPlayerComponent, 0);
}

// @f4 0x142a70df0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AimModelPlayerComponent {
extern float fHk2BSScaleSC_AimModelPlayerComponent;
extern float fBS2HkScaleSC_AimModelPlayerComponent;

float init_bhkConvert_fBS2HkScaleSC_AimModelPlayerComponent()
{
    fBS2HkScaleSC_AimModelPlayerComponent = 1.0f / fHk2BSScaleSC_AimModelPlayerComponent;
    return 1.0f / fHk2BSScaleSC_AimModelPlayerComponent;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AimModelPlayerComponent

// @f4 0x142a70e10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AimModelPlayerComponent {
extern float DEG_15_AimModelPlayerComponent;
extern float fMaxAngleToConsiderForwardC_AimModelPlayerComponent;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AimModelPlayerComponent()
{
    fMaxAngleToConsiderForwardC_AimModelPlayerComponent = DEG_15_AimModelPlayerComponent;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AimModelPlayerComponent

// @f4 0x142a70e30  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModelPlayerComponent {
extern float DEG_15_AimModelPlayerComponent;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModelPlayerComponent;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModelPlayerComponent()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModelPlayerComponent = DEG_15_AimModelPlayerComponent;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AimModelPlayerComponent

// @f4 0x142a70e50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AimModelPlayerComponent {
extern float DEG_1_AimModelPlayerComponent;
extern float fSmallAngleS_AimModelPlayerComponent;

void init_Movement_Constants_fSmallAngleS_AimModelPlayerComponent()
{
    fSmallAngleS_AimModelPlayerComponent = DEG_1_AimModelPlayerComponent;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AimModelPlayerComponent

// @f4 0x142a70e70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AimModelPlayerComponent {
extern float DEG_1_AimModelPlayerComponent;
extern float fSmallAngleSpeedS_AimModelPlayerComponent;

void init_Movement_Constants_fSmallAngleSpeedS_AimModelPlayerComponent()
{
    fSmallAngleSpeedS_AimModelPlayerComponent = DEG_1_AimModelPlayerComponent;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AimModelPlayerComponent

// @f4 0x142a70e90  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_AimModelPlayerComponent;
extern float vBS2HkScaleSC_AimModelPlayerComponent;
extern float vBS2HkScaleSC_m128_f32_1_AimModelPlayerComponent;
extern float vBS2HkScaleSC_m128_f32_2_AimModelPlayerComponent;

void init_bhkConvert_vBS2HkScaleSC_AimModelPlayerComponent()
{
	vBS2HkScaleSC_AimModelPlayerComponent = fBS2HkScaleSC_AimModelPlayerComponent;
	vBS2HkScaleSC_m128_f32_1_AimModelPlayerComponent = fBS2HkScaleSC_AimModelPlayerComponent;
	vBS2HkScaleSC_m128_f32_2_AimModelPlayerComponent = fBS2HkScaleSC_AimModelPlayerComponent;
}

// @f4 0x142a70ec0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AimModelPlayerComponent {
extern float fHk2BSScaleSC_AimModelPlayerComponent;
extern float vHk2BSScaleSC_AimModelPlayerComponent;
extern float vHk2BSScaleSC_m128_f32_1_AimModelPlayerComponent;
extern float vHk2BSScaleSC_m128_f32_2_AimModelPlayerComponent;
void init_bhkConvert_vHk2BSScaleSC_AimModelPlayerComponent()
{
    const float value = fHk2BSScaleSC_AimModelPlayerComponent;
    vHk2BSScaleSC_AimModelPlayerComponent = value;
    vHk2BSScaleSC_m128_f32_1_AimModelPlayerComponent = value;
    vHk2BSScaleSC_m128_f32_2_AimModelPlayerComponent = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AimModelPlayerComponent

// @f4 0x142bc4b10
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc4b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AimModelPlayerComponent

// @f4 0x142bc4b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AimModelPlayerComponent

// @f4 0x142bc4b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AimModelPlayerComponent

// @f4 0x142bc4ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_AimModelPlayerComponent

// @f4 0x142bc4bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AimModelPlayerComponent

// @f4 0x142bc4bc0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AimModelPlayerComponent()
{
}
