// Functions of shared/tesforms/world/TESObjectREFR_ExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "shared/ReadWriteLock.h"
#include "shared/TESEnchantableForm.h"
#include "shared/Form.h"
#include "types/BaseExtraList.h"

// @f4 0x14047e410  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:681
namespace ns_TESObjectREFR_GetCurrentCharge {
// The host holds the object that supplies a displayed numeric value and the
// source from which the current value is read.
struct TESObjectREFR {
    char pad0[0xe0];
    void* valueSource;   // +0xe0
    char pad1[0x18];
    void* readSource;    // +0x100
    float GetCurrentCharge();
};

extern "C" float real_bf800000;

extern "C" float ExtraDataList_GetCurrentCharge(void* source);
extern "C" uint16_t TESEnchantableForm_GetFormBaseCharge(void* valueSource, void* readSource);

float TESObjectREFR::GetCurrentCharge()
{
    float value = ExtraDataList_GetCurrentCharge(readSource);
    if (value == real_bf800000)
        return static_cast<float>(TESEnchantableForm_GetFormBaseCharge(valueSource, readSource));
    return value;
}
}   // namespace ns_TESObjectREFR_GetCurrentCharge

// @f4 0x14047e460  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1224
namespace ns_TESObjectREFR_SetCurrentCharge {
class TESBoundObject : public TESForm {
public:
    virtual ~TESBoundObject();
};



struct BSExtraData {
    uint8_t pad0[0x18];
    float fCharge;
};


struct ExtraDataList;

extern void ExtraDataList_RemoveExtra_BSExtraData(ExtraDataList* list, BSExtraData* extra, bool freeMem);
extern BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* base, uint8_t type);
extern void ExtraDataList_SetCurrentCharge(ExtraDataList* list, float val);
extern uint16_t TESEnchantableForm_GetFormBaseCharge(TESForm* form, const ExtraDataList* list);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct AutoReadLock {
    BSReadWriteLock* lock;
    void Enter(BSReadWriteLock& l) {
        lock = &l;
        BSReadWriteLock_LockForRead(lock);
    }
    void Leave() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct ExtraDataList {
    uint64_t pad0;
    BaseExtraList base;
    BSReadWriteLock lock;

    BSExtraData* GetByType(uint8_t type) {
        AutoReadLock guard;
        guard.Enter(lock);
        BSExtraData* extra = BaseExtraList_GetExtraData(&base, type);
        guard.Leave();
        return extra;
    }
};

class TESObjectREFR {
public:
    uint8_t pad0[0xe0];
    TESBoundObject* pObjectReference;
    uint8_t padE8[0x18];
    ExtraDataList* spExtraList;

    // src: PC_PDB_2019 0x14047e460
    void SetCurrentCharge(float afVal);
};

void TESObjectREFR::SetCurrentCharge(float afVal) {
    if (dynamic_cast<TESEnchantableForm*>(pObjectReference)) {
        float baseCharge = static_cast<float>(TESEnchantableForm_GetFormBaseCharge(pObjectReference, spExtraList));
        BSExtraData* extra = spExtraList->GetByType(0x28);
        if (extra) {
            if (afVal == baseCharge) {
                ExtraDataList_RemoveExtra_BSExtraData(spExtraList, extra, true);
            } else {
                extra->fCharge = afVal;
            }
        } else if (afVal != baseCharge) {
            ExtraDataList_SetCurrentCharge(spExtraList, afVal);
        }
    }
}
}   // namespace ns_TESObjectREFR_SetCurrentCharge

// @f4 0x14047e610  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1316
namespace ns_TESObjectREFR_GetRadius {
class TESObjectLIGH;

// src: RTTI
class ExtraDataList {
public:
    float GetRadius() const;
};

// src: RTTI
class TESForm {
public:
    enum FormType {
        kFormType_LIGH = 0x22,   // src: modding community
        kFormType_STAT = 0x24,
        kFormType_PROJ = 0x33,
    };

    FormType GetFormType() const { return static_cast<FormType>(formType); }

    void* vtable;
    uint8_t unk08[0x10 - 0x08];
    uint32_t formFlags;
    uint32_t formID;
    uint8_t unk18[0x1a - 0x18];
    uint8_t formType;
    uint8_t unk1B[0x20 - 0x1b];
};

class TESBoundObject : public TESForm {
};

// src: RTTI
class TESObjectLIGH : public TESBoundObject {
public:
    uint8_t unk20[0x14c - 0x20];
    uint32_t radius;
};

// src: RTTI
class BGSProjectile : public TESBoundObject {
public:
    uint8_t unk20[0xd0 - 0x20];
    TESObjectLIGH* light;
};

// src: PC_PDB_2019
struct LOADED_REF_DATA {
    uint8_t unk00[0x1c];
    float fRadius;   // cached radius; negative until computed
};

// src: PC_PDB_2019
struct OBJ_REFR {
    uint8_t unk00[0x20];
    TESBoundObject* objectReference;
    uint8_t unk28[0x30 - 0x28];
};

inline bool IsNearZero(float value, float epsilon)
{
    if (value > 0.0f) {
        return value < epsilon;
    }
    return -value < epsilon;
}

extern TESBoundObject* pMapMarker;
extern int iMapMarkerRevealDistance_uValue_str;

// src: PC_PDB_2019 (layout)
class TESObjectCELL;
class BGSInventoryList;
class TESObjectREFR : public TESForm {
public:
    bool HasRadiusOverride() const { return (formFlags >> 13) & 1; }

    float GetRadius() const;
    bool IsMarker() const;

    uint8_t unk20[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x14047e610
float TESObjectREFR::GetRadius() const
{
    if (pLoadedData && pLoadedData->fRadius >= 0.0f) {
        return pLoadedData->fRadius;
    }
    float radius = 0.0f;
    if (IsMarker() && HasRadiusOverride()) {
        radius = spExtraList->GetRadius();
    }
    TESBoundObject* base = data.objectReference;
    switch (base->GetFormType()) {
    case kFormType_LIGH: {
        uint32_t lightRadius = static_cast<TESObjectLIGH*>(base)->radius;
        radius = spExtraList->GetRadius() + static_cast<float>(lightRadius);
        break;
    }
    case kFormType_STAT:
        if (base == pMapMarker) {
            radius = spExtraList->GetRadius();
            if (IsNearZero(radius, 0.001f)) {
                radius = static_cast<float>(iMapMarkerRevealDistance_uValue_str);
            }
        }
        break;
    case kFormType_PROJ: {
        TESObjectLIGH* light = static_cast<BGSProjectile*>(base)->light;
        if (light) {
            radius = static_cast<float>(light->radius);
        } else {
            radius = 0.0f;
        }
        radius += spExtraList->GetRadius();
        break;
    }
    }
    if (pLoadedData) {
        pLoadedData->fRadius = radius;
    }
    return radius;
}
}   // namespace ns_TESObjectREFR_GetRadius

// @f4 0x14047e920  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1470
extern float real_7f7fffff; // the "no value" marker

float ExtraDataList_GetLightFade(void* value);


// src: reasoned
struct Owner
{
    float TESObjectREFR_GetFade(float base);

    uint8_t         unk000[0xE0];
    Form* form;   // 0xE0
    uint8_t         unk0E8[0x18];
    void*           value;  // 0x100
};

// For form type 0x22, adds the owner's value to the base (keeping the "no value" marker); otherwise the base.
float Owner::TESObjectREFR_GetFade(float base)
{
    if (form->formType == 0x22)
    {
        float v = ExtraDataList_GetLightFade(value);
        if (v == real_7f7fffff)
            return real_7f7fffff;
        return v + base;
    }
    return base;
}

// @f4 0x14047e9e0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1517
namespace ns_TESObjectREFR_GetEndDistanceCap {

// src: PDB 1.10.155
struct __declspec(align(16)) OBJ_REFR
{
    uint8_t pad00[0x20];        // Angle, Location
    TESForm* pObjectReference;
};

struct ExtraDataList
{
    float GetLightEndDistanceCap() const;
};

// src: PDB 1.10.155
class TESObjectCELL;
struct TESObjectREFR
{
    uint8_t pad00[0xb8];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t padF0[0x10];        // pLoadedData, pInventoryList
    ExtraDataList* spExtraList;

    float GetRadius() const;
    float GetEndDistanceCap() const;
};

// src: PC_PDB_2019 0x14047e9e0
float TESObjectREFR::GetEndDistanceCap() const
{
    float result = 0.0f;
    if (data.pObjectReference->cFormType == 34)
    {
        result = spExtraList->GetLightEndDistanceCap();
        if (result == 0.0f)
            result = GetRadius();
    }
    return result;
}
}   // namespace ns_TESObjectREFR_GetEndDistanceCap

// @f4 0x14047ead0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1589
float ExtraDataList_GetLightSpotNearClip(void* source);

// The data the value is read from.
struct Item
{
    uint8_t unk00[0x1a];
    uint8_t kind;    // 0x1a: only kind 0x22 carries a value
    uint8_t unk1b[0x160 - 0x1b];
    float value;     // 0x160
};

// The actor that owns the item and the value source.
struct Holder
{
    uint8_t unk00[0xe0];
    Item* item;      // 0xe0
    uint8_t unkE8[0x100 - 0xe8];
    void* source;    // 0x100
};

// The value of an item of the expected kind, 0.0f for any other kind and when
// the source reports none.
float TESObjectREFR_GetLightSpotNearClip(Holder* self)
{
    float result = 0.0f;
    if (self->item->kind == 0x22)
    {
        result = ExtraDataList_GetLightSpotNearClip(self->source);
        if (result == 0.0f)
            result = self->item->value;
    }
    return result;
}

// @f4 0x14047ec50  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:1674
namespace ns_TESObjectREFR_SetTimeLeft {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);  // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

// An extra-data entry holding one float.
struct FloatExtraData {
    void* vftable;   // 00
    void* next;      // 08
    uint8_t type;    // 10
    char pad11[7];
    float value;     // 18
};

struct ExtraDataEntries {
    void* head;
};

// The extra-data list of a reference: entries, then their lock.
struct ExtraDataList {
    void* vftable;              // 00
    ExtraDataEntries entries;   // 08
    char pad10[0x10];
    ReadWriteLock lock;         // 20

    inline FloatExtraData* GetByType(uint8_t type);
};
// Find the entry of a type.
FloatExtraData* BaseExtraList_GetExtraData(ExtraDataEntries* entries, uint8_t type) throw();

// Find the entry of a type under the read lock.
inline FloatExtraData* ExtraDataList::GetByType(uint8_t type)
{
    ReadLockGuard guard(&lock);
    return BaseExtraList_GetExtraData(&entries, type);
}
// Remove an entry (and free it).
void ExtraDataList_RemoveExtra_BSExtraData(ExtraDataList* list, FloatExtraData* entry, bool free);
// Add a float entry of type 0x27.
void ExtraDataList_SetTimeLeft(ExtraDataList* list, float value);

// The base object of a reference; form type 0x22 carries a default for the value.
struct BaseObject {
    char pad00[0x1a];
    uint8_t formType;  // 1A
    char pad1b[0x12d];
    int32_t defaultValue;  // 148
};

struct TESObjectREFR {
    char pad00[0xe0];
    BaseObject* baseObject;  // E0
    char padE8[0x18];
    ExtraDataList* extraList;  // 100

    void TESObjectREFR_SetTimeLeft(float value);
};

// Store `value` in the reference's type-0x27 extra data; drop the entry when it equals the base object's default.
void TESObjectREFR::TESObjectREFR_SetTimeLeft(float afVal)
{
    BaseObject* base = baseObject->formType == 0x22 ? baseObject : NULL;
    if (base == NULL)
    {
        return;
    }
    FloatExtraData* extra = extraList->GetByType(0x27);
    if (extra != NULL)
    {
        if (afVal == static_cast<float>(base->defaultValue))
        {
            ExtraDataList_RemoveExtra_BSExtraData(extraList, extra, true);
        }
        else
        {
            extra->value = afVal;
        }
    }
    else if (afVal != static_cast<float>(base->defaultValue))
    {
        ExtraDataList_SetTimeLeft(extraList, afVal);
    }
}
}   // namespace ns_TESObjectREFR_SetTimeLeft

// @f4 0x1404807a0  shared/tesforms/world/TESObjectREFR_ExtraData.cpp:2392
class TESBoundObject;
class MultiBoundMarkerData {
public:
    NiPoint3 halfExtent;
};

class BGSPrimitive {
public:
    void* vtable;
    unsigned int type;
    NiPoint3 halfExtent;
};

class ExtraDataList {
public:
    MultiBoundMarkerData* GetMultiBoundData() const;
    BGSPrimitive* GetPrimitive() const;
};

extern TESBoundObject* pBoundMarker;
extern TESBoundObject* pRoomMarker;
extern const NiPoint3 MultiBoundMarkerData_DefHalfExtents;

class TESObjectREFR {
public:
    const NiPoint3& GetMultiBoundHalfExtent();

    char pad00[0xe0];
    TESBoundObject* baseObject;
    char padE8[0x18];
    ExtraDataList* spExtraList;
};

// src: PC_PDB_2019 0x1404807a0
const NiPoint3& TESObjectREFR::GetMultiBoundHalfExtent()
{
    MultiBoundMarkerData* marker = nullptr;
    if (baseObject == pBoundMarker || baseObject == pRoomMarker)
        marker = spExtraList->GetMultiBoundData();

    if (BGSPrimitive* primitive = spExtraList->GetPrimitive()) {
        if (marker) {
            // Q14: Snapshot the marker extent before the primitive extent.
            const NiPoint3 oldExtent = marker->halfExtent;
            const NiPoint3 extent = primitive->halfExtent;
            if (extent.x != oldExtent.x || extent.y != oldExtent.y || extent.z != oldExtent.z)
                marker->halfExtent = extent;
        }
        return primitive->halfExtent;
    }

    if (marker)
        return marker->halfExtent;
    return MultiBoundMarkerData_DefHalfExtents;
}
