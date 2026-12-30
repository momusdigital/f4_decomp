// Functions of bsplatform/BSBizIntHelpers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <bitset>
#include <memory>
#include <assert.h>
#include <type_traits>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/SettingLifetime.h"

// @f4 0x1425ad2d0
void* std_forward_bnet_ServerInfo_Protocol(void* value)
{
    return value;
}

// @f4 0x1425ad2e0
// Returns its argument unchanged.
void* std_forward_bnet_ServerInfo_Protocol_2(void* object)
{
    return object;
}

// @f4 0x1425ad520
extern char str_bnet_run[];
extern char str_api_bethesda_net[];
unsigned __int64 bnet_impl_StringUtil_FindString_2(unsigned __int64, void*);

unsigned char bnet_impl_StringUtil_FindString_caller(unsigned __int64 auiArg0)
{
	unsigned __int64 string = bnet_impl_StringUtil_FindString_2(auiArg0, str_bnet_run);
	if (!string)
	{
	unsigned __int64 string2 = bnet_impl_StringUtil_FindString_2(auiArg0, str_api_bethesda_net);
	if (!string2)
	{
	return (unsigned char)string2;
	}
	}
	return 1;
}

// @f4 0x1425ae430
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

Arg1* std_bitset_20_operator_index(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apArg1->u0 = auiArg0;
	apArg1->u8 = auiArg2;
	return apArg1;
}

// @f4 0x1425ae440
namespace ns_std_bitset_20_operator_index_2 {
// std::bitset<20>::test  // src: PDB 1.10.155

namespace std { __declspec(dllimport) void __cdecl _Xout_of_range(const char* msg); }

struct bitset20 {
    unsigned long _Array[1];
    __declspec(noreturn) void _Xran() const;
    bool test(unsigned __int64 pos) const;
};

__declspec(noreturn) inline void bitset20::_Xran() const
{
    std::_Xout_of_range("invalid bitset<N> position");
}

bool bitset20::test(unsigned __int64 pos) const
{
    if (0x14 <= pos)
        _Xran();
    return (_Array[pos / 32] & (1u << pos % 32)) != 0;
}
}   // namespace ns_std_bitset_20_operator_index_2

// @f4 0x1425ae4a0
// std::bitset<20>::reference: the set and the bit position.
struct Reference
{
    bool std_bitset_reference_operator_cast_bool() const; // operator bool

    std::bitset<20>* bits;     // 0x00
    size_t           position; // 0x08
};

bool Reference::std_bitset_reference_operator_cast_bool() const
{
    return bits->test(position);
}

// @f4 0x1425ae8f0
namespace ns_std_bitset_20_Xran {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char* message); // src: the msvcp import
}

// std::bitset<N>::_Xran: throws out_of_range.
__declspec(noreturn) void std_bitset_20_Xran()
{
    std::_Xout_of_range("invalid bitset<N> position");
}
}   // namespace ns_std_bitset_20_Xran

// @f4 0x1425aea90
namespace ns_std_bitset_20_set {
namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xout_of_range(const char*); }

struct Bitset20 {
    Bitset20& std_bitset_20_set(size_t position, bool value);

    uint32_t words[1];
};

// src: VS2012 <bitset> (bitset<20>::set(pos, val))
Bitset20& Bitset20::std_bitset_20_set(size_t position, bool value) {
    if (20 <= position) {
        std::_Xout_of_range("invalid bitset<N> position");
    }
    if (value) {
        words[position / 32] |= static_cast<uint32_t>(1) << position % 32;
    } else {
        words[position / 32] &= ~(static_cast<uint32_t>(1) << position % 32);
    }
    return *this;
}
}   // namespace ns_std_bitset_20_set

// @f4 0x1425af1e0
namespace ns_std_Destroy_range_bnet_UniquePtr_Job {
struct Element {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void std_Destroy_range_bnet_UniquePtr_Job(Element* begin, Element* end)
{
    if (begin == end) {
        return;
    }
    Element* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace ns_std_Destroy_range_bnet_UniquePtr_Job

// @f4 0x1425af230
namespace ns_std_Destroy_range_UniquePtr_Job_Nonscalar_ptr_iterator_tag {
struct Element {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void std_Destroy_range_UniquePtr_Job_Nonscalar_ptr_iterator_tag(Element* begin, Element* end)
{
    if (begin == end) {
        return;
    }
    Element* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace ns_std_Destroy_range_UniquePtr_Job_Nonscalar_ptr_iterator_tag

// @f4 0x1425af2a0
// A pointer together with the function that releases it.
struct OwnedPointer
{
    void* pointer;
    void (*release)(void* pointer);
};

// Releases the held pointer, if a release function is set, and clears it.
void std_Alloc_destroy_Fn_Job(void* unused1, void* unused2, OwnedPointer* owned)
{
    if (owned)
    {
        if (owned->release)
            owned->release(owned->pointer);
        owned->pointer = NULL;
    }
}

// @f4 0x1425af2f0
namespace ns_std_Wrap_alloc_destroy_Job {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void std_Wrap_alloc_destroy_Job(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace ns_std_Wrap_alloc_destroy_Job

// @f4 0x1425af320
namespace ns_std_allocator_traits_destroy_Job {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void std_allocator_traits_destroy_Job(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace ns_std_allocator_traits_destroy_Job

// @f4 0x1425af990
namespace ns_std_vector_dtor_UniquePtr {
void std_vector_Tidy_Job();

void std_vector_dtor_UniquePtr(void)
{
    std_vector_Tidy_Job();
    return;
}
}   // namespace ns_std_vector_dtor_UniquePtr

// @f4 0x1425af9a0
namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_dtor {
extern "C" __declspec(dllimport) void __stdcall bnet_impl_detail_ToValue_ctor_helper(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        bnet_impl_detail_ToValue_ctor_helper(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace ns_std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_dtor

// @f4 0x1425b0c30
struct CallbackEntry
{
    void *context;
    void (*handler)(void *);
};

// src: reasoned name - invokes and then clears each stored callback in a range of entries
void ClearCallbackRange(void *owner, CallbackEntry *first, CallbackEntry *last)
{
    if (first == last)
        return;

    for (CallbackEntry *entry = first; entry != last; ++entry) {
        if (entry != 0) {
            if (entry->handler != 0) {
                void *context = entry->context;
                entry->handler(context);
            }
            entry->context = 0;
        }
    }
}

// @f4 0x1425b0d40
namespace ns_std_vector_Tidy_Job {
extern "C" void* bnet_impl_detail_ToValue_ctor_helper;

struct Element {
    void* ptr;
    void (*dtor)(void*);
};

struct Container {
    Element* begin;
    Element* end;
    uint64_t unk10;
};

extern "C" void std_vector_Tidy_Job(Container* self)
{
    Element* begin = self->begin;
    if (begin != nullptr) {
        Element* end = self->end;
        Element* p = begin;
        while (p != end) {
            if (p != nullptr) {
                void (*dtor)(void*) = p->dtor;
                if (dtor != nullptr) {
                    dtor(p->ptr);
                }
                p->ptr = nullptr;
            }
            ++p;
        }
        void (*freeFn)(void*) = reinterpret_cast<void (*)(void*)>(bnet_impl_detail_ToValue_ctor_helper);
        freeFn(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->unk10 = 0;
    }
}
}   // namespace ns_std_vector_Tidy_Job

// @f4 0x1425b0dc0
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// Releases the owned block and clears the three pointers.
void std_vector_wchar_t_bnet_impl_StdAllocator_wchar_t_Tidy(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        bnet_impl_detail_ToValue_ctor_helper(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}

// @f4 0x1425b0f80  bsplatform/BSBizIntHelpers.cpp:343
namespace ns_BSPlatform_BSBizIntEventManager_HandleBNetInitialize {
void BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn();

void BSPlatform_BSBizIntEventManager_HandleBNetInitialize(void)
{
    BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn();
    return;
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_HandleBNetInitialize

// @f4 0x1425b0f90  bsplatform/BSBizIntHelpers.cpp:353
// Does nothing (an empty override or callback).
void BSPlatform_BSBizIntEventManager_HandleBNetShutdown()
{
}

// @f4 0x1425b0fa0  bsplatform/BSBizIntHelpers.cpp:362
namespace ns_BSPlatform_BSBizIntEventManager_HandleBNetLogin {
extern const char str_empty[];
extern const char str_BI_Event_Login_Initial[];
extern const char str_BI_Event_Login_Refresh[];
extern void* imp_stricmp;

struct StaticString
{
    uint8_t unk00[0x30];
    uint16_t length;
    uint8_t unk32[6];
};

struct AccountIdString
{
    char* data;
    uint16_t length;
    uint8_t unk0a[6];
};

struct BSBizIntEventManager
{
    StaticString session;
    StaticString persistent;
    AccountIdString accountId;
    uint32_t menuType;
    uint8_t didInitial;
    uint8_t unk85[3];
    void HandleBNetLogin(const char* accountId);
};

extern "C" void GenerateUuid(BSBizIntEventManager* manager, uint32_t mode);
extern "C" void GetPersistentUuid(StaticString* str);
extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_Set(AccountIdString* str, const char* value, uint64_t count);
extern "C" void LogClientEventToBNet_InternalEventType_BSPlatform(uint32_t eventType, BSBizIntEventManager* manager, const char* label);

// src: PC_PDB_2019 0x1425b0fa0
void BSBizIntEventManager::HandleBNetLogin(const char* apAccountId)
{
    if (session.length == 0)
        GenerateUuid(this, 0);

    if (persistent.length == 0)
        GetPersistentUuid(&persistent);

    char* raw = this->accountId.data;
    const char* current = str_empty;
    if (raw)
        current = raw;

    if (apAccountId) {
        if (((int (__stdcall *)(const char*, const char*))imp_stricmp)(current, apAccountId) == 0)
            goto skipReset;
    } else if (raw == nullptr) {
        goto skipReset;
    }

    BSStringT_char_1_DynamicMemoryManagementPol_Set(&this->accountId, str_empty, 0);

skipReset:
    uint32_t eventType;
    const char* label;
    if (this->accountId.length == 0) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&this->accountId, apAccountId, 0);
        label = str_BI_Event_Login_Initial;
        eventType = 2;
    } else {
        label = str_BI_Event_Login_Refresh;
        eventType = 3;
    }
    return LogClientEventToBNet_InternalEventType_BSPlatform(eventType, this, label);
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_HandleBNetLogin

// @f4 0x1425b1060  bsplatform/BSBizIntHelpers.cpp:398
// Does nothing (an empty override or callback).
void BSPlatform_BSBizIntEventManager_HandleBNetLogout()
{
}

// @f4 0x1425b1070  bsplatform/BSBizIntHelpers.cpp:407
namespace ns_BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent {
// src: reasoned name
struct BSBizIntEventManager {
    char unknown000[0x80];
    uint32_t mode;

    void BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(uint32_t index);
};

// Sets the mode from a three-entry table.
void BSBizIntEventManager::BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent(uint32_t aeClientEvent)
{
    uint32_t modes[3] = { 1, 2, 3 };
    mode = modes[aeClientEvent];
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_HandleClientTrackingEvent

// @f4 0x1425b10b0  bsplatform/BSBizIntHelpers.cpp:416
namespace ns_BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn {
uint64_t GenerateUuid(uint64_t, uint32_t);
uint64_t GetPersistentUuid(uint64_t);
uint64_t LogClientEventToBNet_InternalEventType_BSPlatform(uint32_t, uint64_t, uint64_t);
uint64_t BSStringT_char_40_FixedLengthMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

extern unsigned char str_BI_Event_BSG_DAU_BNET_Initialize[];
extern unsigned char str_empty[];

uint64_t BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x84);
    if (!(value61 == 0)) {
        *reinterpret_cast<uint8_t*>(self + 0x84) = 0;
        BSStringT_char_40_FixedLengthMemoryManagementPol_Set(self, reinterpret_cast<uintptr_t>(str_empty), 0);
        BSStringT_char_40_FixedLengthMemoryManagementPol_Set(self + 0x38, reinterpret_cast<uintptr_t>(str_empty), 0);
        BSStringT_char_1_DynamicMemoryManagementPol_Set(self + 0x70, reinterpret_cast<uintptr_t>(str_empty), 0);
    }
    *reinterpret_cast<uint8_t*>(self + 0x84) = 1;
    GenerateUuid(self, 0);
    GetPersistentUuid(self + 0x38);
    return LogClientEventToBNet_InternalEventType_BSPlatform(0, self, reinterpret_cast<uintptr_t>(str_BI_Event_BSG_DAU_BNET_Initialize));
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedIn

// @f4 0x1425b1140  bsplatform/BSBizIntHelpers.cpp:437
namespace ns_BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedOut {
extern "C" void BSStringT_char_40_FixedLengthMemoryManagementPol_Set(void* self, void* str, uint32_t flags);
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, void* str, uint32_t flags);
extern "C" char str_empty;

struct BSBizIntEventManager {
    uint8_t unk00[0x38];
    uint8_t unk38[0x38];
    uint8_t unk70[0x14];
    uint8_t unk84;
};

extern "C" void BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedOut(BSBizIntEventManager* self)
{
    self->unk84 = 0;
    BSStringT_char_40_FixedLengthMemoryManagementPol_Set(self, &str_empty, 0);
    BSStringT_char_40_FixedLengthMemoryManagementPol_Set(self->unk38, &str_empty, 0);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self->unk70, &str_empty, 0);
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_HandleFirstPartyUserSignedOut

// @f4 0x1425b1190  bsplatform/BSBizIntHelpers.cpp:452
namespace ns_BSPlatform_BSBizIntEventManager_HandleAppConstrained {
extern "C" void GenerateUuid(void* self, uint32_t val);
extern "C" void GetPersistentUuid(void* self);
extern "C" void LogClientEventToBNet_InternalEventType_BSPlatform(uint32_t a, void* b, const char* c);
extern "C" const char str_BI_Event_DAU_Resume[];

struct BSBizIntEventManager {
    uint8_t unk00[0x30];
    uint16_t f30;
    uint8_t unk32[0x36];
    uint16_t f68;
    uint8_t unk6a[0x1a];
    uint8_t f84;
};

extern "C" void BSPlatform_BSBizIntEventManager_HandleAppConstrained(BSBizIntEventManager* self, bool aIsConstrained)
{
    if (self->f84 == 0 || aIsConstrained != 0) {
        return;
    }
    if (self->f30 == 0) {
        GenerateUuid(self, 0);
    }
    if (self->f68 == 0) {
        GetPersistentUuid(&self->unk32[6]);
    }
    LogClientEventToBNet_InternalEventType_BSPlatform(1, self, str_BI_Event_DAU_Resume);
}
}   // namespace ns_BSPlatform_BSBizIntEventManager_HandleAppConstrained

// @f4 0x1425b11f0  bsplatform/BSBizIntHelpers.cpp:99
const char* ToBiEventTypeString(uint32_t index)
{
    const char* names[4] = { "legacy_login", "legacy_login", "legacy_login", "legacy_login" };
    return names[index];
}

// @f4 0x1425b1220  bsplatform/BSBizIntHelpers.cpp:114
extern const char str_null_2[];
extern const char str_creators_club[];
extern const char str_mods_menu[];

const char* ToBiEcosystemString(uint32_t index)
{
    const char* names[3];
    names[0] = str_null_2;
    names[1] = str_creators_club;
    names[2] = str_mods_menu;
    return names[index];
}

// @f4 0x1425b1260  bsplatform/BSBizIntHelpers.cpp:127
uint32_t ToBiActionType(uint32_t index)
{
    uint32_t values[4] = { 2, 3, 1, 1 };
    return values[index];
}

// @f4 0x1425b12a0  bsplatform/BSBizIntHelpers.cpp:141
uint32_t ToBiReasonType(uint32_t index)
{
    uint32_t values[4];
    values[0] = 3;
    values[1] = 3;
    values[2] = 1;
    values[3] = 2;
    return values[index];
}

// @f4 0x1425b12e0  bsplatform/BSBizIntHelpers.cpp:155
// Reasoned: maps an index 0-2 to the values 1-3.
int32_t ToTrackedMenuType(uint32_t index)
{
    int32_t values[3] = { 1, 2, 3 };
    return values[index];
}

// @f4 0x1425b1310  bsplatform/BSBizIntHelpers.cpp:168
// Maps a kind (0-3) to its group.
int32_t ToInternalEcossystemType(uint32_t kind)
{
    int32_t groups[4] = { 0, 0, 1, 2 };
    return groups[kind];
}

// @f4 0x1425b1340  bsplatform/BSBizIntHelpers.cpp:187
namespace ns_GenerateUuid {
typedef void (*Callback)(__int64);
typedef __int64 (*Callback2)(__int64, unsigned char);
typedef __int64 (*Callback3)(__int64);
extern __int64 imp_CoCreateGuid;
extern unsigned char str_08x_04hx_04hx_04hx_04hx_08x[];
extern unsigned char uPersistentUuidData0[];
extern int uPersistentUuidData0_uValue_str;
extern unsigned char uPersistentUuidData1[];
extern int uPersistentUuidData1_uValue_str;
extern unsigned char uPersistentUuidData2[];
extern int uPersistentUuidData2_uValue_str;
extern unsigned char uPersistentUuidData3[];
extern int uPersistentUuidData3_uValue_str;
extern __int64 SettingT_INIPrefSettingCollection_pCollection;
void SettingT_INIPrefSettingCollection_InitCollection();
void SettingHandlerMap_SettingUpdated(__int64);
__int64 BSStringT_char_40_FixedLengthMemoryManagementPol_SPrintF(__int64, __int64, int, int, int, int, int, int);

__int64 GenerateUuid(__int64 asUuidStringOut, unsigned char abWriteToPrefs)
{
    struct Locals {
        int first;
        unsigned short second;
        unsigned short third;
        unsigned char fourth;
        unsigned char fifth;
        unsigned char sixth;
        unsigned char seventh;
        unsigned char eighth;
        unsigned char ninth;
        unsigned char tenth;
        unsigned char eleventh;
        int twelfth;
        int item13;
        int item14;
        int item15;
    } uuid;
    __int64 ptr;
    ((Callback)imp_CoCreateGuid)((__int64)&uuid);
    unsigned int third2 = uuid.third;
    unsigned int second2 = uuid.second;
    unsigned int fourth2 = uuid.fourth;
    unsigned int eighth2 = uuid.eighth;
    unsigned int first2 = uuid.first;
    unsigned int value7 = fourth2 << 8;
    unsigned int value8 = eighth2 << 8;
    unsigned int value9 = (second2 << 16) | third2;
    unsigned int fifth2 = uuid.fifth;
    unsigned int value11 = first2;
    unsigned int value12 = value7 | fifth2;
    unsigned int sixth2 = uuid.sixth;
    unsigned int value14 = value9;
    unsigned int value15 = value12 << 8;
    unsigned int value16 = value14 >> 16;
    uuid.item13 = value9;
    unsigned int seventh2 = ((value15 | sixth2) << 8) | (unsigned int)uuid.seventh;
    unsigned int ninth2 = value8 | (unsigned int)uuid.ninth;
    unsigned int tenth2 = uuid.tenth;
    unsigned int value20 = seventh2;
    unsigned int value21 = ninth2 << 8;
    unsigned int value22 = value20 >> 16;
    unsigned int value23 = (unsigned short)seventh2;
    unsigned int value24 = value21 | tenth2;
    unsigned int eleventh2 = uuid.eleventh;
    uuid.item14 = seventh2;
    unsigned int value26 = (value24 << 8) | eleventh2;
    __int64 result = BSStringT_char_40_FixedLengthMemoryManagementPol_SPrintF(asUuidStringOut, (__int64)str_08x_04hx_04hx_04hx_04hx_08x, value11, value16, (unsigned int)(unsigned short)value9, value22, value23, value26);
    if ((unsigned char)(unsigned int)abWriteToPrefs != 0) {
        uPersistentUuidData0_uValue_str = first2;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData0);
        uPersistentUuidData1_uValue_str = value9;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData1);
        uPersistentUuidData2_uValue_str = seventh2;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData2);
        uPersistentUuidData3_uValue_str = value26;
        SettingHandlerMap_SettingUpdated((__int64)uPersistentUuidData3);
        SettingT_INIPrefSettingCollection_InitCollection();
        ptr = SettingT_INIPrefSettingCollection_pCollection;
        result = ptr + 8;
        if (result != 0) {
            result = ((Callback2)*(__int64*)((char*)*(__int64*)ptr + 0x28))(ptr, 1);
            if ((unsigned char)result != 0) {
                ((Callback)*(__int64*)((char*)*(__int64*)ptr + 0x40))(ptr);
                result = ((Callback3)*(__int64*)((char*)*(__int64*)ptr + 0x30))(ptr);
            }
        }
    }
    return result;
}
}   // namespace ns_GenerateUuid

// @f4 0x1425b14b0  bsplatform/BSBizIntHelpers.cpp:239
namespace ns_ClearPersistentUuid {
extern int uPersistentUuidData0_uValue_str;
extern int uPersistentUuidData1_uValue_str;
extern int uPersistentUuidData2_uValue_str;
extern int uPersistentUuidData3_uValue_str;
extern unsigned char uPersistentUuidData0[];
extern unsigned char uPersistentUuidData1[];
extern unsigned char uPersistentUuidData2[];
extern unsigned char uPersistentUuidData3[];
void SettingHandlerMap_SettingUpdated(void*);

void ClearPersistentUuid()
{
    uPersistentUuidData0_uValue_str = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData0);
    uPersistentUuidData1_uValue_str = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData1);
    uPersistentUuidData2_uValue_str = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData2);
    uPersistentUuidData3_uValue_str = 0;
    SettingHandlerMap_SettingUpdated(uPersistentUuidData3);
}
}   // namespace ns_ClearPersistentUuid

// @f4 0x1425b1510  bsplatform/BSBizIntHelpers.cpp:254
extern char str_empty[];
extern "C" {
extern uint8_t uPersistentUuidData0;
extern uint32_t uPersistentUuidData0_uValue_str;
extern uint8_t uPersistentUuidData1;
extern uint32_t uPersistentUuidData1_uValue_str;
extern uint16_t uPersistentUuidData1_at_a;
extern uint8_t uPersistentUuidData2;
extern uint32_t uPersistentUuidData2_uValue_str;
extern uint16_t uPersistentUuidData2_at_a;
extern uint8_t uPersistentUuidData3;
extern uint32_t uPersistentUuidData3_uValue_str;
extern const char str_08x_04hx_04hx_04hx_04hx_08x;

void* BSSystemUtility_QInstance(void* obj);
bool BSSystemUtility_GetUserSignedIn(void* value);
void SettingHandlerMap_SettingUpdated(void* cache);
void BSStringT_char_40_FixedLengthMemoryManagementPol_Set(void* obj, const char* text, uint32_t arg);
void GenerateUuid(void* obj, bool value);
void BSStringT_char_40_FixedLengthMemoryManagementPol_SPrintF(void* obj, const char* format, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f);
}

void GetPersistentUuid(void* obj)
{
    if (!BSSystemUtility_GetUserSignedIn(BSSystemUtility_QInstance(obj)))
    {
        uPersistentUuidData0_uValue_str = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData0);
        uPersistentUuidData1_uValue_str = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData1);
        uPersistentUuidData2_uValue_str = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData2);
        uPersistentUuidData3_uValue_str = 0;
        SettingHandlerMap_SettingUpdated(&uPersistentUuidData3);
        return BSStringT_char_40_FixedLengthMemoryManagementPol_Set(obj, str_empty, 0);
    }

    uint32_t formattedId = uPersistentUuidData0_uValue_str;
    if (formattedId == 0)
        return GenerateUuid(obj, true);

    uint32_t part7 = (uint16_t)uPersistentUuidData2_uValue_str;
    uint32_t part6 = (uint16_t)uPersistentUuidData2_at_a;
    uint32_t part8 = uPersistentUuidData3_uValue_str;
    uint32_t part5 = (uint16_t)uPersistentUuidData1_uValue_str;
    uint32_t part4 = (uint16_t)uPersistentUuidData1_at_a;
    return BSStringT_char_40_FixedLengthMemoryManagementPol_SPrintF(obj, &str_08x_04hx_04hx_04hx_04hx_08x, formattedId, part4, part5, part6, part7, part8);
}

// @f4 0x1425b1600  bsplatform/BSBizIntHelpers.cpp:290
namespace ns_LogClientEventToBNet {
class BSString {
public:
  char *pData;
  unsigned short usDataLen, usBufferLen;
  BSString() : pData(0), usDataLen(0), usBufferLen(0) {}
};
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *, const char *, size_t);
extern int BSsprintf_char_uint64(char *, size_t, const char *, ...);
extern int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(void *, const char *, ...);
namespace BSPlatform {
struct BSEventLogInfo {
  int eEventType;
  __int64 iTimestamp;
  BSString sSessionId, sBizIntEventType, sPayload;
  BSEventLogInfo() : eEventType(99), iTimestamp(0) {}
  ~BSEventLogInfo();
};
struct BSStaticString40 {
  char storage[40];
  BSString string;
};
class BSBizIntEventManager {
public:
  BSStaticString40 sSessionUuid, sPersistentUuid;
  BSString sAccountId;
  unsigned eMenuTypeOn;
};
void LogEventToBNet(BSEventLogInfo const &, const char *);
} // namespace BSPlatform
namespace {
enum InternalEventType : unsigned {
  EventLogin,
  EventLogout,
  EventStart,
  EventStop
};
inline const char *EventName(InternalEventType type) {
  const char *names[] = {"legacy_login", "legacy_login", "legacy_login",
                         "legacy_login"};
  return names[type];
}
inline unsigned EcosystemIndex(unsigned menu) {
  unsigned indices[] = {0, 0, 1, 2};
  return indices[menu];
}
inline const char *Ecosystem(unsigned menu) {
  unsigned index = EcosystemIndex(menu);
  const char *names[] = {"null", "\"creators club\"", "\"mods menu\""};
  return names[index];
}
inline unsigned Reason(InternalEventType type) {
  unsigned reasons[] = {3, 3, 1, 2};
  return reasons[type];
}
inline unsigned Action(InternalEventType type) {
  unsigned actions[] = {2, 3, 1, 1};
  return actions[type];
}
// src: PC_PDB_2019 0x1425b1600
void LogClientEventToBNet(
    InternalEventType aeInternalEventType,
    const BSPlatform::BSBizIntEventManager &aBizIntEventManager,
    const char *apFormat, ...) {
  char szBuffer[1024] = "";
  va_list args;
  va_start(args, apFormat);
  vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, args);
  va_end(args);
  BSPlatform::BSEventLogInfo logEventInfo;
  BSStringT_char_1_DynamicMemoryManagementPol_Set(&logEventInfo.sBizIntEventType, EventName(aeInternalEventType),
                0);
  const char *session = aBizIntEventManager.sSessionUuid.string.pData;
  BSStringT_char_1_DynamicMemoryManagementPol_Set(&logEventInfo.sSessionId, session ? session : "", 0);
  char szPersistentUuid[260] = "null";
  const char *uuid = aBizIntEventManager.sPersistentUuid.string.pData;
  if (uuid && *uuid)
    BSsprintf_char_uint64(szPersistentUuid, sizeof(szPersistentUuid), "\"%s\"", uuid);
  char szAccountId[260] = "null";
  const char *account = aBizIntEventManager.sAccountId.pData;
  if (account && *account)
    BSsprintf_char_uint64(szAccountId, sizeof(szAccountId), "\"%s\"", account);
  BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&logEventInfo.sPayload,
                "{ \"account_id\": %s, \"action_type\": %u, \"reason\": %u, "
                "\"ecosystem\": %s, \"persistent_uuid\": %s }",
                szAccountId, Action(aeInternalEventType),
                Reason(aeInternalEventType),
                Ecosystem(aBizIntEventManager.eMenuTypeOn), szPersistentUuid);
  BSPlatform::LogEventToBNet(logEventInfo, szBuffer);
}

} // namespace
}   // namespace ns_LogClientEventToBNet

// @f4 0x1425b1870  bsplatform/BSBizIntHelpers.cpp:335
// BSPlatform_QBizIntPlatformId: returns the constant 10.
// src: reasoned â€” immediate-return shape.
int BSPlatform_QBizIntPlatformId(void* self) { return 10; }

// @f4 0x1425b1880  bsplatform/BSBNetLogger.h:132
namespace ns_BSPlatform_BSEventLogInfo_ctor {
struct BSEventLogInfo;

struct BSEventLogInfo
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned int u28;
	char pad2c[0x4];
	unsigned __int64 u30;
	unsigned int u38;
};

BSEventLogInfo* BSPlatform_BSEventLogInfo_ctor(BSEventLogInfo* apThis, unsigned int aeEventType, __int64 aiTimestamp)
{
	apThis->u0 = (unsigned int)aeEventType;
	apThis->u8 = aiTimestamp;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace ns_BSPlatform_BSEventLogInfo_ctor

// @f4 0x1425b18b0
namespace ns_BSPlatform_BSEventLogInfo_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* manager, unsigned* state);
void MemoryManager_Deallocate(unsigned char* manager, void* block, bool aligned);

namespace BSPlatform
{

struct BSEventLogInfo
{
    int eEventType;
    __int64 iTimestamp;
    struct String
    {
        char* data;
        unsigned short length;
        unsigned short capacity;
        ~String()
        {
            char* block = data;
            if (block) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
                data = nullptr;
            }
        }
    } sSessionId, sBizIntEventType, sPayload;

    ~BSEventLogInfo();
};

} // namespace BSPlatform

// src: PC_PDB_2019 0x1425b18b0
BSPlatform::BSEventLogInfo::~BSEventLogInfo()
{
}
}   // namespace ns_BSPlatform_BSEventLogInfo_dtor

// @f4 0x1425b19a0  bscore/bsstring.h:566
// src: PC_PDB_2019 0x1425b19a0
// Case-insensitive string comparison; a null argument equals only an empty string.
struct BSStringT
{
    char* data;
    uint16_t length;
    uint16_t capacity;

    const char* Text() const { return data ? data : ""; }

    int Compare(const char* other) const
    {
        const char* text = Text();
        if (other)
            return _stricmp(text, other);
        return data != 0;
    }

    bool BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_BSBizIntHelpers(const char* other) const;
};

bool BSStringT::BSStringT_char_1_DynamicMemoryManagementPol_operator_ne_BSBizIntHelpers(const char* other) const
{
    return Compare(other) != 0;
}

// @f4 0x1425b1aa0  bscore/bsstring.h:813
namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_40_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_40_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_40_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    BSStringT_char_40_FixedLengthMemoryManagementPol_VSPrintF(target, apFormat, args);
    va_end(args);
}
}   // namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x1425b1ad0  bscore/bsstring.h:717
namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_Set {
struct StaticString {
    char buf[0x28];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > cap) {
        data = buf;
        cap = 0x28;
        if (auiMaxLen > 0x28) {
            auiMaxLen = 0x28;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (data) {
        if (apString) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (apString + slen > data && data + copyCap > apString) {
                    memmove_s(data, copyCap, apString, slen);
                } else {
                    memcpy_s(data, copyCap, apString, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (auiMaxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_Set

// @f4 0x1425b1bd0  bscore/bsstring.h:779
namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_VSPrintF {
struct FixedString {
    uint64_t b000;
    uint64_t b008;
    uint64_t b010;
    uint64_t b018;
    uint64_t b020;
    char* data;
    uint16_t size;
    uint16_t capacity;

    int BSStringT_char_40_FixedLengthMemoryManagementPol_VSPrintF(char* fmt, va_list args);
};

// Formats a va_list string into a 4KB stack buffer and assigns it to the fixed-capacity string.
// src: reasoned name
int FixedString::BSStringT_char_40_FixedLengthMemoryManagementPol_VSPrintF(char* apFormat, va_list aList) {
    char pstring[4096];
    if (strlen(apFormat) > 4096) {
        apFormat[4095] = '\0';
    }
    int res = vsprintf_s(pstring, sizeof(pstring), apFormat, aList);
    size_t len = strlen(pstring);
    size_t needed = len + 1;
    size_t curCap = capacity;
    if (needed > curCap) {
        data = reinterpret_cast<char*>(this);
        capacity = 40;
        if (needed > 40) {
            needed = 40;
        }
    }
    if (needed <= len) {
        len = needed - 1;
    }
    if (data) {
        uint16_t cap16 = capacity;
        if (cap16 >= 1) {
            size_t capSz = cap16;
            size_t copyLen = (capSz < len) ? capSz : len;
            if (pstring + len > data && data + copyLen > pstring) {
                memmove_s(data, copyLen, pstring, len);
            } else {
                memcpy_s(data, copyLen, pstring, len);
            }
            data[len] = '\0';
            size = static_cast<uint16_t>(len <= 0xffff ? len : 0xffff);
        } else {
            size = 0;
        }
    }
    return res;
}
}   // namespace ns_BSStringT_char_40_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x142b41d20
extern uint64_t bnet_impl_ThreadType_THREAD_DEFAULT_AFFINITY;
extern uint64_t bnet_BNetOption_THREAD_DEFAULT_AFFINITY;

void init_bnet_THREAD_DEFAULT_AFFINITY()
{
    bnet_BNetOption_THREAD_DEFAULT_AFFINITY = bnet_impl_ThreadType_THREAD_DEFAULT_AFFINITY;
}

// @f4 0x142b41d30
extern int bnet_impl_ThreadType_THREAD_DEFAULT_PRIORITY;
extern int bnet_BNetOption_THREAD_DEFAULT_PRIORITY;

void init_bnet_THREAD_DEFAULT_PRIORITY()
{
	bnet_BNetOption_THREAD_DEFAULT_PRIORITY = bnet_impl_ThreadType_THREAD_DEFAULT_PRIORITY;
}

// @f4 0x142b41d40
namespace ns_init_std_Error_objects_int_Generic_object_3 {
void atexit_std_Error_objects_int_Generic_object_3();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_3);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_3

// @f4 0x142b41d50
namespace ns_init_std_Error_objects_int_Iostream_object_3 {
void atexit_std_Error_objects_int_Iostream_object_3();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_3);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_3

// @f4 0x142b41d60
namespace ns_init_std_Error_objects_int_System_object_4 {
void atexit_std_Error_objects_int_System_object_5();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_5);
}
}   // namespace ns_init_std_Error_objects_int_System_object_4

// @f4 0x142b41d70
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_4 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_4()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_4

// @f4 0x142b41d80
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_4 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_4()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_4

// @f4 0x142b41d90
namespace ns_init_std_Error_objects_int_Generic_object_4 {
void atexit_std_Error_objects_int_Generic_object_4();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_4);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_4

// @f4 0x142b41da0
namespace ns_init_std_Error_objects_int_Iostream_object_4 {
void atexit_std_Error_objects_int_Iostream_object_4();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_4);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_4

// @f4 0x142b41db0
namespace ns_init_std_Error_objects_int_System_object_5 {
void atexit_std_Error_objects_int_System_object_6();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_6);
}
}   // namespace ns_init_std_Error_objects_int_System_object_5

// @f4 0x142b41dc0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_5 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_5()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_5

// @f4 0x142b41dd0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_5 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_5()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_5

// @f4 0x142b41de0
namespace ns_atexit_caller {
void atexit_caller_helper();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void atexit_caller()
{
    atexit_atonexit(atexit_caller_helper);
}
}   // namespace ns_atexit_caller

// @f4 0x142b41df0  VC/xmemory0:627
void atexit_std_Error_objects_int_Iostream_object_BSBizIntHelpers();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_BSBizIntHelpers);
}

// @f4 0x142b41e00  bscore/bscoremath.h:46
namespace ns_init_DEG_10_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_41200000;
extern float DEG_10_BSBizIntHelpers;

void init_DEG_10_BSBizIntHelpers()
{
	DEG_10_BSBizIntHelpers = real_41200000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_10_BSBizIntHelpers

// @f4 0x142b41e20  bscore/bscoremath.h:53
namespace ns_init_DEG_120_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_42f00000;
extern float DEG_120_BSBizIntHelpers;

void init_DEG_120_BSBizIntHelpers()
{
	DEG_120_BSBizIntHelpers = real_42f00000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_120_BSBizIntHelpers

// @f4 0x142b41e40  bscore/bscoremath.h:54
namespace ns_init_DEG_135_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_43070000;
extern float DEG_135_BSBizIntHelpers;

void init_DEG_135_BSBizIntHelpers()
{
	DEG_135_BSBizIntHelpers = real_43070000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_135_BSBizIntHelpers

// @f4 0x142b41e60  bscore/bscoremath.h:55
namespace ns_init_DEG_150_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float DEG_150_BSBizIntHelpers;

void init_DEG_150_BSBizIntHelpers()
{
    const float scale = 150.0f;
    DEG_150_BSBizIntHelpers = DEG_1_BSBizIntHelpers * scale;
}
}   // namespace ns_init_DEG_150_BSBizIntHelpers

// @f4 0x142b41e80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_41700000;
extern float DEG_15_BSBizIntHelpers;

void init_DEG_15_BSBizIntHelpers()
{
	DEG_15_BSBizIntHelpers = real_41700000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_15_BSBizIntHelpers

// @f4 0x142b41ea0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_43340000;
extern float DEG_180_BSBizIntHelpers;

void init_DEG_180_BSBizIntHelpers()
{
	DEG_180_BSBizIntHelpers = real_43340000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_180_BSBizIntHelpers

// @f4 0x142b41ec0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSBizIntHelpers {
extern "C" float DEG_TO_RAD_BSBizIntHelpers;
extern "C" float DEG_1_BSBizIntHelpers;

void init_DEG_1_BSBizIntHelpers()
{
    float val = DEG_TO_RAD_BSBizIntHelpers;
    DEG_1_BSBizIntHelpers = val;
}
}   // namespace ns_init_DEG_1_BSBizIntHelpers

// @f4 0x142b41ee0  bscore/bscoremath.h:57
namespace ns_init_DEG_270_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_43870000;
extern float DEG_270_BSBizIntHelpers;

void init_DEG_270_BSBizIntHelpers()
{
	DEG_270_BSBizIntHelpers = real_43870000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_270_BSBizIntHelpers

// @f4 0x142b41f00  bscore/bscoremath.h:48
namespace ns_init_DEG_30_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_41f00000;
extern float DEG_30_BSBizIntHelpers;

void init_DEG_30_BSBizIntHelpers()
{
	DEG_30_BSBizIntHelpers = real_41f00000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_30_BSBizIntHelpers

// @f4 0x142b41f20  bscore/bscoremath.h:58
namespace ns_init_DEG_360_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_43b40000;
extern float DEG_360_BSBizIntHelpers;

void init_DEG_360_BSBizIntHelpers()
{
	DEG_360_BSBizIntHelpers = real_43b40000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_360_BSBizIntHelpers

// @f4 0x142b41f40  bscore/bscoremath.h:49
namespace ns_init_DEG_45_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_42340000;
extern float DEG_45_BSBizIntHelpers;

void init_DEG_45_BSBizIntHelpers()
{
	DEG_45_BSBizIntHelpers = real_42340000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_45_BSBizIntHelpers

// @f4 0x142b41f60  bscore/bscoremath.h:45
namespace ns_init_DEG_5_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_40a00000;
extern float DEG_5_BSBizIntHelpers;

void init_DEG_5_BSBizIntHelpers()
{
	DEG_5_BSBizIntHelpers = real_40a00000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_5_BSBizIntHelpers

// @f4 0x142b41f80  bscore/bscoremath.h:50
namespace ns_init_DEG_60_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_42700000;
extern float DEG_60_BSBizIntHelpers;

void init_DEG_60_BSBizIntHelpers()
{
	DEG_60_BSBizIntHelpers = real_42700000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_60_BSBizIntHelpers

// @f4 0x142b41fa0  bscore/bscoremath.h:51
namespace ns_init_DEG_75_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_42960000;
extern float DEG_75_BSBizIntHelpers;

void init_DEG_75_BSBizIntHelpers()
{
	DEG_75_BSBizIntHelpers = real_42960000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_75_BSBizIntHelpers

// @f4 0x142b41fc0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_BSBizIntHelpers {
extern float DEG_1_BSBizIntHelpers;
extern float real_42b40000;
extern float DEG_90_BSBizIntHelpers;

void init_DEG_90_BSBizIntHelpers()
{
	DEG_90_BSBizIntHelpers = real_42b40000 * DEG_1_BSBizIntHelpers;
}
}   // namespace ns_init_DEG_90_BSBizIntHelpers

// @f4 0x142b41fe0  bsplatform/BSBizIntHelpers.cpp:39
namespace ns_init_uPersistentUuidData0 {

// src: placeholder name init_uPersistentUuidData0 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b41fe0)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData0;
extern void atexit_uPersistentUuidData0();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_uPersistentUuidData0()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&uPersistentUuidData0);
        }
    };
    reinterpret_cast<SettingInit &>(uPersistentUuidData0).SettingInit::SettingInit();
    return atexit(atexit_uPersistentUuidData0);
}
}   // namespace ns_init_uPersistentUuidData0

// @f4 0x142b42050  bsplatform/BSBizIntHelpers.cpp:40
namespace ns_init_uPersistentUuidData1 {

// src: placeholder name init_uPersistentUuidData1 (dynamic initializer for 'uPersistentUuidData1', PC_PDB_2019 0x142b42050)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData1;
extern void atexit_uPersistentUuidData1();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_uPersistentUuidData1()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&uPersistentUuidData1);
        }
    };
    reinterpret_cast<SettingInit &>(uPersistentUuidData1).SettingInit::SettingInit();
    return atexit(atexit_uPersistentUuidData1);
}
}   // namespace ns_init_uPersistentUuidData1

// @f4 0x142b420c0  bsplatform/BSBizIntHelpers.cpp:41
namespace ns_init_uPersistentUuidData2 {

// src: placeholder name init_uPersistentUuidData2 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b420c0)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData2;
extern void atexit_uPersistentUuidData2();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_uPersistentUuidData2()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&uPersistentUuidData2);
        }
    };
    reinterpret_cast<SettingInit &>(uPersistentUuidData2).SettingInit::SettingInit();
    return atexit(atexit_uPersistentUuidData2);
}
}   // namespace ns_init_uPersistentUuidData2

// @f4 0x142b42130  bsplatform/BSBizIntHelpers.cpp:42
namespace ns_init_uPersistentUuidData3 {

// src: placeholder name init_uPersistentUuidData3 (dynamic initializer for 'bEnableBNetPlatform', PC_PDB_2019 0x142b42130)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData3;
extern void atexit_uPersistentUuidData3();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_uPersistentUuidData3()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&uPersistentUuidData3);
        }
    };
    reinterpret_cast<SettingInit &>(uPersistentUuidData3).SettingInit::SettingInit();
    return atexit(atexit_uPersistentUuidData3);
}
}   // namespace ns_init_uPersistentUuidData3

// @f4 0x142c04560
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_3()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}

// @f4 0x142c04570
namespace ns_atexit_std_Error_objects_int_Iostream_object_3 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_3()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_3

// @f4 0x142c04580
namespace ns_atexit_std_Error_objects_int_System_object_5 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_5()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_5

// @f4 0x142c04590
namespace ns_atexit_std_Error_objects_int_Generic_object_4 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_4()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_4

// @f4 0x142c045a0
namespace ns_atexit_std_Error_objects_int_Iostream_object_4 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_4()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_4

// @f4 0x142c045b0
namespace ns_atexit_std_Error_objects_int_System_object_6 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_6()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_6

// @f4 0x142c045c0
namespace ns_atexit_caller_helper {
extern void* atexit_caller_helper_data;
extern void* atexit_caller_helper_data_2;

void atexit_caller_helper()
{
    if (atexit_caller_helper_data_2 != 0)
    {
        ((void* (*)(void*))atexit_caller_helper_data_2)(atexit_caller_helper_data);
    }
    atexit_caller_helper_data = 0;
}
}   // namespace ns_atexit_caller_helper

// @f4 0x142c045f0
namespace ns_atexit_std_Error_objects_int_Iostream_object_BSBizIntHelpers {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_BSBizIntHelpers()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_BSBizIntHelpers

// @f4 0x142c04600
namespace ns_atexit_uPersistentUuidData0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData0;

void atexit_uPersistentUuidData0()
{
    uPersistentUuidData0.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_uPersistentUuidData0

// @f4 0x142c04650
namespace ns_atexit_uPersistentUuidData1 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData1;

void atexit_uPersistentUuidData1()
{
    uPersistentUuidData1.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_uPersistentUuidData1

// @f4 0x142c046a0
namespace ns_atexit_uPersistentUuidData2 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData2;

void atexit_uPersistentUuidData2()
{
    uPersistentUuidData2.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_uPersistentUuidData2

// @f4 0x142c046f0
namespace ns_atexit_uPersistentUuidData3 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> uPersistentUuidData3;

void atexit_uPersistentUuidData3()
{
    uPersistentUuidData3.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_uPersistentUuidData3
