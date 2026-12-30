// Functions of game/interface/hud/HUDCompassMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "Scaleform_GFx_Value.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/HUDCompassMarkerBase.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDCompassMarker.h"

// @f4 0x140a211c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCompassMarker_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCompassMarker_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCompassMarker_lambda_3917b636_operator_call

// @f4 0x140a21210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompassMarker_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCompassMarker_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCompassMarker_lambda_4b841932_operator_call

// @f4 0x140a21450  game/interface/hud/HUDCompassMarker.cpp:82

void BSGFxShaderFXTarget_SetToHUDColor(HUDCompassMarkerBase* object, uint8_t value);  // takes the object and the byte

// src: reasoned name (one instance of a forwarding template). Calls 0x1420f1d40 with the object and its byte at +0xb0.
void HUDCompassMarkerBase::SetCompassMarkerColor()
{
    BSGFxShaderFXTarget_SetToHUDColor(this, bShowHUDWarningColor);
}

// @f4 0x140a21470  game/interface/hud/HUDCompassMarker.cpp:37
namespace ns_HUDCompassMarkerBase_ctor {
struct HUDCompassMarkerBase;

struct HUDCompassMarkerBase
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	unsigned char bShowHUDWarningColor;
};

extern void* HUDCompassMarkerBase_vftable_BSGFxDisplayObject[];
extern void* HUDCompassMarkerBase_vftable_BSTEventSink[];
void BSGFxShaderFXTarget_ctor_BSGFxDisplayObject();
void BSGFxShaderFXTarget_SetToHUDColor(HUDCompassMarkerBase*, unsigned int);

HUDCompassMarkerBase* HUDCompassMarkerBase_ctor(HUDCompassMarkerBase* apThis)
{
	BSGFxShaderFXTarget_ctor_BSGFxDisplayObject();
	apThis->pVtable = HUDCompassMarkerBase_vftable_BSGFxDisplayObject;
	apThis->bShowHUDWarningColor = 0;
	apThis->pVtable50 = HUDCompassMarkerBase_vftable_BSTEventSink;
	BSGFxShaderFXTarget_SetToHUDColor(apThis, 0);
	return apThis;
}
}   // namespace ns_HUDCompassMarkerBase_ctor

// @f4 0x140a214c0  game/interface/hud/HUDCompassMarker.cpp:91
namespace ns_HUDCompassDirectionMarker_ctor {
struct HUDCompassDirectionMarker
{
    void* m0;
    uint8_t pad8[0x48];
    void* m50;
    uint8_t pad58[0x58];
    unsigned char bShowHUDWarningColor;
    uint8_t padb1[0x7];
    unsigned char mb8;
    uint8_t padb9[0x7];
    unsigned char mc0;
    uint8_t padc1[0x47];
    float fHeading;
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

struct GFxValue
{
    void* m0;
    uint32_t m8;
    uint32_t padc;
    void* m10;
};

struct DisplayObjectInit
{
    uint8_t pad0[0xe0];
    void* symbolName_pData;
    void* instanceName_pData;
    uint8_t padf0[0x8];
    void* initArgs_Data_Data;
    uint64_t initArgs_Data_Size;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char HUDCompassMarkerBase_vftable_BSGFxDisplayObject[];
extern unsigned char HUDCompassMarkerBase_vftable_BSTEventSink[];
extern unsigned char HUDCompassDirectionMarker_vftable_BSGFxDisplayObject[];
extern unsigned char HUDCompassDirectionMarker_vftable_BSTEventSink[];
void Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(void*, void*);
void BSFixedStringCS_dtor(void*);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* BSGFxObject_GetMember(void*, void*, const char*);
void BSGFxObject_SetMemberString(void*, const char*, const char*);
void BSGFxShaderFXTarget_ctor_BSGFxDisplayObject(void*, void*, void*);
void BSGFxShaderFXTarget_SetToHUDColor(void*, int);
void* BSGFxDisplayObject_DisplayObjectInit_ctor_char(void*, const char*);
void BSGFxDisplayObject_ctor_Scaleform_Value(void*, void*);
bool BSGFxDisplayObject_SetText(void*, void*);

HUDCompassDirectionMarker* HUDCompassDirectionMarker_ctor(HUDCompassDirectionMarker* apThis, void* arParentObject, float afDirection, void* apLocalizationString)
{
    DisplayObjectInit init;
    GFxValue direction;
    void* pInit = BSGFxDisplayObject_DisplayObjectInit_ctor_char(&init, "DirectionMarkerWidget");
    BSGFxShaderFXTarget_ctor_BSGFxDisplayObject(apThis, arParentObject, pInit);
    apThis->m0 = HUDCompassMarkerBase_vftable_BSGFxDisplayObject;
    apThis->m50 = HUDCompassMarkerBase_vftable_BSTEventSink;
    apThis->bShowHUDWarningColor = 0;
    BSGFxShaderFXTarget_SetToHUDColor(apThis, 0);
    Scaleform_ConstructorCPP_Scaleform_GFx_MemberValue_DestructArray(init.initArgs_Data_Data, (void*)(init.initArgs_Data_Size));
    if (init.initArgs_Data_Data != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(init.initArgs_Data_Data);
    }
    BSFixedStringCS_dtor(&init.instanceName_pData);
    BSFixedStringCS_dtor(&init.symbolName_pData);
    apThis->m0 = HUDCompassDirectionMarker_vftable_BSGFxDisplayObject;
    apThis->m50 = HUDCompassDirectionMarker_vftable_BSTEventSink;
    void* result = BSGFxObject_GetMember((uint8_t*)apThis + 8, &direction, "Direction_tf");
    BSGFxDisplayObject_ctor_Scaleform_Value(&apThis->mb8, result);
    uint32_t flags = direction.m8;
    if (((uint8_t)(flags >> 6) & 1) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(direction.m0, &direction, direction.m10);
    }
    apThis->fHeading = afDirection;
    BSGFxObject_SetMemberString(&apThis->mc0, "autoSize", "center");
    BSGFxDisplayObject_SetText(&apThis->mb8, apLocalizationString);
    return apThis;
}
}   // namespace ns_HUDCompassDirectionMarker_ctor

// @f4 0x140a21d80  game/interface/hud/HUDCompassMarker.cpp:202
namespace ns_HUDCompassMarker_SetCompassMarkerDataInvalid {
// HUDCompassMarker_SetCompassMarkerDataInvalid: sets the 32-bit value at +0xDC to zero.
// src: reasoned (name unknown)
struct HUDCompassMarker {
    uint64_t unk00;  // 00
    uint64_t pObjectInterface;  // 08
    uint64_t unk10;  // 10
    uint64_t mValue;  // 18
    uint64_t DataAux;  // 20
    uint64_t pFunctionsA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pParentDisplayObject;  // 40
    uint64_t InitialState;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ShaderFXObjectsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t CompassMarkerData_MovieCoords;  // C8
    uint64_t unkD0;  // D0
    uint32_t CompassMarkerData_fMarkerDisplayDistance;  // D8
    uint32_t CompassMarkerData_eMarkerIconType;  // DC

    void HUDCompassMarker_SetCompassMarkerDataInvalid();
};

void HUDCompassMarker::HUDCompassMarker_SetCompassMarkerDataInvalid()
{
    CompassMarkerData_eMarkerIconType = 0;
}
}   // namespace ns_HUDCompassMarker_SetCompassMarkerDataInvalid

// @f4 0x140a21da0  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& HUDCompassMarker_lambda_684490c1_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::HUDCompassMarker_lambda_684490c1_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x140a21db0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCompassMarker_lambda_684490c1_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCompassMarker_lambda_684490c1_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCompassMarker_lambda_684490c1_operator_call

// @f4 0x140a21e30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDCompassMarker_lambda_84e30d7b_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDCompassMarker_lambda_84e30d7b_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDCompassMarker_lambda_84e30d7b_operator_call

// @f4 0x140a21ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompassMarker_lambda_305c46d4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCompassMarker_lambda_305c46d4_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCompassMarker_lambda_305c46d4_operator_call

// @f4 0x140a21f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompassMarker_lambda_305c46d4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDCompassMarker_lambda_305c46d4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDCompassMarker_lambda_305c46d4_helper_func_cdecl

// @f4 0x140a21f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDCompassMarker_lambda_3b02fd82_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDCompassMarker_lambda_3b02fd82_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDCompassMarker_lambda_3b02fd82_operator_call

// @f4 0x140a21fb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDCompassMarker_lambda_3b02fd82_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x140a22000  game/interface/UIUtils.h:75
// src: modding community (BSFixedString: equal strings share one pool entry)
class BSFixedString {
public:
    BSFixedString& BSFixedStringCS_operator_assign(const BSFixedString& other);  // takes the other's entry

    void* data;
};

// src: reasoned name. Points the string at the other's entry; returns whether it changed.
bool UIUtils_IfDifferentThenUpdate_BSFixedStringCS(BSFixedString* string, const BSFixedString* other)
{
    if (string->data != other->data) {
        string->BSFixedStringCS_operator_assign(*other);
        return true;
    }
    return false;
}

// @f4 0x140a220e0  Scaleform/src/gfx/gfx_player.h:842
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}

// @f4 0x140a221a0
namespace ns_HUDCompassDirectionMarker_dtor {
// HUDCompassDirectionMarker_dtor: runs BSGFxDisplayObject_dtor on its part at +0xB8, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct BSGFxDisplayObject {
    uint64_t unk00;  // 00

    void BSGFxDisplayObject_dtor();
};

struct HUDCompassDirectionMarker {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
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
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    BSGFxDisplayObject part;  // B8

    void BSGFxShaderFXTarget_dtor();
    void HUDCompassDirectionMarker_dtor();
};

void HUDCompassDirectionMarker::HUDCompassDirectionMarker_dtor()
{
    part.BSGFxDisplayObject_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace ns_HUDCompassDirectionMarker_dtor

// @f4 0x140a221d0
namespace ns_HUDCompassMarker_dtor {


struct HUDCompassMarker
{
    uint8_t baseState[0xf0];
    BSFixedStringCS MajorFrameLabel;
    BSFixedStringCS MinorFrameLabel;
    BSGFxDisplayObject* primary;
    BSGFxDisplayObject* secondary;

    void HUDCompassMarker_dtor();
};

void BSFixedStringCS_dtor(BSFixedStringCS* name);
void BSGFxShaderFXTarget_dtor(HUDCompassMarker* resources);

void HUDCompassMarker::HUDCompassMarker_dtor()
{
    delete secondary;
    delete primary;
    BSFixedStringCS_dtor(&MinorFrameLabel);
    BSFixedStringCS_dtor(&MajorFrameLabel);
    BSGFxShaderFXTarget_dtor(this);
}
}   // namespace ns_HUDCompassMarker_dtor

// @f4 0x140a22240  VC/Memory:1381
struct Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    Base* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* rhs) {
    if (this != rhs) {
        Base* np = rhs->p;
        rhs->p = 0;
        Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}

// @f4 0x140a22338
// src: RTTI, display state inferred from the event sink's position
struct ApplyColorUpdateEvent;

class HUDCompassDirectionMarker : public BSGFxDisplayObject,
                                  public BSTEventSink<ApplyColorUpdateEvent>
{
public:
    virtual ~HUDCompassDirectionMarker();
};

// src: RTTI, virtual destruction through either base
inline HUDCompassDirectionMarker::~HUDCompassDirectionMarker()
{
}

// Q14: Instantiate construction and destruction so both virtual tables are emitted.
template class std::allocator<HUDCompassDirectionMarker>;

// @f4 0x140a22344
namespace ns_HUDCompassMarker_vector_deleting_dtor {
struct HUDCompassMarkerPrimaryBase {
    virtual ~HUDCompassMarkerPrimaryBase();
    char pad[0x48];
};

struct HUDCompassMarkerSecondaryBase {
    virtual ~HUDCompassMarkerSecondaryBase();
};



template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<HUDCompassMarker>();
}   // namespace ns_HUDCompassMarker_vector_deleting_dtor

// @f4 0x140a22350
namespace ns_HUDCompassMarkerBase_vector_deleting_dtor {
struct HUDCompassMarkerBasePrimaryBase {
    virtual ~HUDCompassMarkerBasePrimaryBase();
    char pad[0x48];
};

struct HUDCompassMarkerBaseSecondaryBase {
    virtual ~HUDCompassMarkerBaseSecondaryBase();
};

class HUDCompassMarkerBase : public HUDCompassMarkerBasePrimaryBase, public HUDCompassMarkerBaseSecondaryBase {
public:
    // src: RTTI 0x140a22350
    virtual ~HUDCompassMarkerBase();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<HUDCompassMarkerBase>();
}   // namespace ns_HUDCompassMarkerBase_vector_deleting_dtor

// @f4 0x140a22360
namespace ns_HUDCompassDirectionMarker_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (HUDCompassDirectionMarker), seen only as the member destroyed at +0xb8.
struct HUDCompassDirectionMarker {
    char unk000[0xb8];
    char member[8];  // b8
};

void BSGFxDisplayObject_dtor(void* member);  // the member's destructor
void BSGFxShaderFXTarget_dtor(void* object);  // the base part (destructor of the base class)

// src: RTTI (slot 0 of HUDCompassDirectionMarker's vtable: its scalar deleting destructor, written out). Destroys the member at
// +0xb8 and the base part (destructor of the base class), then returns the memory to the engine heap when bit 0 of flags is set.
void* HUDCompassDirectionMarker_scalar_deleting_dtor(HUDCompassDirectionMarker* object, unsigned int flags)
{
    BSGFxDisplayObject_dtor(object->member);
    BSGFxShaderFXTarget_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HUDCompassDirectionMarker_scalar_deleting_dtor

// @f4 0x140a223d0
namespace ns_HUDCompassMarker_scalar_deleting_dtor {
struct HUDCompassMarker;
struct BSGFxDisplayObject;
struct Object3;

struct HUDCompassMarker
{
    uint8_t pad0[0xf0];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x7];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x7];
    Object3* spLocationIcon_mc; // +0x100
    BSGFxDisplayObject* spMarkerShape_mc; // +0x108
};

struct BSGFxDisplayObject
{
    virtual void* vf0(int);
};

struct Object3
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);
void* BSGFxShaderFXTarget_dtor(void*);

void* HUDCompassMarker_scalar_deleting_dtor(HUDCompassMarker* apArg1, int apArg2)
{
    if (apArg1->spMarkerShape_mc != 0)
    {
        apArg1->spMarkerShape_mc->vf0(1);
    }
    if (apArg1->spLocationIcon_mc != 0)
    {
        apArg1->spLocationIcon_mc->vf0(1);
    }
    BSFixedStringCS_dtor(&apArg1->mf8);
    BSFixedStringCS_dtor(&apArg1->mf0);
    BSGFxShaderFXTarget_dtor(apArg1);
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
}   // namespace ns_HUDCompassMarker_scalar_deleting_dtor

// @f4 0x140a22470
namespace ns_HUDCompassMarkerBase_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSGFxShaderFXTarget_dtor(void*, int);

void* HUDCompassMarkerBase_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSGFxShaderFXTarget_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDCompassMarkerBase_scalar_deleting_dtor

// @f4 0x140a224e0  game/interface/hud/HUDCompassMarker.h:52
namespace ns_HUDCompassDirectionMarker_CanBeVisible {
class HUDCompassDirectionMarker;

bool HUDCompassDirectionMarker_CanBeVisible(const HUDCompassDirectionMarker*)
{
    return true;
}
}   // namespace ns_HUDCompassDirectionMarker_CanBeVisible

// @f4 0x140a224f0  game/interface/hud/HUDCompassMarker.h:69
namespace ns_HUDCompassMarker_CanBeVisible {
// HUDCompassMarker_CanBeVisible: whether the 32-bit value at +0xDC is not zero.
// src: reasoned (name unknown)
struct HUDCompassMarker {
    uint64_t unk00;  // 00
    uint64_t pObjectInterface;  // 08
    uint64_t unk10;  // 10
    uint64_t mValue;  // 18
    uint64_t DataAux;  // 20
    uint64_t pFunctionsA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pParentDisplayObject;  // 40
    uint64_t InitialState;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ShaderFXObjectsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t CompassMarkerData_MovieCoords;  // C8
    uint64_t unkD0;  // D0
    uint32_t CompassMarkerData_fMarkerDisplayDistance;  // D8
    uint32_t CompassMarkerData_eMarkerIconType;  // DC

    bool HUDCompassMarker_CanBeVisible();
};

bool HUDCompassMarker::HUDCompassMarker_CanBeVisible()
{
    return CompassMarkerData_eMarkerIconType != 0;
}
}   // namespace ns_HUDCompassMarker_CanBeVisible

// @f4 0x140a22500  game/interface/hud/HUDCompassMarker.h:54
namespace ns_HUDCompassDirectionMarker_CanStickToSides {
class HUDCompassDirectionMarker;

bool HUDCompassDirectionMarker_CanStickToSides(const HUDCompassDirectionMarker*)
{
    return false;
}
}   // namespace ns_HUDCompassDirectionMarker_CanStickToSides

// @f4 0x140a22510  game/interface/hud/HUDCompassMarker.h:71
// src: reasoned name. An object with a 32-bit kind at +0xdc.
struct KindAtdc {
    char unk00[0xdc];
    uint32_t kind;  // dc
};

// src: reasoned name (one instance of a test template). Whether the kind is between 1 and 2.
bool HUDCompassMarker_CanStickToSides(const KindAtdc* object)
{
    return object->kind - 1 <= 1;
}

// @f4 0x140a22520  bscore/bsstring.h:607
// A fixed-capacity buffer: data at 0x20, capacity at 0x2a.
struct Buffer
{
    int BSStringT_char_32_FixedLengthMemoryManagementPol_CopyFrom(size_t offset, const char* source, size_t count);

    uint8_t  unk00[0x20];
    char*    data;     // 0x20
    uint8_t  unk28[2];
    uint16_t capacity; // 0x2a
};

// Copies into the buffer at offset, clamped to the space left; memmove when the ranges overlap.
int Buffer::BSStringT_char_32_FixedLengthMemoryManagementPol_CopyFrom(size_t offset, const char* source, size_t count)
{
    size_t available = capacity - offset;
    size_t size = available < count ? available : count;
    char* destination = data + offset;
    if (source + count > destination && data + size > source)
    {
        return memmove_s(destination, size, source, count);
    }
    return memcpy_s(destination, size, source, count);
}

// @f4 0x140a22560  bscore/bsstring.h:939
// Clears the 64-bit slot pointed to by the second argument.
void FixedLengthMemoryManagementPol_char_32_Deallocate(void* context, int64_t* value)
{
    *value = 0;
}

// @f4 0x140a22570  game/interface/hud/HUDMarkerData.h:114
// src: reasoned name. An object with a 32-bit kind at +0x24.
struct KindAt24 {
    char unk00[0x24];
    uint32_t kind;  // 24
};

// src: reasoned name (one instance of a test template). Whether the kind is between 1 and 3.
bool HUDMarkerData_DisplaysMarkerDistance(const KindAt24* object)
{
    return object->kind - 1 <= 2;
}

// @f4 0x140a22580  bscore/bsstring.h:910
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x20];
    void* pointer;  // 20
    uint32_t count;  // 28
};

// src: reasoned name. Clears the pointer and the count.
void BSStringT_char_32_FixedLengthMemoryManagementPol_Init(Record* record)
{
    record->pointer = 0;
    record->count = 0;
}

// @f4 0x140a22590  game/interface/hud/HUDCompassMarker.h:55
namespace ns_HUDCompassDirectionMarker_IsDirectionMarker {
class HUDCompassDirectionMarker;

bool HUDCompassDirectionMarker_IsDirectionMarker(const HUDCompassDirectionMarker*)
{
    return true;
}
}   // namespace ns_HUDCompassDirectionMarker_IsDirectionMarker

// @f4 0x140a225a0  game/interface/hud/HUDCompassMarker.h:72
namespace ns_HUDCompassMarker_IsDirectionMarker {
class HUDCompassMarker;

bool HUDCompassMarker_IsDirectionMarker(const HUDCompassMarker*)
{
    return false;
}
}   // namespace ns_HUDCompassMarker_IsDirectionMarker

// @f4 0x140a225b0  game/interface/hud/HUDMarkerData.h:112
namespace ns_HUDMarkerData_IsTargetTypeValid {
// HUDMarkerData_IsTargetTypeValid: whether the 32-bit value at +0x24 is not zero.
// src: reasoned (name unknown)
struct HUDMarkerData {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t MovieCoords;  // 10
    uint64_t unk18;  // 18
    uint32_t fMarkerDisplayDistance;  // 20
    uint32_t eMarkerIconType;  // 24

    bool HUDMarkerData_IsTargetTypeValid();
};

bool HUDMarkerData::HUDMarkerData_IsTargetTypeValid()
{
    return eMarkerIconType != 0;
}
}   // namespace ns_HUDMarkerData_IsTargetTypeValid

// @f4 0x140a225c0  game/interface/hud/HUDCompassMarker.h:53
// src: reasoned name. An object with a float field at +0x108.
struct FieldHolder_f32_108 {
    char unk00[0x108];
    float field;  // 108
};

// src: reasoned name (one instance of a field getter). Returns the field.
float HUDCompassDirectionMarker_QHeading(const FieldHolder_f32_108* holder)
{
    return holder->field;
}

// @f4 0x140a225d0  game/interface/hud/HUDCompassMarker.h:70
// src: reasoned name. An object with a float field at +0xd0.
struct FieldHolder_f32_d0 {
    char unk00[0xd0];
    float field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
float HUDCompassMarker_QHeading(const FieldHolder_f32_d0* holder)
{
    return holder->field;
}

// @f4 0x140a225e0  game/interface/hud/HUDMarkerData.h:110
// src: reasoned name. An object with a uint8_t field at +0x35.
struct FieldHolder_u8_35 {
    char unk00[0x35];
    uint8_t field;  // 35
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t HUDMarkerData_QIsHostile(const FieldHolder_u8_35* holder)
{
    return holder->field;
}

// @f4 0x140a225f0  bscore/bsstring.h:516
// src: reasoned name. An object with a uint16_t field at +0x2a.
struct FieldHolder_u16_2a {
    char unk00[0x2a];
    uint16_t field;  // 2a
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint16_t BSStringT_char_32_FixedLengthMemoryManagementPol_QMaxLength(const FieldHolder_u16_2a* holder)
{
    return holder->field;
}

// @f4 0x140a22600  game/interface/hud/HUDMarkerData.h:96
// src: reasoned name. An object with a float field at +0x20.
struct FieldHolder_f32_20 {
    char unk00[0x20];
    float field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
float HUDMarkerData_QQuestMarkerDisplayDistance(const FieldHolder_f32_20* holder)
{
    return holder->field;
}

// @f4 0x140a22610  bscore/bsstring.h:698
extern const char str_empty[];  // the empty text

// src: reasoned name. An object with an optional name at +0x20.
struct NamedAt20 {
    char unk00[0x20];
    const char* name;  // 20
};

// src: reasoned name. Returns the name, or the empty text when there is none.
const char* BSStringT_char_32_FixedLengthMemoryManagementPol_QString(const NamedAt20* object)
{
    const char* name = object->name;
    const char* result = str_empty;
    if (name) {
        result = name;
    }
    return result;
}

// @f4 0x140a22630  bscore/bsstring.h:813
void BSStringT_char_32_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list arguments);  // the va_list form

// src: reasoned name (one instance of a variadic forwarder). Collects the arguments after the format and hands
// them to 0x140a227b0.
void BSStringT_char_32_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    BSStringT_char_32_FixedLengthMemoryManagementPol_VSPrintF(target, format, arguments);
}

// @f4 0x140a22660  bscore/bsstring.h:717
namespace ns_BSStringT_char_32_FixedLengthMemoryManagementPol_Set {
// src: PC_PDB_2019 0x140a22660

class FixedLengthMemoryManagementPol {
public:
    char m_storage[32];
};

template <typename CharT, int MaxLen, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;

    bool Set(CharT const* apString, unsigned __int64 auiMaxLen);
};

typedef BSStringT<char, 32, FixedLengthMemoryManagementPol> BSString;

bool BSString::Set(char const* apString, unsigned __int64 auiMaxLen)
{
    size_t len;
    if (apString) {
        len = strlen(apString);
    } else { len = 0; }

    if (auiMaxLen == 0)
        auiMaxLen = len + 1;
    else
        ++auiMaxLen;

    if (auiMaxLen > sMaxLen) {
        unsigned short newMax = 32;
        pString = m_storage;
        if (auiMaxLen > newMax)
            auiMaxLen = newMax;
        sMaxLen = newMax;
    }

    if (auiMaxLen <= len)
        len = auiMaxLen - 1;

    if (pString == 0)
        return len != 0;

    if (apString) {
        if (sMaxLen >= 1) {
            size_t copyLen = len;
            if (sMaxLen < copyLen)
                copyLen = sMaxLen;
            if (apString + len <= pString || pString + copyLen <= apString)
                memcpy_s(pString, copyLen, apString, len);
            else
                memmove_s(pString, copyLen, apString, len);
            pString[len] = '\0';
            sLen = (unsigned short)((len <= 0xffff) ? len : 0xffff);
        } else {
            sLen = 0;
        }
    } else {
        if (auiMaxLen) {
            *pString = '\0';
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
    }
    return len != 0;
}
}   // namespace ns_BSStringT_char_32_FixedLengthMemoryManagementPol_Set

// @f4 0x140a227b0  bscore/bsstring.h:779
namespace ns_BSStringT_char_32_FixedLengthMemoryManagementPol_VSPrintF {
struct BSString {
    uint8_t inlineBuf[0x20];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int BSString::Format(char* apFormat, va_list aList) {
    char pstring[0x1000];
    if (strlen(apFormat) > 0x1000) {
        apFormat[0xfff] = '\0';
    }
    int r = vsprintf_s(pstring, 0x1000, apFormat, aList);
    size_t slen = strlen(pstring);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x20;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (pstring + slen > data && data + dstSize > pstring) {
                memmove_s(data, dstSize, pstring, slen);
            } else {
                memcpy_s(data, dstSize, pstring, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_32_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x140a22920  VC/Memory:1432
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_BSGFxDisplayObject(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}

// @f4 0x142a78b30  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompassMarker();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompassMarker() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDCompassMarker);
}

// @f4 0x142a78b60  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDCompassMarker()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a78b70  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a78bc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker

// @f4 0x142a78bd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker

// @f4 0x142a78be0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker

// @f4 0x142a78bf0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDCompassMarker {
extern float DEG_1_HUDCompassMarker;
extern float real_41700000;
extern float DEG_15_HUDCompassMarker;

void init_DEG_15_HUDCompassMarker()
{
	DEG_15_HUDCompassMarker = real_41700000 * DEG_1_HUDCompassMarker;
}
}   // namespace ns_init_DEG_15_HUDCompassMarker

// @f4 0x142a78c10  bscore/bscoremath.h:56
namespace ns_init_DEG_180_HUDCompassMarker {
extern float DEG_1_HUDCompassMarker;
extern float real_43340000;
extern float DEG_180_HUDCompassMarker;

void init_DEG_180_HUDCompassMarker()
{
	DEG_180_HUDCompassMarker = real_43340000 * DEG_1_HUDCompassMarker;
}
}   // namespace ns_init_DEG_180_HUDCompassMarker

// @f4 0x142a78c30  bscore/bscoremath.h:44
extern float DEG_TO_RAD_HUDCompassMarker;
extern float DEG_1_HUDCompassMarker;

void init_DEG_1_HUDCompassMarker()
{
    DEG_1_HUDCompassMarker = DEG_TO_RAD_HUDCompassMarker;
}

// @f4 0x142a78c50  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDCompassMarker[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDCompassMarker()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDCompassMarker, 0);
}

// @f4 0x142a78c60  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCompassMarker {
extern float fHk2BSScaleSC_HUDCompassMarker;
extern float fBS2HkScaleSC_HUDCompassMarker;

float init_bhkConvert_fBS2HkScaleSC_HUDCompassMarker()
{
    fBS2HkScaleSC_HUDCompassMarker = 1.0f / fHk2BSScaleSC_HUDCompassMarker;
    return 1.0f / fHk2BSScaleSC_HUDCompassMarker;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDCompassMarker

// @f4 0x142a78d60  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCompassMarker {
extern float DEG_15_HUDCompassMarker;
extern float fMaxAngleToConsiderForwardC_HUDCompassMarker;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCompassMarker()
{
    fMaxAngleToConsiderForwardC_HUDCompassMarker = DEG_15_HUDCompassMarker;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDCompassMarker

// @f4 0x142a78d80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDCompassMarker {
extern float DEG_1_HUDCompassMarker;
extern float fSmallAngleS_HUDCompassMarker;

void init_Movement_Constants_fSmallAngleS_HUDCompassMarker()
{
    fSmallAngleS_HUDCompassMarker = DEG_1_HUDCompassMarker;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDCompassMarker

// @f4 0x142a78da0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDCompassMarker {
extern float DEG_1_HUDCompassMarker;
extern float fSmallAngleSpeedS_HUDCompassMarker;

void init_Movement_Constants_fSmallAngleSpeedS_HUDCompassMarker()
{
    fSmallAngleSpeedS_HUDCompassMarker = DEG_1_HUDCompassMarker;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDCompassMarker

// @f4 0x142a78dc0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCompassMarker {
extern float fBS2HkScaleSC_HUDCompassMarker;
extern float vBS2HkScaleSC_HUDCompassMarker;
extern float vBS2HkScaleSC_m128_f32_1_HUDCompassMarker;
extern float vBS2HkScaleSC_m128_f32_2_HUDCompassMarker;

void init_bhkConvert_vBS2HkScaleSC_HUDCompassMarker()
{
	vBS2HkScaleSC_HUDCompassMarker = fBS2HkScaleSC_HUDCompassMarker;
	vBS2HkScaleSC_m128_f32_1_HUDCompassMarker = fBS2HkScaleSC_HUDCompassMarker;
	vBS2HkScaleSC_m128_f32_2_HUDCompassMarker = fBS2HkScaleSC_HUDCompassMarker;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDCompassMarker

// @f4 0x142a78df0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCompassMarker {
extern float fHk2BSScaleSC_HUDCompassMarker;
extern float vHk2BSScaleSC_HUDCompassMarker;
extern float vHk2BSScaleSC_m128_f32_1_HUDCompassMarker;
extern float vHk2BSScaleSC_m128_f32_2_HUDCompassMarker;
// src: reasoned name; initializes three floating-point components from one default.
void InitializeUniformFloatComponents()
{
    float value = fHk2BSScaleSC_HUDCompassMarker;
    vHk2BSScaleSC_HUDCompassMarker = value;
    vHk2BSScaleSC_m128_f32_1_HUDCompassMarker = value;
    vHk2BSScaleSC_m128_f32_2_HUDCompassMarker = value;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDCompassMarker

// @f4 0x142bc82c0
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

// @f4 0x142bc8320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDCompassMarker

// @f4 0x142bc8330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDCompassMarker

// @f4 0x142bc8340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDCompassMarker
