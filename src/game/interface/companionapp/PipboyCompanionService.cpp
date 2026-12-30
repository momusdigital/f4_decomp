// Functions of game/interface/companionapp/PipboyCompanionService in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <windows.h>
#include <string.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "types/BGSBaseAlias.h"
#include "enums/BSGraphics.h"
#include "enums/Json.h"
#include "types/BSCompanionConnection.h"

// @f4 0x1409fd020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyCompanionService_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PipboyCompanionService_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCompanionService_lambda_3917b636_operator_call

// @f4 0x1409fd070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCompanionService_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyCompanionService_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PipboyCompanionService_lambda_4b841932_operator_call

// @f4 0x1409fd130  game/interface/companionapp/PipboyCompanionService.cpp:79
namespace ns_PipboyCompanionService_KillSDM {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct PipboyCompanionService {
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;  // the singleton

void BSCompanionService_PipboyCompanionService_Shutdown(PipboyCompanionService* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void PipboyCompanionService_KillSDM()
{
    BSCompanionService_PipboyCompanionService_Shutdown(BSTSingletonSDMBase_pinstanceS_PipboyCompanionService);
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService) {
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService->~PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService = 0;
    }
}
}   // namespace ns_PipboyCompanionService_KillSDM

// @f4 0x1409fd170  game/interface/companionapp/PipboyCompanionService.cpp:87
namespace ns_PipboyCompanionService_Update {
extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;

void PipboyCompanionService_ReceiveCompanionCommands(void*);
void PipboyDataManager_Update(void*);

void PipboyCompanionService_Update()
{
    PipboyDataManager_Update(BSTSingletonSDMBase_pinstanceS_PipboyDataManager);
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService != 0) {
        PipboyCompanionService_ReceiveCompanionCommands(BSTSingletonSDMBase_pinstanceS_PipboyCompanionService);
    }
}
}   // namespace ns_PipboyCompanionService_Update

// @f4 0x1409fd1a0  game/interface/companionapp/PipboyCompanionService.cpp:104
namespace ns_PipboyCompanionService_ctor {
struct PipboyCompanionService;
struct Object2;
struct NiTexture;

struct PipboyCompanionService
{
    void* m0;
    uint8_t pad8[0x190];
    void* m198;
    void* m1a0;
    volatile bool bFullSyncDone;
    uint8_t pad1a9[0x3];
    volatile int UpdateSentThisFrame;
    unsigned char* pCachedMapData;
    unsigned int pCachedMapMemorySize;
    uint8_t pad1bc[0x4];
    NiTexture* spLocalMapTexture;
    unsigned char SerializationBuffer;
    PipboyCompanionService();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
};

struct NiTexture
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

extern unsigned char PipboyCompanionService_vftable_BSCompanionService[];
extern unsigned char PipboyCompanionService_vftable_LocalMapRendered[];
extern unsigned char PipboyCompanionService_vftable_LocalMapPostRendered[];
extern float real_3fc00000;

void* PipboyCompanionService_InitializeSettings(void*);
void* BSCompanionService_PipboyCompanionService_ctor(void*);
void* LocalMapRendered_RegisterSink(void*);
void* LocalMapPostRendered_RegisterSink(void*);
void* BSByteBuffer_ctor(void*, int, float, void*);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
Object2* NiTexture_CreateEmpty(void*, int, int);

PipboyCompanionService::PipboyCompanionService()
{
    int name;
    int name2;

    BSCompanionService_PipboyCompanionService_ctor(this);
    this->m0 = PipboyCompanionService_vftable_BSCompanionService;
    this->m198 = PipboyCompanionService_vftable_LocalMapRendered;
    this->m1a0 = PipboyCompanionService_vftable_LocalMapPostRendered;
    this->bFullSyncDone = false;
    this->UpdateSentThisFrame = 0;
    this->pCachedMapData = 0;
    this->pCachedMapMemorySize = 0;
    this->spLocalMapTexture = 0;

    void* serializationName = BSFixedString_ctor_char(&name, "CompanionSerializationBuffer");
    BSByteBuffer_ctor(&this->SerializationBuffer, 0x100000, real_3fc00000, serializationName);
    BSFixedString_dtor(&name);

    LocalMapRendered_RegisterSink(&this->m198);
    LocalMapPostRendered_RegisterSink(&this->m1a0);

    void* mapName = BSFixedString_ctor_char(&name2, "CompanionMap");
    Object2* newTexture = NiTexture_CreateEmpty(mapName, false, false);
    if (this->spLocalMapTexture != (NiTexture*)newTexture)
    {
        NiTexture* oldTexture = this->spLocalMapTexture;
        if (newTexture != 0)
        {
            _InterlockedIncrement((long*)&newTexture->m8);
        }
        this->spLocalMapTexture = (NiTexture*)newTexture;
        if (oldTexture != 0)
        {
            if (_InterlockedDecrement((long*)&oldTexture->m_uiRefCount) == 0)
            {
                oldTexture->DeleteThis();
            }
        }
    }
    BSFixedString_dtor(&name2);
    PipboyCompanionService_InitializeSettings(this);
}
}   // namespace ns_PipboyCompanionService_ctor

// @f4 0x1409fd2d0  game/interface/companionapp/PipboyCompanionService.cpp:113
namespace ns_PipboyCompanionService_dtor {
struct PipboyCompanionService;
struct Object2;
struct NiTexture;

struct PipboyCompanionService
{
    void* m0; // +0x0
    uint8_t pad8[0x190];
    void* m198; // +0x198
    void* m1a0; // +0x1a0
    uint8_t pad1a8[0x18];
    NiTexture* spLocalMapTexture; // +0x1c0
    unsigned char m1c8; // +0x1c8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct NiTexture
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char BSTEventSink_LocalMapRendered_Event_vftable[];
extern unsigned char BSTEventSink_LocalMapPostRendered_Event_vftable[];
extern unsigned char PipboyCompanionService_vftable_BSCompanionService[];
extern unsigned char PipboyCompanionService_vftable_LocalMapRendered[];
extern unsigned char PipboyCompanionService_vftable_LocalMapPostRendered[];
void BSCompanionService_PipboyCompanionService_dtor(void*);
void LocalMapRendered_UnregisterSink(Object2*);
void LocalMapPostRendered_UnregisterSink(void*);
void BSByteBuffer_dtor(void*);

void PipboyCompanionService_dtor(PipboyCompanionService* apArg1)
{
    apArg1->m0 = PipboyCompanionService_vftable_BSCompanionService;
    Object2* sub = (Object2*)&apArg1->m198;
    sub->m0 = PipboyCompanionService_vftable_LocalMapRendered;
    sub->m8 = PipboyCompanionService_vftable_LocalMapPostRendered;
    LocalMapRendered_UnregisterSink(sub);
    LocalMapPostRendered_UnregisterSink(&apArg1->m1a0);
    BSByteBuffer_dtor(&apArg1->m1c8);
    if (apArg1->spLocalMapTexture != 0)
    {
        NiTexture* value5 = apArg1->spLocalMapTexture;
        long count0 = _InterlockedDecrement((long*)&apArg1->spLocalMapTexture->m_uiRefCount);
        if (count0 == 0)
        {
            value5->DeleteThis();
        }
    }
    apArg1->m1a0 = BSTEventSink_LocalMapPostRendered_Event_vftable;
    apArg1->m198 = BSTEventSink_LocalMapRendered_Event_vftable;
    BSCompanionService_PipboyCompanionService_dtor(apArg1);
}
}   // namespace ns_PipboyCompanionService_dtor

// @f4 0x1409fd6f0  game/interface/companionapp/PipboyCompanionService.cpp:290
namespace ns_PipboyCompanionService_ProcessEvent_LocalMapRendered {
extern "C" void* IRendererResourceManager_pInstance;
extern "C" char BSGraphics_gRenderTargetManager;
extern "C" void* BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(void* a, int b, int c, int d, int e);

struct PipboyCompanionService {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void* PipboyCompanionService_ProcessEvent(PipboyCompanionService* self)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->ptr28) + 0x38);
    if (p != nullptr) {
        void* obj = IRendererResourceManager_pInstance;
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0x108 / 8])(obj, p);
    }
    void* q = self->ptr28;
    void* result = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x14, 0, 0, BSGraphics::USAGE_STAGING);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x38) = result;
    return nullptr;
}
}   // namespace ns_PipboyCompanionService_ProcessEvent_LocalMapRendered

// @f4 0x1409fd9f0  game/interface/companionapp/PipboyCompanionService.cpp:195
namespace ns_PipboyCompanionService_OnClientStarted {
struct PipboyCompanionService
{
    void PipboyCompanionService_OnClientStarted();

    uint8_t unk00[0x1A8];
    uint8_t bFullSyncDone; // 0x1A8
};

// Sets the field at 0x1A8 to 0.
void PipboyCompanionService::PipboyCompanionService_OnClientStarted()
{
    bFullSyncDone = 0;
}
}   // namespace ns_PipboyCompanionService_OnClientStarted

// @f4 0x1409fda00  game/interface/companionapp/PipboyCompanionService.cpp:399
// src: reasoned name (the first parameter is the unused writer). Writes the 32-bit value little-endian at the
// offset in the buffer.
void PipboyCompanionService_WriteInt(void* writer, int32_t value, uint32_t offset, uint8_t* buffer)
{
    buffer[offset] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 1] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 2] = (uint8_t)value;
    value >>= 8;
    buffer[offset + 3] = (uint8_t)value;
}

// @f4 0x1409fda30  game/interface/companionapp/PipboyCompanionService.cpp:409
// src: reasoned name (the first parameter is the unused writer). Writes the float's four bytes at the offset in the
// buffer.
void PipboyCompanionService_WriteFloat(void* writer, float value, uint32_t offset, uint8_t* buffer)
{
    const uint8_t* bytes = (const uint8_t*)&value;
    buffer[offset] = bytes[0];
    buffer[offset + 1] = bytes[1];
    buffer[offset + 2] = bytes[2];
    buffer[offset + 3] = bytes[3];
}

// @f4 0x1409fdd40  game/interface/companionapp/PipboyCompanionService.cpp:119
namespace ns_PipboyCompanionService_InitializeSettings {
// src: PC_PDB_2019 0x1409fdd40 (declaration types; members are read and written at byte offsets)

extern uint64_t sLanguage_uValue_str;
extern uint8_t Json_FastWriter_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
extern uint8_t PipboyCompanionService_SettingsVersionKeySC[];
extern uint8_t PipboyCompanionService_SettingsLangKeySC[];
uint8_t* BGSVersion_GetVersionNumber();
uint8_t* std_basic_string_operator_assign_PipboyCompanionService(uint8_t*, uint8_t*);
uint8_t* Json_FastWriter_ctor(uint8_t*);
uint8_t* Json_Value_ctor_char_jsoncpp_2(uint8_t*, uint8_t*);
uint8_t* Json_Value_ctor_ValueType(uint8_t*, int32_t);
uint8_t* Json_Value_operator_index_char_jsoncpp(uint8_t*, uint8_t*);
uint8_t* BSFixedStringCS_QString(uint8_t*);
void Json_Value_dtor(uint8_t*);
void Json_Writer_dtor(uint8_t*);
void Json_Value_operator_assign(uint8_t*, uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

void PipboyCompanionService_InitializeSettings(uint8_t* self)
{
    uint64_t l88[5];
    uint64_t l60[6];
    uint64_t settingsObject[5];
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* string;
    uint8_t* versionNumber;
    uint8_t* jsoncpp;
    uint8_t* jsoncpp2;
    uint64_t t4;
    uint8_t* string2;
    uint8_t* jsoncpp3;
    uint8_t* jsoncpp4;
    uint8_t* r8;
    uint64_t t9;
    uint64_t r10;
    uint64_t t11;
    uint64_t t12;
    uint64_t t13;
    Json_Value_ctor_ValueType(((uint8_t*)settingsObject), Json::nullValue);
    string = BSFixedStringCS_QString(PipboyCompanionService_SettingsVersionKeySC);
    versionNumber = BGSVersion_GetVersionNumber();
    jsoncpp = Json_Value_ctor_char_jsoncpp_2(((uint8_t*)l88), versionNumber);
    jsoncpp2 = Json_Value_operator_index_char_jsoncpp(((uint8_t*)settingsObject), string);
    Json_Value_operator_assign(jsoncpp2, jsoncpp);
    t4 = sLanguage_uValue_str;
    string2 = BSFixedStringCS_QString(PipboyCompanionService_SettingsLangKeySC);
    jsoncpp3 = Json_Value_ctor_char_jsoncpp_2(((uint8_t*)l88), (uint8_t*)t4);
    jsoncpp4 = Json_Value_operator_index_char_jsoncpp(((uint8_t*)settingsObject), string2);
    Json_Value_operator_assign(jsoncpp4, jsoncpp3);
    r8 = Json_FastWriter_ctor(((uint8_t*)l60));
    t9 = *(uint64_t*)(r8);
    r10 = ((uint64_t (*)(uint8_t*, uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t9 + 0x8))(r8, ((uint8_t*)l88), ((uint8_t*)settingsObject));
    std_basic_string_operator_assign_PipboyCompanionService((self + 0x20), (uint8_t*)r10);
    if ((*(uint64_t*)((uint8_t*)l88 + 0x18) >= (uint64_t)0x10)) {
        t11 = *(uint64_t*)(l88);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t11, false);
        v0 = (uint8_t*)t11;
    } else {
        v0 = jsoncpp3;
    }
    t12 = *(uint64_t*)((uint8_t*)l60 + 0x20);
    *(uint64_t*)((uint8_t*)l88 + 0x18) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l88 + 0x10) = (uint64_t)0;
    *(uint8_t*)(l88) = (uint8_t)0x0;
    *(uint64_t*)(l60) = (uint64_t)Json_FastWriter_vftable;
    if ((t12 >= (uint64_t)0x10)) {
        t13 = *(uint64_t*)((uint8_t*)l60 + 0x8);
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (uint8_t*)t13, false);
        v1 = (uint8_t*)t13;
    } else {
        v1 = v0;
    }
    *(uint64_t*)((uint8_t*)l60 + 0x20) = (uint64_t)0xf;
    *(uint64_t*)((uint8_t*)l60 + 0x18) = (uint64_t)0;
    *(uint8_t*)((uint8_t*)l60 + 0x8) = (uint8_t)0x0;
    Json_Writer_dtor(((uint8_t*)l60));
    Json_Value_dtor(((uint8_t*)settingsObject));
}
}   // namespace ns_PipboyCompanionService_InitializeSettings

// @f4 0x1409fdee0  game/interface/companionapp/PipboyCompanionService.cpp:271
namespace ns_PipboyCompanionService_SendCachedMapData {
struct BSSpinLock
{
    long OwningThread;
    long uiLockCount;

    void Release()
    {
        long previous = uiLockCount;
        long remaining = previous - 1;
        if (remaining == 0)
        {
            OwningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&uiLockCount, remaining, previous);
        }
        else
        {
            _InterlockedDecrement(&uiLockCount);
        }
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
void BSCompanionConnection_QueueMessageNoCopy(void* destination, const void* source, size_t size, uint8_t alignment);

struct UpdateGuard
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

class BSCompanionConnection;
struct PipboyCompanionService
{
    void* dispatch;
    uint32_t state;
    BSSpinLock ConnectionLock;
    BSCompanionConnection* pConnection;
    uint8_t destinationState[0x170];
    volatile bool updatesDisabled;
    uint8_t sourceState[0x1f];
    const void* pCachedMapData;
    uint32_t pCachedMapMemorySize;
    void SendCachedMapData();
};

void PipboyCompanionService::SendCachedMapData()
{
    if (pCachedMapData && pCachedMapMemorySize > 0)
    {
        UpdateGuard guard;
        guard.Enter(&ConnectionLock);
        if (pConnection && !updatesDisabled)
            BSCompanionConnection_QueueMessageNoCopy(pConnection, pCachedMapData, pCachedMapMemorySize, ::BSCompanionConnection::LOCAL_MAP_UPDATE);
        guard.Leave();
    }
}
}   // namespace ns_PipboyCompanionService_SendCachedMapData

// @f4 0x1409fdf80  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t PipboyCompanionService_lambda_b27fc86c_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::PipboyCompanionService_lambda_b27fc86c_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}

// @f4 0x1409fdfb0  shared/tesforms/character/BGSBaseAlias.h:166

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t PipboyCompanionService_lambda_b27fc86c_helper_func_cdecl(BGSBaseAlias* object)
{
    if (object) {
        object->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1409fdff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyCompanionService_lambda_1e69911c_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PipboyCompanionService_lambda_1e69911c_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCompanionService_lambda_1e69911c_operator_call

// @f4 0x1409fe070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyCompanionService_lambda_502408bc_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool PipboyCompanionService_lambda_502408bc_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_PipboyCompanionService_lambda_502408bc_operator_call

// @f4 0x1409fe100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCompanionService_lambda_c90f005a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyCompanionService_lambda_c90f005a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyCompanionService_lambda_c90f005a_operator_call

// @f4 0x1409fe120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCompanionService_lambda_c90f005a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool PipboyCompanionService_lambda_c90f005a_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyCompanionService_lambda_c90f005a_helper_func_cdecl

// @f4 0x1409fe170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCompanionService_lambda_a3556f6c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCompanionService_lambda_a3556f6c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyCompanionService_lambda_a3556f6c_operator_call

// @f4 0x1409fe1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyCompanionService_lambda_a3556f6c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyCompanionService_lambda_a3556f6c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyCompanionService_lambda_a3556f6c_helper_func_cdecl

// @f4 0x1409fe410  bscompanion/bscompanionservice.h:60
namespace ns_BSCompanionService_PipboyCompanionService_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* a_handle);

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// VS2012 basic_string layout using the game heap.
struct HeapString
{
	~HeapString()
	{
		if (reserved >= 16) {
			char* block = data.ptr;
			MemoryManager::GetSingleton().Deallocate(block, false);
		}
		reserved = 15;
		size = 0;
		data.buffer[0] = 0;
	}

	union
	{
		char  buffer[16];
		char* ptr;
	} data;             // 00
	uint64_t size;      // 10
	uint64_t reserved;  // 18
};

// Owned Win32 handle.
struct ScopedHandle
{
	~ScopedHandle() { CloseHandle(handle); }

	void* handle;
};

// Synchronisation object released by address.
struct ServiceSignal
{
	~ServiceSignal() { BSThread_dtor(); }
	void BSThread_dtor() throw();
};

struct SignalA : ServiceSignal
{
	uint8_t storage[0x68];
};

struct SignalB : ServiceSignal
{
	uint8_t storage[0x60];
};

namespace OnCompanionDisconnected
{
	struct Event;
}

template <class Event>
class BSTEventSink  // src: RTTI
{
public:
	virtual ~BSTEventSink() {}
};

class PipboyCompanionService;
extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;  // the running service

// Clears the running-service pointer when the service goes away.
template <class T>
struct CompanionServiceSingleton
{
	~CompanionServiceSingleton() { BSTSingletonSDMBase_pinstanceS_PipboyCompanionService = 0; }
};

template <class T>
class BSCompanionService :
	public CompanionServiceSingleton<T>,
	public BSTEventSink<OnCompanionDisconnected::Event>  // src: RTTI
{
public:
	virtual ~BSCompanionService();

	uint64_t     unk08;      // 008
	uint64_t     unk10;      // 010
	uint64_t     unk18;      // 018
	HeapString   address;    // 020
	uint64_t     unk40;      // 040
	SignalA      signal48;   // 048
	SignalB      signalB0;   // 0B0
	ScopedHandle handle110;  // 110
	ScopedHandle handle118;  // 118
	SignalB      signal120;  // 120
	ScopedHandle handle180;  // 180
	ScopedHandle handle188;  // 188
};

// src: RTTI (BSCompanionService<PipboyCompanionService>) - destructor
template <>
BSCompanionService<PipboyCompanionService>::~BSCompanionService()
{
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_dtor

// @f4 0x1409fe560  sdk/jsoncpp/include/json/Json.h:1765
namespace ns_Json_FastWriter_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* Json_FastWriter_vftable[];

struct FastWriter;
void Json_Writer_dtor(FastWriter* writer);

struct ScrapString
{
    union
    {
        char buffer[16];
        char* pointer;
    } text;
    size_t size;
    size_t capacity;

    void Tidy()
    {
        if (capacity >= 16)
        {
            char* memory = text.pointer;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(memory, false);
        }
        capacity = 15;
        size = 0;
        text.buffer[0] = 0;
    }
};

struct FastWriter
{
    const void* const* vtable;
    ScrapString document;

    void Json_FastWriter_dtor();
};

void FastWriter::Json_FastWriter_dtor()
{
    vtable = Json_FastWriter_vftable;
    document.Tidy();
    Json_Writer_dtor(this);
}
}   // namespace ns_Json_FastWriter_dtor

// @f4 0x1409fe5e0  VC/xstring:913
namespace ns_std_basic_string_operator_assign_PipboyCompanionService {
struct LocalMemoryManager;

extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager*,int32_t*);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);
void std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv(void* destination, void* source);

struct StringData
{
    union
    {
        void* data;
        char inlineData[8];
    };
    uint64_t unk08;
    uint64_t unk10;
    uint64_t capacity;
};

StringData* std_basic_string_operator_assign_PipboyCompanionService(StringData* object, void* _Right)
{
    if (object != _Right)
    {
        if (object->capacity >= 0x10)
        {
            void* buffer = object->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((LocalMemoryManager*)&MemoryManager_Instance_cbuffer, (int32_t*)&MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buffer, false);
        }

        object->capacity = 0xf;
        object->unk10 = 0;
        object->inlineData[0] = 0;
        std_basic_string_char_std_char_traits_char_std_allocator_char_Assign_rv(object, _Right);
    }

    return object;
}
}   // namespace ns_std_basic_string_operator_assign_PipboyCompanionService

// @f4 0x1409fe698
namespace ns_PipboyCompanionService_vector_deleting_dtor {
// src: RTTI PipboyCompanionService and its secondary event sink
// Model the deleting destructor slot shared by both interfaces.
class PipboyCompanionService;
struct CompanionServiceInterface
{
    virtual PipboyCompanionService* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
    std::aligned_storage<0x190, 8>::type serviceState;
};

struct CompanionEventInterface
{
    virtual PipboyCompanionService* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x1409fe698
template<class Service, class Sink>
class CompanionServiceDispatch : public Service, public Sink
{
public:
    CompanionServiceDispatch() {}
    virtual PipboyCompanionService* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
};

template CompanionServiceDispatch<CompanionServiceInterface, CompanionEventInterface>::CompanionServiceDispatch();
}   // namespace ns_PipboyCompanionService_vector_deleting_dtor

// @f4 0x1409fe6a4
namespace ns_PipboyCompanionService_vector_deleting_dtor_2 {
// src: PC_PDB_2019 0x1409fe6a4
class PipboyCompanionService;

// src: RTTI BSCompanionService, modeled at the deleting destructor ABI.
// The service state is opaque up to the secondary virtual table.
template <class T>
class BSCompanionService
{
public:
    virtual void* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags) = 0;

private:
    std::aligned_storage<0x1A0 - sizeof(void*), 8>::type serviceState;
};

// src: reasoned from the event sink's deleting destructor in slot zero
struct EventSinkDeletion
{
    virtual void* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags) = 0;
};

// src: RTTI PipboyCompanionService
// Both base slots dispatch to the same deleting destructor.
template <class T>
class CompanionServiceDeletion : public BSCompanionService<T>, public EventSinkDeletion
{
public:
    CompanionServiceDeletion() {}
    virtual void* PipboyCompanionService_scalar_deleting_dtor(unsigned int flags);
};

template CompanionServiceDeletion<PipboyCompanionService>::CompanionServiceDeletion();
}   // namespace ns_PipboyCompanionService_vector_deleting_dtor_2

// @f4 0x1409fe6b0
namespace ns_BSCompanionService_PipboyCompanionService_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSCompanionService_PipboyCompanionService_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSCompanionService_PipboyCompanionService_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSCompanionService_PipboyCompanionService_dtor(apArg1, apArg2);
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
}   // namespace ns_BSCompanionService_PipboyCompanionService_scalar_deleting_dtor

// @f4 0x1409fe710
namespace ns_BSTEventSink_LocalMapPostRendered_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_LocalMapPostRendered_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_LocalMapPostRendered_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_LocalMapPostRendered_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_LocalMapPostRendered_Event_scalar_deleting_dtor

// @f4 0x1409fe760
namespace ns_BSTEventSink_LocalMapRendered_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_LocalMapRendered_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_LocalMapRendered_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_LocalMapRendered_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_LocalMapRendered_Event_scalar_deleting_dtor

// @f4 0x1409fe7b0
namespace ns_BSTEventSink_OnCompanionDisconnected_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_OnCompanionDisconnected_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_OnCompanionDisconnected_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_OnCompanionDisconnected_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_OnCompanionDisconnected_Event_scalar_deleting_dtor

// @f4 0x1409fe800
namespace ns_Json_FastWriter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Json_FastWriter_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Json_FastWriter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Json_FastWriter_dtor(apArg1, apArg2);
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
}   // namespace ns_Json_FastWriter_scalar_deleting_dtor

// @f4 0x1409fe860
namespace ns_PipboyCompanionService_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyCompanionService_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PipboyCompanionService_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PipboyCompanionService_dtor(apArg1, apArg2);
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
}   // namespace ns_PipboyCompanionService_scalar_deleting_dtor

// @f4 0x1409fe8c0  bscompanion/bscompanionservice.inl:95
namespace ns_BSCompanionService_PipboyCompanionService_Accept {
// addr: 0x1409fe8c0
// src: reasoned from PC_PDB_2019 0x1409fe8c0, BSCompanionService<PipboyCompanionService>::Accept

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSCompanionConnection
{
public:
    virtual ~BSCompanionConnection();
    virtual void UnusedSlot1();
    virtual void Renew();
};

class BSCompanionIListener
{
public:
    virtual ~BSCompanionIListener();
    virtual BSCompanionConnection* AcceptConnection(bool& renewed);
};

struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long lockCount;
};

struct Backoff
{
    uint32_t n;
    Backoff() : n(0) {}
    void Wait()
    {
        if (n < 10000)
        {
            ++n;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

struct Service
{
    void* pVftable;
    uint32_t uiSingletonState;
    BSSpinLock lock;
    BSCompanionConnection* pConnection;
    char pad20[0x20];
    BSCompanionIListener* pListener;
    char pad48[0x60];
    bool bShouldRun;

    static void BSCompanionService_PipboyCompanionService_Accept(Service* self);
};

extern "C" bool BSCompanionService_PipboyCompanionService_ProcessConnection(Service* self, BSCompanionConnection* pAccepted);

void Service::BSCompanionService_PipboyCompanionService_Accept(Service* self)
{
    do
    {
        bool renewed;
        BSCompanionConnection* pAccepted = self->pListener->AcceptConnection(renewed);

        if (renewed && self->pConnection != 0)
        {
            BSSpinLock& kLock = self->lock;
            const unsigned long threadId = GetCurrentThreadId();
            if (kLock.OwningThread == threadId)
            {
                _InterlockedIncrement(&kLock.lockCount);
            }
            else
            {
                Backoff kBackoff;
                while (_InterlockedCompareExchange(&kLock.lockCount, 1, 0) != 0)
                {
                    kBackoff.Wait();
                }
                kLock.OwningThread = threadId;
                _mm_mfence();
            }

            if (self->pConnection != 0)
            {
                self->pConnection->Renew();
            }

            const long count = kLock.lockCount;
            const long remaining = count - 1;
            if (remaining == 0)
            {
                kLock.OwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&kLock.lockCount, 0, count);
            }
            else
            {
                _InterlockedDecrement(&kLock.lockCount);
            }
        }

        if (pAccepted != 0)
        {
            if (!BSCompanionService_PipboyCompanionService_ProcessConnection(self, pAccepted))
            {
                delete pAccepted;
            }
        }
    }
    while (self->bShouldRun);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_Accept

// @f4 0x1409fe9e0  bscompanion/bscompanionservice.inl:288
namespace ns_BSCompanionService_PipboyCompanionService_CloseConnections {
struct BSCompanionConnection
{
    virtual void unk00();
    virtual void IsConnected();
    virtual void Disconnect();
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    BSSpinLock lock;
    uint64_t unk18_ptr;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

void BSCompanionService_PipboyCompanionService_CloseConnections(Container* container)
{
    if (container->unk18_ptr == 0)
        return;

    BSSpinLock* lock = (BSSpinLock*)((char*)container + 0xc);
    BSSpinLock_Lock(lock, 0);

    BSCompanionConnection* object = (BSCompanionConnection*)container->unk18_ptr;
    if (object != nullptr)
        object->Disconnect();

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_CloseConnections

// @f4 0x1409feae0  bscore/bstsingleton.h:184
struct LazyStatic;
struct LazyResult;

LazyResult* PipboyCompanionService_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDM_InitSDM_PipboyCompanionService()
{
    if (!BSTSingletonSDMBase_pinstanceS_PipboyCompanionService) {
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService = PipboyCompanionService_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer);
    }
}

// @f4 0x1409feb10  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_PipboyCompanionService {
struct LazyStatic;
struct LazyResult;

LazyResult* PipboyCompanionService_ctor(LazyStatic* object);  // sets up the static object and returns what it provides

extern LazyStatic BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object the first time.
void BSTSingletonSDMBase_InitSDM_PipboyCompanionService()
{
    if (!BSTSingletonSDMBase_pinstanceS_PipboyCompanionService) {
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService = PipboyCompanionService_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyCompanionService_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PipboyCompanionService

// @f4 0x1409feb40  bscompanion/bscompanionservice.inl:49
namespace ns_BSCompanionService_PipboyCompanionService_Initialize {
struct Object;

struct Member48_Object
{
	char data[0x60];
};

struct Memberb0_Object
{
	char data[0x70];
};

struct BSCompanionThread
{
	char data[0x70];
};

struct Object
{
	char pad00[0x48];
	Member48_Object k48;
	unsigned char ua8;
	char pada9[0x7];
	Memberb0_Object kb0;
	BSCompanionThread k120;
	unsigned char u190;
};

extern char str_BSCompanionService_Service[];
extern char str_BSCompanionService_Receive[];
extern char str_BSCompanionService_Send[];
void BSCompanionService_PipboyCompanionService_ServiceThreadFunc();
void BSCompanionThread_Start(void*, void*, Object*, void*);
void BSCompanionService_PipboyCompanionService_ReceiveThreadFunc();
void BSCompanionService_PipboyCompanionService_SendThreadFunc();

void BSCompanionService_PipboyCompanionService_Initialize(Object* apThis)
{
	apThis->ua8 = 1;
	apThis->u190 = 0;
	BSCompanionThread_Start(&apThis->k48, BSCompanionService_PipboyCompanionService_ServiceThreadFunc, apThis, str_BSCompanionService_Service);
	BSCompanionThread_Start(&apThis->kb0, BSCompanionService_PipboyCompanionService_ReceiveThreadFunc, apThis, str_BSCompanionService_Receive);
	BSCompanionThread_Start(&apThis->k120, BSCompanionService_PipboyCompanionService_SendThreadFunc, apThis, str_BSCompanionService_Send);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_Initialize

// @f4 0x1409febd0  bscompanion/bscompanionservice.inl:31
namespace ns_BSCompanionService_PipboyCompanionService_KillSDM {
// src: reasoned name. A singleton with a virtual destructor in vtable slot 0.
struct PipboyCompanionService {
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService;  // the singleton

void BSCompanionService_PipboyCompanionService_Shutdown(PipboyCompanionService* singleton);  // stops it

// src: reasoned name (one instance of a teardown). Stops the singleton, destroys it (without freeing) and forgets
// it.
void BSCompanionService_PipboyCompanionService_KillSDM()
{
    BSCompanionService_PipboyCompanionService_Shutdown(BSTSingletonSDMBase_pinstanceS_PipboyCompanionService);
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService) {
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService->~PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService = 0;
    }
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_KillSDM

// @f4 0x1409fec10  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_PipboyCompanionService {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer>
struct PipboyCompanionServiceSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global) {
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global->~PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PipboyCompanionService

// @f4 0x1409fec40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PipboyCompanionService {
// PipboyCompanionService: the singleton object (destroyed through its virtual destructor).
class PipboyCompanionService {
public:
    virtual ~PipboyCompanionService();
};

extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PipboyCompanionService,BSTSingletonSDMOpStaticBuffer<PipboyCompanionService>>>
struct PipboyCompanionServiceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PipboyCompanionServiceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global) {
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global->~PipboyCompanionService();
        BSTSingletonSDMBase_pinstanceS_PipboyCompanionService_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PipboyCompanionService

// @f4 0x1409fec70  bscompanion/bscompanionservice.h:74
// Does nothing (an empty override or callback).
void BSCompanionService_PipboyCompanionService_OnClientStarted()
{
}

// @f4 0x1409fec80  bscompanion/bscompanionservice.inl:274
namespace ns_BSCompanionService_PipboyCompanionService_OnConnected {
void BSCompanionAutodiscover_SetIsBusy(bool enabled);

void BSCompanionService_PipboyCompanionService_OnConnected()
{
    BSCompanionAutodiscover_SetIsBusy(true);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_OnConnected

// @f4 0x1409fec90  bscompanion/bscompanionservice.inl:281
namespace ns_BSCompanionService_PipboyCompanionService_OnDisconnected {
void BSCompanionAutodiscover_SetIsBusy(bool enabled);

void BSCompanionService_PipboyCompanionService_OnDisconnected()
{
    BSCompanionAutodiscover_SetIsBusy(false);
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_OnDisconnected

// @f4 0x1409fee00  bscompanion/bscompanionservice.inl:253
namespace ns_BSCompanionService_PipboyCompanionService_ProcessEvent {
class PipboyCompanionService;

void BSCompanionConnection_End(void* object) throw();

// src: RTTI (class name)
template <class T>
class BSCompanionService
{
public:
    virtual ~BSCompanionService() {}
    virtual uint32_t ProcessEvent();
    virtual void Unknown10() = 0;
    virtual void Notify() = 0;      // 0x18

    char pad08[0x10];
    void* object;                   // 0x18
    char pad20[0x190 - 0x20];
    bool flag;                      // 0x190
};

template <class T>
uint32_t BSCompanionService<T>::ProcessEvent()
{
    BSCompanionConnection_End(object);
    flag = true;
    Notify();
    return 0;
}

template class BSCompanionService<PipboyCompanionService>;
}   // namespace ns_BSCompanionService_PipboyCompanionService_ProcessEvent

// @f4 0x1409feec0  bscompanion/bscompanionservice.inl:137
namespace ns_BSCompanionService_PipboyCompanionService_ReceiveThreadFunc {
extern void BSCompanionConnection_ReceiveRoutine(void* workItem);
extern DWORD (*imp_WaitForSingleObject)(HANDLE handle, DWORD milliseconds);
extern BOOL (*imp_ReleaseSemaphore)(HANDLE semaphore, LONG releaseCount, LPLONG previousCount);

struct WorkerState
{
    uint8_t unk00[0x18];
    void* workItem;
    uint8_t unk20[0x88];
    uint8_t running;
    uint8_t unka9[0x67];
    void* waitHandle;
    void* semaphore;
};

int BSCompanionService_PipboyCompanionService_ReceiveThreadFunc(WorkerState* apArg)
{
    while (apArg->running != 0)
    {
        imp_WaitForSingleObject(apArg->waitHandle, INFINITE);
        if (apArg->running == 0)
            break;
        BSCompanionConnection_ReceiveRoutine(apArg->workItem);
        imp_ReleaseSemaphore(apArg->semaphore, 1, NULL);
    }
    return 0;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_ReceiveThreadFunc

// @f4 0x1409fef30  bscompanion/bscompanionservice.inl:170
namespace ns_BSCompanionService_PipboyCompanionService_SendThreadFunc {
extern "C" void* imp_WaitForSingleObject;
extern "C" void* imp_ReleaseSemaphore;
extern "C" void BSCompanionConnection_SendRoutine(void* self);

struct Cls {
    uint8_t unk00[0x18];
    void* unk18;
    uint8_t unk20[0x88];
    uint8_t unk_a8;
    uint8_t unk_a9[0xd7];
    void* unk180;
    void* unk188;
};

extern "C" uint32_t BSCompanionService_PipboyCompanionService_SendThreadFunc(Cls* apArg)
{
    if (apArg->unk_a8 != 0) {
        do {
            reinterpret_cast<uint32_t(__stdcall*)(void*, uint32_t)>(imp_WaitForSingleObject)(apArg->unk180, 0xFFFFFFFFU);
            if (apArg->unk_a8 == 0) {
                break;
            }
            BSCompanionConnection_SendRoutine(apArg->unk18);
            reinterpret_cast<int(__stdcall*)(void*, int, int)>(imp_ReleaseSemaphore)(apArg->unk188, 1, 0);
        } while (apArg->unk_a8 != 0);
    }
    return 0;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_SendThreadFunc

// @f4 0x1409fefa0  bscompanion/bscompanionservice.inl:123
namespace ns_BSCompanionService_PipboyCompanionService_ServiceThreadFunc {
void BSCompanionService_PipboyCompanionService_Accept();

int BSCompanionService_PipboyCompanionService_ServiceThreadFunc()
{
    BSCompanionService_PipboyCompanionService_Accept();
    return 0;
}
}   // namespace ns_BSCompanionService_PipboyCompanionService_ServiceThreadFunc

// @f4 0x1409ff0a0  VC/xstring:948
// A small-string-optimised text buffer: 16 inline bytes, a size and a
// capacity.  src: reasoned name
struct TextBuffer {
    union {
        char inlineText[0x10];  // +0x00
        char* heapText;         // +0x00
    };
    size_t size;      // +0x10
    size_t capacity;  // +0x18
};

// Moves the contents of one buffer into another, leaving the source empty.
// src: reasoned name
void MoveText(TextBuffer* destination, TextBuffer* source)
{
    if (source->capacity < 0x10) {
        size_t count = source->size + 1;
        if (count != 0)
            memmove(destination, source, count);
    } else {
        if (destination != NULL)
            destination->heapText = source->heapText;
        source->heapText = NULL;
    }

    destination->size = source->size;
    destination->capacity = source->capacity;
    source->capacity = 0xF;
    source->size = 0;
    source->inlineText[0] = 0;
}

// @f4 0x142a77270  game/interface/companionapp/PipboyCompanionService.cpp:55
namespace ns_init_PipboyCompanionService_CommandArgumentsKeySC {
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandArgumentsKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_CommandArgumentsKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_CommandArgumentsKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_CommandArgumentsKeySC, "args");
    atexit_atonexit(atexit_PipboyCompanionService_CommandArgumentsKeySC);
}
}   // namespace ns_init_PipboyCompanionService_CommandArgumentsKeySC

// @f4 0x142a772a0  game/interface/companionapp/PipboyCompanionService.cpp:53
namespace ns_init_PipboyCompanionService_CommandIdKeySC {
extern unsigned char PipboyCompanionService_CommandIdKeySC[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyCompanionService_CommandIdKeySC();

void init_PipboyCompanionService_CommandIdKeySC()
{
    BSFixedStringCS_ctor_char(PipboyCompanionService_CommandIdKeySC, "id");
    atexit_atonexit(atexit_PipboyCompanionService_CommandIdKeySC);
}
}   // namespace ns_init_PipboyCompanionService_CommandIdKeySC

// @f4 0x142a772d0  game/interface/companionapp/PipboyCompanionService.cpp:54
class BSFixedString;

extern BSFixedString PipboyCompanionService_CommandTypeKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_CommandTypeKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_CommandTypeKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_CommandTypeKeySC, "type");
    atexit_atonexit(atexit_PipboyCompanionService_CommandTypeKeySC);
}

// @f4 0x142a773c0  game/interface/companionapp/PipboyCompanionService.cpp:58
namespace ns_init_PipboyCompanionService_SettingsLangKeySC {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsLangKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_SettingsLangKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_SettingsLangKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_SettingsLangKeySC, "lang");
    atexit_atonexit(atexit_PipboyCompanionService_SettingsLangKeySC);
}
}   // namespace ns_init_PipboyCompanionService_SettingsLangKeySC

// @f4 0x142a773f0  game/interface/companionapp/PipboyCompanionService.cpp:57
namespace ns_init_PipboyCompanionService_SettingsVersionKeySC {
class BSFixedString;

extern BSFixedString PipboyCompanionService_SettingsVersionKeySC;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyCompanionService_SettingsVersionKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyCompanionService_SettingsVersionKeySC()
{
    BSFixedStringCS_ctor_char(&PipboyCompanionService_SettingsVersionKeySC, "version");
    atexit_atonexit(atexit_PipboyCompanionService_SettingsVersionKeySC);
}
}   // namespace ns_init_PipboyCompanionService_SettingsVersionKeySC

// @f4 0x142a77420  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyCompanionService {
extern float DEG_1_PipboyCompanionService;
extern float real_41700000;
extern float DEG_15_PipboyCompanionService;

void init_DEG_15_PipboyCompanionService()
{
	DEG_15_PipboyCompanionService = real_41700000 * DEG_1_PipboyCompanionService;
}
}   // namespace ns_init_DEG_15_PipboyCompanionService

// @f4 0x142a77440  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyCompanionService {
extern float DEG_TO_RAD_PipboyCompanionService;
extern float DEG_1_PipboyCompanionService;

void init_DEG_1_PipboyCompanionService()
{
    DEG_1_PipboyCompanionService = DEG_TO_RAD_PipboyCompanionService;
}
}   // namespace ns_init_DEG_1_PipboyCompanionService

// @f4 0x142a77460  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyCompanionService[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyCompanionService()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyCompanionService, 0);
}

// @f4 0x142a77470  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCompanionService {
extern float fHk2BSScaleSC_PipboyCompanionService;
extern float fBS2HkScaleSC_PipboyCompanionService;

float init_bhkConvert_fBS2HkScaleSC_PipboyCompanionService()
{
    fBS2HkScaleSC_PipboyCompanionService = 1.0f / fHk2BSScaleSC_PipboyCompanionService;
    return 1.0f / fHk2BSScaleSC_PipboyCompanionService;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyCompanionService

// @f4 0x142a77490  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCompanionService {
extern float DEG_15_PipboyCompanionService;
extern float fMaxAngleToConsiderForwardC_PipboyCompanionService;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCompanionService()
{
    fMaxAngleToConsiderForwardC_PipboyCompanionService = DEG_15_PipboyCompanionService;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyCompanionService

// @f4 0x142a774b0  bspathfinding/MovementDefines.h:205
extern float DEG_1_PipboyCompanionService;
extern float fSmallAngleS_PipboyCompanionService;

void init_Movement_Constants_fSmallAngleS_PipboyCompanionService()
{
    fSmallAngleS_PipboyCompanionService = DEG_1_PipboyCompanionService;
}

// @f4 0x142a774d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCompanionService {
extern float DEG_1_PipboyCompanionService;
extern float fSmallAngleSpeedS_PipboyCompanionService;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyCompanionService()
{
    fSmallAngleSpeedS_PipboyCompanionService = DEG_1_PipboyCompanionService;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyCompanionService

// @f4 0x142a774f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCompanionService {
extern float fBS2HkScaleSC_PipboyCompanionService;
extern float vBS2HkScaleSC_PipboyCompanionService;
extern float vBS2HkScaleSC_m128_f32_1_PipboyCompanionService;
extern float vBS2HkScaleSC_m128_f32_2_PipboyCompanionService;

void init_bhkConvert_vBS2HkScaleSC_PipboyCompanionService()
{
	vBS2HkScaleSC_PipboyCompanionService = fBS2HkScaleSC_PipboyCompanionService;
	vBS2HkScaleSC_m128_f32_1_PipboyCompanionService = fBS2HkScaleSC_PipboyCompanionService;
	vBS2HkScaleSC_m128_f32_2_PipboyCompanionService = fBS2HkScaleSC_PipboyCompanionService;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyCompanionService

// @f4 0x142a77520  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCompanionService {
extern float fHk2BSScaleSC_PipboyCompanionService;
extern float vHk2BSScaleSC_PipboyCompanionService;
extern float vHk2BSScaleSC_m128_f32_1_PipboyCompanionService;
extern float vHk2BSScaleSC_m128_f32_2_PipboyCompanionService;

void init_bhkConvert_vHk2BSScaleSC_PipboyCompanionService()
{
	vHk2BSScaleSC_PipboyCompanionService = fHk2BSScaleSC_PipboyCompanionService;
	vHk2BSScaleSC_m128_f32_1_PipboyCompanionService = fHk2BSScaleSC_PipboyCompanionService;
	vHk2BSScaleSC_m128_f32_2_PipboyCompanionService = fHk2BSScaleSC_PipboyCompanionService;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyCompanionService

// @f4 0x142bc7950
namespace ns_atexit_PipboyCompanionService_CommandArgumentsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandArgumentsKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_CommandArgumentsKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandArgumentsKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_CommandArgumentsKeySC

// @f4 0x142bc7960
namespace ns_atexit_PipboyCompanionService_CommandIdKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandIdKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_CommandIdKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandIdKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_CommandIdKeySC

// @f4 0x142bc7970
namespace ns_atexit_PipboyCompanionService_CommandTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_CommandTypeKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_CommandTypeKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_CommandTypeKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_CommandTypeKeySC

// @f4 0x142bc7980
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

// @f4 0x142bc7a10
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsLangKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_SettingsLangKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsLangKeySC); }

// @f4 0x142bc7a20
namespace ns_atexit_PipboyCompanionService_SettingsVersionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyCompanionService_SettingsVersionKeySC;
void BSFixedStringCS_dtor(void *object);

void atexit_PipboyCompanionService_SettingsVersionKeySC() { BSFixedStringCS_dtor(&PipboyCompanionService_SettingsVersionKeySC); }
}   // namespace ns_atexit_PipboyCompanionService_SettingsVersionKeySC
