// Functions of shared/ai/BGSAIWorldLocationPointRadius in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>
#include <xmmintrin.h>
#include "shared/BGSAIWorldLocation.h"
#include "shared/BGSTypedItem.h"
#include "shared/ManagedObject.h"
#include "shared/Writer.h"
#include "shared/IAIWorldLocation.h"
#include "types/TESObjectCELL.h"

// @f4 0x140007d40  shared/ai/BGSAIWorldLocationPointRadius.cpp:51
namespace ns_BGSAIWorldLocationPointRadius_ctor {
// src: PC_PDB_2019 0x140007d40 (class layout from the same build)
class TESWorldSpace;

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}

    float x, y, z;
};

extern NiPoint3 NiPoint3_INFINITY_POINT3;

class BGSAIWorldLocationPointRadius : public BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>
{
public:
    BGSAIWorldLocationPointRadius();

    NiPoint3 Point;                // 08
    TESObjectCELL* pParentCell;    // 18
    TESWorldSpace* pWorldSpace;    // 20
    float fRadius;                 // 28
    float fOrientation;            // 2C
    bool bShouldOrient;            // 30
    bool bPreferSoftPathing;       // 31
};

BGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius()
    : Point(NiPoint3_INFINITY_POINT3), pParentCell(0), pWorldSpace(0), fRadius(0.0f), fOrientation(0.0f), bShouldOrient(false),
      bPreferSoftPathing(true)
{
}
}   // namespace ns_BGSAIWorldLocationPointRadius_ctor

// @f4 0x140007d90  shared/ai/BGSAIWorldLocationPointRadius.cpp:121
namespace ns_BGSAIWorldLocationPointRadius_Clone {
struct BGSAIWorldLocationPointRadius;

class TESWorldSpace;
struct BGSAIWorldLocationPointRadius
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    TESObjectCELL* pParentCell; // +0x18
    TESWorldSpace* pWorldSpace; // +0x20
    float fRadius; // +0x28
};

extern __declspec(thread) int etMemContextS;
void BGSAIWorldLocationPointRadius_Allocate_2(void*, void*, void*, float);

void BGSAIWorldLocationPointRadius_Clone(BGSAIWorldLocationPointRadius* apThis)
{
    int value = etMemContextS;
    etMemContextS = 0x70;
    BGSAIWorldLocationPointRadius_Allocate_2(&apThis->m8, apThis->pParentCell, apThis->pWorldSpace, apThis->fRadius);
    etMemContextS = value;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_Clone

// @f4 0x140007e00  shared/ai/BGSAIWorldLocationPointRadius.cpp:132
namespace ns_BGSAIWorldLocationPointRadius_GetRefDistanceSqFrom {
class TESWorldSpace;

class TESObjectREFR {
public:
    char precedingFields[0xc0];
    struct OBJ_REFR {
        __declspec(align(16)) NiPoint3 angle;
        __declspec(align(16)) NiPoint3 location;
    } data;
};

class BGSAIWorldLocationPointRadius {
public:
    virtual ~BGSAIWorldLocationPointRadius();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsInSameWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const;

    NiPoint3 Point;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
    float fRadius, fOrientation;
    bool bShouldOrient, bPreferSoftPathing;
};

// src: PC_PDB_2019 0x140007e00
float BGSAIWorldLocationPointRadius::GetRefDistanceSqFrom(TESObjectREFR* apThatRef) const {
    float distance = FLT_MAX;
    if (IsInSameWorld(apThatRef)) {
        const NiPoint3& location = apThatRef->data.location;
        NiPoint3 delta = Point;
        delta.x -= location.x;
        delta.y -= location.y;
        delta.z -= location.z;
        distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    }
    return distance;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetRefDistanceSqFrom

// @f4 0x140007e80  shared/ai/BGSAIWorldLocationPointRadius.cpp:148
// BGSAIWorldLocationPointRadius_IsRefAt: BGSAIWorldLocationPointRadius, virtual function slot 5 (point within radius test).

struct Actor
{
    char pad[0xd0];
    float x;
    float y;
    float z;
};

class LocalBGSAIWorldLocationPointRadius
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual bool IsValid();
    virtual void V4();
    bool BGSAIWorldLocationPointRadius_IsRefAt(Actor* ref);

    float x;
    float y;
    float z;
    char pad[0x14];
    float radius;
};

bool LocalBGSAIWorldLocationPointRadius::BGSAIWorldLocationPointRadius_IsRefAt(Actor* ref)
{
    bool result = false;
    if (IsValid()) {
        float dz = ref->z - z;
        if (!((dz < 0.0f ? -dz : dz) > radius)) {
            float dx = ref->x - x;
            float dy = ref->y - y;
            result = dx * dx + dy * dy <= radius * radius;
        }
    }
    return result;
}

// @f4 0x140007f10  shared/ai/BGSAIWorldLocationPointRadius.cpp:166
// BGSAIWorldLocationPointRadius, virtual function slot 6 (src: RTTI):
// returns the float member at offset 0x2c.
class BGSAIWorldLocationPointRadius
{
public:
    virtual float GetOrientation(void);

    int Point_x;
    int Point_y;
    int Point_z;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int fRadius;
    float fOrientation;
};

static_assert(offsetof(BGSAIWorldLocationPointRadius, fOrientation) == 0x2c, "");

float BGSAIWorldLocationPointRadius::GetOrientation(void)
{
    return fOrientation;
}

// @f4 0x140007f20  shared/ai/BGSAIWorldLocationPointRadius.cpp:173
namespace ns_BGSAIWorldLocationPointRadius_GetLocationCoord {
struct BGSAIWorldLocationPointRadius
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* BGSAIWorldLocationPointRadius_GetLocationCoord(BGSAIWorldLocationPointRadius* object)
{
    return &object->value;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetLocationCoord

// @f4 0x140007f30  shared/ai/BGSAIWorldLocationPointRadius.cpp:179
namespace ns_BGSAIWorldLocationPointRadius_GetParentCell {
struct BGSAIWorldLocationPointRadius
{
    uint8_t unk00[0x18];
    uint64_t pParentCell; // 0x18
};

// Returns the 64-bit field at offset 0x18.
uint64_t BGSAIWorldLocationPointRadius_GetParentCell(const BGSAIWorldLocationPointRadius* object)
{
    return object->pParentCell;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetParentCell

// @f4 0x140007f40  shared/ai/BGSAIWorldLocationPointRadius.cpp:185
namespace ns_BGSAIWorldLocationPointRadius_GetWorldSpace {
struct BGSAIWorldLocationPointRadius
{
    uint8_t unk00[0x20];
    uint64_t pWorldSpace; // 0x20
};

// Returns the 64-bit field at offset 0x20.
uint64_t BGSAIWorldLocationPointRadius_GetWorldSpace(const BGSAIWorldLocationPointRadius* object)
{
    return object->pWorldSpace;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetWorldSpace

// @f4 0x140007f50  shared/ai/BGSAIWorldLocationPointRadius.cpp:197
// Always answers false.
bool BGSAIWorldLocationPointRadius_IsMobile()
{
    return false;
}

// @f4 0x140007f60  shared/ai/BGSAIWorldLocationPointRadius.cpp:208
namespace ns_BGSAIWorldLocationPointRadius_GetPathingShouldOrientAtEnd {
struct BGSAIWorldLocationPointRadius {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pParentCell;
    uint64_t pWorldSpace;
    uint64_t unk28;
    uint8_t bShouldOrient;
};

unsigned int BGSAIWorldLocationPointRadius_GetPathingShouldOrientAtEnd(const BGSAIWorldLocationPointRadius* self) {
    return self->bShouldOrient;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetPathingShouldOrientAtEnd

// @f4 0x140007f70  shared/ai/BGSAIWorldLocationPointRadius.cpp:219
extern float fDefaultAngleTolerance_uValue_str;
extern const float DEG_TO_RAD_BGSAIWorldLocationPointRadius;

float BGSAIWorldLocationPointRadius_GetPathingOrientAtEndTolerance()
{
    return DEG_TO_RAD_BGSAIWorldLocationPointRadius * fDefaultAngleTolerance_uValue_str;
}

// @f4 0x140007f90  shared/ai/BGSAIWorldLocationPointRadius.cpp:230
struct WorldLocationPosition {
  WorldLocationPosition(float x, float y, float z) : x(x), y(y), z(z) {}
  float x;
  float y;
  float z;
};
struct WorldLocationOutput {
  WorldLocationPosition position;
  void *space;
};
struct PointRadiusLocation {
  void **vtable;
  WorldLocationPosition position;
  float radius;
  void *cell;
  void *world;
};

// src: RTTI BGSAIWorldLocationPointRadius; reasoned position and space output.
bool CopyPointRadiusLocation(const PointRadiusLocation *location,
                              WorldLocationOutput *output) {
  void *space = location->cell;
  if (!space)
    space = location->world;
  WorldLocationPosition position(location->position.x, location->position.y,
                                  location->position.z);
  output->space = space;
  output->position = position;
  return space != 0;
}

// @f4 0x140007fd0  shared/ai/BGSAIWorldLocationPointRadius.cpp:237
namespace ns_BGSAIWorldLocationPointRadius_GetPreferSoftPathing {
struct BGSAIWorldLocationPointRadius {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pParentCell;
    uint64_t pWorldSpace;
    uint64_t unk28;
    uint8_t bShouldOrient;
    uint8_t bPreferSoftPathing;
};

unsigned int BGSAIWorldLocationPointRadius_GetPreferSoftPathing(const BGSAIWorldLocationPointRadius* self) {
    return self->bPreferSoftPathing;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_GetPreferSoftPathing

// @f4 0x140007fe0  shared/ai/BGSAIWorldLocationPointRadius.cpp:243
namespace ns_BGSAIWorldLocationPointRadius_SetRadius {
// BGSAIWorldLocationPointRadius_SetRadius: float setter at offset 0x28.
// src: reasoned â€” movss setter shape.
struct BGSAIWorldLocationPointRadius {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float fRadius;
};
void BGSAIWorldLocationPointRadius_SetRadius(BGSAIWorldLocationPointRadius* self, float afRadius) { self->fRadius = afRadius; }
}   // namespace ns_BGSAIWorldLocationPointRadius_SetRadius

// @f4 0x140007ff0  shared/ai/BGSAIWorldLocationPointRadius.cpp:59
namespace ns_BGSAIWorldLocationPointRadius_Allocate {
class TESWorldSpace;
struct TESObjectREFR {
    bool IsActor() const { return (flags & 1) != 0; }

    uint8_t unk00[0x40];
    uint8_t flags;
    uint8_t unk41[0x87];
    void* parent;
};

struct NiPoint3 {
    __forceinline NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    int32_t x;
    int32_t y;
    int32_t z;
};

struct ImpactEvent {
    uint64_t unk00;
    NiPoint3 position;
    uint32_t unk14;
    TESObjectREFR* ref;
    void* owner;
    float strength;
    float radius;
    bool active;
    bool clamped;
};

class EventPool {
public:
    virtual void Unk00();
    virtual ImpactEvent* Create();
};

extern EventPool* BGSAIWorldLocationPointRadius_LocFactory;
extern const float fAIDistanceRadiusForceToMinLocation_uValue_str;
extern const float fAIDistanceRadiusMinLocation_uValue_str;

// Queues an impact event.
void BGSAIWorldLocationPointRadius_Allocate(const NiPoint3* arPoint, TESObjectREFR* apParentCell, void* apWorldSpace, float afRadius, float afOrientation) {
    ImpactEvent* event = BGSAIWorldLocationPointRadius_LocFactory->Create();
    bool clamped = afRadius < fAIDistanceRadiusForceToMinLocation_uValue_str;
    event->position = *arPoint;
    event->ref = apParentCell;
    event->owner = apWorldSpace;
    if (clamped) {
        afRadius = fAIDistanceRadiusMinLocation_uValue_str;
    }
    event->strength = afRadius;
    event->active = true;
    event->clamped = clamped;
    event->radius = afOrientation;
    if (apParentCell) {
        if (!apWorldSpace) {
            apWorldSpace = apParentCell->IsActor() ? 0 : apParentCell->parent;
        }
        event->owner = apWorldSpace;
        event->ref = apParentCell->IsActor() ? apParentCell : 0;
    }
}
}   // namespace ns_BGSAIWorldLocationPointRadius_Allocate

// @f4 0x1400080c0  shared/ai/BGSAIWorldLocationPointRadius.cpp:92
namespace ns_BGSAIWorldLocationPointRadius_Allocate_2 {
// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x, y, z;
};

class TESWorldSpace;

// src: PC_PDB_2019 (TESObjectCELL; only the fields used here)
class TESObjectCELL
{
public:
    enum { CF_INTERIOR = 1 };

    bool IsInterior() const { return (sCellFlags & CF_INTERIOR) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    char m_formData[0x40];      // 00 (TESForm, TESFullName and the grass locks)
    uint16_t sCellFlags;        // 40
    char m_cellData[0x86];      // 42
    TESWorldSpace* pWorldSpace; // C8
};


// src: reasoned name: the registered creator of a world-location type (BSTDerivedCreator, a factory entry)
class IAIWorldLocationCreator
{
public:
    virtual ~IAIWorldLocationCreator();
    virtual IAIWorldLocation* Create() const;
};

extern IAIWorldLocationCreator* BGSAIWorldLocationPointRadius_LocFactory;   // creator registered for BGSAIWorldLocationPointRadius

// src: PC_PDB_2019 (BGSAIWorldLocationPointRadius, Shared/AI/BGSAIWorldLocationPointRadius.h)
class BGSAIWorldLocationPointRadius
{
public:
    static BGSAIWorldLocationPointRadius* Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                   TESWorldSpace* apWorldSpace, float afRadius);

    void* m_vtable;                 // 00
    NiPoint3 Point;                 // 08
    TESObjectCELL* pParentCell;     // 18
    TESWorldSpace* pWorldSpace;     // 20
    float fRadius;                  // 28
    float fOrientation;             // 2C
    bool bShouldOrient;             // 30
    bool bPreferSoftPathing;        // 31
};

// src: PC_PDB_2019 0x1400080c0
BGSAIWorldLocationPointRadius* BGSAIWorldLocationPointRadius::Allocate(const NiPoint3& arPoint, TESObjectCELL* apParentCell,
                                                                       TESWorldSpace* apWorldSpace, float afRadius)
{
    BGSAIWorldLocationPointRadius* pLocation = (BGSAIWorldLocationPointRadius*)BGSAIWorldLocationPointRadius_LocFactory->Create();
    bool bTooSmall = afRadius < 25.0f;
    pLocation->Point = arPoint;
    pLocation->pParentCell = apParentCell;
    pLocation->pWorldSpace = apWorldSpace;
    pLocation->fRadius = bTooSmall ? 100.0f : afRadius;
    pLocation->bShouldOrient = false;
    pLocation->bPreferSoftPathing = bTooSmall;
    if (apParentCell) {
        pLocation->pWorldSpace = apWorldSpace ? apWorldSpace : apParentCell->GetWorldSpace();
        pLocation->pParentCell = apParentCell->IsInterior() ? apParentCell : 0;
    }
    return pLocation;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_Allocate_2

// @f4 0x140008180  shared/ai/BGSAIWorldLocationPointRadius.cpp:251
namespace ns_BGSAIWorldLocationPointRadius_SaveGame {
// src: RTTI; the class whose virtual slot 24 this is.
class TESWorldSpace;
class BGSAIWorldLocationPointRadius
{
public:
    virtual ~BGSAIWorldLocationPointRadius();

    float     Point_x;    // 08
    float     Point_y;    // 0c
    float     Point_z;    // 10
    uint32_t  unk14;    // 14
    TESObjectCELL*     pParentCell;    // 18
    TESWorldSpace*     pWorldSpace;    // 20
    float     fRadius;    // 28
    float     fOrientation;    // 2c
    uint8_t   bShouldOrient;    // 30
    uint8_t   bPreferSoftPathing;    // 31
};

void BGSSaveGameBuffer_SaveFormID_TESForm(void* writer, const void* value, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

inline void WriterFloat(Writer* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterByte(Writer* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterVector(Writer* writer, float x, float y, float z)
{
    uint32_t end = writer->used + 12;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    float* at = (float*)&writer->data[writer->used];
    at[0] = x;
    at[1] = y;
    at[2] = z;
    writer->used = end;
}

void BGSAIWorldLocationPointRadius_SaveGame(const BGSAIWorldLocationPointRadius* location, Writer* apSaveGameBuffer)
{
    float x = location->Point_x;
    float y = location->Point_y;
    float z = location->Point_z;
    WriterVector(apSaveGameBuffer, x, y, z);

    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, location->pParentCell, false);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, location->pWorldSpace, false);

    WriterFloat(apSaveGameBuffer, location->fRadius);
    WriterFloat(apSaveGameBuffer, location->fOrientation);
    WriterByte(apSaveGameBuffer, location->bShouldOrient);
    WriterByte(apSaveGameBuffer, location->bPreferSoftPathing);
}
}   // namespace ns_BGSAIWorldLocationPointRadius_SaveGame

// @f4 0x1400082d0  shared/ai/BGSAIWorldLocationPointRadius.cpp:264
namespace ns_BGSAIWorldLocationPointRadius_LoadGame {

class TESWorldSpace : public TESForm
{
public:
    virtual ~TESWorldSpace();
};

struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

// What the loader fills in for a cell reference.
struct BGSAIWorldLocationPointRadius
{
    uint64_t        unk00;
    uint32_t        Point_x;
    uint32_t        Point_y;
    uint32_t        Point_z;
    uint32_t        unk14;
    TESObjectCELL*  pParentCell;        // 18
    TESWorldSpace*  pWorldSpace;  // 20
    uint32_t        fRadius;
    uint32_t        fOrientation;
    uint8_t         bShouldOrient;
    uint8_t         bPreferSoftPathing;
};

void BGSAIWorldLocationPointRadius_LoadGame(BGSAIWorldLocationPointRadius* data, Reader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->Point_x, 12, 4);

    data->pParentCell = dynamic_cast<TESObjectCELL*>(ReadForm(apLoadGameBuffer));
    data->pWorldSpace = dynamic_cast<TESWorldSpace*>(ReadForm(apLoadGameBuffer));

    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->fRadius, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->fOrientation, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->bShouldOrient, 1, 1);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &data->bPreferSoftPathing, 1, 1);
}
}   // namespace ns_BGSAIWorldLocationPointRadius_LoadGame

// @f4 0x1400083e0  shared/ai/BGSAIWorldLocationPointRadius.cpp:277
// BGSAIWorldLocationPointRadius virtual slot 26: empty implementation, returns immediately.
void BGSAIWorldLocationPointRadius_InitLoadGame() {
}

// @f4 0x1400083f0  bsmain/BSQueuedResourceCollection.h:216
// Copies a 32-bit value from source to destination and returns the destination.
uint32_t* BGSAIWorldLocationPointRadius_lambda_b0fd01f3_ctor(uint32_t* destination, const uint32_t* source)
{
    *destination = *source;
    return destination;
}

// @f4 0x140008400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationPointRadius_lambda_b0fd01f3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationPointRadius_lambda_b0fd01f3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_lambda_b0fd01f3_operator_call

// @f4 0x140008480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationPointRadius_lambda_75535eee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationPointRadius_lambda_75535eee_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_lambda_75535eee_operator_call

// @f4 0x140008550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationPointRadius_lambda_36fae11d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationPointRadius_lambda_36fae11d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAIWorldLocationPointRadius_lambda_36fae11d_operator_call

// @f4 0x1400085a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationPointRadius_lambda_36fae11d_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140008620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationPointRadius_lambda_dbda1aec_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAIWorldLocationPointRadius_lambda_dbda1aec_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_lambda_dbda1aec_operator_call

// @f4 0x140008640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationPointRadius_lambda_dbda1aec_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAIWorldLocationPointRadius_lambda_dbda1aec_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_lambda_dbda1aec_helper_func_cdecl

// @f4 0x140008670  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESWorldSpace {
class TESWorldSpace : public TESForm {
};

bool BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: reasoned name (reads a form ID and resolves it to a worldspace)
bool ReadWorldSpace(void* stream, TESWorldSpace** worldSpace)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(stream, &formID);
    *worldSpace = dynamic_cast<TESWorldSpace*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESWorldSpace

// @f4 0x1400086d0  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_float {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t requiredCapacity);

// src: byte-buffer append routine
void AppendFloat(void* buffer, float aData)
{
    uint8_t* self = static_cast<uint8_t*>(buffer);
    uint32_t& size = *reinterpret_cast<uint32_t*>(self + 0x14);
    const uint32_t end = size + 4;

    if (end > *reinterpret_cast<uint32_t*>(self + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, end);

    const uint32_t offset = size;
    uint8_t* data = *reinterpret_cast<uint8_t**>(self + 0x08);
    *reinterpret_cast<float*>(data + offset) = aData;
    size = end;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_float

// @f4 0x140008780
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPointRadius {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPointRadius(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationPointRadius

// @f4 0x1400087e0
namespace ns_BGSAIWorldLocationPointRadius_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationPointRadius_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAIWorldLocationPointRadius_scalar_deleting_dtor

// @f4 0x140008860  shared/ai/BGSAIWorldLocationPointRadius.h:60
namespace ns_BGSAIWorldLocationPointRadius_GetRadius {
// BGSAIWorldLocationPointRadius_GetRadius: float getter at offset 0x28.
// src: reasoned â€” movss getter shape.
struct BGSAIWorldLocationPointRadius {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    float fRadius;
};
float BGSAIWorldLocationPointRadius_GetRadius(const BGSAIWorldLocationPointRadius* self) { return self->fRadius; }
}   // namespace ns_BGSAIWorldLocationPointRadius_GetRadius

// @f4 0x140008870  shared/tesforms/world/BGSWorldLocation.h:46
struct BGSWorldLocation
{
    uint8_t unk00[0x10];
    uint64_t pSpace; // 0x10
    uint64_t GetSpace() const;
};

// Returns the 64-bit field at offset 0x10.
uint64_t BGSWorldLocation::GetSpace() const
{
    return pSpace;
}

// @f4 0x140008880  shared/tesforms/world/TESObjectCELL.h:1053
struct AIWorldLocation  // src: field offsets from the executable
{
    uint8_t pad00[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    void* linkedLocation;
};

// TESObjectCELL_GetWorldSpace: return the linked location unless the disabled bit is set.
void* TESObjectCELL_GetWorldSpace(AIWorldLocation* self)
{
    if (self->flags & 1)
        return nullptr;
    return self->linkedLocation;
}

// @f4 0x1400088a0  game/savegame/buffers/BGSLoadGameBuffer.h:87
namespace ns_BGSLoadGameBuffer_LoadData_float {
class BGSLoadGameBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_float(BGSLoadGameBuffer* apArg1, void* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_float

// @f4 0x1400088b0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QType {
extern uint8_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName[];

// Returns the address of a static object.
void* BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QType()
{
    return BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_QType

// @f4 0x1400088c0  game/savegame/buffers/BGSSaveGameBuffer.h:91
struct BGSSaveGameBuffer
{
    void* vtable;
    unsigned char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    void SaveData(const float& source, uint32_t byteCount, uint32_t writeFlags);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredCapacity);
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveGameBuffer* buffer, const void* source, uint32_t byteCount,
                   uint32_t elementSize, uint32_t writeFlags);

void BGSSaveGameBuffer::SaveData(const float& source, uint32_t byteCount, uint32_t writeFlags)
{
    if (byteCount == sizeof(float))
    {
        const float value = source;
        const uint32_t newSize = iBufferPosition + byteCount;
        if (newSize > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(this, newSize);
        *reinterpret_cast<float __unaligned*>(Buffer + iBufferPosition) = value;
        iBufferPosition = newSize;
    }
    else
    {
        BGSSaveGameBuffer_SaveDataEndian(this, &source, byteCount, sizeof(float), writeFlags);
    }
}

// @f4 0x14299fe60  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPointRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPointRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPointRadius);
}

// @f4 0x14299fe70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius

// @f4 0x14299fe80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPointRadius {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPointRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPointRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPointRadius);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPointRadius

// @f4 0x14299fe90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius

// @f4 0x14299fea0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName();
extern uint64_t BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName

// @f4 0x14299fec0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationPointRadius[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationPointRadius()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIWorldLocationPointRadius, 0);
}

// @f4 0x142b51630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPointRadius {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPointRadius()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationPointRadius

// @f4 0x142b51640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationPointRadius

// @f4 0x142b51650
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationPointRadius()
{
}

// @f4 0x142b51660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationPointRadius

// @f4 0x142b51670
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName {
void BSFixedString_dtor(void* object);
extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName()
{
    BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
}
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName
