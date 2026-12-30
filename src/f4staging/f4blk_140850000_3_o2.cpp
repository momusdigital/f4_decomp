// src/f4staging/f4blk_140850000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1408530f0
namespace f4m_1408530f0 {
extern SettingT<GameSettingCollection> iCombatChargingDirectionOffsetCount;
extern const float DAT_145a59410;
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

extern void FUN_1411ecd60(void* self, void* search);
extern void FUN_142489990(void* location, void* out);
extern void* FUN_1408597b0(void* search);
extern void FUN_1408517b0(void* self, void* start, void* goal);
extern float FUN_141b8f780(void* vec);


struct BSFastNavmeshTriLocation
{
    char unk00[0x10];
    NiPoint3 Location;
};

struct CombatPathBuilder
{
    char unk00[0x18];
    BSPathingLocation StartLocation;
};

struct CombatPathingRequest
{
    char unk00[0x3b];
    uint8_t uiClientData;
    char unk01[4];
    float Tangent;
    char unk02[0x100];
    uint32_t Flags;

    bool IsCharging() const { return ((Flags >> 1) & 1) != 0; }
};

struct CombatNavmeshSearch
{
    virtual void unk0() = 0;
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void AddStartNode(BSFastNavmeshTriLocation* node, float weight) = 0;
    char unk00[0x160];
    CombatPathBuilder* pBuilder;
    CombatPathingRequest* pRequest;
};

struct CombatPathingGoalPolicyCharge
{
    char unk00[0x18];
    NiPoint3 GoalLocation;
};

struct CombatChargingSearchData
{
    char unk00[0x34];
    NiPoint3 ChosenLocation;
    float fStartAngle;
    char unk01[4];
    float fCurrentAngle;
    char unk02[0xc];
    uint32_t uiDirection;
};

struct CombatPathingSearchPolicyStandard
{
    CombatNavmeshSearch* pSearch;
};

struct CombatPathingSearchPolicyCharge : CombatPathingSearchPolicyStandard
{
    char unk00[0x18];
    CombatChargingSearchData* spSearchData;

    void Setup(CombatNavmeshSearch* apSearch);
};

inline float NormalizeAngle(float afAngle)
{
    float fValue = fmodf(afAngle, DAT_145a59410);
    return fValue >= 0.0f ? fValue : fValue + DAT_145a59410;
}

inline float MaxAngle(float a, float b)
{
    return a > b ? a : b;
}

// CombatPathingSearchPolicyCharge::Setup  // src: PC_PDB_2019 0x1408530f0
void CombatPathingSearchPolicyCharge::Setup(CombatNavmeshSearch* apSearch)
{
    FUN_1411ecd60(this, apSearch);

    BSFastNavmeshTriLocation startNode;
    FUN_142489990(&this->pSearch->pBuilder->StartLocation, &startNode);

    CombatPathingGoalPolicyCharge* goal =
        (CombatPathingGoalPolicyCharge*)FUN_1408597b0(this->pSearch);
    NiPoint3* goalLocation = &goal->GoalLocation;

    if (!this->pSearch->pRequest->IsCharging())
    {
        FUN_1408517b0(this->spSearchData, &startNode.Location, goalLocation);

        CombatPathingRequest* pPtr = this->pSearch->pRequest;
        pPtr->uiClientData &= 0xfc;
        pPtr->Tangent = 3.402823466e38f;
        uint32_t i = 0;
        if (iCombatChargingDirectionOffsetCount.uValue.u + 1 != 0)
        {
            uint32_t j = i + 1;
            do
            {
                this->spSearchData->uiDirection = 2 * i;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                this->spSearchData->uiDirection = j;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                ++i;
                j += 2;
            } while (i < iCombatChargingDirectionOffsetCount.uValue.u + 1);
        }
    }
    else
    {
        uint32_t dir = this->spSearchData->uiDirection & 1;
        uint32_t i = 0;
        if (iCombatChargingDirectionOffsetCount.uValue.u + 1 != 0)
        {
            uint32_t d = dir;
            do
            {
                this->spSearchData->uiDirection = d;
                this->pSearch->AddStartNode(&startNode, 0.0f);
                ++i;
                d += 2;
            } while (i < iCombatChargingDirectionOffsetCount.uValue.u + 1);
        }

        NiPoint3 vec;
        vec.x = startNode.Location.x - goalLocation->x;
        vec.y = startNode.Location.y - goalLocation->y;
        vec.z = startNode.Location.z - goalLocation->z;
        float delta;
        if (dir != 0)
        {
            float startAngle = this->spSearchData->fStartAngle;
            delta = startAngle - FUN_141b8f780(&vec);
        }
        else
        {
            float startAngle = this->spSearchData->fStartAngle;
            float angle = FUN_141b8f780(&vec);
            delta = angle - startAngle;
        }
        CombatChargingSearchData* pData = this->spSearchData;
        float fCurrent = pData->fCurrentAngle;
        pData->fCurrentAngle = MaxAngle(NormalizeAngle(delta), fCurrent);
    }

    CombatChargingSearchData* pSearchData = this->spSearchData;
    pSearchData->ChosenLocation.x = DAT_145c08da0;
    pSearchData->ChosenLocation.y = DAT_145c08da4;
    pSearchData->ChosenLocation.z = DAT_145c08da8;
}
}   // namespace f4m_1408530f0

// @f4 0x140853340
namespace f4m_140853340 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void FUN_1411ece80();
void FUN_14108bbf0(unsigned __int64, unsigned __int64);

void FUN_140853340(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_1411ece80();
	FUN_14108bbf0(auiArg1, apThis->u18);
	FUN_14108bbf0(auiArg1, apThis->u20);
}
}   // namespace f4m_140853340

// @f4 0x140853380
namespace f4m_140853380 {
// Reference-counted object: the count sits just after the vtable pointer and
// the object destroys itself through the second virtual slot.
struct RefCounted
{
    virtual void DeleteThis();  // vtable +0
    virtual void Destroy();     // vtable +8
    long refCount;              // +0x08

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    long DecRefCount()
    {
        return _InterlockedDecrement(&refCount);
    }
};

// Engine smart pointer: assigning a raw pointer retains the new target and
// releases the old one, skipping the work when both are equal.
struct RefPtr
{
    RefCounted* pointer;

    RefPtr& operator=(RefCounted* rhs)
    {
        RefCounted* old = pointer;
        if (old != rhs)
        {
            if (rhs)
                rhs->IncRefCount();
            pointer = rhs;
            if (old)
            {
                long count = old->DecRefCount();
                if (count == 0)
                    old->Destroy();
            }
        }
        return *this;
    }
};

struct Arg;

struct Target
{
    uint8_t prefix[0x18];
    RefPtr  refA;
    RefPtr  refB;
};

void FUN_1411ecfc0(Target* self, Arg* arg);
RefCounted* FUN_14108b190(Arg* arg);

void FUN_140853380(Target* self, Arg* arg)
{
    FUN_1411ecfc0(self, arg);
    self->refA = FUN_14108b190(arg);
    self->refB = FUN_14108b190(arg);
}
}   // namespace f4m_140853380

// @f4 0x140853410
namespace f4m_140853410 {
// src: PC_PDB_2019 0x140853410 (declaration types; members are read and written at byte offsets)

void FUN_140857030(uint8_t*, uint8_t*);

void FUN_140853410(uint8_t* self, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t t0;
    uint64_t t1;
    int32_t r2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(self) = *(uint64_t*)(a1);
    *(uint64_t*)(self + 0x8) = *(uint64_t*)(a1 + 0x8);
    *(uint64_t*)(self + 0x10) = *(uint64_t*)(a1 + 0x10);
    t0 = *(uint64_t*)(self + 0x18);
    t1 = *(uint64_t*)(a1 + 0x18);
    if ((t0 != t1)) {
        if ((t1 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            v0 = t1;
        } else {
            v0 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x18) = v0;
        if ((t0 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0) + 0x8))();
            }
        }
    }
    t3 = *(uint64_t*)(self + 0x20);
    t4 = *(uint64_t*)(a1 + 0x20);
    if ((t3 != t4)) {
        if ((t4 != (uint64_t)0)) {
            _InterlockedIncrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            v1 = t4;
        } else {
            v1 = (uint64_t)0;
        }
        *(uint64_t*)(self + 0x20) = v1;
        if ((t3 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
            }
        }
    }
    FUN_140857030((a1 + 0x28), (self + 0x28));
}
}   // namespace f4m_140853410

// @f4 0x140853510
namespace f4m_140853510 {
// Movement speed metrics queried from an actor's movement interface.
struct MovementSpeedData
{
    uint8_t cReservedHeader[0x1C];  // 0x00
    float fCurrentSpeed;            // 0x1C
    uint8_t cReservedGap[0x04];     // 0x20
    float fMaxSpeed;                // 0x24
};

// Base movement interface queried from MovementControllerNPC.
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual const MovementSpeedData* GetSpeedData() const = 0;  // +0x08
};

// NPC movement controller holding an intrusive reference count and movement interfaces.
class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC() = 0;
    virtual void OnControllerAttach() = 0;
    virtual void OnControllerDetach() = 0;
    virtual IMovementInterface* QueryMovementInterface(const void* apInterfaceID) = 0;  // +0x18

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    long DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;        // 0x08
};

// Intrusive smart-pointer handle returned by Actor::QMovementControllerNPC.
template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

class Actor
{
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;

    uint8_t cActorBaseData[0x130];  // 0x000
    uint32_t uiActorStateFlags;     // 0x130 (bits 14-16: knock state)
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);
};

// Singleton holding the player actor pointer at +0x90.
struct PlayerCharacterHolder
{
    uint8_t cHolderData[0x90];      // 0x00
    Actor* pPlayer;                 // 0x90
};

extern PlayerCharacterHolder* DAT_1458e2a30;
extern const void* DAT_146594990;
extern float DAT_14371fe50;
extern float DAT_14371fe68;

// src: PC_PDB_2019 0x140853510
// Returns true when an actor should stop for a contact event: standing or recovering from knock,
// not incapacitated, not the player, and moving above the minimum speed but below the run threshold.
bool ShouldStopForContactEvent(Actor& arActor)
{
    bool bStop = false;
    const uint32_t uiKnockState = (arActor.uiActorStateFlags >> 14) & 7;
    if ((uiKnockState == 0 || uiKnockState == 5)
        && !CombatUtilities::IsTargetIncapacitated(&arActor)
        && &arActor != DAT_1458e2a30->pPlayer)
    {
        const BSTSmartPointer<MovementControllerNPC>& rControllerRef = arActor.QMovementControllerNPC();
        MovementControllerNPC* pController = rControllerRef.pObject;
        if (rControllerRef.pObject)
            rControllerRef.pObject->IncRef();
        if (pController)
        {
            IMovementInterface* pMovement = pController->QueryMovementInterface(&DAT_146594990);
            if (pMovement)
            {
                const MovementSpeedData* pSpeedData = pMovement->GetSpeedData();
                float fSpeed = pSpeedData->fCurrentSpeed;
                float fSpeedFactor = DAT_14371fe68;
                bStop = (fSpeed >= DAT_14371fe50) && !(fSpeedFactor * fSpeed >= pSpeedData->fMaxSpeed);
            }
            if (pController->DecRef() == 0)
                delete pController;
        }
    }
    return bStop;
}
}   // namespace f4m_140853510

// @f4 0x140853710
namespace f4m_140853710 {
extern "C" void FUN_1411ece80(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct BSSimpleList_140853710 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Target_140853710 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
};

extern "C" void FUN_140853710(Target_140853710* self, BSSimpleList_140853710* list)
{
    FUN_1411ece80(self);
    float value = self->unk18;
    uint32_t newSize = list->unk14 + 4;
    if (newSize > list->unk10) {
        FUN_140d0a110(list, newSize);
    }
    uint32_t index = list->unk14;
    uint8_t* data = reinterpret_cast<uint8_t*>(list->unk08);
    *reinterpret_cast<float*>(data + index) = value;
    list->unk14 = newSize;
}
}   // namespace f4m_140853710

// @f4 0x140853770
namespace f4m_140853770 {
// src: reasoned name. An object with a 4-byte value at +0x18 that is written out.
struct WrittenAt18 {
    char unk00[0x18];
    uint32_t value;  // 18
};

void FUN_1411ecfc0(WrittenAt18* object);  // the first step
void FUN_140d06e20(void* stream, void* data, uint32_t size, uint32_t count);  // writes the data

// src: reasoned name (one instance of a save template). Runs the first step, then writes the 4-byte value.
void FUN_140853770(WrittenAt18* object, void* stream)
{
    FUN_1411ecfc0(object);
    FUN_140d06e20(stream, &object->value, 4, 4);
}
}   // namespace f4m_140853770

// @f4 0x140853800
namespace f4m_140853800 {
struct Point
{
    float x, y, z;
};

struct WriteBuffer
{
    uintptr_t unknown00;
    uint8_t* bytes;
    uint32_t capacity;
    uint32_t used;

    uint8_t* WritePosition(uint32_t end);
    void WritePoint(const Point& point);
    void WriteFloat(float value);
};

void FUN_140d0a110(WriteBuffer* buffer, uint32_t capacity);

inline uint8_t* WriteBuffer::WritePosition(uint32_t end)
{
    if (end > capacity)
        FUN_140d0a110(this, end);
    return bytes + used;
}

__forceinline void WriteBuffer::WritePoint(const Point& point)
{
    const float x = point.x;
    const float y = point.y;
    const float z = point.z;
    const uint32_t end = used + 3 * sizeof(float);
    float* dest = reinterpret_cast<float*>(WritePosition(end));
    dest[0] = x;
    dest[1] = y;
    dest[2] = z;
    used = end;
}

inline void WriteBuffer::WriteFloat(float value)
{
    const uint32_t end = used + sizeof(float);
    *reinterpret_cast<float*>(WritePosition(end)) = value;
    used = end;
}

struct SpatialRecord
{
    uintptr_t unknown00;
    Point start;
    Point end;
    float radius;
};

void FUN_140853800(const SpatialRecord* record, WriteBuffer* buffer)
{
    buffer->WritePoint(record->start);
    buffer->WritePoint(record->end);
    buffer->WriteFloat(record->radius);
}
}   // namespace f4m_140853800

// @f4 0x1408538f0
namespace f4m_1408538f0 {
struct Stream_1408538f0
{
    void FUN_140d06e20(void* data, uint32_t size, uint32_t alignment);
};

struct Data_1408538f0
{
    void FUN_1408538f0(Stream_1408538f0* stream);

    char pad00[8];
    float a[3];         // 0x08
    float b[3];         // 0x14
    float c;            // 0x20
};

void Data_1408538f0::FUN_1408538f0(Stream_1408538f0* stream)
{
    stream->FUN_140d06e20(a, 12, 4);
    stream->FUN_140d06e20(b, 12, 4);
    stream->FUN_140d06e20(&c, 4, 4);
}
}   // namespace f4m_1408538f0

// @f4 0x140853970
namespace f4m_140853970 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140853970(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140853970

// @f4 0x1408539f0
namespace f4m_1408539f0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1408539f0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408539f0

// @f4 0x140853a80
namespace f4m_140853a80 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140853a80(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140853a80

// @f4 0x140853aa0
namespace f4m_140853aa0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140853aa0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140853aa0

// @f4 0x140853af0
namespace f4m_140853af0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140853af0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140853af0

// @f4 0x140853b40
namespace f4m_140853b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140853b40(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140853b40

// @f4 0x140853bf0
namespace f4m_140853bf0 {
struct Object_140853bf0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_140853bf0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_140853bf0 handleRef;
};

struct PathSource_140853bf0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_140853bf0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_140853bf0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_140853bf0 {
    Params_140853bf0* params;
};

struct __declspec(align(16)) ReferenceHolder_140853bf0 {
    Reference_140853bf0* pointer;
};

void FUN_140023740(const uint32_t* handle, Reference_140853bf0** reference);
float FUN_1410b6b10(Reference_140853bf0* reference, const void* points);

static inline const void* PointsOrNull_140853bf0(const PathSource_140853bf0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_140853bf0(const Filter_140853bf0* self, Reference_140853bf0* reference)
{
    float distance = FUN_1410b6b10(reference, PointsOrNull_140853bf0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x140853bf0
int FUN_140853bf0(Filter_140853bf0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_140853bf0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, &sppartner.pointer);

    Reference_140853bf0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_140853bf0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_140853bf0

// @f4 0x140853cc0
namespace f4m_140853cc0 {
struct Reference_140853bf0;

struct Object_140853cc0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_140853cc0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_140853cc0 handleRef;
};

struct PathSource_140853cc0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_140853cc0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_140853cc0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_140853cc0 {
    Params_140853cc0* params;
};

struct __declspec(align(16)) ReferenceHolder_140853cc0 {
    Reference_140853cc0* pointer;
};
void FUN_140023740(const uint32_t*,Reference_140853bf0**);
float FUN_1410b6b10(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_140853cc0(const PathSource_140853cc0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_140853cc0(const Filter_140853cc0* self, Reference_140853cc0* reference)
{
    float distance = FUN_1410b6b10((Reference_140853bf0*)reference, PointsOrNull_140853cc0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x140853cc0
int FUN_140853cc0(Filter_140853cc0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_140853cc0 sppartner;
    sppartner.pointer = 0;
    FUN_140023740(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_140853cc0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_140853cc0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_140853cc0

// @f4 0x140853eb0
namespace f4m_140853eb0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class FunctionType, class A> class CombatBehaviorMemberFunc1 {
public:
    FunctionType Function;
    A Arg1;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140853eb0
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextChargingMovement::*)(bool), bool> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Expression.Function)(Expression.Arg1);
}
}   // namespace f4m_140853eb0

// @f4 0x140853f20
namespace f4m_140853f20 {
// addr: 0x1408765c0
// src: reasoned; PC_PDB_2019 0x1408765c0 (CombatBehaviorTreeValueNodeT::GetValue)

struct ValueEntry1408765c0
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray1408765c0
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry1408765c0* heapEntries;
        ValueEntry1408765c0 localEntries[1];
    };

    ValueEntry1408765c0* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle1408765c0
{
    ValueArray1408765c0* values;
    uint32_t index;
};

struct ThreadContext1408765c0
{
    char pad000[0x128];
    ValueHandle1408765c0 handle;
};

extern __declspec(thread) ThreadContext1408765c0* DAT_146a8c8f0;

inline void* GetValuePointer1408765c0(ValueArray1408765c0* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA1408765c0
{
    uint64_t unk00;
};

struct ContextBaseB1408765c0
{
    uint64_t unk00;
};

struct CombatBehaviorContextChargingMovement : ContextBaseA1408765c0, ContextBaseB1408765c0
{
    bool Test() const;
};

typedef bool (CombatBehaviorContextChargingMovement::*MemberFunc1408765c0)() const;

struct ValueNode1408765c0
{
    MemberFunc1408765c0 func;
    char pad00[0x30];
    
};

uint32_t FUN_140853f20(const ValueNode1408765c0* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer1408765c0(DAT_146a8c8f0->handle.values, DAT_146a8c8f0->handle.index))->*node->func)();
}
}   // namespace f4m_140853f20

// @f4 0x140853f80
namespace f4m_140853f80 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class CombatBehaviorContextCloseMovement {};
class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140853f80
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Expression.Function)();
}
}   // namespace f4m_140853f80

// @f4 0x140853fe0
namespace f4m_140853fe0 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return DAT_146a8c8f0;}
class BehaviorBaseA {};
class BehaviorBaseB {};
class CombatBehaviorContextChargingMovement : public BehaviorBaseA, public BehaviorBaseB {};
template<class Context, class FunctionType, class A> class CombatBehaviorMemberFunc1 {
public:
    FunctionType Function;
    A Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x140853fe0
template<> template<>
CombatBehaviorMemberFunc1<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextChargingMovement::*)(bool), bool>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Function)(Arg1);
}
}   // namespace f4m_140853fe0
