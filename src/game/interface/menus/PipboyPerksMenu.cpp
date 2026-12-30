// Functions of game/interface/menus/PipboyPerksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/VtableObject.h"

// @f4 0x140b98700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPerksMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPerksMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPerksMenu_lambda_3917b636_operator_call

// @f4 0x140b98750  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPerksMenu_lambda_4b841932_operator_call

// @f4 0x140b987a0  game/interface/menus/PipboyPerksMenu.cpp:30
extern char PipboyPerksMenu_vftable;

void PipboySubMenu_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PipboyPerksMenu_ctor(VtableObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &PipboyPerksMenu_vftable;
    return object;
}

// @f4 0x140b987d0  game/interface/menus/PipboyPerksMenu.cpp:37
namespace ns_PipboyPerksMenu_UpdateData {
namespace Scaleform
{
// Reference-counted render object (AddRef/Release are not inlined here).
class RefCountImpl
{
public:
    void Scaleform_RefCountImpl_AddRef() throw();       // AddRef
    void Scaleform_GFx_Movie_Release() throw();       // Release
};

template <class C>
class Ptr
{
public:
    explicit Ptr(C* object) throw()
    {
        if (object)
            object->Scaleform_RefCountImpl_AddRef();
        pObject = object;
    }
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Scaleform_GFx_Movie_Release();
    }

    C* pObject;
};

namespace GFx
{

// src: Scaleform GFx 4 SDK (layout and type codes)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,

        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const throw();   // GetMember
        bool RemoveElements(void* data, uint32_t index, int32_t count) throw();                               // RemoveElements
        void ObjectRelease(Value* value, void* data) throw();                                               // ObjectRelease

        void* vtable;                           // 0x00
        RefCountImpl* pMovieRoot;     // 0x08
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue);
    }

    bool IsManagedValue() const { return ((uint32_t)Type >> 6) & 1; }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue, name, value, IsDisplayObject());
    }
    bool ClearElements() { return pObjectInterface->RemoveElements(mValue, 0, -1); }

    ObjectInterface* pObjectInterface;  // 0x00
    ValueType Type;                     // 0x08
    void* mValue;                       // 0x10
};

}
}

// The player's perk list (src: symbol map name ReadValue28 / ObjectWithValue28).
struct TESPackage
{
    char pad00[0x18];
    void** perks;           // 0x18
};

uint32_t ReadValue28(const TESPackage* object) throw();     // perk count

struct PlayerCharacter
{
    char pad000[0x320];
    TESPackage* perkList;        // 0x320
};

extern PlayerCharacter* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;   // the player

struct PerkEntryBuilder
{
    Scaleform::Ptr<Scaleform::RefCountImpl>* movie;
    Scaleform::GFx::Value* list;

    void PipboyPerksMenu_lambda_9e60007a_operator_call(void* perk) throw();       // appends one perk entry to the list
};

// src: RTTI (class name)
class PipboyPerksMenu
{
public:
    void UpdateData();

    void* vtable;                           // 0x00
    Scaleform::GFx::Value* menuObject;      // 0x08
};

// Virtual slot 2: rebuilds the menu's "PerksList" array from the player's perks.
void PipboyPerksMenu::UpdateData()
{
    Scaleform::GFx::Value PerkChainArrayObj;
    PlayerCharacter* player = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
    menuObject->GetMember("PerksList", &PerkChainArrayObj);
    if (PerkChainArrayObj.IsArray())
    {
        PerkChainArrayObj.ClearElements();
        Scaleform::Ptr<Scaleform::RefCountImpl> spMovie(PerkChainArrayObj.pObjectInterface->pMovieRoot);
        PerkEntryBuilder builder = { &spMovie, &PerkChainArrayObj };
        for (uint32_t i = 0; i < ReadValue28(player->perkList); ++i)
            builder.PipboyPerksMenu_lambda_9e60007a_operator_call(player->perkList->perks[i]);
    }
}
}   // namespace ns_PipboyPerksMenu_UpdateData

// @f4 0x140b98f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPerksMenu_lambda_9ab6d898_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPerksMenu_lambda_9ab6d898_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPerksMenu_lambda_9ab6d898_operator_call

// @f4 0x140b98fe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPerksMenu_lambda_a42429a1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPerksMenu_lambda_a42429a1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPerksMenu_lambda_a42429a1_operator_call

// @f4 0x140b99070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksMenu_lambda_73022e62_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyPerksMenu_lambda_73022e62_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyPerksMenu_lambda_73022e62_operator_call

// @f4 0x140b99090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksMenu_lambda_73022e62_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyPerksMenu_lambda_73022e62_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyPerksMenu_lambda_73022e62_helper_func_cdecl

// @f4 0x140b990e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksMenu_lambda_263d3ae9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksMenu_lambda_263d3ae9_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPerksMenu_lambda_263d3ae9_operator_call

// @f4 0x140b99130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPerksMenu_lambda_263d3ae9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPerksMenu_lambda_263d3ae9_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPerksMenu_lambda_263d3ae9_helper_func_cdecl

// @f4 0x140b99190  game/interface/PipboyPerksData.h:88
namespace ns_PipboyPerksData_ForEachPerkChain_lambda_9e60007a {
extern "C" uint32_t PipboyArray_GetSize(const void* obj);
extern "C" void PipboyPerksMenu_lambda_9e60007a_operator_call(void* self, void* item);

struct PipboyPerksData {
    uint64_t unk00[20];
    void* rPerkChains;
};

struct SubObject {
    uint64_t unk00[3];
    void** unk18;
};

extern "C" void PipboyPerksData_ForEachPerkChain_lambda_9e60007a(PipboyPerksData* self, void* arFunc)
{
    uint32_t count = PipboyArray_GetSize(self->rPerkChains);
    uint32_t i = 0;
    if (count != 0) {
        do {
            SubObject* obj = static_cast<SubObject*>(self->rPerkChains);
            void* item = obj->unk18[i];
            PipboyPerksMenu_lambda_9e60007a_operator_call(arFunc, item);
            ++i;
        } while (i < PipboyArray_GetSize(self->rPerkChains));
    }
}
}   // namespace ns_PipboyPerksData_ForEachPerkChain_lambda_9e60007a

// @f4 0x140b99210  game/interface/PipboyObject.h:102
namespace ns_PipboyObject_GetMember_PipboyArray_PipboyPerksMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetMember_PipboyArray_PipboyPerksMenu

// @f4 0x140b992a0  game/interface/PipboyObject.h:126
namespace ns_PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu

// @f4 0x140b99330  game/interface/PipboyObject.h:126
namespace ns_PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu

// @f4 0x140b993d0
namespace ns_PipboyPerksMenu_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyPerksMenu@@)
class PipboyPerksMenu : public PipboySubMenu {
public:
    virtual ~PipboyPerksMenu() {}
};

// src: RTTI (slot 0 of PipboyPerksMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPerksMenu* object, unsigned int flags)
{
    object->PipboyPerksMenu::~PipboyPerksMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPerksMenu_scalar_deleting_dtor

// @f4 0x142a887a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu

// @f4 0x142a887d0  bsmain/bspointerhandlemanager.h:614
// src: reasoned - static-init thunk: hands the object at BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock to BSReadWriteLock_ctor.
extern "C" char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyPerksMenu()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a887e0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a88830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu {
// src: reasoned - static-init thunk: hands the object at atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu to atexit_atonexit.
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu;
void atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu

// @f4 0x142a88840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu {
// src: reasoned - static-init thunk: hands the object at atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu to atexit_atonexit.
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu;
void atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu

// @f4 0x142a88850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu

// @f4 0x142a88860  bscore/bscoremath.h:47
extern float DEG_1_PipboyPerksMenu;
extern float DEG_15_PipboyPerksMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyPerksMenu()
{
    DEG_15_PipboyPerksMenu = DEG_1_PipboyPerksMenu * 15.0f;
}

// @f4 0x142a88880  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyPerksMenu {
extern float DEG_TO_RAD_PipboyPerksMenu;
extern float DEG_1_PipboyPerksMenu;

void init_DEG_1_PipboyPerksMenu()
{
    DEG_1_PipboyPerksMenu = DEG_TO_RAD_PipboyPerksMenu;
}
}   // namespace ns_init_DEG_1_PipboyPerksMenu

// @f4 0x142a888a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyPerksMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPerksMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyPerksMenu, 0);
}

// @f4 0x142a888b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPerksMenu {
extern float fHk2BSScaleSC_PipboyPerksMenu;
extern float fBS2HkScaleSC_PipboyPerksMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyPerksMenu()
{
    fBS2HkScaleSC_PipboyPerksMenu = 1.0f / fHk2BSScaleSC_PipboyPerksMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPerksMenu

// @f4 0x142a888d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksMenu {
extern float DEG_15_PipboyPerksMenu;
extern float fMaxAngleToConsiderForwardC_PipboyPerksMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksMenu()
{
    fMaxAngleToConsiderForwardC_PipboyPerksMenu = DEG_15_PipboyPerksMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPerksMenu

// @f4 0x142a888f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPerksMenu {
extern float DEG_1_PipboyPerksMenu;
extern float fSmallAngleS_PipboyPerksMenu;

void init_Movement_Constants_fSmallAngleS_PipboyPerksMenu()
{
    fSmallAngleS_PipboyPerksMenu = DEG_1_PipboyPerksMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPerksMenu

// @f4 0x142a88910  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksMenu {
extern float DEG_1_PipboyPerksMenu;
extern float fSmallAngleSpeedS_PipboyPerksMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksMenu()
{
    fSmallAngleSpeedS_PipboyPerksMenu = DEG_1_PipboyPerksMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPerksMenu

// @f4 0x142a88930  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPerksMenu {
extern float fBS2HkScaleSC_PipboyPerksMenu;
extern float vBS2HkScaleSC_PipboyPerksMenu;
extern float vBS2HkScaleSC_m128_f32_1_PipboyPerksMenu;
extern float vBS2HkScaleSC_m128_f32_2_PipboyPerksMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PipboyPerksMenu()
{
    vBS2HkScaleSC_PipboyPerksMenu = fBS2HkScaleSC_PipboyPerksMenu;
    vBS2HkScaleSC_m128_f32_1_PipboyPerksMenu = fBS2HkScaleSC_PipboyPerksMenu;
    vBS2HkScaleSC_m128_f32_2_PipboyPerksMenu = fBS2HkScaleSC_PipboyPerksMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPerksMenu

// @f4 0x142a88960  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_PipboyPerksMenu;
extern float vHk2BSScaleSC_PipboyPerksMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyPerksMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyPerksMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyPerksMenu()
{
    vHk2BSScaleSC_PipboyPerksMenu = fHk2BSScaleSC_PipboyPerksMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyPerksMenu = fHk2BSScaleSC_PipboyPerksMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyPerksMenu = fHk2BSScaleSC_PipboyPerksMenu;
}

// @f4 0x142bcf3c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyPerksMenu

// @f4 0x142bcf420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyPerksMenu

// @f4 0x142bcf430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyPerksMenu

// @f4 0x142bcf440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyPerksMenu
