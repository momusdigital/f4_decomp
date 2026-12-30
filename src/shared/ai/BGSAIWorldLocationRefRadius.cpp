// Functions of shared/ai/BGSAIWorldLocationRefRadius in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BaseFormComponent.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Setting.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/IAIWorldLocation.h"
#include "shared/ManagedObject.h"
#include "shared/Member18_Object.h"
#include "shared/RefCounted.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BGSTypedItem.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/IBSTCreator.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/TBO_InstanceData.h"
#include "shared/HandleManager.h"
#include "types/BGSWorldLocation.h"
#include "TESFileContainer.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"
#include "types/BGSAIWorldLocationRefRadius.h"

// @f4 0x14000b220  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSAIWorldLocationRefRadius_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14000b240  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSAIWorldLocationRefRadius_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSAIWorldLocationRefRadius_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14000b280  shared/ai/BGSAIWorldLocationRefRadius.cpp:46
namespace ns_BGSAIWorldLocationRefRadius_ctor {
// src: RTTI (??_7BGSAIWorldLocationRefRadius@@6B@) and PDB 1.10.155
struct BGSAIWorldLocationRefRadius {
    virtual ~BGSAIWorldLocationRefRadius() {}

    uint64_t locationRef;
    uint64_t radius;
    bool enabled;

    BGSAIWorldLocationRefRadius();
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius()
{
    memset(&locationRef, 0, sizeof(uint64_t));
    radius = 0;
    enabled = true;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_ctor

// @f4 0x14000b2b0  shared/ai/BGSAIWorldLocationRefRadius.cpp:55
namespace ns_BGSAIWorldLocationRefRadius_ctor_NiPointer_TESObjectREFR_float {
// src: PC_PDB_2019 0x14000b2b0


// A handle into the game's reference table.
template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;  // 0x00
};


// The base form of a reference. Only the vtable slot used by the constructor is
// declared; the slots before it are named by their vtable offsets.
class TESForm
{
public:
    virtual void slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void slot28();
    virtual void slot30();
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
    virtual bool IsUsable();
};

class TESObjectREFR;

// A placed reference. Only the members the constructor uses are named.
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool IsFurniture() const;

    unsigned long long unk000;  // 0x000
    unsigned long long unk008;  // 0x008
    unsigned long long unk010;  // 0x010
    unsigned long long unk018;  // 0x018
    unsigned long long unk020;  // 0x020
    unsigned long long unk028;  // 0x028
    unsigned long long unk030;  // 0x030
    unsigned long long unk038;  // 0x038
    unsigned long long unk040;  // 0x040
    unsigned long long unk048;  // 0x048
    unsigned long long unk050;  // 0x050
    unsigned long long unk058;  // 0x058
    unsigned long long unk060;  // 0x060
    unsigned long long unk068;  // 0x068
    unsigned long long unk070;  // 0x070
    unsigned long long unk078;  // 0x078
    unsigned long long unk080;  // 0x080
    unsigned long long unk088;  // 0x088
    unsigned long long unk090;  // 0x090
    unsigned long long unk098;  // 0x098
    unsigned long long unk0A0;  // 0x0a0
    unsigned long long unk0A8;  // 0x0a8
    unsigned long long unk0B0;  // 0x0b0
    unsigned long long unk0B8;  // 0x0b8
    unsigned long long unk0C0;  // 0x0c0
    unsigned long long unk0C8;  // 0x0c8
    unsigned long long unk0D0;  // 0x0d0
    unsigned long long unk0D8;  // 0x0d8
    TESForm* baseForm;          // 0x0e0
};

extern const float DEG_TO_RAD_BGSAIWorldLocationRefRadius;
extern const float fAIMinLocationHeight_uValue_str;
extern const float fAIFurnitureDestinationRadius_uValue_str;
extern const float fAIMarkerDestinationRadius_uValue_str;
extern const float fAIDistanceRadiusForceToMinLocation_uValue_str;
extern const float fFurnitureMarkerAngleTolerance_uValue_str;
extern const float fDefaultAngleTolerance_uValue_str;
extern const float fHeadingMarkerAngleTolerance_uValue_str;
extern const float fAIDistanceRadiusMinLocation_uValue_str;
extern TESForm* pXMarker;

// An AI world location that points at a reference with a radius.
class BGSAIWorldLocationRefRadius
{
public:
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius);

    virtual void slot00();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;  // 0x08
    float fRadius;                                                         // 0x0c
    float fHeight;                                                         // 0x10
    float fAngleTolerance;                                                 // 0x14
    bool bPreferSoftPathing;                                               // 0x18
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius)
    : hRef(aspRef->GetHandle())
{
    fRadius = 0.0f;
    fHeight = afRadius > fAIMinLocationHeight_uValue_str ? afRadius : fAIMinLocationHeight_uValue_str;
    TESForm* pBase = aspRef->baseForm;
    bPreferSoftPathing = true;
    if (pBase->IsUsable() || pBase == pXMarker)
    {
        fRadius = afRadius > fAIMarkerDestinationRadius_uValue_str ? afRadius : fAIMarkerDestinationRadius_uValue_str;
        fAngleTolerance = DEG_TO_RAD_BGSAIWorldLocationRefRadius * fHeadingMarkerAngleTolerance_uValue_str;
    }
    else if (aspRef->IsFurniture())
    {
        fRadius = afRadius > fAIFurnitureDestinationRadius_uValue_str ? afRadius : fAIFurnitureDestinationRadius_uValue_str;
        fAngleTolerance = fFurnitureMarkerAngleTolerance_uValue_str * DEG_TO_RAD_BGSAIWorldLocationRefRadius;
        bPreferSoftPathing = fAIFurnitureDestinationRadius_uValue_str >= afRadius;
    }
    else
    {
        bool preferSoft = fAIDistanceRadiusForceToMinLocation_uValue_str > afRadius;
        fAngleTolerance = fDefaultAngleTolerance_uValue_str * DEG_TO_RAD_BGSAIWorldLocationRefRadius;
        fRadius = preferSoft ? fAIDistanceRadiusMinLocation_uValue_str : afRadius;
        bPreferSoftPathing = preferSoft;
    }
}
}   // namespace ns_BGSAIWorldLocationRefRadius_ctor_NiPointer_TESObjectREFR_float

// @f4 0x14000b400  shared/ai/BGSAIWorldLocationRefRadius.cpp:89
namespace ns_BGSAIWorldLocationRefRadius_ctor_NiPointer_TESObjectREFR_float_2 {
class TESFile;

// A form with a size in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// A handle (an index into the handle table) that finds an object while it exists.  src: PC_PDB_2019 (class names);
// layout src: modding community (CommonLibF4)
template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A reference: one placed instance of a base object.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
    // src: PC_PDB_2019 (bound name)
    bool IsFurniture() const;
    char unk00[0xe0];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (data names)
extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation;
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
// The base object of heading markers.  src: reasoned
extern TESBoundObject* pXMarker;

// A place an actor can go to: a reference and the radius around it (its base, BGSTypedItem, is not modelled).  src:
// PC_PDB_2019 (class name, field names)
class BGSAIWorldLocationRefRadius {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight);
    virtual ~BGSAIWorldLocationRefRadius();
    BSPointerHandle<TESObjectREFR> hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight)
    : hRef(aspRef->GetHandle()), fRadius(0.0f),
      fHeight(afHeight > fAIMinLocationHeight.uValue.f ? afHeight : fAIMinLocationHeight.uValue.f)
{
    TESBoundObject* pBase = aspRef->pObjectReference;
    if (!pBase->IsHeadingMarker() && pBase != pXMarker) {
        if (aspRef->IsFurniture()) {
            fRadius = afRadius > fAIFurnitureDestinationRadius.uValue.f ? afRadius : fAIFurnitureDestinationRadius.uValue.f;
            fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * 0.017453292f;
            bPreferSoftPathing = fAIFurnitureDestinationRadius.uValue.f >= afRadius;
        } else {
            bool bForce = fAIDistanceRadiusForceToMinLocation.uValue.f > afRadius;
            fAngleTolerance = fDefaultAngleTolerance.uValue.f * 0.017453292f;
            if (bForce)
                afRadius = fAIDistanceRadiusMinLocation.uValue.f;
            fRadius = afRadius;
            bPreferSoftPathing = bForce;
        }
    } else {
        fRadius = afRadius > fAIMarkerDestinationRadius.uValue.f ? afRadius : fAIMarkerDestinationRadius.uValue.f;
        fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * 0.017453292f;
        bPreferSoftPathing = true;
    }
}
}   // namespace ns_BGSAIWorldLocationRefRadius_ctor_NiPointer_TESObjectREFR_float_2

// @f4 0x14000b560  shared/ai/BGSAIWorldLocationRefRadius.cpp:197
namespace ns_BGSAIWorldLocationRefRadius_Clone {
// addr: 0x14000b560
// src: RTTI, PC_PDB_2019 0x14000b560

extern __declspec(thread) int etMemContextS;

struct BSHandleRefObject
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};



struct BGSAIWorldLocationRefRadius;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out) throw();
BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius_Allocate_2(TESObjectREFR** spref, float radius, float height) throw();

struct MemContextScope
{
    int saved;
    MemContextScope(int ctx) throw() : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemContextScope() throw() { etMemContextS = saved; }
};

struct BGSAIWorldLocationRefRadius : IAIWorldLocation
{
    uint32_t hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;

    IAIWorldLocation* BGSAIWorldLocationRefRadius_Clone() const;
};


struct NiPointer
{
    TESObjectREFR* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefCount(); }
    operator TESObjectREFR*() const throw() { return m_pObject; }
};
IAIWorldLocation* BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius_Clone() const
{
    MemContextScope scope(0x70);
    TESObjectREFR* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&hRef, &spref);
    IAIWorldLocation* result = 0;
    {
        NiPointer ref;
        ref.m_pObject = spref;
        if (ref)
            result = BGSAIWorldLocationRefRadius_Allocate_2(&spref, fRadius, fHeight);
    }
    return result;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_Clone

// @f4 0x14000b620  shared/ai/BGSAIWorldLocationRefRadius.cpp:214
namespace ns_BGSAIWorldLocationRefRadius_GetRefDistanceSqFrom {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct NiPoint3A
{
    float x;
    float y;
    float z;

    float DistanceSquared(const NiPoint3A& other) const
    {
        const float dz = z - other.z;
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float zSquared = dz * dz;
        const float xSquared = dx * dx;
        const float ySquared = dy * dy;
        return ySquared + xSquared + zSquared;
    }
};

class TESFileArray;
struct TESObjectREFR
{
    const void* formVtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t formRuntimeData;
    NiRefObject handle;
    const void* inactiveGraphEventVtable;
    const void* animationEventVtable;
    const void* inventoryEventVtable;
    const void* animationGraphManagerVtable;
    const void* keywordFormVtable;
    const void* actorValueOwnerVtable;
    const void* mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t referenceStorage70;
    uint64_t referenceStorage78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t referenceStorage88;
    uint64_t referenceStorage90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t referenceStorageA0;
    uint64_t referenceStorageA8;
    uint64_t referenceStorageB0;
    uint64_t pParentCell;
    uint32_t data_Angle_x;
    NiPoint3A rotation;
    NiPoint3A data_Location;
};

struct ReferencePtr
{
    TESObjectREFR* reference;
};

struct BGSAIWorldLocationRefRadius
{
    virtual ~BGSAIWorldLocationRefRadius();
    virtual void Initialize();
    virtual void Clear();
    virtual bool Contains(const TESObjectREFR* reference);

    uint32_t centerHandle;

    float GetRefDistanceSqFrom(TESObjectREFR* candidate);
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, ReferencePtr* result);

float BGSAIWorldLocationRefRadius::GetRefDistanceSqFrom(TESObjectREFR* apThatRef)
{
    float distance = FLT_MAX;
    ReferencePtr spref = {nullptr};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&centerHandle, &spref);
    TESObjectREFR* reference = spref.reference;
    if (reference)
    {
        if (Contains(apThatRef))
            distance = reference->data_Location.DistanceSquared(apThatRef->data_Location);
        reference->handle.Release();
    }
    return distance;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_GetRefDistanceSqFrom

// @f4 0x14000b7e0  shared/ai/BGSAIWorldLocationRefRadius.cpp:249
namespace ns_BGSAIWorldLocationRefRadius_GetOrientation {
// BGSAIWorldLocationRefRadius, virtual function slot 6 (RTTI). Resolves the
// world-location reference to a radius value; returns 0.0f when unresolved.

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* handle, void** result);

// Ref-counted header at +0x20 of the resolved reference: vtable at +0x00,
// 32-bit reference count at +0x08; releasing the last count calls slot 1.
struct NiRefObject {
    virtual void slot0() {}
    virtual void releaseHook() {}
    long m_uiRefCount;   // +0x08
};

// The resolved world-location reference object.
struct ResolvedRef {
    int unk00;   // +0x00
    int unk04;   // +0x04
    int unk08;   // +0x08
    int unk0c;   // +0x0c
    int unk10;   // +0x10
    int unk14;   // +0x14
    int unk18;   // +0x18
    int unk1c;   // +0x1c
    NiRefObject counter;   // +0x20 (vtable +0x20, refCount +0x28)
    int unk30;   // +0x30
    int unk34;   // +0x34
    int unk38;   // +0x38
    int unk3c;   // +0x3c
    int unk40;   // +0x40
    int unk44;   // +0x44
    int unk48;   // +0x48
    int unk4c;   // +0x4c
    int unk50;   // +0x50
    int unk54;   // +0x54
    int unk58;   // +0x58
    int unk5c;   // +0x5c
    int unk60;   // +0x60
    int unk64;   // +0x64
    int unk68;   // +0x68
    int unk6c;   // +0x6c
    int unk70;   // +0x70
    int unk74;   // +0x74
    int unk78;   // +0x78
    int unk7c;   // +0x7c
    int unk80;   // +0x80
    int unk84;   // +0x84
    int unk88;   // +0x88
    int unk8c;   // +0x8c
    int unk90;   // +0x90
    int unk94;   // +0x94
    int unk98;   // +0x98
    int unk9c;   // +0x9c
    int unka0;   // +0xa0
    int unka4;   // +0xa4
    int unka8;   // +0xa8
    int unkac;   // +0xac
    int unkb0;   // +0xb0
    int unkb4;   // +0xb4
    int unkb8;   // +0xb8
    int unkbc;   // +0xbc
    int unkc0;   // +0xc0
    int unkc4;   // +0xc4
    float radius;   // +0xc8
};

struct BGSAIWorldLocationRefRadius {
    int unk00;   // +0x00 (vtable pointer)
    int unk04;   // +0x04
    unsigned int handle;   // +0x08
};

extern "C" float BGSAIWorldLocationRefRadius_GetOrientation(BGSAIWorldLocationRefRadius* self) {
    ResolvedRef* ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&self->handle, (void**)&ref);
    if (ref) {
        NiRefObject* counter = &ref->counter;
        float radius = ref->radius;
        long oldCount = _InterlockedExchangeAdd(&counter->m_uiRefCount, -1);
        if (((oldCount - 1) & 0x3ff) == 0) {
            counter->releaseHook();
        }
        return radius;
    }
    return 0.0f;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_GetOrientation

// @f4 0x14000b850  shared/ai/BGSAIWorldLocationRefRadius.cpp:256
extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* source, void** result);
extern uint8_t NiPoint3_INFINITY_POINT3;
}

class ReferenceState {
public:
    virtual void Slot0() = 0;
    virtual void Release() = 0;

    long count;
};

// src: target disassembly, resolves the value and releases the temporary reference.
void* ResolveReferencedValue(void* self)
{
    void* object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(static_cast<uint8_t*>(self) + 8, &object);

    if (object) {
        uint8_t* base = static_cast<uint8_t*>(object);
        void* value = base + 0xd0;
        ReferenceState* reference = reinterpret_cast<ReferenceState*>(base + 0x20);
        if ((_InterlockedDecrement(&reference->count) & 0x3ff) == 0)
            reference->Release();
        return value;
    }

    return &NiPoint3_INFINITY_POINT3;
}

// @f4 0x14000b8c0  shared/ai/BGSAIWorldLocationRefRadius.cpp:263
namespace ns_BGSAIWorldLocationRefRadius_GetParentCell {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0xb0];
    void* unk_b8;
};

extern "C" void* BGSAIWorldLocationRefRadius_GetParentCell(Cls* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(ptr) + 0xb8);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return rbx;
    }
    return nullptr;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_GetParentCell

// @f4 0x14000bac0  shared/ai/BGSAIWorldLocationRefRadius.cpp:314
namespace ns_BGSAIWorldLocationRefRadius_GetAsRef {
// BGSAIWorldLocationRefRadius_GetAsRef: returns the 32-bit handle at +0x08 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct BGSAIWorldLocationRefRadius {
    uint64_t unk00;  // 00
    uint32_t hRef;  // 08

    Handle BGSAIWorldLocationRefRadius_GetAsRef();
};

Handle BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius_GetAsRef()
{
    return Handle(hRef);
}
}   // namespace ns_BGSAIWorldLocationRefRadius_GetAsRef

// @f4 0x14000bad0  shared/ai/BGSAIWorldLocationRefRadius.cpp:325
float BGSAIWorldLocationRefRadius_GetPathingOrientAtEndTolerance(const BGSAIWorldLocationRefRadius* self) { return self->fAngleTolerance; }

// @f4 0x14000bae0  shared/ai/BGSAIWorldLocationRefRadius.cpp:336
namespace ns_BGSAIWorldLocationRefRadius_GetWorldLocation {
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;

struct NiRefObject {
    virtual void Func0() throw();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};

struct Obj {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    NiRefObject counter;
};


struct BGSWorldLocation {
    NiPoint3 Point;
    uint8_t padc[0x4];
    TESForm* pSpace;
};

struct Ptr {
    Obj* ptr;
    Ptr(Obj* p) throw() : ptr(p) {}
    ~Ptr() throw() {
        if (ptr) {
            NiRefObject* c = &ptr->counter;
            if ((_InterlockedDecrement(&c->m_uiRefCount) & 0x3ff) == 0) {
                c->DeleteThis();
            }
        }
    }
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, Obj** out) throw();
BGSWorldLocation* TESObjectREFR_GetWorldLocation(Obj* obj, BGSWorldLocation* tmp) throw();

class BGSAIWorldLocationRefRadius {
public:
    bool BGSAIWorldLocationRefRadius_GetWorldLocation(BGSWorldLocation& out);
};

bool BGSAIWorldLocationRefRadius::BGSAIWorldLocationRefRadius_GetWorldLocation(BGSWorldLocation& arWorldLocation)
{
    Obj* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(this + 8, &spref);
    Ptr h(spref);
    BGSWorldLocation tmp;
    BGSWorldLocation tmp2;
    BGSWorldLocation* src;
    if (h.ptr) {
        src = TESObjectREFR_GetWorldLocation(h.ptr, &tmp2);
    } else {
        tmp.Point.x = NiPoint3_INFINITY_POINT3;
        tmp.Point.y = NiPoint3_INFINITY_POINT3_y;
        tmp.Point.z = NiPoint3_INFINITY_POINT3_z;
        tmp.pSpace = nullptr;
        src = &tmp;
    }
    arWorldLocation.Point = src->Point;
    arWorldLocation.pSpace = src->pSpace;
    return h.ptr != nullptr;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_GetWorldLocation

// @f4 0x14000bbb0  shared/ai/BGSAIWorldLocationRefRadius.cpp:344
namespace ns_BGSAIWorldLocationRefRadius_IsValid {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;
template <class T, class Handle = UntypedHandle> class BSPointerHandle : public Handle {};

struct HandleEntry {
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool IsValid(const BSPointerHandle<T>& handle)
    {
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        bool valid = false;
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;

// Interface prefix through IsValid. The unnamed accessors are identified by
// their implementations in the two reference-backed location classes.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const;
    virtual void RecycleChildren() const;
    virtual bool IsRefInSameCellOrWorld(TESObjectREFR* ref) const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* ref) const;
    virtual bool IsRefAt(TESObjectREFR* ref) const;
    virtual float GetHeading() const;
    virtual const NiPoint3& GetPosition() const;
    virtual TESObjectCELL* GetCell() const;
    virtual TESWorldSpace* GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool UsesMinimumRadius() const;
    virtual float GetAngleTolerance() const;
    virtual bool GetWorldLocation(BGSWorldLocation& location) const;
    virtual bool IsRadiusLocation() const;
    virtual BSPointerHandle<TESObjectREFR> GetRefHandle() const;
    virtual bool IsValid() const;
};

class BGSAIWorldLocation : public IAIWorldLocation {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
public:
    virtual bool IsValid() const;
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    float radius;
    float height;
    float angleTolerance;
    bool usesMinimumRadius;
};

// src: PC_PDB_2019 0x14000bbb0
bool BGSAIWorldLocationRefRadius::IsValid() const
{
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(refHandle) &&
        (GetWorldSpace() || GetCell());
}
}   // namespace ns_BGSAIWorldLocationRefRadius_IsValid

// @f4 0x14000bc30  shared/ai/BGSAIWorldLocationRefRadius.cpp:350
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int BGSAIWorldLocationRefRadius_GetPreferSoftPathing(UnkObject* self) {
    return self->unk18;
}

// @f4 0x14000bc40  shared/ai/BGSAIWorldLocationRefRadius.cpp:356
namespace ns_BGSAIWorldLocationRefRadius_IsAirborne {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* self, void** out);

struct BGSAIWorldLocationRefRadius {
    uint8_t unk00[8];
    uint8_t unk08[0x18];
};

extern "C" bool BGSAIWorldLocationRefRadius_IsAirborne(BGSAIWorldLocationRefRadius* self)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(self->unk08, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        bool r = reinterpret_cast<bool(*)(void*)>(vtbl[0x5a])(ptr);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            reinterpret_cast<TESObjectREFR*>(rc)->GetFormComponentType();
        }
        return r;
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_IsAirborne

// @f4 0x14000bcc0  shared/ai/BGSAIWorldLocationRefRadius.cpp:363
void BGSAIWorldLocationRefRadius_SetRadius(BGSAIWorldLocationRefRadius* self, float v) { self->fRadius = v; }

// @f4 0x14000bdf0  shared/ai/BGSAIWorldLocationRefRadius.cpp:382
namespace ns_BGSAIWorldLocationRefRadius_LoadGame {
struct BGSAIWorldLocationRefRadius;

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct BGSAIWorldLocationRefRadius
{
	char pad00[0x8];
	Member8_Object hRef;
	Memberc_Object kc;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned __int64, void*);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void BGSAIWorldLocationRefRadius_LoadGame(BGSAIWorldLocationRefRadius* apThis, unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &apThis->hRef);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->kc, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k14, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k18, 1, 1);
}
}   // namespace ns_BGSAIWorldLocationRefRadius_LoadGame

// @f4 0x14000be70  shared/ai/BGSAIWorldLocationRefRadius.cpp:393
namespace ns_BGSAIWorldLocationRefRadius_InitLoadGame {
// src: RTTI (BGSAIWorldLocationRefRadius, virtual slot 26)
struct BGSAIWorldLocationRefRadius {
    virtual ~BGSAIWorldLocationRefRadius();

    void InitLoadGame();
};

// Empty override: this location type has nothing to do here.
void BGSAIWorldLocationRefRadius::InitLoadGame()
{
}
}   // namespace ns_BGSAIWorldLocationRefRadius_InitLoadGame

// @f4 0x14000be80  shared/ai/BGSAIWorldLocationRefRadius.cpp:120
namespace ns_BGSAIWorldLocationRefRadius_Allocate {
struct Handle
{
    uint32_t value;
};

struct BGSAIWorldLocationRefRadius
{
    void* vtable;
    Handle hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};

struct WorldLocationFactory
{
    virtual void Slot0();
    virtual BGSAIWorldLocationRefRadius* Allocate();
};

struct TESBoundObject
{
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual bool UseDefaultRadius();
};

struct TESObjectREFR
{
    uint8_t pad0[0xe0];
    TESBoundObject* data_pObjectReference;
};

struct RefPointer
{
    TESObjectREFR* object;
};

extern WorldLocationFactory* BGSAIWorldLocationRefRadius_LocFactory;
extern TESBoundObject* pXMarker;
extern float DEG_TO_RAD_BGSAIWorldLocationRefRadius;
extern float fAIFurnitureDestinationRadius_uValue_str;
extern float fAIMarkerDestinationRadius_uValue_str;
extern float fAIDistanceRadiusMinLocation_uValue_str;
extern float fAIDistanceRadiusForceToMinLocation_uValue_str;
extern float fAIMinLocationHeight_uValue_str;
extern float fFurnitureMarkerAngleTolerance_uValue_str;
extern float fHeadingMarkerAngleTolerance_uValue_str;
extern float fDefaultAngleTolerance_uValue_str;

Handle* TESObjectREFR_GetHandle(void*, void*);
unsigned char TESObjectREFR_IsFurniture(void*);

BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius_Allocate(const RefPointer& aspRef, float afRadius)
{

    BGSAIWorldLocationRefRadius* result = BGSAIWorldLocationRefRadius_LocFactory->Allocate();
    Handle handle;
    result->hRef.value = TESObjectREFR_GetHandle(aspRef.object, &handle)->value;

    float height = fAIMinLocationHeight_uValue_str;
    if (afRadius > fAIMinLocationHeight_uValue_str)
        height = afRadius;
    (&result->fHeight)[0] = height;

    TESBoundObject* baseObject = aspRef.object->data_pObjectReference;
    if (!(!baseObject->UseDefaultRadius() && baseObject != pXMarker)) {
        if (!(afRadius > fAIMarkerDestinationRadius_uValue_str))
            afRadius = fAIMarkerDestinationRadius_uValue_str;
        result->fRadius = afRadius;
        float angleTolerance = DEG_TO_RAD_BGSAIWorldLocationRefRadius * fHeadingMarkerAngleTolerance_uValue_str;
        auto* __restrict fieldPtr1 = &result->bPreferSoftPathing;
        (fieldPtr1)[0] = true;
        result->fAngleTolerance = angleTolerance;
    } else {
        if (TESObjectREFR_IsFurniture(aspRef.object) != 0)
        {
            float radius = fAIFurnitureDestinationRadius_uValue_str;
            if (afRadius > fAIFurnitureDestinationRadius_uValue_str)
                radius = afRadius;
            result->fRadius = radius;
            (&result->fAngleTolerance)[0] = fFurnitureMarkerAngleTolerance_uValue_str * DEG_TO_RAD_BGSAIWorldLocationRefRadius;
            (&result->bPreferSoftPathing)[0] = fAIFurnitureDestinationRadius_uValue_str >= afRadius;
            return result;
        }

        bool preferSoftPathing = fAIDistanceRadiusForceToMinLocation_uValue_str > afRadius;
        result->fAngleTolerance = fDefaultAngleTolerance_uValue_str * DEG_TO_RAD_BGSAIWorldLocationRefRadius;
        if (preferSoftPathing)
            afRadius = fAIDistanceRadiusMinLocation_uValue_str;
        result->fRadius = afRadius;
        result->bPreferSoftPathing = preferSoftPathing;
    }
    return result;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_Allocate

// @f4 0x14000bfd0  shared/ai/BGSAIWorldLocationRefRadius.cpp:160
namespace ns_BGSAIWorldLocationRefRadius_Allocate_2 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESFile;


class TESForm
{
public:
    virtual ~TESForm();
    // Slots 0x08-0xE8 are not used here.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    // Name is a guess: false in TESForm; TESObjectSTAT returns true for a form flag or one fixed form ID.
    virtual bool IsLocationMarker() const;

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};









class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESBoundObject : public TESForm {};
struct OBJ_REFR
{
    NiPoint3A rotation;                 // +00 guess
    NiPoint3A position;                 // +10 guess
    TESBoundObject* pBaseObject;         // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    BSPointerHandle<TESObjectREFR> GetHandle();
    bool IsFurniture() const;
};

extern SettingT<GameSettingCollection> fAIMinLocationHeight;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIFurnitureDestinationRadius;
extern SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIDistanceRadiusForceToMinLocation;
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;
extern SettingT<GameSettingCollection> fDefaultAngleTolerance;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BGSAIWorldLocation : public IAIWorldLocation {};

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>
{
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight);

    BSPointerHandle<TESObjectREFR> hRef;
    float fRadius;
    float fHeight;
    float fAngleTolerance;
    bool bPreferSoftPathing;
};


extern IBSTCreator<IAIWorldLocation>* BGSAIWorldLocationRefRadius_LocFactory;
extern TESBoundObject* pXMarker;
const float DEG_TO_RAD = 3.14159265358979323846f / 180.0f;

// src: PC_PDB_2019 0x14000bfd0
BGSAIWorldLocationRefRadius* BGSAIWorldLocationRefRadius::Allocate(
    const NiPointer<TESObjectREFR>& aspRef, float afRadius, float afHeight)
{
    BGSAIWorldLocationRefRadius* location = static_cast<BGSAIWorldLocationRefRadius*>(BGSAIWorldLocationRefRadius_LocFactory->Create());
    location->hRef = aspRef.m_pObject->GetHandle();
    location->fHeight = afHeight > fAIMinLocationHeight.uValue.f ? afHeight : fAIMinLocationHeight.uValue.f;

    TESBoundObject* baseObject = aspRef.m_pObject->data.pBaseObject;
    if (baseObject->IsLocationMarker() || baseObject == pXMarker)
    {
        location->fRadius = afRadius > fAIMarkerDestinationRadius.uValue.f ? afRadius : fAIMarkerDestinationRadius.uValue.f;
        location->fAngleTolerance = fHeadingMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
        location->bPreferSoftPathing = true;
    }
    else if (aspRef.m_pObject->IsFurniture())
    {
        location->fRadius = afRadius > fAIFurnitureDestinationRadius.uValue.f ? afRadius : fAIFurnitureDestinationRadius.uValue.f;
        location->fAngleTolerance = fFurnitureMarkerAngleTolerance.uValue.f * DEG_TO_RAD;
        location->bPreferSoftPathing = afRadius <= fAIFurnitureDestinationRadius.uValue.f;
    }
    else
    {
        bool useMinimum = afRadius < fAIDistanceRadiusForceToMinLocation.uValue.f;
        location->fAngleTolerance = fDefaultAngleTolerance.uValue.f * DEG_TO_RAD;
        location->fRadius = useMinimum ? fAIDistanceRadiusMinLocation.uValue.f : afRadius;
        location->bPreferSoftPathing = useMinimum;
    }
    return location;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_Allocate_2

// @f4 0x14000c140  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationRefRadius_lambda_c0db0c28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationRefRadius_lambda_c0db0c28_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_lambda_c0db0c28_operator_call

// @f4 0x14000c1c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationRefRadius_lambda_8c96de9a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationRefRadius_lambda_8c96de9a_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_lambda_8c96de9a_operator_call

// @f4 0x14000c250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationRefRadius_lambda_d3b3fbed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationRefRadius_lambda_d3b3fbed_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSAIWorldLocationRefRadius_lambda_d3b3fbed_operator_call

// @f4 0x14000c2a0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationRefRadius_lambda_d3b3fbed_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x14000c320  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationRefRadius_lambda_14563468_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAIWorldLocationRefRadius_lambda_14563468_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_lambda_14563468_operator_call

// @f4 0x14000c340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationRefRadius_lambda_14563468_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAIWorldLocationRefRadius_lambda_14563468_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationRefRadius_lambda_14563468_helper_func_cdecl

// @f4 0x14000c3a0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationRefRadius {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationRefRadius(void* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationRefRadius

// @f4 0x14000c400
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationRefRadius_scalar_deleting_dtor(void* object, uint32_t flags)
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

// @f4 0x14000c470  shared/ai/BGSAIWorldLocationRefRadius.h:60
float BGSAIWorldLocationRefRadius_GetRadius(const BGSAIWorldLocationRefRadius* self) { return self->fRadius; }

// @f4 0x14000c480  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_QType {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

class BGSAIWorldLocationRefRadius;
class BGSAIWorldLocation;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>::QType() const
{
    return &BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_QType

// @f4 0x14299ff80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius

// @f4 0x14299ffb0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSAIWorldLocationRefRadius(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x14299ffc0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationRefRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationRefRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationRefRadius);
}

// @f4 0x14299ffd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius

// @f4 0x14299ffe0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName

// @f4 0x1429a0000  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationRefRadius[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationRefRadius()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIWorldLocationRefRadius, 0);
}

// @f4 0x142b51730
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius {
// Reference-counted object: virtual slots, then a 32-bit count.
struct NiRefObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long m_uiRefCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    NiRefObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_Pathing;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; index >= 0; --index) {
        --cursor;
        NiRefObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSAIWorldLocationRefRadius

// @f4 0x142b51790
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationRefRadius()
{
}

// @f4 0x142b517a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationRefRadius

// @f4 0x142b517b0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName
