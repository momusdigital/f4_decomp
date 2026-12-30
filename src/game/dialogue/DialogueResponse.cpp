// Functions of game/dialogue/DialogueResponse in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSFixedString.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSKeyword.h"
#include "types/BSFixedStringCS.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140ca1b00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueResponse_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DialogueResponse_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialogueResponse_lambda_3917b636_operator_call

// @f4 0x140ca1b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueResponse_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DialogueResponse_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DialogueResponse_lambda_4b841932_operator_call

// @f4 0x140ca1ba0  game/dialogue/DialogueResponse.cpp:29
extern "C" void BSFixedStringCS_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    uint8_t unk39;
};

extern "C" Cls* DialogueResponse_ctor(Cls* self)
{
    BSFixedStringCS_ctor(self);
    self->unk08 = 0;
    self->unk10 = 0;
    BSFixedString_ctor(&self->unk18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk39 = 0;
    return self;
}

// @f4 0x140ca1e80  game/dialogue/DialogueResponse.cpp:93
namespace ns_DialogueResponse_SaveGame {
// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};



// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveString(const char* apString, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};



// src: PC_PDB_2019
class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1e80
void DialogueResponse::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveString(cText.QString(), 0);
    apSaveGameBuffer->SaveString(strVoice.QString(), 0);
    apSaveGameBuffer->Write(bUseEmotion);
    apSaveGameBuffer->SaveFormID(pSpeakerIdle, 0);
    apSaveGameBuffer->SaveFormID(pListenIdle, 0);
    apSaveGameBuffer->SaveFormID(pVoiceSound, 0);
    apSaveGameBuffer->Write(bSoundLip);
    apSaveGameBuffer->Write(uiPercent);
    apSaveGameBuffer->SaveFormID(pAnimFaceArchType, 0);
    apSaveGameBuffer->Write(bEndonSceneEnd);
}
}   // namespace ns_DialogueResponse_SaveGame

// @f4 0x140ca1fc0  game/dialogue/DialogueResponse.cpp:111
namespace ns_DialogueResponse_LoadGame {
// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};




// src: symbol map (AssignStringHandle)
void** AssignStringHandle(void** apHandle, const char* apString);

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pString;
};

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pString, apString);
        return *this;
    }

    void* pString;
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1fc0
void DialogueResponse::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    char pstring[1000];
    apLoadGameBuffer->LoadStringA(pstring);
    cText = pstring;
    apLoadGameBuffer->LoadStringA(pstring);
    strVoice = pstring;
    apLoadGameBuffer->LoadDataEndian(&bUseEmotion, sizeof(bool), sizeof(bool));
    uint32_t uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pSpeakerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pListenIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pVoiceSound = dynamic_cast<BGSSoundDescriptorForm*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bSoundLip, sizeof(bool), sizeof(bool));
    apLoadGameBuffer->LoadDataEndian(&uiPercent, sizeof(uint16_t), sizeof(uint16_t));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pAnimFaceArchType = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bEndonSceneEnd, sizeof(bool), sizeof(bool));
}
}   // namespace ns_DialogueResponse_LoadGame

// @f4 0x140ca2190  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// DialogueResponse_lambda_d57affb0_operator_call: notify the optional object, then report success.
int DialogueResponse_lambda_d57affb0_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140ca21c0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int DialogueResponse_lambda_d57affb0_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140ca2200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueResponse_lambda_d4c65ae5_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool DialogueResponse_lambda_d4c65ae5_operator_call(void* const* object);
};

bool LocalVisitor::DialogueResponse_lambda_d4c65ae5_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_DialogueResponse_lambda_d4c65ae5_operator_call

// @f4 0x140ca2280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DialogueResponse_lambda_4c85a39d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DialogueResponse_lambda_4c85a39d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DialogueResponse_lambda_4c85a39d_operator_call

// @f4 0x140ca2310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueResponse_lambda_5256f215_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DialogueResponse_lambda_5256f215_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DialogueResponse_lambda_5256f215_operator_call

// @f4 0x140ca2330  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool DialogueResponse_lambda_5256f215_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140ca2380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueResponse_lambda_0b94f968_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool DialogueResponse_lambda_0b94f968_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_DialogueResponse_lambda_0b94f968_operator_call

// @f4 0x140ca23d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DialogueResponse_lambda_0b94f968_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueResponse_lambda_0b94f968_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DialogueResponse_lambda_0b94f968_helper_func_cdecl

// @f4 0x142a9a890  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueResponse {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueResponse();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueResponse() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueResponse);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueResponse

// @f4 0x142a9a8c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DialogueResponse()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9a8d0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueResponse();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueResponse()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueResponse);
}

// @f4 0x142a9a8e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse

// @f4 0x142a9a8f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse

// @f4 0x142a9a900  bscore/bscoremath.h:47
namespace ns_init_DEG_15_DialogueResponse {
extern float DEG_1_DialogueResponse;
extern float real_41700000;
extern float DEG_15_DialogueResponse;

void init_DEG_15_DialogueResponse()
{
	DEG_15_DialogueResponse = real_41700000 * DEG_1_DialogueResponse;
}
}   // namespace ns_init_DEG_15_DialogueResponse

// @f4 0x142a9a920  bscore/bscoremath.h:44
extern float DEG_TO_RAD_DialogueResponse;
extern float DEG_1_DialogueResponse;

void init_DEG_1_DialogueResponse()
{
    DEG_1_DialogueResponse = DEG_TO_RAD_DialogueResponse;
}

// @f4 0x142a9a940  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DialogueResponse[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DialogueResponse()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DialogueResponse, 0);
}

// @f4 0x142a9a950  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueResponse {
extern float fHk2BSScaleSC_DialogueResponse;
extern float fBS2HkScaleSC_DialogueResponse;

float init_bhkConvert_fBS2HkScaleSC_DialogueResponse()
{
    fBS2HkScaleSC_DialogueResponse = 1.0f / fHk2BSScaleSC_DialogueResponse;
    return 1.0f / fHk2BSScaleSC_DialogueResponse;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueResponse

// @f4 0x142a9a970  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueResponse {
extern float DEG_15_DialogueResponse;
extern float fMaxAngleToConsiderForwardC_DialogueResponse;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueResponse()
{
    fMaxAngleToConsiderForwardC_DialogueResponse = DEG_15_DialogueResponse;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueResponse

// @f4 0x142a9a990  bspathfinding/MovementDefines.h:205
extern float DEG_1_DialogueResponse;
extern float fSmallAngleS_DialogueResponse;

void init_Movement_Constants_fSmallAngleS_DialogueResponse()
{
    fSmallAngleS_DialogueResponse = DEG_1_DialogueResponse;
}

// @f4 0x142a9a9b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueResponse {
extern float DEG_1_DialogueResponse;
extern float fSmallAngleSpeedS_DialogueResponse;

void init_Movement_Constants_fSmallAngleSpeedS_DialogueResponse()
{
    fSmallAngleSpeedS_DialogueResponse = DEG_1_DialogueResponse;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueResponse

// @f4 0x142a9a9d0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueResponse {
extern float fBS2HkScaleSC_DialogueResponse;
extern float vBS2HkScaleSC_DialogueResponse;
extern float vBS2HkScaleSC_m128_f32_1_DialogueResponse;
extern float vBS2HkScaleSC_m128_f32_2_DialogueResponse;

void init_bhkConvert_vBS2HkScaleSC_DialogueResponse()
{
	vBS2HkScaleSC_DialogueResponse = fBS2HkScaleSC_DialogueResponse;
	vBS2HkScaleSC_m128_f32_1_DialogueResponse = fBS2HkScaleSC_DialogueResponse;
	vBS2HkScaleSC_m128_f32_2_DialogueResponse = fBS2HkScaleSC_DialogueResponse;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueResponse

// @f4 0x142a9aa00  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_DialogueResponse {
extern float fHk2BSScaleSC_DialogueResponse;
extern float vHk2BSScaleSC_DialogueResponse;
extern float vHk2BSScaleSC_m128_f32_1_DialogueResponse;
extern float vHk2BSScaleSC_m128_f32_2_DialogueResponse;

void init_bhkConvert_vHk2BSScaleSC_DialogueResponse()
{
	vHk2BSScaleSC_DialogueResponse = fHk2BSScaleSC_DialogueResponse;
	vHk2BSScaleSC_m128_f32_1_DialogueResponse = fHk2BSScaleSC_DialogueResponse;
	vHk2BSScaleSC_m128_f32_2_DialogueResponse = fHk2BSScaleSC_DialogueResponse;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DialogueResponse

// @f4 0x142bd7210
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

// @f4 0x142bd7270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueResponse {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueResponse()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueResponse

// @f4 0x142bd7280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueResponse

// @f4 0x142bd7290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueResponse
