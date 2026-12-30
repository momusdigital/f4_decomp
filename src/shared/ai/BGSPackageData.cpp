// Functions of shared/ai/BGSPackageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <atomic>
#include "BSFixedString.h"
#include "TESForm.h"
#include "shared/BGSNamedPackageData.h"
#include "shared/ChainTarget.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "shared/ManagedObject.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/ScatterEntry.h"
#include "MemoryManager.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/FixedString.h"
#include "shared/IBSTCreator.h"
#include "types/IAITarget.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSPackageDataValidationContext.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/PACK_TARG_FILE_ALT.h"
#include "types/PACK_TARG_FILE.h"
#include "types/PackageTarget.h"
#include "types/PackageLocation.h"
#include "enums/BSContainer.h"

// @f4 0x1406a93d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageData_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageData_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageData_lambda_3917b636_operator_call

// @f4 0x1406a9420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageData_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSPackageData_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPackageData_lambda_4b841932_operator_call

// @f4 0x1406a9480  game/ai/AIProcess.h:1380
namespace ns_BGSPackageData_lambda_799b7a45_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSPackageData_lambda_799b7a45_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageData_lambda_799b7a45_operator_call

// @f4 0x1406a94b0  game/ai/AIProcess.h:1395
namespace ns_BGSPackageData_lambda_83efdad9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSPackageData_lambda_83efdad9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageData_lambda_83efdad9_operator_call

// @f4 0x1406a94d0  shared/ai/BGSPackageData.cpp:60
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSPackageDataValidationContext_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406a94f0  shared/ai/BGSPackageData.cpp:647
namespace ns_BGSPackageDataBool_GetDescription {
// The string the caller hands in. This only passes it on; nothing here looks inside it.
struct StringBuffer;

// Writes text into target, replacing whatever it held. A length of 0 means the helper takes the
// length from the terminator itself.
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(StringBuffer* target, const char* text, unsigned __int64 length);

// A package data value holding a single boolean. The vpointer takes the first eight bytes, so the
// state byte below sits where this function reads it.
struct BGSPackageDataBool {
    virtual bool GetValueAsString(StringBuffer* target);

    unsigned char field_8;  // +0x08: bit 1 is the stored value
};

// Renders the stored value as the game's own "True" / "False" text.
// src: reasoned name
bool BGSPackageDataBool::GetValueAsString(StringBuffer* arBuf)
{
    unsigned char value = field_8 >> 1;

    return BSStringT_char_1_DynamicMemoryManagementPol_Set(arBuf, (value & 1) ? "True" : "False", 0);
}
}   // namespace ns_BGSPackageDataBool_GetDescription

// @f4 0x1406a9520  shared/ai/BGSPackageData.cpp:653
namespace ns_BGSPackageDataBool_Copy {
// src: RTTI (BGSPackageDataBool : IPackageData). Virtual slot 3: copies the boolean (bit 1 of the data word at +8)
// from another package data object when it is also a BGSPackageDataBool.


// src: RTTI (BGSPackageDataBool)
class BGSPackageDataBool : public IPackageData
{
public:
    virtual void CopyFrom(IPackageData* other);

    bool GetValue() const { return value; }
    void SetValue(bool newValue) { raw = newValue ? (raw | 2) : (raw & ~(uint64_t)2); }

    union
    {
        uint64_t raw;   // 08
        struct
        {
            uint64_t unk08 : 1;
            uint64_t value : 1;
            uint64_t unk08High : 62;
        };
    };
};

void BGSPackageDataBool::CopyFrom(IPackageData* apSource)
{
    BGSPackageDataBool* source = dynamic_cast<BGSPackageDataBool*>(apSource);
    if (source)
        SetValue(source->GetValue());
}
}   // namespace ns_BGSPackageDataBool_Copy

// @f4 0x1406a9590  shared/ai/BGSPackageData.cpp:664
namespace ns_BGSPackageDataBool_Compare {

template <class T>
class BGSNamedPackageData : public T {
protected:
    uint64_t reserved : 1;
    uint64_t value : 1;
    uint64_t name : 62;

public:
    virtual bool Compare(const IPackageData* apCompare) const {
        const BGSNamedPackageData* other = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        // Q14: Keep the named-data result separate from the derived value comparison.
        bool different;
        if (other && other->name == name)
            different = false;
        else
            different = true;
        return different;
    }
};

class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    bool GetValue() const { return value != 0; }
    virtual bool Compare(const IPackageData* apCompare) const;
};

// src: PC_PDB_2019 0x1406a9590
bool BGSPackageDataBool::Compare(const IPackageData* apCompare) const {
    bool different = BGSNamedPackageData<IPackageData>::Compare(apCompare);
    if (!different) {
        const BGSPackageDataBool* other = dynamic_cast<const BGSPackageDataBool*>(apCompare);
        different = !other || other->GetValue() != GetValue();
    }
    return different;
}
}   // namespace ns_BGSPackageDataBool_Compare

// @f4 0x1406a9640  shared/ai/BGSPackageData.cpp:239
namespace ns_BGSPackageDataBool_Load {
enum CHUNK_ID { CHUNK_CNAM = 0x4d414e43 };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class IPackageData
{
public:
    virtual void Slot0();
    virtual void InitItem();
    virtual void Load(TESFile* apFile);     // slot 2
    uint64_t flags;                         // 0x08
    void SetFlag(uint64_t mask, bool on) { uint64_t f = flags; if (on) f |= mask; else f &= ~mask; flags = f; }
};


class BGSPackageDataBool : public BGSNamedPackageData<IPackageData>
{
public:
    // src: PC_PDB_2019 0x1406a9640
    virtual void Load(TESFile* apFile);
};

void BGSPackageDataBool::Load(TESFile* apFile)
{
    BGSNamedPackageData<IPackageData>::Load(apFile);
    if (apFile->GetTESChunk() == CHUNK_CNAM)
    {
        struct DataStruct { bool bValue; };
        DataStruct dataStruct = DataStruct();
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        SetFlag(2, dataStruct.bValue);
    }
}
}   // namespace ns_BGSPackageDataBool_Load

// @f4 0x1406a96c0  shared/ai/BGSPackageData.cpp:676
namespace ns_BGSPackageDataBool_Validate {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool Validate();  // vtable slot 5
    virtual void InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataBool::Validate()
{
    return true;
}
}   // namespace ns_BGSPackageDataBool_Validate

// @f4 0x1406a96d0  shared/ai/BGSPackageData.cpp:682
namespace ns_BGSPackageDataBool_QType {
class BSFixedString;
extern BSFixedString kPackageDataBoolTypeName;

class BGSPackageDataBool {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataBool::GetTypeName() const
{
    return kPackageDataBoolTypeName;
}
}   // namespace ns_BGSPackageDataBool_QType

// @f4 0x1406a96e0  shared/ai/BGSPackageData.cpp:690
namespace ns_BGSPackageDataBool_SaveGame {
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    void SaveData(const unsigned char* source, unsigned int count, unsigned int elementCount = 1)
    {
        if (count != 1) {
            SaveDataEndian(source, count, 1, elementCount);
            return;
        }
        const unsigned char value = *source;
        const unsigned int end = position + 1;
        if (end > capacity)
            ExpandBuffer(end);
        buffer[position] = value;
        position = end;
    }

    void SaveDataEndian(const void* source, unsigned int size, unsigned int elementSize, unsigned int elementCount);

protected:
    void ExpandBuffer(unsigned int size);

private:
    unsigned char* buffer;
    unsigned int capacity;
    unsigned int position;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class TESFile;


class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;

private:
    bool GetValue() const { return (nameAndFlags >> 1) & 1; }
};

// src: PC_PDB_2019 0x1406a96e0
void BGSPackageDataBool::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const bool data = GetValue();
    apSaveGameBuffer->SaveData(reinterpret_cast<const unsigned char*>(&data), sizeof(data));
}
}   // namespace ns_BGSPackageDataBool_SaveGame

// @f4 0x1406a9740  shared/ai/BGSPackageData.cpp:698
namespace ns_BGSPackageDataBool_LoadGame {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);

struct BGSPackageDataBool {
    uint64_t unk00;
    uint64_t NameAndFlags;
};

extern "C" void BGSPackageDataBool_LoadGame(BGSPackageDataBool* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint8_t v = static_cast<uint8_t>((self->NameAndFlags >> 1) & 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &v, 1, 1);
    if (v != 0) {
        self->NameAndFlags |= 2;
    } else {
        self->NameAndFlags &= 0xFFFFFFFFFFFFFFFDULL;
    }
}
}   // namespace ns_BGSPackageDataBool_LoadGame

// @f4 0x1406a97a0  shared/ai/BGSPackageData.cpp:707
namespace ns_BGSPackageDataBool_InitLoadGame {
// src: RTTI .?AVBGSPackageDataBool@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataBool {
public:
    virtual bool Validate();  // vtable slot 5
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataBool::InitLoadGame()
{
}
}   // namespace ns_BGSPackageDataBool_InitLoadGame

// @f4 0x1406a97b0  shared/ai/BGSPackageData.cpp:589
namespace ns_BGSPackageDataFloat_GetDescription {
// name: vtable BGSPackageDataFloat slot 10, format "%f"

class BSString;

extern const char str_f[];

int FormatBSString(BSString* str, const char* format, ...);

// src: reasoned name (forwards a float field to the string formatter with a fixed format)
int BGSPackageDataFloat_GetDataAsString(void* obj, BSString* arBuf)
{
    float value = *(float*)((char*)obj + 0x10);
    return FormatBSString(arBuf, str_f, (double)value);
}
}   // namespace ns_BGSPackageDataFloat_GetDescription

// @f4 0x1406a97e0  shared/ai/BGSPackageData.cpp:597
namespace ns_BGSPackageDataFloat_SaveGame {
class BGSPackageDataFloat;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct BGSSaveFormBuffer {
    uint64_t unk00;
    void* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void BGSPackageDataFloat_SaveGame(void* src, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(src) + 0x10);
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t idx = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = static_cast<uint8_t*>(apSaveGameBuffer->Buffer);
    *reinterpret_cast<float*>(data + idx) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_BGSPackageDataFloat_SaveGame

// @f4 0x1406a9840  shared/ai/BGSPackageData.cpp:604
namespace ns_BGSPackageDataFloat_LoadGame {
class BGSLoadFormBuffer;
class BGSPackageDataFloat;
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void BGSPackageDataFloat_LoadGame(BGSPackageDataFloat* rcx, BGSLoadFormBuffer* apLoadGameBuffer) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = apLoadGameBuffer;

    BGSLoadGameBuffer_LoadDataEndian(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace ns_BGSPackageDataFloat_LoadGame

// @f4 0x1406a9860  shared/ai/BGSPackageData.cpp:611
namespace ns_BGSPackageDataFloat_InitLoadGame {
// src: RTTI .?AVBGSPackageDataFloat@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataFloat {
public:
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataFloat::InitLoadGame()
{
}
}   // namespace ns_BGSPackageDataFloat_InitLoadGame

// @f4 0x1406a9870  shared/ai/BGSPackageData.cpp:618
namespace ns_BGSPackageDataInt_GetDescription {
class BSString;
int FormatBSString(BSString* out, const char* format, ...); // src: the import's mangled name

extern const char str_d[]; // the format

// Reasoned: formats the value at 0x10 into a string.
struct BGSPackageDataInt
{
    int BGSPackageDataInt_GetDescription(BSString* out) const;

    uint8_t  unk00[0x10];
    uint32_t Data; // 0x10
};

int BGSPackageDataInt::BGSPackageDataInt_GetDescription(BSString* arBuf) const
{
    return FormatBSString(arBuf, str_d, Data);
}
}   // namespace ns_BGSPackageDataInt_GetDescription

// @f4 0x1406a9890  shared/ai/BGSPackageData.cpp:626
namespace ns_BGSPackageDataInt_SaveGame {
struct BGSSaveFormBuffer {
    void* vtable;
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct BGSPackageDataInt {
    uint8_t unk00[0x10];
    uint32_t Data;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t newSize);

void BGSPackageDataInt_SaveGame(const BGSPackageDataInt* source, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t value = source->Data;
    uint32_t newPosition = apSaveGameBuffer->iBufferPosition + 4;
    if (newPosition > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newPosition);
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newPosition;
}
}   // namespace ns_BGSPackageDataInt_SaveGame

// @f4 0x1406a98e0  shared/ai/BGSPackageData.cpp:633
namespace ns_BGSPackageDataInt_LoadGame {
class BGSLoadFormBuffer;
class BGSPackageDataInt;
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* rcx, void* rdx, uint32_t r8, uint32_t r9);

extern "C" void BGSPackageDataInt_LoadGame(BGSPackageDataInt* rcx, BGSLoadFormBuffer* apLoadGameBuffer) {
    void* r8_val = (void*)4;
    void* rdx_val = (uint8_t*)rcx + 0x10;
    void* rcx_val = apLoadGameBuffer;

    BGSLoadGameBuffer_LoadDataEndian(rcx_val, rdx_val, (uint32_t)r8_val, 4);
}
}   // namespace ns_BGSPackageDataInt_LoadGame

// @f4 0x1406a9900  shared/ai/BGSPackageData.cpp:640
namespace ns_BGSPackageDataInt_InitLoadGame {
// src: RTTI .?AVBGSPackageDataInt@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataInt {
public:
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataInt::InitLoadGame()
{
}
}   // namespace ns_BGSPackageDataInt_InitLoadGame

// @f4 0x1406a9910  shared/ai/BGSPackageData.cpp:161
namespace ns_BGSPackageDataRefOLD_InitItem {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* obj);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct BGSPackageDataRefOLD {
    uint8_t unk00[0x10];
    uint32_t field10;
};

extern "C" void BGSPackageDataRefOLD_InitItem(BGSPackageDataRefOLD* self)
{
    void* obj = TESForm_GetFormByNumericID(self->field10);
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void* (__fastcall *Fn)(void*);
        void* result = reinterpret_cast<Fn>(vtable[0x198 / 8])(obj);
        if (result != nullptr) {
            if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 0x28) & 0x3FF) != 0) {
                uint32_t out;
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out, result);
                self->field10 = out;
                return;
            }
        }
    }
    self->field10 = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_BGSPackageDataRefOLD_InitItem

// @f4 0x1406a9a30  shared/ai/BGSPackageData.cpp:78
namespace ns_BGSPackageDataRefOLD_GetRefOrContainer {
// BGSPackageDataRefOLD_GetRefOrContainer: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct BGSPackageDataRefOLD {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t NameAndFlags;  // 10
    uint32_t Data;  // 18

    Handle BGSPackageDataRefOLD_GetRefOrContainer();
};

Handle BGSPackageDataRefOLD::BGSPackageDataRefOLD_GetRefOrContainer()
{
    return Handle(Data);
}
}   // namespace ns_BGSPackageDataRefOLD_GetRefOrContainer

// @f4 0x1406a9a40  shared/ai/BGSPackageData.cpp:83
namespace ns_BGSPackageDataRefOLD_GetObjectA {
struct Tag {};
struct BGSPackageDataRefOLD;
struct Object2;
struct NiRefObject;

struct BGSPackageDataRefOLD
{
    uint8_t pad0[0x18];
    int Data; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xbf];
    void* me0; // +0xe0
};

struct NiRefObject
{
    virtual void vf1();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);

void* BGSPackageDataRefOLD_GetObjectA(const BGSPackageDataRefOLD* apArg1, Tag)
{
    int handleIndex = (&apArg1->Data)[0];
    Object2* spRef;
    spRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handleIndex, &spRef);
    void* object = 0;
    if (spRef != 0)
    {
        NiRefObject* sub = (NiRefObject*)&spRef->m20;
        void* value = (&spRef->me0)[0];
        long previous = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        object = value;
    }
    return object;
}
}   // namespace ns_BGSPackageDataRefOLD_GetObjectA

// @f4 0x1406a9ab0  shared/ai/BGSPackageData.cpp:94
namespace ns_BGSPackageDataRefOLD_GetAcquireType {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::GetAcquireType()
{
    return 1;
}
}   // namespace ns_BGSPackageDataRefOLD_GetAcquireType

// @f4 0x1406a9b30  shared/ai/BGSPackageData.cpp:105
namespace ns_BGSPackageDataRefOLD_GetHasFurtherTargets {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRefOLD::GetHasFurtherTargets()
{
    return false;
}
}   // namespace ns_BGSPackageDataRefOLD_GetHasFurtherTargets

// @f4 0x1406a9b40  shared/ai/BGSPackageData.cpp:110
namespace ns_BGSPackageDataRefOLD_AdvanceToNextTarget {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Does nothing in this class.
void BGSPackageDataRefOLD::AdvanceToNextTarget()
{
}
}   // namespace ns_BGSPackageDataRefOLD_AdvanceToNextTarget

// @f4 0x1406a9b50  shared/ai/BGSPackageData.cpp:117
namespace ns_BGSPackageDataRefOLD_GetCount {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool BGSPackageDataRefOLD_IsRefAtLocation();  // vtable slot 3
    virtual uint32_t GetAcquireType();  // vtable slot 6
    virtual bool GetHasFurtherTargets();  // vtable slot 8
    virtual void AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t GetCount();  // vtable slot 10
};

// Returns the constant 1 for this class.
uint32_t BGSPackageDataRefOLD::GetCount()
{
    return 1;
}
}   // namespace ns_BGSPackageDataRefOLD_GetCount

// @f4 0x1406a9b60  shared/ai/BGSPackageData.cpp:565
namespace ns_BGSPackageDataRefOLD_GetDescription {
class BSString;
class TESObjectREFR;

template <class T, int N> class DynamicMemoryManagementPol {};

template <class T, int N, template <class, int> class P> class BSStringT {
public:
	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
	bool Set(const char* src, unsigned long long len);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSStringDyn;

int FormatBSString(BSString* buf, const char* fmt, ...);

template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
	unsigned int handle;
};


template <class T> class NiPointer {
public:
	T* p;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
	__declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

class BSHandleRefObject {
public:
	virtual ~BSHandleRefObject();
	virtual void DeleteThis();
	long refCount;
	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
			DeleteThis();
	}
};

class TESForm {
public:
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
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void Slot50();
	virtual void Slot51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual const char* GetName() const;
	unsigned long long reserved8;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned long long reserved18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
	char reserved30[0x88];
	TESForm* pExtra;
};

class BGSPackageDataRefOLD {
public:
	unsigned long long reserved8;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > handle;
	virtual void Slot0();
	virtual void AllocateLocation();
	virtual void GetAsPackageLocation();
	virtual void IsRefAtLocation();
	virtual void GetRefOrContainer();
	virtual void GetObjectA();
	virtual void GetAcquireType();
	virtual void IsValidTarget();
	virtual void GetHasFurtherTargets();
	virtual void AdvanceToNextTarget();
	virtual void GetDescription(BSStringDyn& arBuf, TESForm*) const;
};

// src: PC_PDB_2019 0x1406a9b60
void BGSPackageDataRefOLD::GetDescription(BSStringDyn& arBuf, TESForm*) const
{
	NiPointer<TESObjectREFR> spref;
	spref.p = 0;
	BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href(handle);
	BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
	TESObjectREFR* ref = spref.p;
	if (ref) {
		TESForm* extra = ref->pExtra;
		if (extra) {
			unsigned int refID = ref->iFormID;
			unsigned int extraID = extra->iFormID;
			const char* extraName = extra->GetName();
			FormatBSString((BSString*)&arBuf, "%s (%08X) in %s (%08X)", ref->GetName(), refID, extraName, extraID);
		} else {
			unsigned int refID = ref->iFormID;
			FormatBSString((BSString*)&arBuf, "%s (%08X)", ref->GetName(), refID);
		}
		ref->DecRef();
	} else {
		arBuf.Set("(none)", 0);
	}
}
}   // namespace ns_BGSPackageDataRefOLD_GetDescription

// @f4 0x1406a9c70  shared/ai/BGSPackageData.cpp:136
namespace ns_BGSPackageDataRefOLD_InternalLoad {
enum CHUNK_ID { kCNAM = 'MANC' };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* data, unsigned int size);
    bool NextChunk();
};

class BGSPackageDataRefOLD
{
    virtual void InternalLoad(TESFile* file);

    char precedingFormID[0x18 - sizeof(void*)];
    uint32_t formID;
};

// src: PC_PDB_2019 0x1406a9c70
void BGSPackageDataRefOLD::InternalLoad(TESFile* apFile)
{
    if (apFile->GetTESChunk() == kCNAM) {
        uint32_t dataStruct;
        memset(&dataStruct, 0, sizeof(dataStruct));
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        formID = dataStruct;
    }
}
}   // namespace ns_BGSPackageDataRefOLD_InternalLoad

// @f4 0x1406a9cd0  shared/ai/BGSPackageData.cpp:714
namespace ns_BGSPackageDataLocation_GetDescription {
struct Part;
void PackageLocation_GetDescription(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct BGSPackageDataLocation {
    char unknown000[0x10];
    Part* NameAndFlags;

    void BGSPackageDataLocation_GetDescription();
};

// Hands the part on when there is one.
void BGSPackageDataLocation::BGSPackageDataLocation_GetDescription()
{
    if (NameAndFlags)
        PackageLocation_GetDescription(NameAndFlags);
}
}   // namespace ns_BGSPackageDataLocation_GetDescription

// @f4 0x1406a9cf0  shared/ai/BGSPackageData.cpp:298
namespace ns_BGSPackageDataLocation_AllocateLocation {
// Hands out a value.  src: reasoned name
struct PackageLocation {
    virtual void Unknown00();
    virtual void* Get() = 0;  // vtable +0x8
};

// An object with an optional part at +0x18.  src: reasoned name
struct BGSPackageDataLocation {
    char unknown000[0x18];
    PackageLocation* part;

    void* BGSPackageDataLocation_AllocateLocation();
};

// The part's value, or null when there is no part.
void* BGSPackageDataLocation::BGSPackageDataLocation_AllocateLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_BGSPackageDataLocation_AllocateLocation

// @f4 0x1406a9d10  shared/ai/BGSPackageData.cpp:304
namespace ns_BGSPackageDataLocation_GetAsPackageLocation {
// Hands out a value.  src: reasoned name
struct PackageLocation {
    virtual void Unknown00();
    virtual void AllocateLocation();
    virtual void* Get() = 0;  // vtable +0x10
};

// An object with an optional part at +0x18.  src: reasoned name
struct BGSPackageDataLocation {
    char unknown000[0x18];
    PackageLocation* part;

    void* BGSPackageDataLocation_GetAsPackageLocation();
};

// The part's value, or null when there is no part.
void* BGSPackageDataLocation::BGSPackageDataLocation_GetAsPackageLocation()
{
    return part ? part->Get() : 0;
}
}   // namespace ns_BGSPackageDataLocation_GetAsPackageLocation

// @f4 0x1406a9d30  shared/ai/BGSPackageData.cpp:311
namespace ns_BGSPackageDataLocation_IsRefAtLocation {
class TESObjectREFR;
class Inner
{
public:
    virtual bool Slot0(void* a, void* b);
    virtual bool AllocateLocation(void* a, void* b);
    virtual bool GetAsPackageLocation(void* a, void* b);
    virtual bool IsRefAtLocation(void* a, void* b);
};

class PackageLocation
{
public:
    virtual void Slot0();
    virtual void AllocateLocation();
    virtual Inner* GetInner();
};

class BGSPackageDataLocation
{
public:
    char pad[0x18];
    PackageLocation* provider; // 0x18
    bool BGSPackageDataLocation_IsRefAtLocation(void* a, TESObjectREFR* b);
};

bool BGSPackageDataLocation::BGSPackageDataLocation_IsRefAtLocation(void* arUser, TESObjectREFR* apThatRef)
{
    bool result = false;
    if (provider)
    {
        Inner* inner = provider->GetInner();
        if (inner)
            result = inner->IsRefAtLocation(arUser, apThatRef);
    }
    return result;
}
}   // namespace ns_BGSPackageDataLocation_IsRefAtLocation

// @f4 0x1406a9e30  shared/ai/BGSPackageData.cpp:343
extern "C" {
    uint32_t PackageLocation_GetLocType(void* param);
}

struct BGSPackageDataLocation_QIsCurrLoc_Param {
    uint8_t unk00[0x10];
    void* target;
};

bool BGSPackageDataLocation_QIsCurrLoc(BGSPackageDataLocation_QIsCurrLoc_Param* self) {
    uint32_t result = PackageLocation_GetLocType(self->target);
    return (result == 2);
}

// @f4 0x1406a9e50  shared/ai/BGSPackageData.cpp:723
namespace ns_BGSPackageDataLocation_SaveGame {
// BGSPackageDataLocation_SaveGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void PackageLocation_SaveGame();
};

struct BGSPackageDataLocation {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void BGSPackageDataLocation_SaveGame();
};

void BGSPackageDataLocation::BGSPackageDataLocation_SaveGame()
{
    inner->PackageLocation_SaveGame();
}
}   // namespace ns_BGSPackageDataLocation_SaveGame

// @f4 0x1406a9e60  shared/ai/BGSPackageData.cpp:730
namespace ns_BGSPackageDataLocation_LoadGame {
// BGSPackageDataLocation_LoadGame: passes the call on to the object held at +0x10.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void PackageLocation_LoadGame();
};

struct BGSPackageDataLocation {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner* inner;  // 10

    void BGSPackageDataLocation_LoadGame();
};

void BGSPackageDataLocation::BGSPackageDataLocation_LoadGame()
{
    inner->PackageLocation_LoadGame();
}
}   // namespace ns_BGSPackageDataLocation_LoadGame

// @f4 0x1406a9e70  shared/ai/BGSPackageData.cpp:737
namespace ns_BGSPackageDataLocation_InitLoadGame {
// src: RTTI .?AVBGSPackageDataLocation@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocation {
public:
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocation::InitLoadGame()
{
}
}   // namespace ns_BGSPackageDataLocation_InitLoadGame

// @f4 0x1406a9e80  shared/ai/BGSPackageData.cpp:272
namespace ns_BGSPackageDataLocation_InternalLoad {
enum CHUNK_ID { CHUNK_PLDT = 0x54444c50 };
struct PACK_LOC_FILE { uint64_t a; uint64_t b; };

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, unsigned int auiSize);
    bool NextChunk();
};

class PackageLocation
{
public:
    explicit PackageLocation(PACK_LOC_FILE* apData);
    virtual ~PackageLocation();

    PackageLocation& operator=(const PackageLocation& o)
    {
        type = o.type;
        radius = o.radius;
        unk10 = o.unk10;
        u.pData = o.u.pData;
        u.handle = o.u.handle;
        u.value = o.u.value;
        u.pData2 = o.u.pData2;
        u.pData3 = o.u.pData3;
        u.handle2 = o.u.handle2;
        u.value2 = o.u.value2;
        u.index = o.u.index;
        return *this;
    }

    uint8_t type;     // 08
    uint32_t radius;  // 0C
    uint32_t unk10;   // 10
    union {
        void* pData;
        uint32_t handle;
        uint32_t value;
        void* pData2;
        void* pData3;
        uint32_t handle2;
        uint32_t value2;
        uint8_t index;
    } u;              // 18
};


class BGSPackageDataLocation
{
public:
    virtual void v0();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    virtual void InternalLoad(TESFile* apFile);
    uint8_t pad[0x10];
    PackageLocation* pData;  // 0x18
};

// src: PC_PDB_2019 0x1406a9e80
void BGSPackageDataLocation::InternalLoad(TESFile* apFile)
{
    if (apFile->GetTESChunk() == CHUNK_PLDT) {
        PACK_LOC_FILE PLData = { 0, 0 };
        apFile->GetChunkData(&PLData, 16);
        apFile->NextChunk();
        *pData = PackageLocation(&PLData);
    }
}
}   // namespace ns_BGSPackageDataLocation_InternalLoad

// @f4 0x1406a9f80  shared/ai/BGSPackageData.cpp:359
namespace ns_BGSPackageDataLocationWrapper_ctor {
struct BGSPackageDataLocationWrapper;

struct BGSPackageDataLocationWrapper
{
	void** pVtable;
	void** pVtable8;
	unsigned __int64 u10;
};

extern void* BGSPackageDataLocationWrapper_vftable_IAIWorldLocationHandle[];
extern void* BGSPackageDataLocationWrapper_vftable_IPackageData[];

BGSPackageDataLocationWrapper* BGSPackageDataLocationWrapper_ctor(BGSPackageDataLocationWrapper* apThis, unsigned __int64 apLocation)
{
	apThis->u10 = apLocation;
	apThis->pVtable = BGSPackageDataLocationWrapper_vftable_IAIWorldLocationHandle;
	apThis->pVtable8 = BGSPackageDataLocationWrapper_vftable_IPackageData;
	return apThis;
}
}   // namespace ns_BGSPackageDataLocationWrapper_ctor

// @f4 0x1406a9fb0  shared/ai/BGSPackageData.cpp:363
namespace ns_BGSPackageDataLocationWrapper_dtor {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t IPackageData_vftable[];
extern uint8_t IAIWorldLocationHandle_vftable[];
extern uint8_t BGSPackageDataLocationWrapper_vftable_IAIWorldLocationHandle[];
extern uint8_t BGSPackageDataLocationWrapper_vftable_IPackageData[];
uint64_t BSTSingletonImplicit_QInstance_IAIWorldLocation();
uint64_t BSTFactoryManager_GetFactory_IAIWorldLocation(uint64_t, uint64_t);

void BGSPackageDataLocationWrapper_dtor(uint64_t *self)

{
  int64_t *value1;
  uint64_t value2;
  uint64_t iAIWorldLocation;
  int64_t *iAIWorldLocation2;

  value1 = (int64_t *)self[2];
  *self = (uint64_t)BGSPackageDataLocationWrapper_vftable_IAIWorldLocationHandle;
  self[1] = (uint64_t)BGSPackageDataLocationWrapper_vftable_IPackageData;
  if (value1 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));
    iAIWorldLocation = BSTSingletonImplicit_QInstance_IAIWorldLocation();
    iAIWorldLocation2 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(iAIWorldLocation),(uint64_t)(value2));
    if (iAIWorldLocation2 != (int64_t *)0x0) {
      (*reinterpret_cast<const StoredCallback2*>((*iAIWorldLocation2 + 0x10)))((uint64_t)(iAIWorldLocation2), (uint64_t)(value1));
    }
  }
  self[1] = (uint64_t)IPackageData_vftable;
  *self = (uint64_t)IAIWorldLocationHandle_vftable;
  return;
}
}   // namespace ns_BGSPackageDataLocationWrapper_dtor

// @f4 0x1406aa040  shared/ai/BGSPackageData.cpp:368
namespace ns_BGSPackageDataLocationWrapper_InitItem {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void InitItem();  // vtable slot 1
    virtual void Load();  // vtable slot 2
    virtual bool Compare();  // vtable slot 4
    virtual bool Validate();  // vtable slot 5
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::InitItem()
{
}
}   // namespace ns_BGSPackageDataLocationWrapper_InitItem

// @f4 0x1406aa050  shared/ai/BGSPackageData.cpp:376
namespace ns_BGSPackageDataLocationWrapper_Load {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void InitItem();  // vtable slot 1
    virtual void Load();  // vtable slot 2
    virtual bool Compare();  // vtable slot 4
    virtual bool Validate();  // vtable slot 5
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::Load()
{
}
}   // namespace ns_BGSPackageDataLocationWrapper_Load

// @f4 0x1406aa060  shared/ai/BGSPackageData.cpp:380
namespace ns_BGSPackageDataLocationWrapper_Copy {
// Forward declarations for callee functions
extern "C" void* BSTSingletonImplicit_QInstance_IAIWorldLocation();  // BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance
extern "C" void* __fastcall BSTFactoryManager_GetFactory_IAIWorldLocation(void* manager, void* type_name);  // BSTFactoryManager::GetFactory

// IPackageData: base interface
struct IPackageData
{
    void** vtable;
};

// IAIWorldLocation: interface for AI world locations
struct IAIWorldLocation
{
    void** vtable;
};

// IBSTCreator: factory interface
struct IBSTCreator
{
    void** vtable;
};

// BGSPackageDataLocationWrapper: wraps an IAIWorldLocation pointer
struct BGSPackageDataLocationWrapper
{
    void** vtable;
    IAIWorldLocation* pLocation;  // src: PDB 1.10.155
};

// BGSPackageDataLocationWrapper::Copy  // src: PDB 1.10.155
void __fastcall BGSPackageDataLocationWrapper_Copy(BGSPackageDataLocationWrapper* thisPtr, const IPackageData* apSource)
{
    void** vtblThis = thisPtr->vtable;
    void* qTypeThis = ((void*(__fastcall*)(BGSPackageDataLocationWrapper*))vtblThis[11])(thisPtr);

    void** vtblSource = apSource->vtable;
    void* qTypeSource = ((void*(__fastcall*)(const IPackageData*))vtblSource[11])(apSource);

    if (*(void**)qTypeSource == *(void**)qTypeThis)
    {
        IAIWorldLocation* pLocation = thisPtr->pLocation;

        if (pLocation != nullptr)
        {
            void** vtblLoc = pLocation->vtable;
            void* typeName = ((void*(__fastcall*)(IAIWorldLocation*))vtblLoc[23])(pLocation);
            void* manager = BSTSingletonImplicit_QInstance_IAIWorldLocation();
            void* factory = BSTFactoryManager_GetFactory_IAIWorldLocation(manager, typeName);

            if (factory != nullptr)
            {
                IBSTCreator* creator = (IBSTCreator*)factory;
                ((void(__fastcall*)(IBSTCreator*, IAIWorldLocation*))creator->vtable[2])(creator, pLocation);
            }
        }

        IAIWorldLocation* sourceLocation = ((const BGSPackageDataLocationWrapper*)apSource)->pLocation;
        thisPtr->pLocation = ((IAIWorldLocation*(__fastcall*)(IAIWorldLocation*))sourceLocation->vtable[1])(sourceLocation);
    }
}
}   // namespace ns_BGSPackageDataLocationWrapper_Copy

// @f4 0x1406aa100  shared/ai/BGSPackageData.cpp:393
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void InitItem();  // vtable slot 1
    virtual void Load();  // vtable slot 2
    virtual bool Compare();  // vtable slot 4
    virtual bool Validate();  // vtable slot 5
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::Compare()
{
    return true;
}

// @f4 0x1406aa110  shared/ai/BGSPackageData.cpp:399
namespace ns_BGSPackageDataLocationWrapper_Validate {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void InitItem();  // vtable slot 1
    virtual void Load();  // vtable slot 2
    virtual bool Compare();  // vtable slot 4
    virtual bool Validate();  // vtable slot 5
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void InitLoadGame();  // vtable slot 9
};

// Always answers true for this class.
bool BGSPackageDataLocationWrapper::Validate()
{
    return true;
}
}   // namespace ns_BGSPackageDataLocationWrapper_Validate

// @f4 0x1406aa120  shared/ai/BGSPackageData.cpp:406
namespace ns_BGSPackageDataLocationWrapper_RemapInterruptData {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void InitItem();  // vtable slot 1
    virtual void Load();  // vtable slot 2
    virtual bool Compare();  // vtable slot 4
    virtual bool Validate();  // vtable slot 5
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::RemapInterruptData()
{
}
}   // namespace ns_BGSPackageDataLocationWrapper_RemapInterruptData

// @f4 0x1406aa130  shared/ai/BGSPackageData.cpp:410
class PinnedArrayAllocator;
void BGSAIWorldLocation_SaveLocation(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BGSPackageDataLocationWrapper_SaveGame();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BGSPackageDataLocationWrapper_SaveGame()
{
    BGSAIWorldLocation_SaveLocation(allocator);
}

// @f4 0x1406aa140  shared/ai/BGSPackageData.cpp:416
namespace ns_BGSPackageDataLocationWrapper_LoadGame {
struct BGSPackageDataLocationWrapper;

struct BGSPackageDataLocationWrapper
{
	char pad00[0x8];
	unsigned __int64 u8;
};

unsigned __int64 BGSAIWorldLocation_LoadLocation(unsigned __int64);

void BGSPackageDataLocationWrapper_LoadGame(BGSPackageDataLocationWrapper* apThis, unsigned __int64 apLoadGameBuffer)
{
	unsigned __int64 loadLocation = BGSAIWorldLocation_LoadLocation(apLoadGameBuffer);
	unsigned __int64 v0 = loadLocation;
	apThis->u8 = v0;
}
}   // namespace ns_BGSPackageDataLocationWrapper_LoadGame

// @f4 0x1406aa170  shared/ai/BGSPackageData.cpp:422
namespace ns_BGSPackageDataLocationWrapper_InitLoadGame {
// src: RTTI .?AVBGSPackageDataLocationWrapper@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataLocationWrapper {
public:
    virtual void InitItem();  // vtable slot 1
    virtual void Load();  // vtable slot 2
    virtual bool Compare();  // vtable slot 4
    virtual bool Validate();  // vtable slot 5
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataLocationWrapper::InitLoadGame()
{
}
}   // namespace ns_BGSPackageDataLocationWrapper_InitLoadGame

// @f4 0x1406aa180  shared/ai/BGSPackageData.cpp:441
namespace ns_BGSPackageDataLocationWrapper_GetDescription {
extern "C" int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(void* bsString, const char* format, ...);
extern "C" const char* BSFixedString_QString(void* self);
extern "C" const char str_Wrapped_location_s[];

struct BGSPackageDataLocationWrapper {
    uint64_t unk00;
    void* inner;
};

extern "C" int BGSPackageDataLocationWrapper_GetDescription(BGSPackageDataLocationWrapper* self, void* akBuf)
{
    void* inner = self->inner;
    void** vtbl = *reinterpret_cast<void***>(inner);
    const char* name = reinterpret_cast<const char* (*)(void*)>(vtbl[0xB8 / 8])(inner);
    const char* resolved = BSFixedString_QString(const_cast<char*>(name));
    return BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(akBuf, str_Wrapped_location_s, resolved);
}
}   // namespace ns_BGSPackageDataLocationWrapper_GetDescription

// @f4 0x1406aa1c0  shared/ai/BGSPackageData.cpp:447
namespace ns_BGSPackageDataLocationWrapper_QType {
class BSFixedString;
extern BSFixedString kPackageDataLocationWrapperTypeName;

class BGSPackageDataLocationWrapper {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the class. The static fixed string names the package data type.
const BSFixedString& BGSPackageDataLocationWrapper::GetTypeName() const
{
    return kPackageDataLocationWrapperTypeName;
}
}   // namespace ns_BGSPackageDataLocationWrapper_QType

// @f4 0x1406aa1d0  shared/ai/BGSPackageData.cpp:456
namespace ns_BGSPackageDataLocationWrapper_AllocateLocation {
// BGSPackageDataLocationWrapper_AllocateLocation: calls virtual function 1 of the object held at +0x10.
// src: reasoned (name unknown)
class IAIWorldLocation {
public:
    virtual void Unk00();
    virtual void Clone();  // 08
};

struct BGSPackageDataLocationWrapper {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    IAIWorldLocation* inner;  // 10

    void BGSPackageDataLocationWrapper_AllocateLocation();
};

void BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper_AllocateLocation()
{
    inner->Clone();
}
}   // namespace ns_BGSPackageDataLocationWrapper_AllocateLocation

// @f4 0x1406aa1f0  shared/ai/BGSPackageData.cpp:474
namespace ns_BGSPackageDataLocationWrapper_GetAsPackageLocation {
class BGSPackageDataLocationWrapper;

int BGSPackageDataLocationWrapper_GetAsPackageLocation(const BGSPackageDataLocationWrapper*)
{
    return 0;
}
}   // namespace ns_BGSPackageDataLocationWrapper_GetAsPackageLocation

// @f4 0x1406aa200  shared/ai/BGSPackageData.cpp:462
class BGSPackageDataLocationWrapper_IsRefAtLocation_Handler
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();    virtual bool Handle(void* value); // 0x28
};

// Reasoned: asks the handler at 0x10 (false without one; the first argument is not used).
struct BGSPackageDataLocationWrapper_IsRefAtLocation_Owner
{
    bool BGSPackageDataLocationWrapper_IsRefAtLocation(void* unused, void* value);

    uint8_t                 unk00[0x10];
    BGSPackageDataLocationWrapper_IsRefAtLocation_Handler* handler; // 0x10
};

bool BGSPackageDataLocationWrapper_IsRefAtLocation_Owner::BGSPackageDataLocationWrapper_IsRefAtLocation(void* unused, void* value)
{
    if (handler)
        return handler->Handle(value);
    return false;
}

// @f4 0x1406aa220  shared/ai/BGSPackageData.cpp:480
namespace ns_BGSPackageDataLocationWrapper_QTypeS {
extern void* kPackageDataLocationWrapperTypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fd8.
void* BGSPackageDataLocationWrapper_QTypeS()
{
    return &kPackageDataLocationWrapperTypeName;
}
}   // namespace ns_BGSPackageDataLocationWrapper_QTypeS

// @f4 0x1406aa230  shared/ai/BGSPackageData.cpp:744
namespace ns_BGSPackageDataTargetSelector_GetDescription {
void PackageTarget_GetDescription(void* selector);

// src: RTTI (BGSPackageDataTargetSelector, virtual slot 10)
class PackageTarget;
class BGSPackageDataTargetSelector
{
public:
    char pad00[0x10];
    PackageTarget* selector;   // 0x10

    void GetDescription();
};

// Forwards to PackageTarget_GetDescription for the selector, when there is one.
void BGSPackageDataTargetSelector::GetDescription()
{
    if (selector)
        PackageTarget_GetDescription(selector);
}
}   // namespace ns_BGSPackageDataTargetSelector_GetDescription

// @f4 0x1406aa250  shared/ai/BGSPackageData.cpp:753
namespace ns_BGSPackageDataTargetSelector_SaveGame {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void SaveGame();  // vtable slot 7
    virtual void LoadGame();  // vtable slot 8
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::SaveGame()
{
}
}   // namespace ns_BGSPackageDataTargetSelector_SaveGame

// @f4 0x1406aa260  shared/ai/BGSPackageData.cpp:760
namespace ns_BGSPackageDataTargetSelector_LoadGame {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void SaveGame();  // vtable slot 7
    virtual void LoadGame();  // vtable slot 8
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::LoadGame()
{
}
}   // namespace ns_BGSPackageDataTargetSelector_LoadGame

// @f4 0x1406aa270  shared/ai/BGSPackageData.cpp:767
namespace ns_BGSPackageDataTargetSelector_InitLoadGame {
// src: RTTI .?AVBGSPackageDataTargetSelector@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataTargetSelector {
public:
    virtual void SaveGame();  // vtable slot 7
    virtual void LoadGame();  // vtable slot 8
    virtual void InitLoadGame();  // vtable slot 9
};

// Does nothing in this class.
void BGSPackageDataTargetSelector::InitLoadGame()
{
}
}   // namespace ns_BGSPackageDataTargetSelector_InitLoadGame

// @f4 0x1406aa280  shared/ai/BGSPackageData.cpp:496
namespace ns_BGSPackageDataTargetSelector_InternalLoad {
class TESFile;




extern "C" uint32_t TESFile_GetTESChunk(TESFile* apFile);
extern "C" bool TESFile_NextChunk(TESFile* apFile);
extern "C" bool TESFile_GetChunkData_uint(TESFile* apFile, void* apData, uint32_t auiSize);
extern "C" PackageTarget* PackageTarget_ctor_PACK_TARG_FILE(PackageTarget* apTarget, PACK_TARG_FILE* apData);
extern "C" PackageTarget* PackageTarget_ctor_PACK_TARG_FILE_ALT(PackageTarget* apTarget, PACK_TARG_FILE_ALT* apData);
extern "C" void PackageTarget_dtor(PackageTarget* apTarget);

class BGSPackageDataTargetSelector
{
public:
    virtual void InternalLoad(TESFile* apFile);

    void* pReserved08;
    PackageTarget* pTarget;
};

// src: PC_PDB_2019 0x1406aa280
void BGSPackageDataTargetSelector::InternalLoad(TESFile* apFile)
{
    uint32_t eChunk = TESFile_GetTESChunk(apFile);
    if (eChunk == 0x41445450)
    {
        PACK_TARG_FILE_ALT PTData;
        memset(&PTData, 0, sizeof(PTData));
        TESFile_GetChunkData_uint(apFile, &PTData, sizeof(PTData));
        TESFile_NextChunk(apFile);
        PackageTarget kTemp;
        *pTarget = *PackageTarget_ctor_PACK_TARG_FILE_ALT(&kTemp, &PTData);
        PackageTarget_dtor(&kTemp);
    }
    else if (eChunk == 0x54445450)
    {
        PACK_TARG_FILE PTData;
        memset(&PTData, 0, sizeof(PTData));
        TESFile_GetChunkData_uint(apFile, &PTData, sizeof(PTData));
        TESFile_NextChunk(apFile);
        PackageTarget kTemp;
        *pTarget = *PackageTarget_ctor_PACK_TARG_FILE(&kTemp, &PTData);
        PackageTarget_dtor(&kTemp);
    }
}
}   // namespace ns_BGSPackageDataTargetSelector_InternalLoad

// @f4 0x1406aa350  shared/ai/BGSPackageData.cpp:544
namespace ns_UnitTestBGSPackageDataFactory {
struct ValueInterface {
  void *methods;
};
struct ReferenceBase {
  void *methods;
};
struct ReferenceValue : ReferenceBase, ValueInterface {};
struct Factory {
  virtual void destroy() = 0;
  virtual ValueInterface *getValue() = 0;
};
struct Binding {
  const char *key;
  Factory *factory;
  Binding *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const char *, unsigned);
struct Registry {
  void *allocator;
  unsigned state, capacity, freeCount, nextFree;
  Binding *sentinel;
  Binding localBuckets[256];
  Binding *entries;
  Binding *find(const char *const &key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    if (entries) {
      Binding *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        while (entry && entry->key != key) {
          entry = entry->next;
          if (!entry || entry == sentinel)
            return 0;
        }
        return entry;
      }
    }
    return 0;
  }
  bool locate(const char *const &key, Binding *&result) {
    result = find(key);
    return result != 0;
  }
  void lookup(const char *const &key, ValueInterface *&result) {
    Binding *entry = 0;
    locate(key, entry);
    if (entry && entry->factory)
      result = entry->factory->getValue();
  }
};
extern Registry *BSTSingletonImplicit_QInstance_IPackageData();
extern const char *kPackageDataRefTypeName_2, *kPackageDataIntTypeName, *kPackageDataFloatTypeName,
    *kPackageDataBoolTypeName;
struct ValueList {
  void *state[4];
  void BGSPackageDataList_ctor();
  void BGSPackageDataList_dtor();
  void BGSPackageDataList_Add(void *, unsigned char);
  void BGSPackageDataList_DeleteData();
};
void UnitTestBGSPackageDataFactory() {
  ValueList PackageDataList;
  PackageDataList.BGSPackageDataList_ctor();
  ValueInterface *value = 0;
  BSTSingletonImplicit_QInstance_IPackageData()->lookup(kPackageDataRefTypeName_2, value);
  ReferenceValue *reference = static_cast<ReferenceValue *>(value);
  PackageDataList.BGSPackageDataList_Add(static_cast<ValueInterface *>(reference), 255);
  ValueInterface *integer = 0;
  BSTSingletonImplicit_QInstance_IPackageData()->lookup(kPackageDataIntTypeName, integer);
  PackageDataList.BGSPackageDataList_Add(integer, 255);
  ValueInterface *number = 0;
  BSTSingletonImplicit_QInstance_IPackageData()->lookup(kPackageDataFloatTypeName, number);
  PackageDataList.BGSPackageDataList_Add(number, 255);
  ValueInterface *boolean = 0;
  BSTSingletonImplicit_QInstance_IPackageData()->lookup(kPackageDataBoolTypeName, boolean);
  PackageDataList.BGSPackageDataList_Add(boolean, 255);
  PackageDataList.BGSPackageDataList_DeleteData();
  PackageDataList.BGSPackageDataList_dtor();
}
}   // namespace ns_UnitTestBGSPackageDataFactory

// @f4 0x1406aa600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageData_lambda_ab0418bf_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageData_lambda_ab0418bf_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageData_lambda_ab0418bf_operator_call

// @f4 0x1406aa680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPackageData_lambda_7d4d007a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSPackageData_lambda_7d4d007a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSPackageData_lambda_7d4d007a_operator_call

// @f4 0x1406aa730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageData_lambda_d1926287_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSPackageData_lambda_d1926287_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSPackageData_lambda_d1926287_operator_call

// @f4 0x1406aa780  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageData_lambda_d1926287_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPackageData_lambda_d1926287_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSPackageData_lambda_d1926287_helper_func_cdecl

// @f4 0x1406aa800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageData_lambda_3afa466a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSPackageData_lambda_3afa466a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPackageData_lambda_3afa466a_operator_call

// @f4 0x1406aa820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPackageData_lambda_3afa466a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSPackageData_lambda_3afa466a_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPackageData_lambda_3afa466a_helper_func_cdecl

// @f4 0x1406aa8b0  game/ai/AIProcess.h:1441
namespace ns_BGSPackageData_lambda_e0539b55_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageData_lambda_e0539b55_operator_call

// @f4 0x1406aa8f0  game/ai/AIProcess.h:1453
namespace ns_BGSPackageData_lambda_8502e2d7_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* object);

struct Holder
{
    void* object; // 0x00
};

struct Visitor
{
    uint32_t BGSPackageData_lambda_8502e2d7_operator_call();

    Holder* holder; // 0x00
};

// Processes the held object; always asks to continue.
uint32_t Visitor::BGSPackageData_lambda_8502e2d7_operator_call()
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(holder->object);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageData_lambda_8502e2d7_operator_call

// @f4 0x1406aa930  game/ai/AIProcess.h:1441
namespace ns_BGSPackageData_lambda_79b180f1_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSPackageData_lambda_79b180f1_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSPackageData_lambda_79b180f1_operator_call

// @f4 0x1406aa990  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_IPackageData(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_IPackageData(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IPackageData(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_IPackageData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_IPackageData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData

// @f4 0x1406aab00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData {
// BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData: inserts a string key and its value into a scatter table that keeps its entries in a fixed block
// inside the table, growing the table until the insertion succeeds. The key is hashed by its string pointer.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const BSFixedString& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.pData, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator (field names after CommonLibF4); a private stand-in until
// include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        BSFixedString key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(Entry* table, uint32_t hash, const BSFixedString& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_IPackageData();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(const BSFixedString& key, const uint64_t& value, bool& flag);

    unsigned char unknown000[0x1818];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(const BSFixedString& aKey, const uint64_t& aValue, bool& arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_IPackageData();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData

// @f4 0x1406aaba0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataBool {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataBool;
// vtable of AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataBool;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataBool(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataBool;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataBool;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataBool

// @f4 0x1406aabf0  bssystem/bstcreatefactory.h:124
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataFloat;
// vtable of AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataFloat;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataFloat(const void** creator, const BSFixedString& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataFloat;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataFloat;
    return creator;
}

// @f4 0x1406aac40  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataInt {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataInt;
// vtable of AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataInt;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataInt(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataInt;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataInt;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataInt

// @f4 0x1406aac90  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataLocation {
struct Creator
{
    const void* dispatch;
};

struct CreatorTable;
struct FactoryManager
{
    void* dispatch;
    CreatorTable* Table()
    {
        return reinterpret_cast<CreatorTable*>(this + 1);
    }
};

extern const void* AutoRegisterFactory_vftable_BGSPackageDataLocation;
extern const void* AutoRegisterCreator_vftable_BGSPackageDataLocation;
FactoryManager* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(CreatorTable* table, const FixedString* name, Creator* const* creator);

Creator* AutoRegisterCreator_ctor_BGSPackageDataLocation(Creator* creator, const FixedString* arIdentifier)
{
    creator->dispatch = &AutoRegisterFactory_vftable_BGSPackageDataLocation;
    Creator* registration = creator;
    FactoryManager* manager = BSTSingletonImplicit_QInstance_IPackageData();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(manager->Table(), arIdentifier, &registration);
    creator->dispatch = &AutoRegisterCreator_vftable_BGSPackageDataLocation;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataLocation

// @f4 0x1406aace0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataLocationWrapper {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataLocationWrapper;
// vtable of AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataLocationWrapper;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataLocationWrapper(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataLocationWrapper;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataLocationWrapper;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataLocationWrapper

// @f4 0x1406aad30  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataRefOLD {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataRefOLD;
// vtable of AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataRefOLD;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataRefOLD(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataRefOLD;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataRefOLD;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataRefOLD

// @f4 0x1406aad80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSPackageDataTargetSelector {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataTargetSelector;
// vtable of AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterCreator_vftable_BGSPackageDataTargetSelector;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the IPackageData
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSPackageDataTargetSelector(const void** creator, const BSFixedString& arIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataTargetSelector;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, arIdentifier, &self);
    *creator = &AutoRegisterCreator_vftable_BGSPackageDataTargetSelector;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSPackageDataTargetSelector

// @f4 0x1406aadd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataBool {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataBool;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataBool(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataBool;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataBool

// @f4 0x1406aae20  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataFloat {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataFloat;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataFloat, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataFloat(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataFloat;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataFloat

// @f4 0x1406aae70  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataInt {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataInt;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataInt(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataInt;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataInt

// @f4 0x1406aaec0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataLocation {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataLocation;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataLocation(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataLocation;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataLocation

// @f4 0x1406aaf10  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataLocationWrapper {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataLocationWrapper;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataLocationWrapper(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataLocationWrapper;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataLocationWrapper

// @f4 0x1406aaf60  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataRefOLD {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataRefOLD;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataRefOLD(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataRefOLD;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataRefOLD

// @f4 0x1406aafb0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSPackageDataTargetSelector {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
extern const void* const AutoRegisterFactory_vftable_BGSPackageDataTargetSelector;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_IPackageData();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// (constructor): registers the creator under its key with the IPackageData factory manager.
const void** AutoRegisterFactory_BGSPackageDataTargetSelector(const void** creator, const BSFixedString& aIdentifier)
{
    *creator = &AutoRegisterFactory_vftable_BGSPackageDataTargetSelector;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(static_cast<char*>(BSTSingletonImplicit_QInstance_IPackageData()) + 8, aIdentifier, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSPackageDataTargetSelector

// @f4 0x1406ab000  shared/ai/BGSNamedPackageData.h:214
namespace ns_BGSNamedPackageData_IAITarget_ctor {
extern unsigned char BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern unsigned char BGSNamedPackageData_IAITarget_vftable_IPackageData[];

struct BGSNamedPackageData
{
    void* unknown000;
    void* unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor(uint64_t* field);

BGSNamedPackageData* BGSNamedPackageData_IAITarget_ctor(BGSNamedPackageData* object)
{
    object->unknown000 = BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle;
    object->unknown008 = BGSNamedPackageData_IAITarget_vftable_IPackageData;
    object->unknown010 = 1;
    if (&object->unknown010)
        BSFixedString_ctor(&object->unknown010);
    return object;
}
}   // namespace ns_BGSNamedPackageData_IAITarget_ctor

// @f4 0x1406ab040  shared/ai/BGSNamedPackageData.h:214
namespace ns_BGSNamedPackageData_IPackageData_ctor {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char BGSNamedPackageData_IPackageData_vftable[];

uint64_t BGSNamedPackageData_IPackageData_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageData_vftable);
    *reinterpret_cast<uint64_t*>((self + 8)) = 1;
    if ((self + 8) == 0) {
        return self;
    }
    BSFixedString_ctor((self + 8));
    return self;
}
}   // namespace ns_BGSNamedPackageData_IPackageData_ctor

// @f4 0x1406ab070  shared/ai/BGSNamedPackageData.h:214
namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_ctor {
extern unsigned char BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle[];
extern unsigned char BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData[];

struct BGSNamedPackageData
{
    void* unknown000;
    void* unknown008;
    uint64_t unknown010;
};

void BSFixedString_ctor(uint64_t* field);

BGSNamedPackageData* BGSNamedPackageData_IPackageDataAIWorldLocationHandle_ctor(BGSNamedPackageData* object)
{
    object->unknown000 = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle;
    object->unknown008 = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData;
    object->unknown010 = 1;
    if (&object->unknown010)
        BSFixedString_ctor(&object->unknown010);
    return object;
}
}   // namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_ctor

// @f4 0x1406ab110  shared/ai/BGSNamedPackageData.h:332
namespace ns_BGSPackageDataBasicTemplate_ctor_int {
// src: RTTI - constructor of BGSPackageDataBasicTemplate<IPackageData, int,
// kPackageDataIntTypeName, iPackageDataIntDefault>.  The named base installs
// its vtable and reference first, then the derived template installs its own
// vtable and zero-initializes the integer value.

extern "C" char  BGSNamedPackageData_IPackageData_vftable[];   // vtable: BGSNamedPackageData<IPackageData>
extern "C" char  BGSPackageDataBasicTemplate_vftable_int[];   // vtable: BGSPackageDataBasicTemplate<...>
extern "C" void  BSFixedString_ctor(void* reference);

struct IntPackageData
{
    void*    vtable;     // 0x00
    uint64_t reference;  // 0x08 - bound by the shared reference initializer
    uint32_t value;      // 0x10 - the package's integer value
};

// src: reasoned name from the RTTI vtable the function installs.
IntPackageData* ConstructIntPackageData(IntPackageData* self)
{
    self->vtable = BGSNamedPackageData_IPackageData_vftable;
    self->reference = 1;
    uint64_t* reference = &self->reference;
    if (reference)
        BSFixedString_ctor(reference);
    self->value = 0;
    self->vtable = BGSPackageDataBasicTemplate_vftable_int;
    return self;
}
}   // namespace ns_BGSPackageDataBasicTemplate_ctor_int

// @f4 0x1406ab150  shared/ai/BGSNamedPackageData.h:332
namespace ns_BGSPackageDataBasicTemplate_ctor_float {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char BGSNamedPackageData_IPackageData_vftable[];
extern unsigned char BGSPackageDataBasicTemplate_vftable_float[];

uint64_t BGSPackageDataBasicTemplate_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageData_vftable);
    *reinterpret_cast<uint64_t*>((self + 8)) = 1;
    if ((self + 8) == 0) {
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataBasicTemplate_vftable_float);
        return self;
    }
    BSFixedString_ctor((self + 8));
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataBasicTemplate_vftable_float);
    return self;
}
}   // namespace ns_BGSPackageDataBasicTemplate_ctor_float

// @f4 0x1406ab190  shared/ai/BGSNamedPackageData.h:462
namespace ns_BGSPackageDataPointerTemplate_ctor_IPackageData {
class MemoryManager;
unsigned char * InitializeFields0And8And10(unsigned char *);
uint8_t * BGSPackageDataPointerTemplate_ctor_IPackageData(uint8_t *self);
class MemoryManager {
    friend uint8_t * BGSPackageDataPointerTemplate_ctor_IPackageData(uint8_t *self);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t BGSNamedPackageData_IPackageData_vftable;
extern uint8_t BGSPackageDataPointerTemplate_vftable_kPackageDataTargetSelectorTypeName;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

uint8_t BSFixedString_ctor(uint8_t *);

uint8_t * BGSPackageDataPointerTemplate_ctor_IPackageData(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *this_00;

    *(uint8_t ***)self = (uint8_t **)(&BGSNamedPackageData_IPackageData_vftable);
    this_00 = (uint8_t *)(self + 8);
    *(uint64_t *)this_00 = 1;
    if (this_00 > 0) {
        BSFixedString_ctor(this_00);
    }
    *(uint64_t *)(self + 0x10) = 0;
    *(uint8_t ***)self = (uint8_t **)(&BGSPackageDataPointerTemplate_vftable_kPackageDataTargetSelectorTypeName);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    v1 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x18, 0, false)));
    if (v1 != (uint8_t *)0x0) {
        v1 = InitializeFields0And8And10(v1);
        *(uint8_t **)(self + 0x10) = v1;
        return self;
    }
    *(uint64_t *)(self + 0x10) = 0;
    return self;
}
}   // namespace ns_BGSPackageDataPointerTemplate_ctor_IPackageData

// @f4 0x1406ab2e0
namespace ns_BGSPackageDataSaveableTemplate_ctor_int {
// Constructor of BGSPackageDataSaveableTemplate<IPackageData, int, ...> (src: RTTI vtable names).

class BSFixedString
{
public:
    void* data;
};

void BSFixedString_ctor(BSFixedString* a_name) throw();

// Registers a name in place; its storage already holds the initial flag bit.
class PackageName : public BSFixedString
{
public:
    PackageName() { BSFixedString_ctor(this); }
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;


template <class T>
class BGSNamedPackageData : public T
{
public:
    // The name starts out with only its flag bit set and is then registered.
    BGSNamedPackageData()
    {
        packageName.data = reinterpret_cast<void*>(static_cast<unsigned __int64>(1));
        new (&packageName) PackageName();
    }

    virtual void ResetValue();

    BSFixedString packageName;
};

template <class T, class V, const BSFixedString& TypeName, const int* Default>
class BGSPackageDataSaveableTemplate : public BGSNamedPackageData<T>
{
public:
    BGSPackageDataSaveableTemplate() :
        value(0)
    {
    }

    virtual void ResetValue();

    V value;
};

template BGSPackageDataSaveableTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::BGSPackageDataSaveableTemplate();
}   // namespace ns_BGSPackageDataSaveableTemplate_ctor_int

// @f4 0x1406ab320
namespace ns_BGSPackageDataSaveableTemplate_ctor_float {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char BGSNamedPackageData_IPackageData_vftable[];
extern unsigned char BGSPackageDataSaveableTemplate_vftable[];

uint64_t BGSPackageDataSaveableTemplate_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageData_vftable);
    *reinterpret_cast<uint64_t*>((self + 8)) = 1;
    if ((self + 8) == 0) {
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataSaveableTemplate_vftable);
        return self;
    }
    BSFixedString_ctor((self + 8));
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataSaveableTemplate_vftable);
    return self;
}
}   // namespace ns_BGSPackageDataSaveableTemplate_ctor_float

// @f4 0x1406ab3d0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_IPackageData {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_IPackageData(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_IPackageData

// @f4 0x1406ab400  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_IPackageData(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_IPackageData(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1406ab450
namespace ns_BGSPackageDataBool_ctor {
class BGSPackageDataBool;
extern "C" void* BGSNamedPackageData_IPackageData_vftable;
extern "C" void* BGSPackageDataBool_vftable;
extern "C" void BSFixedString_ctor(void* self);

extern "C" void* BGSPackageDataBool_ctor(BGSPackageDataBool* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &BGSNamedPackageData_IPackageData_vftable;
    *reinterpret_cast<uint64_t*>(p + 8) = 1;
    if (p + 8 != nullptr) {
        BSFixedString_ctor(p + 8);
    }
    *reinterpret_cast<void**>(p) = &BGSPackageDataBool_vftable;
    return self;
}
}   // namespace ns_BGSPackageDataBool_ctor

// @f4 0x1406ab490
namespace ns_BGSPackageDataFloat_ctor {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char BGSNamedPackageData_IPackageData_vftable[];
extern unsigned char BGSPackageDataFloat_vftable[];

uint64_t BGSPackageDataFloat_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageData_vftable);
    *reinterpret_cast<uint64_t*>((self + 8)) = 1;
    if ((self + 8) == 0) {
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataFloat_vftable);
        return self;
    }
    BSFixedString_ctor((self + 8));
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataFloat_vftable);
    return self;
}
}   // namespace ns_BGSPackageDataFloat_ctor

// @f4 0x1406ab4d0
namespace ns_BGSPackageDataInt_ctor {
uint64_t BSFixedString_ctor(uint64_t);

extern unsigned char BGSNamedPackageData_IPackageData_vftable[];
extern unsigned char BGSPackageDataInt_vftable[];

uint64_t BGSPackageDataInt_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 8) - 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageData_vftable);
    *reinterpret_cast<uint64_t*>((self + 8)) = 1;
    if ((self + 8) == 0) {
        *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataInt_vftable);
        return self;
    }
    BSFixedString_ctor((self + 8));
    *reinterpret_cast<uint32_t*>(self + 0x10) = 0;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataInt_vftable);
    return self;
}
}   // namespace ns_BGSPackageDataInt_ctor

// @f4 0x1406ab510
namespace ns_BGSPackageDataLocation_ctor {
struct BGSPackageDataLocation
{
	void** pVtable;
	void** pVtable8;
};
extern void* BGSPackageDataLocation_vftable_IAIWorldLocationHandle[];
void BGSPackageDataPointerTemplate_ctor_IPackageDataAIWorldLocationHandle(BGSPackageDataLocation* apThis);
extern void* BGSPackageDataLocation_vftable_IPackageData[];

BGSPackageDataLocation* BGSPackageDataLocation_ctor(BGSPackageDataLocation* apThis)
{
	BGSPackageDataPointerTemplate_ctor_IPackageDataAIWorldLocationHandle(apThis);
	apThis->pVtable = BGSPackageDataLocation_vftable_IAIWorldLocationHandle;
	apThis->pVtable8 = BGSPackageDataLocation_vftable_IPackageData;
	return apThis;
}
}   // namespace ns_BGSPackageDataLocation_ctor

// @f4 0x1406ab540
namespace ns_BGSPackageDataRefOLD_ctor {
extern "C" {
extern const unsigned char BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern const unsigned char BGSNamedPackageData_IAITarget_vftable_IPackageData[];
extern const unsigned char BGSPackageDataRefOLD_vftable_IAIWorldLocationHandle[];
extern const unsigned char BGSPackageDataRefOLD_vftable_IPackageData[];
extern "C" void BSFixedString_ctor(void* name);
}

class BGSPackageDataRefOLD
{
public:
    const void* vftableWorld;
    const void* vftablePackage;
    uint64_t nameAndFlags;
    uint32_t iBits;

    // src: PC_PDB_2019 0x1406ab540
    BGSPackageDataRefOLD();
};

// src: PC_PDB_2019 0x1406ab540
BGSPackageDataRefOLD::BGSPackageDataRefOLD()
{
    uint64_t* name = &this->nameAndFlags;
    char* base = reinterpret_cast<char*>(name);
    *reinterpret_cast<const void**>(base - 0x10) = BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle;
    *name = 1;
    *reinterpret_cast<const void**>(base - 8) = BGSNamedPackageData_IAITarget_vftable_IPackageData;
    void* pv = (void*)((char*)this + 0x10);
    if (pv)
        BSFixedString_ctor(pv);
    this->vftableWorld = BGSPackageDataRefOLD_vftable_IAIWorldLocationHandle;
    this->iBits = 0;
    this->vftablePackage = BGSPackageDataRefOLD_vftable_IPackageData;
}
}   // namespace ns_BGSPackageDataRefOLD_ctor

// @f4 0x1406ab5a0
namespace ns_BGSPackageDataTargetSelector_ctor {
struct BGSPackageDataTargetSelector {
    const void* const* dispatch;
    BGSPackageDataTargetSelector* BGSPackageDataPointerTemplate_ctor_IPackageData();
    BGSPackageDataTargetSelector* BGSPackageDataTargetSelector_ctor();
};

extern const void* const BGSPackageDataTargetSelector_vftable[];

BGSPackageDataTargetSelector* BGSPackageDataTargetSelector::BGSPackageDataTargetSelector_ctor()
{
    BGSPackageDataPointerTemplate_ctor_IPackageData();
    dispatch = BGSPackageDataTargetSelector_vftable;
    return this;
}
}   // namespace ns_BGSPackageDataTargetSelector_ctor

// @f4 0x1406ab710  shared/ai/BGSNamedPackageData.h:221
namespace ns_BGSNamedPackageData_IAITarget_dtor {

// src: RTTI (??1BSFixedString@@QEAA@XZ in the target's call)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    uintptr_t data;
};

class IAIWorldLocationHandle
{
public:
    ~IAIWorldLocationHandle() {}

    virtual void Unused0();
};

class IPackageData
{
public:
    ~IPackageData() {}

    virtual void Unused1();
};

template <class T>
class BGSNamedPackageData : public IAIWorldLocationHandle, public IPackageData
{
public:
    ~BGSNamedPackageData()
    {
        name.data &= ~static_cast<uintptr_t>(3);
    }

private:
    BSFixedString name;  // 0x10
};

typedef BGSNamedPackageData<IAITarget> NamedPackageData;

// BGSNamedPackageData_IAITarget_dtor: 71 bytes.
void BGSNamedPackageData_IAITarget_dtor(NamedPackageData* self)
{
    self->~NamedPackageData();
}
}   // namespace ns_BGSNamedPackageData_IAITarget_dtor

// @f4 0x1406ab7a0  shared/ai/BGSNamedPackageData.h:221
namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_dtor {
class BSFixedString
{
public:
    ~BSFixedString() throw();
    uint64_t bits;
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle() {}
};

class IPackageData
{
public:
    virtual ~IPackageData() {}
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

template <class Base>
class BGSNamedPackageData : public Base
{
public:
    virtual ~BGSNamedPackageData() throw();
    void BGSNamedPackageData_IPackageDataAIWorldLocationHandle_dtor() { this->BGSNamedPackageData::~BGSNamedPackageData(); }

    BSFixedString name;         // 0x10
};

template <class Base>
BGSNamedPackageData<Base>::~BGSNamedPackageData() throw()
{
    name.bits &= 0xfffffffffffffffcULL;
}

template class BGSNamedPackageData<IPackageDataAIWorldLocationHandle>;
}   // namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_dtor

// @f4 0x1406ab880  shared/ai/BGSNamedPackageData.h:341
namespace ns_BGSPackageDataBasicTemplate_dtor_float {
// Destructor of the named package data wrapper: clears the tag bits of the name, which then releases itself, and
// falls back to the base interface.

class IPackageData
{
public:
	virtual ~IPackageData() {}
};

struct PackageDataName
{
	~PackageDataName() { BSFixedString_dtor(); }

	void BSFixedString_dtor() throw();

	uint64_t bits;  // 00
};

template <class T>
class BGSNamedPackageData : public T
{
public:
	virtual ~BGSNamedPackageData();

	PackageDataName name;  // 08
};

// src: RTTI (BGSNamedPackageData<IPackageData> vtable)
template <>
BGSNamedPackageData<IPackageData>::~BGSNamedPackageData()
{
	name.bits &= ~static_cast<uint64_t>(3);
}
}   // namespace ns_BGSPackageDataBasicTemplate_dtor_float

// @f4 0x1406ab8c0  shared/ai/BGSNamedPackageData.h:465
namespace ns_BGSPackageDataPointerTemplate_dtor_IPackageData {
extern uint8_t IPackageData_vftable[];
extern uint8_t BGSNamedPackageData_IPackageData_vftable[];
extern uint8_t BGSPackageDataPointerTemplate_vftable_kPackageDataTargetSelectorTypeName[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void PackageTarget_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);

void BGSPackageDataPointerTemplate_dtor_IPackageData(uint64_t *self)

{
  int64_t value1;

  value1 = self[2];
  *self = (uint64_t)BGSPackageDataPointerTemplate_vftable_kPackageDataTargetSelectorTypeName;
  if (value1 != 0) {
    PackageTarget_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
  }
  self[1] = self[1] & 0xfffffffffffffffc;
  *self = (uint64_t)BGSNamedPackageData_IPackageData_vftable;
  BSFixedString_dtor((uint64_t)(self + 1));
  *self = (uint64_t)IPackageData_vftable;
  return;
}
}   // namespace ns_BGSPackageDataPointerTemplate_dtor_IPackageData

// @f4 0x1406ab950  shared/ai/BGSNamedPackageData.h:465
namespace ns_BGSPackageDataPointerTemplate_dtor_IPackageDataAIWorldLocationHandle {
uint64_t BSFixedString_dtor(uint64_t);
class PackageLocation {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BGSPackageDataPointerTemplate_vftable[];
extern unsigned char BGSPackageDataPointerTemplate_vftable_2[];
extern unsigned char BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle[];
extern unsigned char BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData[];
extern unsigned char IPackageData_vftable[];
extern unsigned char IAIWorldLocationHandle_vftable[];

uint64_t BGSPackageDataPointerTemplate_dtor_IPackageDataAIWorldLocationHandle(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSPackageDataPointerTemplate_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BGSPackageDataPointerTemplate_vftable_2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value3 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x10) = (*reinterpret_cast<const uint64_t*>(self + 0x10) & 0xfffffffffffffffcULL);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle);
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData);
        const uint64_t callResult1 = BSFixedString_dtor(self + 0x10);
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(IPackageData_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IAIWorldLocationHandle_vftable);
        return reinterpret_cast<uintptr_t>(IAIWorldLocationHandle_vftable);
    }
    const uint64_t callResult1 = reinterpret_cast<PackageLocation*>(value3)->Invoke(1);
    *reinterpret_cast<uint64_t*>(self + 0x10) = (*reinterpret_cast<const uint64_t*>(self + 0x10) & 0xfffffffffffffffcULL);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData);
    BSFixedString_dtor(self + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(IPackageData_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IAIWorldLocationHandle_vftable);
    return reinterpret_cast<uintptr_t>(IAIWorldLocationHandle_vftable);
}
}   // namespace ns_BGSPackageDataPointerTemplate_dtor_IPackageDataAIWorldLocationHandle

// @f4 0x1406abb90
namespace ns_BGSPackageDataRefOLD_dtor {

// src: RTTI (??1BSFixedString@@QEAA@XZ in the target's call)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    uintptr_t data;
};

class IAIWorldLocationHandle
{
public:
    ~IAIWorldLocationHandle() {}

    virtual void Unused0();
};

class IPackageData
{
public:
    ~IPackageData() {}

    virtual void Unused1();
};

template <class T>
class BGSNamedPackageData : public IAIWorldLocationHandle, public IPackageData
{
public:
    ~BGSNamedPackageData()
    {
        name.data &= ~static_cast<uintptr_t>(3);
    }

private:
    BSFixedString name;  // 0x10
};

typedef BGSNamedPackageData<IAITarget> NamedPackageData;

// BGSPackageDataRefOLD_dtor: 71 bytes.
void BGSPackageDataRefOLD_dtor(NamedPackageData* self)
{
    self->~NamedPackageData();
}
}   // namespace ns_BGSPackageDataRefOLD_dtor

// @f4 0x1406abd30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataBool {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataBool, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataBool_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataBool

// @f4 0x1406abd80
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataFloat {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataFloat, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataFloat_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataFloat

// @f4 0x1406abdd0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataInt {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataInt, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataInt_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataInt

// @f4 0x1406abe20
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataLocation {
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int zero);  // MemoryManager::Deallocate // src: PDB 1.10.155

extern void *IBSTCreator_IPackageData_vftable;  // IBSTCreator<IPackageData> vtable
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;           // MemoryManager initFence

// Deleting destructor for AutoRegisterCreator<BGSPackageDataLocation,
// BSTCreateFactoryManager<BSFixedString, IPackageData, 256>> (virtual slot 0).
// src: PDB 1.10.155
void *AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataLocation(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &IBSTCreator_IPackageData_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
    }

    return thisPtr;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataLocation

// @f4 0x1406abe70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataLocationWrapper {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataLocationWrapper, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataLocationWrapper_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataLocationWrapper

// @f4 0x1406abec0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataRefOLD {

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataRefOLD, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataRefOLD_BSTCreateFactoryManager_BSFixedString_IPackageData_256_ScalarDeletingDestructor(IBSTCreator<IPackageData>* object, uint32_t flags)
{
    object->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataRefOLD

// @f4 0x1406abf10
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataTargetSelector {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSPackageDataTargetSelector, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterCreator_BGSPackageDataTargetSelector_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSPackageDataTargetSelector

// @f4 0x1406abf60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataBool {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataBool, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataBool_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataBool

// @f4 0x1406abfb0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataFloat {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


// Creator interface of a factory.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Auto-registering creator of BGSPackageDataFloat.
class PackageDataFloatFactory : public IBSTCreator<IPackageData>
{
public:
    PackageDataFloatFactory* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataFloat(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
PackageDataFloatFactory* PackageDataFloatFactory::AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataFloat(uint32_t flags)
{
    this->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataFloat

// @f4 0x1406ac000
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataInt {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataInt, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataInt_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataInt

// @f4 0x1406ac050
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataLocation {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocation, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataLocation_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataLocation

// @f4 0x1406ac0a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataLocationWrapper {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataLocationWrapper_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataLocationWrapper

// @f4 0x1406ac0f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataRefOLD {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator interface for a record type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
IBSTCreator<IPackageData>* AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataRefOLD(IBSTCreator<IPackageData>* creator, uint8_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(creator);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataRefOLD

// @f4 0x1406ac140
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataTargetSelector {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData>, BSTCreateFactoryManager<BSFixedString, IPackageData, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IPackageData>* AutoRegisterFactory_BSTDerivedCreator_BGSPackageDataTargetSelector_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSPackageDataTargetSelector

// @f4 0x1406ac190
namespace ns_BGSNamedPackageData_IAITarget_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

extern const void* const BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern const void* const BGSNamedPackageData_IAITarget_vftable_IPackageData[];
extern const void* const IPackageData_vftable[];
extern const void* const IAIWorldLocationHandle_vftable[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void BSFixedString_dtor(PackageName* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = BGSNamedPackageData_IAITarget_vftable_IPackageData;
        BSFixedString_dtor(&name);
        vtable = IPackageData_vftable;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* BGSNamedPackageData_IAITarget_scalar_deleting_dtor(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::BGSNamedPackageData_IAITarget_scalar_deleting_dtor(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle;
    package.Release();
    targetVtable = IAIWorldLocationHandle_vftable;

    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSNamedPackageData_IAITarget_scalar_deleting_dtor

// @f4 0x1406ac220
namespace ns_BGSNamedPackageData_IPackageData_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSNamedPackageData_IPackageData_scalar_deleting_dtor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSNamedPackageData_IPackageData_scalar_deleting_dtor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSNamedPackageData_IPackageData_scalar_deleting_dtor

// @f4 0x1406ac2a0
namespace ns_BGSNamedPackageData_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1406ac2a0
// BGSNamedPackageData<IPackageDataAIWorldLocationHandle>::`scalar deleting destructor'

class BSFixedString { public: ~BSFixedString() throw(); };
class MemoryManager {
public: void Deallocate(void*, bool) throw();
protected: static void UpdateInitState(char*, unsigned int*) throw();
friend void* BGSNamedPackageData_scalar_deleting_dtor(void*, unsigned int);
};
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern "C" char BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle[];
extern "C" char BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData[];
extern "C" char IPackageData_vftable[];
extern "C" char IAIWorldLocationHandle_vftable[];

// src: PC_PDB_2019 0x1406ac2a0
void* BGSNamedPackageData_scalar_deleting_dtor(void* p, unsigned int flags)
{
    *(void**)p = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle;
    *(void**)((char*)p + 8) = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData;
    *(unsigned __int64*)((char*)p + 0x10) &= 0xfffffffffffffffcULL;
    ((BSFixedString*)((char*)p + 0x10))->~BSFixedString();
    *(void**)((char*)p + 8) = IPackageData_vftable;
    *(void**)p = IAIWorldLocationHandle_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    return p;
}
}   // namespace ns_BGSNamedPackageData_scalar_deleting_dtor

// @f4 0x1406ac330
namespace ns_BGSPackageDataBasicTemplate_scalar_deleting_dtor_IAITarget {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

extern const void* const BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern const void* const BGSNamedPackageData_IAITarget_vftable_IPackageData[];
extern const void* const IPackageData_vftable[];
extern const void* const IAIWorldLocationHandle_vftable[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void BSFixedString_dtor(PackageName* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = BGSNamedPackageData_IAITarget_vftable_IPackageData;
        BSFixedString_dtor(&name);
        vtable = IPackageData_vftable;
    }
};

struct ReferencePackageData
{
    const void* const* targetVtable;
    NamedPackage package;

    ReferencePackageData* BGSPackageDataBasicTemplate_scalar_deleting_dtor_IAITarget(unsigned int destructionFlags);
};

ReferencePackageData* ReferencePackageData::BGSPackageDataBasicTemplate_scalar_deleting_dtor_IAITarget(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle;
    package.Release();
    targetVtable = IAIWorldLocationHandle_vftable;

    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataBasicTemplate_scalar_deleting_dtor_IAITarget

// @f4 0x1406ac3c0
namespace ns_BGSPackageDataBasicTemplate_scalar_deleting_dtor_int {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataBasicTemplate_scalar_deleting_dtor_int(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataBasicTemplate_scalar_deleting_dtor_int(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataBasicTemplate_scalar_deleting_dtor_int

// @f4 0x1406ac440
namespace ns_BGSPackageDataBasicTemplate_scalar_deleting_dtor_float {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataBasicTemplate_scalar_deleting_dtor_float(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataBasicTemplate_scalar_deleting_dtor_float(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataBasicTemplate_scalar_deleting_dtor_float

// @f4 0x1406ac4c0
namespace ns_BGSPackageDataPointerTemplate_scalar_deleting_dtor_IPackageData {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataPointerTemplate_dtor_IPackageData(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataPointerTemplate_scalar_deleting_dtor_IPackageData(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_IPackageData(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataPointerTemplate_scalar_deleting_dtor_IPackageData

// @f4 0x1406ac520
namespace ns_BGSPackageDataPointerTemplate_scalar_deleting_dtor_IPackageDataAIWorldLocationHandle {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataPointerTemplate_dtor_IPackageDataAIWorldLocationHandle(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataPointerTemplate_scalar_deleting_dtor_IPackageDataAIWorldLocationHandle(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_IPackageDataAIWorldLocationHandle(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataPointerTemplate_scalar_deleting_dtor_IPackageDataAIWorldLocationHandle

// @f4 0x1406ac580
namespace ns_BGSPackageDataSaveableTemplate_scalar_deleting_dtor_int {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataSaveableTemplate_scalar_deleting_dtor_int(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataSaveableTemplate_scalar_deleting_dtor_int(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataSaveableTemplate_scalar_deleting_dtor_int

// @f4 0x1406ac600
namespace ns_BGSPackageDataSaveableTemplate_scalar_deleting_dtor_float {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataSaveableTemplate_scalar_deleting_dtor_float(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataSaveableTemplate_scalar_deleting_dtor_float(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataSaveableTemplate_scalar_deleting_dtor_float

// @f4 0x1406ac680
namespace ns_BSTDerivedCreator_BGSPackageDataBool_IPackageData_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataBool, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataBool_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataBool_IPackageData_scalar_deleting_dtor

// @f4 0x1406ac6d0
namespace ns_BSTDerivedCreator_BGSPackageDataFloat_IPackageData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
}


template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Product* Create() = 0;

    IBSTCreator* BSTDerivedCreator_BGSPackageDataFloat_IPackageData_scalar_deleting_dtor(uint32_t flags);
};

template<>
IBSTCreator<IPackageData>* IBSTCreator<IPackageData>::BSTDerivedCreator_BGSPackageDataFloat_IPackageData_scalar_deleting_dtor(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataFloat_IPackageData_scalar_deleting_dtor

// @f4 0x1406ac720
namespace ns_BSTDerivedCreator_BGSPackageDataInt_IPackageData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeCreator(void* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, creator, false);
}


template<class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    virtual Product* Create() = 0;

    IBSTCreator* BSTDerivedCreator_BGSPackageDataInt_IPackageData_scalar_deleting_dtor(uint32_t flags);
};

template<>
IBSTCreator<IPackageData>* IBSTCreator<IPackageData>::BSTDerivedCreator_BGSPackageDataInt_IPackageData_scalar_deleting_dtor(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
        FreeCreator(this);
    return this;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataInt_IPackageData_scalar_deleting_dtor

// @f4 0x1406ac770
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataLocation {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataLocation, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataLocation_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataLocation

// @f4 0x1406ac7c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataLocationWrapper {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataLocationWrapper_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataLocationWrapper

// @f4 0x1406ac810
namespace ns_BSTDerivedCreator_BGSPackageDataRefOLD_IPackageData_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataRefOLD_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataRefOLD_IPackageData_scalar_deleting_dtor

// @f4 0x1406ac860
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataTargetSelector {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSPackageDataTargetSelector, IPackageData> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IPackageData>* BSTDerivedCreator_BGSPackageDataTargetSelector_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSPackageDataTargetSelector

// @f4 0x1406ac8b0
namespace ns_IBSTCreator_IPackageData_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<IPackageData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IPackageData>* IBSTCreator_IPackageData_ScalarDeletingDestructor(IBSTCreator<IPackageData>* creator, uint32_t flags)
{
    creator->IBSTCreator<IPackageData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_IPackageData_scalar_deleting_dtor

// @f4 0x1406ac900
namespace ns_BGSPackageDataBool_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataBool_scalar_deleting_dtor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataBool_scalar_deleting_dtor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataBool_scalar_deleting_dtor

// @f4 0x1406ac980
namespace ns_BGSPackageDataFloat_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataFloat_scalar_deleting_dtor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataFloat_scalar_deleting_dtor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataFloat_scalar_deleting_dtor

// @f4 0x1406aca00
namespace ns_BGSPackageDataInt_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();
void BSFixedString_dtor(void* str) throw(); // releases a fixed string

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: RTTI
class IPackageData
{
public:
    virtual ~IPackageData() {}
};

// src: RTTI
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual ~BGSNamedPackageData()
    {
        name &= ~(uint64_t)3;
        BSFixedString_dtor(&name);
    }

    uint64_t name; // 0x08, a fixed string with two tag bits
};

// src: RTTI
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData>
{
public:
    BGSPackageDataInt* BGSPackageDataInt_scalar_deleting_dtor(uint32_t flags);

    int32_t value; // 0x10
};

// Virtual slot 0, the scalar deleting destructor: destroys the base part and frees the block when asked.
BGSPackageDataInt* BGSPackageDataInt::BGSPackageDataInt_scalar_deleting_dtor(uint32_t flags)
{
    this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataInt_scalar_deleting_dtor

// @f4 0x1406aca80
namespace ns_BGSPackageDataLocation_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataPointerTemplate_dtor_IPackageDataAIWorldLocationHandle(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataLocation_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_IPackageDataAIWorldLocationHandle(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataLocation_scalar_deleting_dtor

// @f4 0x1406acae0
namespace ns_BGSPackageDataLocationWrapper_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataLocationWrapper_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataLocationWrapper_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSPackageDataLocationWrapper_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataLocationWrapper_scalar_deleting_dtor

// @f4 0x1406acb40
namespace ns_BGSPackageDataRefOLD_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

extern const void* const BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle[];
extern const void* const BGSNamedPackageData_IAITarget_vftable_IPackageData[];
extern const void* const IPackageData_vftable[];
extern const void* const IAIWorldLocationHandle_vftable[];

struct PackageName
{
    uintptr_t taggedEntry;
};

void BSFixedString_dtor(PackageName* name);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct NamedPackage
{
    const void* const* vtable;
    PackageName name;

    void Release()
    {
        vtable = BGSNamedPackageData_IAITarget_vftable_IPackageData;
        BSFixedString_dtor(&name);
        vtable = IPackageData_vftable;
    }
};

struct BGSPackageDataRefOLD
{
    const void* const* targetVtable;
    NamedPackage package;

    BGSPackageDataRefOLD* BGSPackageDataRefOLD_scalar_deleting_dtor(unsigned int destructionFlags);
};

BGSPackageDataRefOLD* BGSPackageDataRefOLD::BGSPackageDataRefOLD_scalar_deleting_dtor(unsigned int destructionFlags)
{
    package.name.taggedEntry &= ~uintptr_t(3);
    targetVtable = BGSNamedPackageData_IAITarget_vftable_IAIWorldLocationHandle;
    package.Release();
    targetVtable = IAIWorldLocationHandle_vftable;

    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSPackageDataRefOLD_scalar_deleting_dtor

// @f4 0x1406acbd0
namespace ns_BGSPackageDataTargetSelector_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSPackageDataPointerTemplate_dtor_IPackageData(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSPackageDataTargetSelector_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSPackageDataPointerTemplate_dtor_IPackageData(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSPackageDataTargetSelector_scalar_deleting_dtor

// @f4 0x1406acc30
namespace ns_IAITarget_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IAIWorldLocationHandle_vftable[];
extern uint8_t IPackageData_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* IAITarget_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[1] = IPackageData_vftable;
    self[0] = IAIWorldLocationHandle_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_IAITarget_scalar_deleting_dtor

// @f4 0x1406acc90
namespace ns_IAIWorldLocationHandle_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IAIWorldLocationHandle_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IAIWorldLocationHandle_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IAIWorldLocationHandle_vftable;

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
}   // namespace ns_IAIWorldLocationHandle_scalar_deleting_dtor

// @f4 0x1406acce0
namespace ns_IPackageData_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *item, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];
extern "C" char IPackageData_vftable;

struct IPackageData
{
    // src: RTTI vtable ??_7?$IBSTCreator@VMovementMessage@@@@6B@ - restores the creator vtable, then frees the
    // block through the shared pool when the low bit of the flag asks for it.
    void *IPackageData_scalar_deleting_dtor(unsigned char flag);
};

void *IPackageData::IPackageData_scalar_deleting_dtor(unsigned char flag)
{
    *(void **)this = &IPackageData_vftable;

    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }

    return this;
}
}   // namespace ns_IPackageData_scalar_deleting_dtor

// @f4 0x1406acd30
namespace ns_IPackageDataAIWorldLocationHandle_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IAIWorldLocationHandle_vftable[];
extern uint8_t IPackageData_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* IPackageDataAIWorldLocationHandle_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[1] = IPackageData_vftable;
    self[0] = IAIWorldLocationHandle_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_IPackageDataAIWorldLocationHandle_scalar_deleting_dtor

// @f4 0x1406acd90
namespace ns_PackageTarget_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void PackageTarget_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* PackageTarget_scalar_deleting_dtor(void* object, uint32_t flags)
{
    PackageTarget_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_PackageTarget_scalar_deleting_dtor

// @f4 0x1406ace00  shared/ai/BGSNamedPackageData.h:232
namespace ns_BGSNamedPackageData_IAITarget_Compare {
extern "C" void* BGSNamedPackageData_IAITarget_RTTI_Type_Descriptor;
extern "C" void* IPackageData_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flag);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" bool BGSNamedPackageData_IAITarget_Compare(Cls* self, void* apCompare)
{
    void* result = RTDynamicCast(apCompare, nullptr, &IPackageData_RTTI_Type_Descriptor, &BGSNamedPackageData_IAITarget_RTTI_Type_Descriptor, 0);
    if (result != nullptr) {
        uint64_t v = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(result) + 0x10);
        v ^= self->unk08;
        if ((v & ~0x3ULL) == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_BGSNamedPackageData_IAITarget_Compare

// @f4 0x1406ace60  shared/ai/BGSNamedPackageData.h:232
namespace ns_BGSNamedPackageData_IPackageData_Compare {
// src: RTTI
template <class Base>
class BGSNamedPackageData : public Base
{
public:
    bool Compare(IPackageData* other) const;

    uintptr_t name; // 0x08, low two bits are flags
};

// True unless the other data is a named package data with the same name.
template <>
bool BGSNamedPackageData<IPackageData>::Compare(IPackageData* apCompare) const
{
    BGSNamedPackageData* named = dynamic_cast<BGSNamedPackageData*>(apCompare);
    if (named && ((named->name ^ name) & ~static_cast<uintptr_t>(3)) == 0)
    {
        return false;
    }
    return true;
}
}   // namespace ns_BGSNamedPackageData_IPackageData_Compare

// @f4 0x1406acec0  shared/ai/BGSNamedPackageData.h:232
namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Compare {
extern "C" void* BGSNamedPackageData_IPackageDataAIWorldLocationHandle;
extern "C" void* IPackageData_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);

struct Cls {
    uint8_t unk00[8];
    uint64_t unk08;
};

extern "C" bool BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Compare(Cls* self, void* apCompare)
{
    int flags = 0;
    void* result = RTDynamicCast(apCompare, nullptr, &IPackageData_RTTI_Type_Descriptor, &BGSNamedPackageData_IPackageDataAIWorldLocationHandle, flags);
    if (result != nullptr) {
        uint64_t v = *reinterpret_cast<uint64_t*>(static_cast<uint8_t*>(result) + 0x10);
        v ^= self->unk08;
        if ((v & ~0x3ULL) == 0) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Compare

// @f4 0x1406acf20  shared/ai/BGSNamedPackageData.h:356
namespace ns_BGSPackageDataBasicTemplate_Compare_IAITarget {
extern unsigned char IPackageData_RTTI_Type_Descriptor[];
extern unsigned char BGSPackageDataBasicTemplate_IAITarget[];
extern unsigned char BGSNamedPackageData_IAITarget_RTTI_Type_Descriptor[];

// Runtime helper used by dynamic_cast; returns a pointer to the requested subobject.
extern "C" struct PackageView* RTDynamicCast(const void* object, int vfOffset,
                                             const unsigned char* fromType,
                                             const unsigned char* toType,
                                             int isReference);

// Layout of a package datum: AI-world-location and package vtables, name/flags word, value.
struct PackageView {
    void*    locationVftable;  // 0x00
    void*    packageVftable;   // 0x08
    uint64_t nameAndFlags;     // 0x10
    uint32_t data;             // 0x18
};

// Local holder that keeps the comparison result in a register across the branch.
struct CompareResult {
    bool value;
};

// src: PDB 1.10.155  BGSPackageDataBasicTemplate<IAITarget,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,kPackageDataRefTypeName,0>::Compare
struct BGSPackageDataBasicTemplate {
    bool Compare(const void* apCompare);
};

bool BGSPackageDataBasicTemplate::Compare(const void* apCompare)
{
    PackageView* thisView = (PackageView*)this;
    PackageView* named = RTDynamicCast(apCompare, 0, IPackageData_RTTI_Type_Descriptor, BGSNamedPackageData_IAITarget_RTTI_Type_Descriptor, 0);
    CompareResult holder;
    holder.value = (named == nullptr) ||
        (((named->nameAndFlags ^ (uint64_t)thisView->packageVftable) & ~3ULL) != 0);
    bool result = holder.value;
    if (!result)
    {
        PackageView* typed = RTDynamicCast(apCompare, 0, IPackageData_RTTI_Type_Descriptor, BGSPackageDataBasicTemplate_IAITarget, 0);
        result = (typed == nullptr) || ((uint32_t)thisView->nameAndFlags != typed->data);
    }
    return result;
}
}   // namespace ns_BGSPackageDataBasicTemplate_Compare_IAITarget

// @f4 0x1406acfc0  shared/ai/BGSNamedPackageData.h:356
namespace ns_BGSPackageDataBasicTemplate_Compare_int {
// src: PC_PDB_2019 (BSFixedString: one pool entry pointer; equal when the entries match, the low two bits aside)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRhs) const { return (((uintptr_t)pData ^ (uintptr_t)arRhs.pData) & ~(uintptr_t)3) == 0; }

    void* pData;
};


// src: PC_PDB_2019 (BGSNamedPackageData<T>: the name at 0x8)
template <class T>
class BGSNamedPackageData : public T
{
public:
    virtual bool Compare(const IPackageData* apCompare) const
    {
        const BGSNamedPackageData* pNamed = dynamic_cast<const BGSNamedPackageData*>(apCompare);
        if (pNamed && pNamed->sName == sName)
            return false;
        return true;
    }

    BSFixedString sName;
};

extern const BSFixedString kPackageDataIntTypeName;
extern const int iPackageDataIntDefault;

// src: PC_PDB_2019 (BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>: the value at 0x10)
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
class BGSPackageDataBasicTemplate : public BGSNamedPackageData<T>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    DataT Data;
};

// Whether the other package data differs from this one (in name, type or value).
// src: PC_PDB_2019 0x1406acfc0
template <class T, class DataT, const BSFixedString& TypeName, const DataT* Default>
bool BGSPackageDataBasicTemplate<T, DataT, TypeName, Default>::Compare(const IPackageData* apCompare) const
{
    const bool bNameDiffers = BGSNamedPackageData<T>::Compare(apCompare);
    bool bDiffers = bNameDiffers;
    if (!bNameDiffers)
    {
        const BGSPackageDataBasicTemplate* pOther = dynamic_cast<const BGSPackageDataBasicTemplate*>(apCompare);
        bDiffers = !pOther || Data != pOther->Data;
    }
    return bDiffers;
}

template class BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>;
}   // namespace ns_BGSPackageDataBasicTemplate_Compare_int

// @f4 0x1406ad100  shared/ai/BGSNamedPackageData.h:488
namespace ns_BGSPackageDataPointerTemplate_Compare_kPackageDataTargetSelectorTypeName {
// src: PC_PDB_2019 0x1406ad100


// A resolved package target: what the package acts on.
class PackageTarget
{
public:
    bool Compare(PackageTarget* apTarget);
};

// The name of the package-data type this selector stores.
extern const BSFixedString kPackageDataTargetSelectorTypeName;

// Package data that carries a name; the low two bits of the name are flags.
template <class T>
class BGSNamedPackageData : public T
{
public:
    uintptr_t m_name;   // 0x08
};

// Package data holding a pointer to a package target.
template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<Base>
{
public:
    virtual bool Compare(const IPackageData* apCompare) const;

    Target* m_pPointer;   // 0x10
};

// Tells whether this package data differs from apCompare: another name, or another target.
template <class Base, class Target, const BSFixedString& TypeName>
bool BGSPackageDataPointerTemplate<Base, Target, TypeName>::Compare(const IPackageData* apCompare) const
{
    const BGSNamedPackageData<Base>* pNamed =
        dynamic_cast<const BGSNamedPackageData<Base>*>(apCompare);
    bool bDiffers = pNamed == 0 || ((pNamed->m_name ^ this->m_name) & ~(uintptr_t)3) != 0;
    if (bDiffers << 1)
        return bDiffers;

    const BGSPackageDataPointerTemplate* pOther =
        dynamic_cast<const BGSPackageDataPointerTemplate*>(apCompare);
    if (pOther == 0 || this->m_pPointer->Compare(pOther->m_pPointer))
        return true;
    return false;
}

template class BGSPackageDataPointerTemplate<IPackageData, PackageTarget,
                                             kPackageDataTargetSelectorTypeName>;
}   // namespace ns_BGSPackageDataPointerTemplate_Compare_kPackageDataTargetSelectorTypeName

// @f4 0x1406ad1a0  shared/ai/BGSNamedPackageData.h:488
namespace ns_BGSPackageDataPointerTemplate_Compare_IPackageDataAIWorldLocationHandle {
extern unsigned char IPackageData_RTTI_Type_Descriptor[];
extern unsigned char BGSPackageDataPointerTemplate_IPackageDataAIWorldLocationHandle[];
extern unsigned char BGSNamedPackageData_IPackageDataAIWorldLocationHandle[];

__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
bool PackageLocation_Compare(__int64, __int64);

struct IPackageData;
struct IPackageDataAIWorldLocationHandle;
struct PackageLocation;
struct BSFixedString;

// src: PDB 1.10.155  kPackageDataLocationTypeName
extern const BSFixedString kPackageDataLocationTypeName;

template <class T, class U, const BSFixedString& Name>
struct BGSPackageDataPointerTemplate
{
    bool Compare(const IPackageData* apCompare) const;
};

// src: PDB 1.10.155  BGSNamedPackageData<IPackageDataAIWorldLocationHandle>
struct PackageDataLocation
{
    unsigned char reserved[8];
    const void* vftable;
    PackageLocation* nameAndFlags;
};

// src: PDB 1.10.155  BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName>
struct NamedPackageData
{
    unsigned char reserved[0x10];
    const void* vftable;
    PackageLocation* location;
};

// src: PC_PDB_2019 0x1406ad1a0
bool BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::Compare(const IPackageData* apCompare) const
{
    const PackageDataLocation* self = (const PackageDataLocation*)this;
    NamedPackageData* named = (NamedPackageData*)RTDynamicCast(
        (__int64)apCompare, 0, (__int64)IPackageData_RTTI_Type_Descriptor, (__int64)BGSNamedPackageData_IPackageDataAIWorldLocationHandle, 0);
    bool result = named == nullptr
        || (((__int64)named->vftable ^ (__int64)self->vftable) & ~(__int64)3) != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (!result)
    {
        NamedPackageData* casted = (NamedPackageData*)RTDynamicCast(
            (__int64)apCompare, 0, (__int64)IPackageData_RTTI_Type_Descriptor, (__int64)BGSPackageDataPointerTemplate_IPackageDataAIWorldLocationHandle, 0);
        if (casted != nullptr)
        {
            if (PackageLocation_Compare((__int64)self->nameAndFlags, (__int64)casted->location))
                return true;
            std::atomic_signal_fence(std::memory_order_seq_cst);
            return false;
        }
        return true;
    }
    return result;
}
}   // namespace ns_BGSPackageDataPointerTemplate_Compare_IPackageDataAIWorldLocationHandle

// @f4 0x1406ad240  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_IPackageData {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_IPackageData(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_IPackageData

// @f4 0x1406ad290  shared/ai/BGSNamedPackageData.h:229
// Does nothing (an empty override or callback).
void BGSNamedPackageData_IAITarget_Copy()
{
}

// @f4 0x1406ad2a0  shared/ai/BGSNamedPackageData.h:229
// Does nothing (an empty override or callback).
void BGSNamedPackageData_IPackageData_Copy()
{
}

// @f4 0x1406ad2b0  shared/ai/BGSNamedPackageData.h:229
// Does nothing (an empty override or callback).
void BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Copy()
{
}

// @f4 0x1406ad2c0  shared/ai/BGSNamedPackageData.h:345
namespace ns_BGSPackageDataBasicTemplate_Copy_IAITarget {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSPackageDataBasicTemplate_IAITarget[];
extern unsigned char IPackageData_RTTI_Type_Descriptor[];

void BGSPackageDataBasicTemplate_Copy_IAITarget(uint64_t self, uint64_t apSource)
{
    const uint64_t callResult1 = RTDynamicCast(apSource, 0, reinterpret_cast<uintptr_t>(IPackageData_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSPackageDataBasicTemplate_IAITarget), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value2;
    return;
}
}   // namespace ns_BGSPackageDataBasicTemplate_Copy_IAITarget

// @f4 0x1406ad300  shared/ai/BGSNamedPackageData.h:345
namespace ns_BGSPackageDataBasicTemplate_Copy_int {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSPackageDataBasicTemplate_int[];
extern unsigned char IPackageData_RTTI_Type_Descriptor[];

void BGSPackageDataBasicTemplate_Copy_int(uint64_t self, uint64_t apSource)
{
    const uint64_t callResult1 = RTDynamicCast(apSource, 0, reinterpret_cast<uintptr_t>(IPackageData_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSPackageDataBasicTemplate_int), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value2;
    return;
}
}   // namespace ns_BGSPackageDataBasicTemplate_Copy_int

// @f4 0x1406ad340  shared/ai/BGSNamedPackageData.h:345
namespace ns_BGSPackageDataBasicTemplate_Copy_float {
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSPackageDataBasicTemplate_float[];
extern unsigned char IPackageData_RTTI_Type_Descriptor[];

void BGSPackageDataBasicTemplate_Copy_float(uint64_t self, uint64_t apSource)
{
    const uint64_t callResult1 = RTDynamicCast(apSource, 0, reinterpret_cast<uintptr_t>(IPackageData_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSPackageDataBasicTemplate_float), 0);
    if (callResult1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value2;
    return;
}
}   // namespace ns_BGSPackageDataBasicTemplate_Copy_float

// @f4 0x1406ad380  shared/ai/BGSNamedPackageData.h:471
namespace ns_BGSPackageDataPointerTemplate_Copy_kPackageDataTargetSelectorTypeName {
extern "C" void* BGSPackageDataPointerTemplate_IPackageData;
extern "C" void* IPackageData_RTTI_Type_Descriptor;
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void PackageTarget_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* PackageTarget_ctor(void* self);
extern "C" void PackageTarget_Copy(void* self, void* ptr);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

extern "C" void BGSPackageDataPointerTemplate_Copy_kPackageDataTargetSelectorTypeName(Cls* self, void* apSource)
{
    void* casted = RTDynamicCast(apSource, nullptr, &IPackageData_RTTI_Type_Descriptor, &BGSPackageDataPointerTemplate_IPackageData, 0);
    if (casted == nullptr) {
        return;
    }
    void* rsi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(casted) + 0x10);
    if (rsi == nullptr) {
        return;
    }
    void* rdi = self->ptr10;
    if (rdi != nullptr) {
        PackageTarget_dtor(rdi);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* rax = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);
    void* rbx = nullptr;
    if (rax != nullptr) {
        rbx = PackageTarget_ctor(rax);
    }
    self->ptr10 = rbx;
    PackageTarget_Copy(rbx, rsi);
}
}   // namespace ns_BGSPackageDataPointerTemplate_Copy_kPackageDataTargetSelectorTypeName

// @f4 0x1406ad480  shared/ai/BGSNamedPackageData.h:471
namespace ns_BGSPackageDataPointerTemplate_Copy_IPackageDataAIWorldLocationHandle {
struct Object;
struct Object2;
struct PackageLocation;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    PackageLocation* m10; // +0x10
};

struct PackageLocation
{
    virtual void vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IPackageData_RTTI_Type_Descriptor[];
extern unsigned char BGSPackageDataPointerTemplate_IPackageDataAIWorldLocationHandle[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* PackageLocation_ctor(void*);
void PackageLocation_Copy(void*, void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void BGSPackageDataPointerTemplate_Copy_IPackageDataAIWorldLocationHandle(Object2* apArg1, void* apSource)
{
    Object* result = (Object*)(RTDynamicCast(apSource, 0, IPackageData_RTTI_Type_Descriptor, BGSPackageDataPointerTemplate_IPackageDataAIWorldLocationHandle, 0));
    void* value12 = 0;
    if (result != 0)
    {
        void* value10 = 0;
        void* value11 = result->m18;
        if (value11 != 0)
        {
            void* value4 = value11;
            if (apArg1->m10 != 0)
            {
                void* value2 = value11;
                apArg1->m10->vf0(0 + 1);
                value4 = value2;
            }
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x20, 0, 0);
            void* value8 = 0;
            if (result4 != 0)
            {
                void* result5 = PackageLocation_ctor(result4);
                value8 = result5;
            }
            apArg1->m10 = (PackageLocation*)value8;
            PackageLocation_Copy(value8, value4, 0);
            value10 = value8;
            value11 = value4;
        }
        value12 = value10;
    }
}
}   // namespace ns_BGSPackageDataPointerTemplate_Copy_IPackageDataAIWorldLocationHandle

// @f4 0x1406ad540  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataBool_IPackageData_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataBool : public BGSNamedPackageData<IPackageData> {
public:
    virtual ~BGSPackageDataBool();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad540
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataBool, IPackageData>::Create() const;
}   // namespace ns_BSTDerivedCreator_BGSPackageDataBool_IPackageData_Create

// @f4 0x1406ad5c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataFloat_IPackageData_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataFloat : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataFloat() : value(0.0f) {}
    virtual ~BGSPackageDataFloat();
private:
    float value;
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad5c0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataFloat, IPackageData>::Create() const;
}   // namespace ns_BSTDerivedCreator_BGSPackageDataFloat_IPackageData_Create

// @f4 0x1406ad640  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataInt_IPackageData_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataInt : public BGSNamedPackageData<IPackageData> {
public:
    BGSPackageDataInt() : value(0) {}
    virtual ~BGSPackageDataInt();
private:
    int value;
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad640
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataInt, IPackageData>::Create() const;
}   // namespace ns_BSTDerivedCreator_BGSPackageDataInt_IPackageData_Create

// @f4 0x1406ad6c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataLocation_IPackageData_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7BGSPackageDataLocation@@6B@
extern const void* const BGSPackageDataLocation_vftable_IAIWorldLocationHandle[];
// src: RTTI vtable ??_7BGSPackageDataLocation@@6BIPackageData@@@
extern const void* const BGSPackageDataLocation_vftable_IPackageData[];

// BGSPackageDataLocation (src: RTTI), 0x20 bytes
struct BGSPackageDataLocation {
    const void* const* vtable;
    const void* const* vtableIPackageData;
    char unknown10[0x10];
};

// base class constructor
void BGSPackageDataPointerTemplate_ctor_IPackageDataAIWorldLocationHandle(BGSPackageDataLocation* object);

// src: RTTI (allocates and constructs a BGSPackageDataLocation)
void* CreateBGSPackageDataLocation()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BGSPackageDataLocation* object = static_cast<BGSPackageDataLocation*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BGSPackageDataLocation), 0, false));
    if (object) {
        BGSPackageDataPointerTemplate_ctor_IPackageDataAIWorldLocationHandle(object);
        object->vtable = BGSPackageDataLocation_vftable_IAIWorldLocationHandle;
        object->vtableIPackageData = BGSPackageDataLocation_vftable_IPackageData;
        return &object->vtableIPackageData;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataLocation_IPackageData_Create

// @f4 0x1406ad730  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataLocationWrapper_IPackageData_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);


class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    BGSPackageDataLocationWrapper() : location(0) {}
    virtual ~BGSPackageDataLocationWrapper();
    PackageLocation* location;
};


template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1406ad730
IPackageData* BSTDerivedCreator<BGSPackageDataLocationWrapper, IPackageData>::Create() const
{
    return new BGSPackageDataLocationWrapper;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataLocationWrapper_IPackageData_Create

// @f4 0x1406ad7a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataRefOLD_IPackageData_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSFixedString;
extern void BSFixedString_ctor(BSFixedString*) throw();
class BSFixedString {
    const char* data;
public:
    BSFixedString() { BSFixedString_ctor(this); }
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {};
template<class Base>
class BGSNamedPackageData : public Base {
    union { size_t nameTag; unsigned char nameStorage[sizeof(BSFixedString)]; };
public:
    virtual ~BGSNamedPackageData();
    BGSNamedPackageData() : nameTag(1) { new (nameStorage) BSFixedString; }
};
class BGSPackageDataRefOLD : public BGSNamedPackageData<IAITarget> {
public:
    BGSPackageDataRefOLD() : value(0) {}
    virtual ~BGSPackageDataRefOLD();
private:
    unsigned value;
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406ad7a0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IPackageData* BSTDerivedCreator<BGSPackageDataRefOLD, IPackageData>::Create() const;
}   // namespace ns_BSTDerivedCreator_BGSPackageDataRefOLD_IPackageData_Create

// @f4 0x1406ad840  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSPackageDataTargetSelector_IPackageData_Create {
struct MemoryManager;

struct PackageTargetSelector
{
    const void* dispatchTable;
    void* target;
    uint32_t targetType;
    uint32_t flags;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const BGSPackageDataTargetSelector_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BGSPackageDataPointerTemplate_ctor_IPackageData(PackageTargetSelector* selector);

PackageTargetSelector* BSTDerivedCreator_BGSPackageDataTargetSelector_IPackageData_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    PackageTargetSelector* selector = static_cast<PackageTargetSelector*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(PackageTargetSelector), 0, false));
    if (selector)
    {
        BGSPackageDataPointerTemplate_ctor_IPackageData(selector);
        selector->dispatchTable = BGSPackageDataTargetSelector_vftable;
        return selector;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_BGSPackageDataTargetSelector_IPackageData_Create

// @f4 0x1406ad8b0  bssystem/bstcreatefactory.h:92
namespace ns_BSTCreateFactoryManager_BSFixedString_IAIWorldLocation_16_Destroy {
struct BSFixedString;
struct IAIWorldLocation;

// Factory creator for world locations; Destroy is the third virtual slot.
struct WorldLocationCreator {
    virtual void ReserveSlot0() = 0;
    virtual void ReserveSlot1() = 0;
    virtual void Destroy(const IAIWorldLocation* aCreatedObject) = 0;
};

void* BSTSingletonImplicit_QInstance_IAIWorldLocation(void);
WorldLocationCreator* BSTFactoryManager_GetFactory_IAIWorldLocation(void* aManager, const BSFixedString* aIdentifier);

// BSTCreateFactoryManager<BSFixedString,IAIWorldLocation,16>::Destroy  // src: PDB 1.10.155
void BSTCreateFactoryManager_BSFixedString_IAIWorldLocation_16_Destroy(const BSFixedString* arIdentifier, const IAIWorldLocation* apCreatedObject)
{
    void* manager = BSTSingletonImplicit_QInstance_IAIWorldLocation();
    WorldLocationCreator* factory = BSTFactoryManager_GetFactory_IAIWorldLocation(manager, arIdentifier);
    if (factory)
        factory->Destroy(apCreatedObject);
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IAIWorldLocation_16_Destroy

// @f4 0x1406ad8f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataBool_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad910  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataFloat_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad930  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataInt_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad950  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataLocation_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad970  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataLocationWrapper_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad990  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataRefOLD_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad9b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IPackageData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IPackageData_DESTRUCTOR_DECLARED
#define IPackageData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSPackageDataTargetSelector_IPackageData_Destroy(void*, IPackageData* product)
{
    delete product;
}
#pragma pop_macro("IPackageData_DESTRUCTOR_DECLARED")

// @f4 0x1406ad9d0  shared/ai/IAIWorldLocation.h:148
namespace ns_BGSAIWorldLocationFactory_DestroySafe {
class IAIWorldLocation;
extern "C" void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern "C" void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* a, void* b);

extern "C" void BGSAIWorldLocationFactory_DestroySafe(void* apLoc)
{
    if (apLoc == nullptr) {
        return;
    }
    void** vtable = *reinterpret_cast<void***>(apLoc);
    typedef void* (__fastcall *FnB8)(void*);
    void* r = reinterpret_cast<FnB8>(vtable[0xb8 / 8])(apLoc);
    void* a = BSTSingletonImplicit_QInstance_IAIWorldLocation();
    void* obj = BSTFactoryManager_GetFactory_IAIWorldLocation(a, r);
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef void (__fastcall *Fn10)(void*, void*);
        reinterpret_cast<Fn10>(vt[0x10 / 8])(obj, apLoc);
    }
}
}   // namespace ns_BGSAIWorldLocationFactory_DestroySafe

// @f4 0x1406ada20  shared/ai/IAIWorldLocation.h:130
// Returns zero.
int IAIWorldLocationHandle_GetAsPackageLocation() { return 0; }

// @f4 0x1406ada30  shared/ai/IAITarget.h:92
// Returns zero.
int IAITarget_GetIterInterface() { return 0; }

// @f4 0x1406ada40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_IPackageData {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_IPackageData(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_IPackageData

// @f4 0x1406adac0  shared/ai/BGSNamedPackageData.h:226
// Does nothing (an empty override or callback).
void BGSNamedPackageData_IAITarget_InitItem()
{
}

// @f4 0x1406adad0  shared/ai/BGSNamedPackageData.h:226
// Does nothing (an empty override or callback).
void BGSNamedPackageData_IPackageData_InitItem()
{
}

// @f4 0x1406adae0  shared/ai/BGSNamedPackageData.h:226
// Does nothing (an empty override or callback).
void BGSNamedPackageData_IPackageDataAIWorldLocationHandle_InitItem()
{
}

// @f4 0x1406adaf0  shared/ai/BGSNamedPackageData.h:532
namespace ns_BGSPackageDataPointerTemplate_InitItem_IPackageData {
struct Part;
void PackageTarget_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataPointerTemplate_InitItem_IPackageData();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataPointerTemplate_InitItem_IPackageData()
{
    if (part)
        PackageTarget_InitItem(part);
}
}   // namespace ns_BGSPackageDataPointerTemplate_InitItem_IPackageData

// @f4 0x1406adb00  shared/ai/BGSNamedPackageData.h:532
namespace ns_BGSPackageDataPointerTemplate_InitItem_IPackageDataAIWorldLocationHandle {
struct Part;
void PackageLocation_InitItem(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void BGSPackageDataPointerTemplate_InitItem_IPackageDataAIWorldLocationHandle();
};

// Hands the part on when there is one.
void Owner::BGSPackageDataPointerTemplate_InitItem_IPackageDataAIWorldLocationHandle()
{
    if (part)
        PackageLocation_InitItem(part);
}
}   // namespace ns_BGSPackageDataPointerTemplate_InitItem_IPackageDataAIWorldLocationHandle

// @f4 0x1406adb10  shared/ai/IPackageData.h:74
namespace ns_IPackageData_InitLoadGame {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void LoadGame();  // vtable slot 8
    virtual void InitLoadGame();  // vtable slot 9
    virtual bool QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::InitLoadGame()
{
}
}   // namespace ns_IPackageData_InitLoadGame

// @f4 0x1406adb20  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_IPackageData(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x1406adb40  shared/ai/BGSNamedPackageData.h:431
namespace ns_BGSPackageDataSaveableTemplate_InternalLoad_int {
enum CHUNK_ID {
    CHUNK_CNAM = 0x4d414e43
};

class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, uint32_t aiSize);
    bool NextChunk();
};

class PackageDataInt {
public:
    void* vftable;
    uint64_t unk08;
    int32_t data;

    void BGSPackageDataSaveableTemplate_InternalLoad_int(TESFile* apFile);
};

// src: reasoned
void PackageDataInt::BGSPackageDataSaveableTemplate_InternalLoad_int(TESFile* apFile) {
    if (apFile->GetTESChunk() == CHUNK_CNAM) {
        struct DataStruct {
            int32_t data;
        } dataStruct;
        memset(&dataStruct, 0, sizeof(dataStruct));
        apFile->GetChunkData(&dataStruct, sizeof(dataStruct));
        apFile->NextChunk();
        this->data = dataStruct.data;
    }
}
}   // namespace ns_BGSPackageDataSaveableTemplate_InternalLoad_int

// @f4 0x1406adb90  shared/ai/BGSNamedPackageData.h:431
namespace ns_BGSPackageDataSaveableTemplate_InternalLoad_float {
// src: RTTI BGSPackageDataSaveableTemplate<IPackageData, float, ...>, virtual slot 13
class BGSPackageDataFloatTemplate {
public:
    void* unk00;
    void* unk08;
    float unk10;

    void BGSPackageDataSaveableTemplate_InternalLoad_float(void* stream);
};

int TESFile_GetTESChunk(void* stream);
void TESFile_NextChunk(void* stream);
void TESFile_GetChunkData_uint(void* stream, void* dst, unsigned int size);

// Loads the float value from a 'CNAM' sub-record when the stream is positioned on one.
void BGSPackageDataFloatTemplate::BGSPackageDataSaveableTemplate_InternalLoad_float(void* apFile)
{
    if (TESFile_GetTESChunk(apFile) == 0x4d414e43) {
        float dataStruct;
        memset(&dataStruct, 0, sizeof(dataStruct));
        TESFile_GetChunkData_uint(apFile, &dataStruct, sizeof(dataStruct));
        TESFile_NextChunk(apFile);
        unk10 = dataStruct;
    }
}
}   // namespace ns_BGSPackageDataSaveableTemplate_InternalLoad_float

// @f4 0x1406adbf0  shared/ai/BGSPackageData.h:168
namespace ns_BGSPackageDataRefOLD_IsRefAtLocation {
// src: RTTI .?AVBGSPackageDataRefOLD@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSPackageDataRefOLD {
public:
    virtual bool IsRefAtLocation();  // vtable slot 3
    virtual uint32_t BGSPackageDataRefOLD_GetAcquireType();  // vtable slot 6
    virtual bool BGSPackageDataRefOLD_GetHasFurtherTargets();  // vtable slot 8
    virtual void BGSPackageDataRefOLD_AdvanceToNextTarget();  // vtable slot 9
    virtual uint32_t BGSPackageDataRefOLD_GetCount();  // vtable slot 10
};

// Always answers false for this class.
bool BGSPackageDataRefOLD::IsRefAtLocation()
{
    return false;
}
}   // namespace ns_BGSPackageDataRefOLD_IsRefAtLocation

// @f4 0x1406adc00  shared/ai/BGSNamedPackageData.h:246
namespace ns_BGSNamedPackageData_IAITarget_Load {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void BSFixedString_operator_shl(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void TESFile_NextChunk(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void BGSNamedPackageData_IAITarget_Load(NamedPackageRecord* record, TESFile* apFile) {
    if (TESFile_GetTESChunk(apFile) == 0x4d414e42) {
        char pmessage[0x104];
        TESFile_GetChunkData_uint(apFile, pmessage, 0x104);
        TESFile_NextChunk(apFile);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        BSFixedString_operator_shl(&name, pmessage);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (TESFile_GetTESChunk(apFile) == 0x4d414e50) {
        uint32_t enabled = 0;
        TESFile_GetChunkData_uint(apFile, &enabled, 4);
        TESFile_NextChunk(apFile);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace ns_BGSNamedPackageData_IAITarget_Load

// @f4 0x1406adce0  shared/ai/BGSNamedPackageData.h:246
namespace ns_BGSNamedPackageData_IPackageData_Load {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void BSFixedString_operator_shl(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void TESFile_NextChunk(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void BGSNamedPackageData_IPackageData_Load(NamedPackageRecord* record, TESFile* apFile) {
    if (TESFile_GetTESChunk(apFile) == 0x4d414e42) {
        char pmessage[0x104];
        TESFile_GetChunkData_uint(apFile, pmessage, 0x104);
        TESFile_NextChunk(apFile);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        BSFixedString_operator_shl(&name, pmessage);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (TESFile_GetTESChunk(apFile) == 0x4d414e50) {
        uint32_t enabled = 0;
        TESFile_GetChunkData_uint(apFile, &enabled, 4);
        TESFile_NextChunk(apFile);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace ns_BGSNamedPackageData_IPackageData_Load

// @f4 0x1406addc0  shared/ai/BGSNamedPackageData.h:246
namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Load {
struct TESFile;

// Engine string handle: the low bits of the stored pointer are flag bits.
struct BSFixedString {
    uint64_t bits;
};

void BSFixedString_operator_shl(BSFixedString* name, const char* text);

struct NamedPackageRecord {
    uint64_t field_00;
    uint64_t nameHandle;
};

uint32_t TESFile_GetTESChunk(TESFile* file);
void TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void TESFile_NextChunk(TESFile* file);

// Reads the optional name chunk and the flag chunk from a record.
void BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Load(NamedPackageRecord* record, TESFile* apFile) {
    if (TESFile_GetTESChunk(apFile) == 0x4d414e42) {
        char pmessage[0x104];
        TESFile_GetChunkData_uint(apFile, pmessage, 0x104);
        TESFile_NextChunk(apFile);
        BSFixedString name;
        name.bits = record->nameHandle & 0xfffffffffffffffcull;
        BSFixedString_operator_shl(&name, pmessage);
        record->nameHandle = (record->nameHandle & 3) | name.bits;
    }
    if (TESFile_GetTESChunk(apFile) == 0x4d414e50) {
        uint32_t enabled = 0;
        TESFile_GetChunkData_uint(apFile, &enabled, 4);
        TESFile_NextChunk(apFile);
        if (enabled != 0) {
            record->nameHandle |= 1;
        } else {
            record->nameHandle &= 0xfffffffffffffffeull;
        }
    }
}
}   // namespace ns_BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Load

// @f4 0x1406adea0  shared/ai/BGSNamedPackageData.h:375
namespace ns_BGSPackageDataBasicTemplate_Load_IAITarget {
extern "C" {
    void BGSNamedPackageData_IAITarget_Load(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataBasicTemplate_Load_IAITarget(void* self, void* apFile) {
    BGSNamedPackageData_IAITarget_Load(self);

    void* rbx = self;
    void* rdi = apFile;

    void* vtable_ptr_addr = (uint8_t*)rbx - 8;
    void* vtable_ptr = *(void**)vtable_ptr_addr;

    typedef void (*VirtualFuncPtr)(void*, void*);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(*(void**)((uintptr_t)vtable_ptr + 0x60));

    func(vtable_ptr_addr, rdi);
}
}   // namespace ns_BGSPackageDataBasicTemplate_Load_IAITarget

// @f4 0x1406aded0  shared/ai/BGSNamedPackageData.h:375
namespace ns_BGSPackageDataBasicTemplate_Load_int {
extern "C" {
    void BGSNamedPackageData_IPackageData_Load(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataBasicTemplate_Load_int(void* self, void* apFile) {
    BGSNamedPackageData_IPackageData_Load(self);

    const void* vtable = *(const void**)(self);
    void* param_rbx = apFile;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(self, param_rbx);
}
}   // namespace ns_BGSPackageDataBasicTemplate_Load_int

// @f4 0x1406adf00  shared/ai/BGSNamedPackageData.h:375
namespace ns_BGSPackageDataBasicTemplate_Load_float {
extern "C" {
    void BGSNamedPackageData_IPackageData_Load(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataBasicTemplate_Load_float(void* self, void* apFile) {
    BGSNamedPackageData_IPackageData_Load(self);

    const void* vtable = *(const void**)(self);
    void* param_rbx = apFile;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(self, param_rbx);
}
}   // namespace ns_BGSPackageDataBasicTemplate_Load_float

// @f4 0x1406adf30  shared/ai/BGSNamedPackageData.h:546
namespace ns_BGSPackageDataPointerTemplate_Load_IPackageData {
extern "C" {
    void BGSNamedPackageData_IPackageData_Load(void* param);
}

struct TargetObject {
    const void* vtable;
};

void BGSPackageDataPointerTemplate_Load_IPackageData(void* self, void* apFile) {
    BGSNamedPackageData_IPackageData_Load(self);

    const void* vtable = *(const void**)(self);
    void* param_rbx = apFile;

    typedef void (*VirtualFuncPtr)(void*, void*);
    const void** vtable_ptr = (const void**)vtable;
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);

    func(self, param_rbx);
}
}   // namespace ns_BGSPackageDataPointerTemplate_Load_IPackageData

// @f4 0x1406adf60  shared/ai/BGSNamedPackageData.h:546
namespace ns_BGSPackageDataPointerTemplate_Load_IPackageDataAIWorldLocationHandle {
// The sub-object's vtable: slot 4 takes the argument.  src: reasoned name
struct SubVtbl {
    void* m_pad00[4];
    void (*slot4)(void* self, void* pArg);   // +0x20
};

// The sub-object located just before the function's receiver.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVTable;   // +0x00
};

// Prepares the receiver for the update.  src: traced callee
extern "C" void BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Load(void* self, void* pArg);

// Runs the update on the owning object.
// src: RTTI (BGSPackageDataPointerTemplate, virtual function slot 2)
void BGSPackageDataPointerTemplate_Load_IPackageDataAIWorldLocationHandle(void* self, void* apFile)
{
    BGSNamedPackageData_IPackageDataAIWorldLocationHandle_Load(self, apFile);

    SubObject* pSub = (SubObject*)((char*)self - 8);
    pSub->m_pVTable->slot4(pSub, apFile);
}
}   // namespace ns_BGSPackageDataPointerTemplate_Load_IPackageDataAIWorldLocationHandle

// @f4 0x1406adf90  shared/ai/IPackageData.h:73
namespace ns_IPackageData_LoadGame {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void LoadGame();  // vtable slot 8
    virtual void InitLoadGame();  // vtable slot 9
    virtual bool QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::LoadGame()
{
}
}   // namespace ns_IPackageData_LoadGame

// @f4 0x1406adfa0  shared/ai/BGSNamedPackageData.h:387
namespace ns_BGSPackageDataBasicTemplate_QData_IAITarget {
// BGSPackageDataBasicTemplate_QData_IAITarget: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle BGSPackageDataBasicTemplate_QData_IAITarget();
};

Handle Object::BGSPackageDataBasicTemplate_QData_IAITarget()
{
    return Handle(handle);
}
}   // namespace ns_BGSPackageDataBasicTemplate_QData_IAITarget

// @f4 0x1406adfb0  shared/ai/BGSNamedPackageData.h:558
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSPackageDataPointerTemplate_QData(UnkObject* self) {
    return self->unk18;
}

// @f4 0x1406adfc0  shared/ai/IPackageData.h:88
namespace ns_IPackageData_QIsCurrLoc {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void IPackageData_RemapInterruptData();  // vtable slot 6
    virtual void IPackageData_SaveGame();  // vtable slot 7
    virtual void LoadGame();  // vtable slot 8
    virtual void InitLoadGame();  // vtable slot 9
    virtual bool QIsCurrLoc();  // vtable slot 12
};

// Always answers false for this class.
bool IPackageData::QIsCurrLoc()
{
    return false;
}
}   // namespace ns_IPackageData_QIsCurrLoc

// @f4 0x1406adfd0  shared/ai/BGSNamedPackageData.h:382
namespace ns_BGSPackageDataBasicTemplate_QType_IAITarget {
class BSFixedString;
extern const BSFixedString kPackageDataRefTypeName_2;

class IAITarget;
class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle;

template <class Object, class Handle>
class BSPointerHandle;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, kPackageDataRefTypeName_2, nullptr> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, kPackageDataRefTypeName_2, nullptr>::GetTypeName() const
{
    return kPackageDataRefTypeName_2;
}
}   // namespace ns_BGSPackageDataBasicTemplate_QType_IAITarget

// @f4 0x1406adfe0  shared/ai/BGSNamedPackageData.h:382
class BSFixedString;
extern const BSFixedString kPackageDataIntTypeName;

class IPackageData;
extern const int iPackageDataIntDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IPackageData, int, kPackageDataIntTypeName, &iPackageDataIntDefault>::GetTypeName() const
{
    return kPackageDataIntTypeName;
}

// @f4 0x1406adff0  shared/ai/BGSNamedPackageData.h:382
namespace ns_BGSPackageDataBasicTemplate_QType_float {
class BSFixedString;
extern const BSFixedString kPackageDataFloatTypeName;

class IPackageData;
extern const float fPackageDataFloatDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

template <>
class BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName, &fPackageDataFloatDefault>::GetTypeName() const
{
    return kPackageDataFloatTypeName;
}
}   // namespace ns_BGSPackageDataBasicTemplate_QType_float

// @f4 0x1406ae000  shared/ai/BGSNamedPackageData.h:553
namespace ns_BGSPackageDataPointerTemplate_QType_IPackageData {
class BSFixedString;
extern const BSFixedString kPackageDataTargetSelectorTypeName_2;

class IPackageData;
class PackageTarget;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName_2> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName_2>::GetTypeName() const
{
    return kPackageDataTargetSelectorTypeName_2;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QType_IPackageData

// @f4 0x1406ae010  shared/ai/BGSNamedPackageData.h:553
namespace ns_BGSPackageDataPointerTemplate_QType_IPackageDataAIWorldLocationHandle {
class BSFixedString;
extern const BSFixedString kPackageDataLocationTypeName;

class IPackageDataAIWorldLocationHandle;
class PackageLocation;

template <class Base, class Value, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName> {
public:
    virtual const BSFixedString& GetTypeName() const;
};

// src: RTTI identifies the package data specialization and its type-name string.
const BSFixedString& BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>::GetTypeName() const
{
    return kPackageDataLocationTypeName;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QType_IPackageDataAIWorldLocationHandle

// @f4 0x1406ae020  shared/ai/BGSNamedPackageData.h:383
namespace ns_BGSPackageDataBasicTemplate_QTypeS_IAITarget {
extern void* kPackageDataRefTypeName_2;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fa8.
void* BGSPackageDataBasicTemplate_QTypeS_IAITarget()
{
    return &kPackageDataRefTypeName_2;
}
}   // namespace ns_BGSPackageDataBasicTemplate_QTypeS_IAITarget

// @f4 0x1406ae030  shared/ai/BGSNamedPackageData.h:554
namespace ns_BGSPackageDataPointerTemplate_QTypeS_IPackageDataAIWorldLocationHandle {
extern void* kPackageDataLocationTypeName;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x145a02fc8.
void* BGSPackageDataPointerTemplate_QTypeS_IPackageDataAIWorldLocationHandle()
{
    return &kPackageDataLocationTypeName;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QTypeS_IPackageDataAIWorldLocationHandle

// @f4 0x1406ae040  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_IPackageData {
struct Obj { void* f0; void* f8; };
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* slot, void* b, void* pc);
// Forwards the slot and the by-reference argument to the handler.
bool BSTFactoryManager_RegisterFactory_IPackageData(Obj* a, void* arName, void* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(&a->f8, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_IPackageData

// @f4 0x1406ae060  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_IPackageData {
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_IPackageData(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x1818);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x1818) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(self, *reinterpret_cast<void**>(base + 0x1818), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_IPackageData

// @f4 0x1406ae110  shared/ai/IPackageData.h:63
namespace ns_IPackageData_RemapInterruptData {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::RemapInterruptData()
{
}
}   // namespace ns_IPackageData_RemapInterruptData

// @f4 0x1406ae120  shared/ai/IPackageData.h:72
namespace ns_IPackageData_SaveGame {
// src: RTTI .?AVIPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IPackageData {
public:
    virtual void RemapInterruptData();  // vtable slot 6
    virtual void SaveGame();  // vtable slot 7
    virtual void IPackageData_LoadGame();  // vtable slot 8
    virtual void IPackageData_InitLoadGame();  // vtable slot 9
    virtual bool IPackageData_QIsCurrLoc();  // vtable slot 12
};

// Does nothing in this class.
void IPackageData::SaveGame()
{
}
}   // namespace ns_IPackageData_SaveGame

// @f4 0x1406ae130  bscore/bsthashmap.h:182
namespace ns_BSTHashMapBase_SetAt_IPackageData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void*);

void BSTHashMapBase_SetAt_IPackageData(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_IPackageData

// @f4 0x1406ae140  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_IPackageData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_IPackageData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2

// @f4 0x1406ae290  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2 {

struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterEntry storage[256];
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(FixedScatterTable* table, ScatterEntry* entries, uint32_t hash, void** key, void* value, bool* result);
void BSTScatterTableBase_Rehash_IPackageData(FixedScatterTable* table);

// Inserts key/value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(FixedScatterTable* table, void** aKey, void* aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, keyHash, aKey, aValue, &result))
    {
        BSTScatterTableBase_Rehash_IPackageData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2

// @f4 0x1406ae370  shared/ai/BGSNamedPackageData.h:380
namespace ns_BGSPackageDataBasicTemplate_Validate_IAITarget {
class IAITarget;
class TESObjectREFR;
class BSFixedString;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle;

template <class Object, class Handle>
class BSPointerHandle;

template <class Interface, class Value, const BSFixedString& TypeName, unsigned Flags>
class BGSPackageDataBasicTemplate;

extern const BSFixedString kPackageDataRefTypeName;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
typedef BGSPackageDataBasicTemplate<IAITarget, ReferenceHandle, kPackageDataRefTypeName, 0> ReferencePackageData;

bool BGSPackageDataBasicTemplate_Validate_IAITarget(const ReferencePackageData*)
{
    return true;
}
}   // namespace ns_BGSPackageDataBasicTemplate_Validate_IAITarget

// @f4 0x1406ae380  shared/ai/BGSNamedPackageData.h:380
bool BGSPackageDataBasicTemplate_Validate_int(const void* /*packageData*/)
{
    return true;
}

// @f4 0x1406ae390  shared/ai/BGSNamedPackageData.h:380
namespace ns_BGSPackageDataBasicTemplate_Validate_float {
class IPackageData;
class BSFixedString;
extern const BSFixedString kPackageDataFloatTypeName;
extern const float fPackageDataFloatDefault;

template <class Base, class Value, const BSFixedString& TypeName, const Value* DefaultValue>
class BGSPackageDataBasicTemplate;

typedef BGSPackageDataBasicTemplate<IPackageData, float, kPackageDataFloatTypeName,
                                    &fPackageDataFloatDefault> BGSPackageDataFloat;

bool BGSPackageDataBasicTemplate_Validate_float(const BGSPackageDataFloat*)
{
    return true;
}
}   // namespace ns_BGSPackageDataBasicTemplate_Validate_float

// @f4 0x1406ae3a0  shared/ai/BGSNamedPackageData.h:551
namespace ns_BGSPackageDataPointerTemplate_Validate_IPackageData {
class BSFixedString;
class IPackageData;
class PackageTarget;
extern const BSFixedString kPackageDataTargetSelectorTypeName;

template <class Base, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate;

template <>
class BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName> {
public:
    virtual bool Validate() const;
};

bool BGSPackageDataPointerTemplate<IPackageData, PackageTarget, kPackageDataTargetSelectorTypeName>::Validate() const
{
    return true;
}
}   // namespace ns_BGSPackageDataPointerTemplate_Validate_IPackageData

// @f4 0x1406ae3b0  shared/ai/BGSNamedPackageData.h:551
// Always true (a trivial override).
bool BGSPackageDataPointerTemplate_Validate_IPackageDataAIWorldLocationHandle()
{
    return true;
}

// @f4 0x142a560a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData

// @f4 0x142a560d0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSPackageData(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a560e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageData

// @f4 0x142a560f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData

// @f4 0x142a56100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData

// @f4 0x142a56110  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageData);
}

// @f4 0x142a56120  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData

// @f4 0x142a56130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData

// @f4 0x142a56140  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData

// @f4 0x142a56160  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSPackageData {
extern float DEG_1_BGSPackageData;
extern float DEG_15_BGSPackageData;

// Static initialiser: derives the scaled setting from its base value.
void init_DEG_15_BGSPackageData()
{
    DEG_15_BGSPackageData = DEG_1_BGSPackageData * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSPackageData

// @f4 0x142a56180  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSPackageData {
extern float DEG_TO_RAD_BGSPackageData;
extern float DEG_1_BGSPackageData;

void init_DEG_1_BGSPackageData()
{
    DEG_1_BGSPackageData = DEG_TO_RAD_BGSPackageData;
}
}   // namespace ns_init_DEG_1_BGSPackageData

// @f4 0x142a561a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSPackageData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackageData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPackageData, 0);
}

// @f4 0x142a561b0  shared/ai/BGSPackageData.cpp:532
namespace ns_init_autoRegBGSPackageDataBool {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataBool;
    extern uint64_t kPackageDataBoolTypeName;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataBool[];
    void atexit_autoRegBGSPackageDataBool();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a561b0
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataBool;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataBoolTypeName, creator);
        autoRegBGSPackageDataBool = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataBool));
    }
    return atexit(atexit_autoRegBGSPackageDataBool);
}
}   // namespace ns_init_autoRegBGSPackageDataBool

// @f4 0x142a56280  shared/ai/BGSPackageData.cpp:530
namespace ns_init_autoRegBGSPackageDataFloat {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataFloat;
    extern uint64_t kPackageDataFloatTypeName;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataFloat[];
    void atexit_autoRegBGSPackageDataFloat();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56280
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataFloat;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataFloatTypeName, creator);
        autoRegBGSPackageDataFloat = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataFloat));
    }
    return atexit(atexit_autoRegBGSPackageDataFloat);
}
}   // namespace ns_init_autoRegBGSPackageDataFloat

// @f4 0x142a56350  shared/ai/BGSPackageData.cpp:531
namespace ns_init_autoRegBGSPackageDataInt {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataInt;
    extern uint64_t kPackageDataIntTypeName;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataInt[];
    void atexit_autoRegBGSPackageDataInt();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56350
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataInt;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataIntTypeName, creator);
        autoRegBGSPackageDataInt = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataInt));
    }
    return atexit(atexit_autoRegBGSPackageDataInt);
}
}   // namespace ns_init_autoRegBGSPackageDataInt

// @f4 0x142a56420  shared/ai/BGSPackageData.cpp:527
namespace ns_init_autoRegBGSPackageDataLocation {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataLocation;
    extern uint64_t kPackageDataLocationTypeName;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataLocation[];
    void atexit_autoRegBGSPackageDataLocation();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56420
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataLocation;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataLocationTypeName, creator);
        autoRegBGSPackageDataLocation = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataLocation));
    }
    return atexit(atexit_autoRegBGSPackageDataLocation);
}
}   // namespace ns_init_autoRegBGSPackageDataLocation

// @f4 0x142a564f0  shared/ai/BGSPackageData.cpp:539
namespace ns_init_autoRegBGSPackageDataLocationSelector {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern unsigned char AutoRegisterFactory_vftable_BGSPackageDataLocation[];
extern unsigned char AutoRegisterCreator_vftable_BGSPackageDataLocation[];
extern void* autoRegBGSPackageDataLocationSelector;
Object* BSTSingletonImplicit_QInstance_IPackageData();
void* BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(void*, void*, void*);
void* BSFixedString_ctor_char(void*, const char*);
void* BSFixedString_dtor(void*);
void atexit_atonexit(void (*)());
void atexit_autoRegBGSPackageDataLocationSelector();

void init_autoRegBGSPackageDataLocationSelector()
{
    {
        __int64 tmp;
        void* tmp2;
        void* result = BSFixedString_ctor_char(&tmp, "LocationSelector");
        autoRegBGSPackageDataLocationSelector = AutoRegisterFactory_vftable_BGSPackageDataLocation;
        tmp2 = &autoRegBGSPackageDataLocationSelector;
        Object* result2 = BSTSingletonImplicit_QInstance_IPackageData();
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData_2(&result2->m8, result, &tmp2);
        autoRegBGSPackageDataLocationSelector = AutoRegisterCreator_vftable_BGSPackageDataLocation;
        BSFixedString_dtor(&tmp);
    }
    atexit_atonexit(atexit_autoRegBGSPackageDataLocationSelector);
}
}   // namespace ns_init_autoRegBGSPackageDataLocationSelector

// @f4 0x142a56570  shared/ai/BGSPackageData.cpp:534
namespace ns_init_autoRegBGSPackageDataLocationWrapper {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataLocationWrapper;
    extern uint64_t kPackageDataLocationWrapperTypeName;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataLocationWrapper[];
    void atexit_autoRegBGSPackageDataLocationWrapper();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56570
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataLocationWrapper;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataLocationWrapperTypeName, creator);
        autoRegBGSPackageDataLocationWrapper = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataLocationWrapper));
    }
    return atexit(atexit_autoRegBGSPackageDataLocationWrapper);
}
}   // namespace ns_init_autoRegBGSPackageDataLocationWrapper

// @f4 0x142a56640  shared/ai/BGSPackageData.cpp:529
namespace ns_init_autoRegBGSPackageDataRefOLD {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataRefOLD;
    extern uint64_t kPackageDataRefTypeName_2;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataRefOLD[];
    void atexit_autoRegBGSPackageDataRefOLD();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56640
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataRefOLD;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataRefTypeName_2, creator);
        autoRegBGSPackageDataRefOLD = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataRefOLD));
    }
    return atexit(atexit_autoRegBGSPackageDataRefOLD);
}
}   // namespace ns_init_autoRegBGSPackageDataRefOLD

// @f4 0x142a56710  shared/ai/BGSPackageData.cpp:528
namespace ns_init_autoRegBGSPackageDataTargetSelector {
struct BSTScatterTable {
    uint8_t pad[0x1818];
    void* entries;
};

struct LocalBSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
    extern void* autoRegBGSPackageDataTargetSelector;
    extern uint64_t kPackageDataTargetSelectorTypeName_2;
    extern const void* AutoRegisterCreator_vftable_BGSPackageDataTargetSelector[];
    void atexit_autoRegBGSPackageDataTargetSelector();
    int atexit(void (*func)(void));
    LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IPackageData();
    void BSCRC32_GenerateCRC_uint64(uint32_t& outHash, uint64_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint64_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_IPackageData(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint64_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_IPackageData(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSPackageData(table, table->entries, hh, key, value, functor));
    }
}

// Dynamic initializer registering an AutoRegisterCreator into BSTFactoryManager.
// src: PC_PDB_2019 0x142a56710
int InitCreator() {
    {
        void* creator = &autoRegBGSPackageDataTargetSelector;
        LocalBSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_IPackageData();
        InsertEntry(&mgr.table, kPackageDataTargetSelectorTypeName_2, creator);
        autoRegBGSPackageDataTargetSelector = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_BGSPackageDataTargetSelector));
    }
    return atexit(atexit_autoRegBGSPackageDataTargetSelector);
}
}   // namespace ns_init_autoRegBGSPackageDataTargetSelector

// @f4 0x142a567e0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageData {
extern float DEG_15_BGSPackageData;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageData;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageData()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageData = DEG_15_BGSPackageData;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSPackageData

// @f4 0x142a56800  shared/ai/BGSPackageData.cpp:47
namespace ns_init_kPackageDataBoolTypeName {
class BSFixedString;

extern BSFixedString kPackageDataBoolTypeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_kPackageDataBoolTypeName();
extern int atexit_atonexit(void (*cleanup)());

void init_kPackageDataBoolTypeName()
{
    BSFixedString_ctor_char(&kPackageDataBoolTypeName, "Bool");
    atexit_atonexit(atexit_kPackageDataBoolTypeName);
}
}   // namespace ns_init_kPackageDataBoolTypeName

// @f4 0x142a56830  shared/ai/BGSPackageData.cpp:46
namespace ns_init_kPackageDataFloatTypeName {
class BSFixedString;

extern BSFixedString kPackageDataFloatTypeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_kPackageDataFloatTypeName();
extern int atexit_atonexit(void (*cleanup)());

void init_kPackageDataFloatTypeName()
{
    BSFixedString_ctor_char(&kPackageDataFloatTypeName, "Float");
    atexit_atonexit(atexit_kPackageDataFloatTypeName);
}
}   // namespace ns_init_kPackageDataFloatTypeName

// @f4 0x142a56860  shared/ai/BGSPackageData.cpp:48
namespace ns_init_kPackageDataIntTypeName {
extern unsigned char kPackageDataIntTypeName[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_kPackageDataIntTypeName();

void init_kPackageDataIntTypeName()
{
    BSFixedString_ctor_char(kPackageDataIntTypeName, "Int");
    atexit_atonexit(atexit_kPackageDataIntTypeName);
}
}   // namespace ns_init_kPackageDataIntTypeName

// @f4 0x142a56890  shared/ai/BGSPackageData.cpp:49
namespace ns_init_kPackageDataLocationTypeName {
class BSFixedString;

extern BSFixedString kPackageDataLocationTypeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_kPackageDataLocationTypeName();
extern int atexit_atonexit(void (*cleanup)());

void init_kPackageDataLocationTypeName()
{
    BSFixedString_ctor_char(&kPackageDataLocationTypeName, "Location");
    atexit_atonexit(atexit_kPackageDataLocationTypeName);
}
}   // namespace ns_init_kPackageDataLocationTypeName

// @f4 0x142a568c0  shared/ai/BGSPackageData.cpp:51
namespace ns_init_kPackageDataLocationWrapperTypeName {
class BSFixedString;

extern BSFixedString kPackageDataLocationWrapperTypeName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_kPackageDataLocationWrapperTypeName();
extern int atexit_atonexit(void (*cleanup)());

void init_kPackageDataLocationWrapperTypeName()
{
    BSFixedString_ctor_char(&kPackageDataLocationWrapperTypeName, "LocWrapper");
    atexit_atonexit(atexit_kPackageDataLocationWrapperTypeName);
}
}   // namespace ns_init_kPackageDataLocationWrapperTypeName

// @f4 0x142a568f0  shared/ai/BGSPackageData.cpp:45
namespace ns_init_kPackageDataRefTypeName {
extern unsigned char kPackageDataRefTypeName_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_kPackageDataRefTypeName();

void init_kPackageDataRefTypeName()
{
    BSFixedString_ctor_char(kPackageDataRefTypeName_2, "Ref");
    atexit_atonexit(atexit_kPackageDataRefTypeName);
}
}   // namespace ns_init_kPackageDataRefTypeName

// @f4 0x142a56920  shared/ai/BGSPackageData.cpp:50
namespace ns_init_kPackageDataTargetSelectorTypeName {
class BSFixedString;

extern BSFixedString kPackageDataTargetSelectorTypeName_2;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_kPackageDataTargetSelectorTypeName();
extern int atexit_atonexit(void (*cleanup)());

void init_kPackageDataTargetSelectorTypeName()
{
    BSFixedString_ctor_char(&kPackageDataTargetSelectorTypeName_2, "TargetSelector");
    atexit_atonexit(atexit_kPackageDataTargetSelectorTypeName);
}
}   // namespace ns_init_kPackageDataTargetSelectorTypeName

// @f4 0x142bb8430
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPackageData

// @f4 0x142bb8490
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPackageData()
{
}

// @f4 0x142bb84a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPackageData

// @f4 0x142bb84b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPackageData

// @f4 0x142bb84c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSPackageData

// @f4 0x142bb84d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPackageData

// @f4 0x142bb84e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPackageData

// @f4 0x142bb84f0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSPackageData

// @f4 0x142bb8500
namespace ns_atexit_autoRegBGSPackageDataBool {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataBool;

void atexit_autoRegBGSPackageDataBool()
{
    autoRegBGSPackageDataBool = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataBool

// @f4 0x142bb8510
namespace ns_atexit_autoRegBGSPackageDataFloat {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataFloat;

void atexit_autoRegBGSPackageDataFloat()
{
    autoRegBGSPackageDataFloat = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataFloat

// @f4 0x142bb8520
namespace ns_atexit_autoRegBGSPackageDataInt {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataInt;

void atexit_autoRegBGSPackageDataInt()
{
    autoRegBGSPackageDataInt = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataInt

// @f4 0x142bb8530
namespace ns_atexit_autoRegBGSPackageDataLocation {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataLocation;

void atexit_autoRegBGSPackageDataLocation()
{
    autoRegBGSPackageDataLocation = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataLocation

// @f4 0x142bb8540
namespace ns_atexit_autoRegBGSPackageDataLocationSelector {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataLocationSelector;

void atexit_autoRegBGSPackageDataLocationSelector()
{
    autoRegBGSPackageDataLocationSelector = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataLocationSelector

// @f4 0x142bb8550
namespace ns_atexit_autoRegBGSPackageDataLocationWrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataLocationWrapper;

void atexit_autoRegBGSPackageDataLocationWrapper()
{
    autoRegBGSPackageDataLocationWrapper = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataLocationWrapper

// @f4 0x142bb8560
namespace ns_atexit_autoRegBGSPackageDataRefOLD {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataRefOLD;

void atexit_autoRegBGSPackageDataRefOLD()
{
    autoRegBGSPackageDataRefOLD = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataRefOLD

// @f4 0x142bb8570
namespace ns_atexit_autoRegBGSPackageDataTargetSelector {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IPackageData_vftable;
extern void* autoRegBGSPackageDataTargetSelector;

void atexit_autoRegBGSPackageDataTargetSelector()
{
    autoRegBGSPackageDataTargetSelector = &IBSTCreator_IPackageData_vftable;
}
}   // namespace ns_atexit_autoRegBGSPackageDataTargetSelector

// @f4 0x142bb8580
namespace ns_atexit_kPackageDataBoolTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataBoolTypeName;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataBoolTypeName() { BSFixedString_dtor(&kPackageDataBoolTypeName); }
}   // namespace ns_atexit_kPackageDataBoolTypeName

// @f4 0x142bb8590
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataFloatTypeName;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataFloatTypeName() { BSFixedString_dtor(&kPackageDataFloatTypeName); }

// @f4 0x142bb85a0
namespace ns_atexit_kPackageDataIntTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataIntTypeName;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataIntTypeName() { BSFixedString_dtor(&kPackageDataIntTypeName); }
}   // namespace ns_atexit_kPackageDataIntTypeName

// @f4 0x142bb85b0
namespace ns_atexit_kPackageDataLocationTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataLocationTypeName;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataLocationTypeName() { BSFixedString_dtor(&kPackageDataLocationTypeName); }
}   // namespace ns_atexit_kPackageDataLocationTypeName

// @f4 0x142bb85c0
namespace ns_atexit_kPackageDataLocationWrapperTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataLocationWrapperTypeName;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataLocationWrapperTypeName() { BSFixedString_dtor(&kPackageDataLocationWrapperTypeName); }
}   // namespace ns_atexit_kPackageDataLocationWrapperTypeName

// @f4 0x142bb85d0
namespace ns_atexit_kPackageDataRefTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataRefTypeName_2;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataRefTypeName() { BSFixedString_dtor(&kPackageDataRefTypeName_2); }
}   // namespace ns_atexit_kPackageDataRefTypeName

// @f4 0x142bb85e0
namespace ns_atexit_kPackageDataTargetSelectorTypeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kPackageDataTargetSelectorTypeName_2;
void BSFixedString_dtor(void *object);

void atexit_kPackageDataTargetSelectorTypeName() { BSFixedString_dtor(&kPackageDataTargetSelectorTypeName_2); }
}   // namespace ns_atexit_kPackageDataTargetSelectorTypeName
