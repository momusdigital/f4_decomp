// Functions of shared/ai/PackageTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "fields/PackageTarget.h"
#include "types/BGSKeyword.h"
#include "enums/BSContainer.h"

// @f4 0x140729090  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* PackageTarget_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1407290b0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PackageTarget_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PackageTarget_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1407290f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* PackageTarget_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140729100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageTarget_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageTarget_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageTarget_lambda_3917b636_operator_call

// @f4 0x140729150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageTarget_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageTarget_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PackageTarget_lambda_4b841932_operator_call

// @f4 0x1407291b0  game/ai/AIProcess.h:1380
namespace ns_PackageTarget_lambda_e7474d26_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PackageTarget_lambda_e7474d26_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PackageTarget_lambda_e7474d26_operator_call

// @f4 0x1407291e0  game/ai/AIProcess.h:1395
namespace ns_PackageTarget_lambda_dd39800d_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void *object);

int PackageTarget_lambda_dd39800d_operator_call(void *object) {
  BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*reinterpret_cast<void **>(object));
  return BSContainer::Continue;
}
}   // namespace ns_PackageTarget_lambda_dd39800d_operator_call

// @f4 0x140729200  shared/ai/PackageTarget.cpp:116
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10(uint8_t* fields) {
    fields[0] = 0x2;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    return fields;
}

// @f4 0x140729220  shared/ai/PackageTarget.cpp:139
namespace ns_PackageTarget_ctor_PACK_TARG_FILE {

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE)
struct PACK_TARG_FILE
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
    float fPadding;     // 0c
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729220
PackageTarget::PackageTarget(PACK_TARG_FILE* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace ns_PackageTarget_ctor_PACK_TARG_FILE

// @f4 0x140729300  shared/ai/PackageTarget.cpp:181
namespace ns_PackageTarget_ctor_PACK_TARG_FILE_ALT {

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE_ALT)
struct PACK_TARG_FILE_ALT
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE_ALT* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729300
PackageTarget::PackageTarget(PACK_TARG_FILE_ALT* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace ns_PackageTarget_ctor_PACK_TARG_FILE_ALT

// @f4 0x1407293e0  shared/ai/PackageTarget.cpp:219
// Does nothing (an empty override or callback).
void PackageTarget_dtor()
{
}

// @f4 0x1407293f0  shared/ai/PackageTarget.cpp:228
namespace ns_PackageTarget_GetRef {
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

// A form as this code reads it: flags at +0x28.
struct TESObjectREFR {
    char unk00[0x28];   // 00
    uint32_t m_uiRefCount;     // 28
};

// What a target is resolved against: the subject reference and the package data.
class TESQuest;
struct AITargetContext {
    void* rUser;      // 00
    TESQuest* pQuest;      // 08
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the invalid handle

TESObjectREFR* TESObjectREFR_GetLinkedRef(void* subject, void* form);                              // the subject's matching form
T93F0Handle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(T93F0Handle* handle, TESObjectREFR* form);                  // the handle of a form
T93F0Handle* TESQuest_GetAliasedRef(void* package, T93F0Handle* handle, uint32_t index);    // a package target's handle
T93F0Handle* TESQuest_GetAliasCollectionRef(void* package, T93F0Handle* handle, uint32_t index, uint32_t unk);  // a package target's handle
T93F0Handle* TESObjectREFR_GetHandle(void* reference, T93F0Handle* handle);                 // a reference's handle

// src: reasoned name (a procedure target; the real name is not known yet).
// A target: its kind (0-8) and what it names.
class PackageTarget {
public:
    uint8_t kind;        // 00
    char unk01[0x07];    // 01
    void* pObject;          // 08
    uint32_t iValue;      // 10

    T93F0Handle PackageTarget_GetRef(AITargetContext* context);
};

inline void* T93F0FormOf(const PackageTarget* target)
{
    return target->kind == 3 ? target->pObject : NULL;
}

// The reference handle the target names in the context: a stored handle (kind 0), the subject's matching form
// (kind 3, invalid when that form has none of the low ten flag bits set), a package target (kinds 4 and 8) or the
// subject (kinds 5 and 6); any other kind gives the invalid handle.
T93F0Handle PackageTarget::PackageTarget_GetRef(AITargetContext* arContext)
{
    T93F0Handle made;
    T93F0Handle found4;
    T93F0Handle found8;
    T93F0Handle subject5;
    T93F0Handle subject6;
    T93F0Handle handle;
    handle.value = BSUntypedPointerHandle_21_5_hNull;
    switch (kind) {
    case 0:
        handle.value = *reinterpret_cast<uint32_t*>(&pObject);
        return handle;
    case 3: {
        TESObjectREFR* form = TESObjectREFR_GetLinkedRef(arContext->rUser, T93F0FormOf(this));
        if (form && !(form->m_uiRefCount & 0x3FF)) {
            handle.value = BSUntypedPointerHandle_21_5_hNull;
            return handle;
        }
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&made, form);
        handle = made;
        return handle;
    }
    case 4:
        if (arContext->pQuest) {
            handle = *TESQuest_GetAliasedRef(arContext->pQuest, &found4, *reinterpret_cast<uint32_t*>(&pObject));
            return handle;
        }
        break;
    case 8:
        if (arContext->pQuest) {
            handle = *TESQuest_GetAliasCollectionRef(arContext->pQuest, &found8, *reinterpret_cast<uint32_t*>(&pObject), iValue);
            return handle;
        }
        break;
    case 5:
        handle = *TESObjectREFR_GetHandle(arContext->rUser, &subject5);
        break;
    case 6:
        handle = *TESObjectREFR_GetHandle(arContext->rUser, &subject6);
        break;
    }
    return handle;
}
}   // namespace ns_PackageTarget_GetRef

// @f4 0x140729520  shared/ai/PackageTarget.cpp:330
namespace ns_PackageTarget_GetTargType {
// Stand-in for the object whose byte field at 0x0 is read.
struct PackageTarget {
    uint8_t eTargType;
    uint8_t GetTargType();
};

uint8_t PackageTarget::GetTargType()
{
    return eTargType;
}
}   // namespace ns_PackageTarget_GetTargType

// @f4 0x140729530  shared/ai/PackageTarget.cpp:355
namespace ns_PackageTarget_GetTargObject {
class TESForm;
struct PackageTarget {
    unsigned char eTargType;
    char m_pad_0x1[0x7];
    void* pObject;
    void* GetTargObject();
};

void* PackageTarget::GetTargObject() { return eTargType == 1 ? pObject : 0; }
}   // namespace ns_PackageTarget_GetTargObject

// @f4 0x140729550  shared/ai/PackageTarget.cpp:370
// Reasoned: a typed value; the 32-bit payload when the type is 2, else 0.
struct PackageTarget_GetTargObjectType_Value
{
    uint32_t PackageTarget_GetTargObjectType() const;

    uint8_t  type;  // 0x00
    uint8_t  unk01[7];
    uint32_t value; // 0x08
};

uint32_t PackageTarget_GetTargObjectType_Value::PackageTarget_GetTargObjectType() const
{
    return type == 2 ? value : 0;
}

// @f4 0x140729570  shared/ai/PackageTarget.cpp:383
// Reasoned: a typed value; the 32-bit payload when the type is 4, else -1.
struct PackageTarget_GetTargRefAlias_Value
{
    int32_t PackageTarget_GetTargRefAlias() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t PackageTarget_GetTargRefAlias_Value::PackageTarget_GetTargRefAlias() const
{
    return type == 4 ? value : -1;
}

// @f4 0x140729590  shared/ai/PackageTarget.cpp:392
// Reasoned: a typed value; the 32-bit payload when the type is 8, else -1.
struct PackageTarget_GetTargRefCollectionAlias_Value
{
    int32_t PackageTarget_GetTargRefCollectionAlias() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t PackageTarget_GetTargRefCollectionAlias_Value::PackageTarget_GetTargRefCollectionAlias() const
{
    return type == 8 ? value : -1;
}

// @f4 0x1407295b0  shared/ai/PackageTarget.cpp:401
// Reasoned: a typed value; the 32-bit payload when the type is 5, else -1.
struct PackageTarget_GetTargInterruptData_Value
{
    int32_t PackageTarget_GetTargInterruptData() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t PackageTarget_GetTargInterruptData_Value::PackageTarget_GetTargInterruptData() const
{
    return type == 5 ? value : -1;
}

// @f4 0x1407295d0  shared/ai/PackageTarget.cpp:411
// The object whose value this accessor returns.
struct Holder
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint32_t value; // 10
};

// Returns the object's value.
uint32_t PackageTarget_GetTargValue(Holder* self)
{
    return self->value;
}

// @f4 0x1407295e0  shared/ai/PackageTarget.cpp:417
namespace ns_PackageTarget_GetTargLinkedRefKeyword {
class BGSKeyword;
struct PackageTarget {
    unsigned char eTargType;
    char m_pad_0x1[0x7];
    void* pObject;
    void* GetTargLinkedRefKeyword();
};

void* PackageTarget::GetTargLinkedRefKeyword() { return eTargType == 3 ? pObject : 0; }
}   // namespace ns_PackageTarget_GetTargLinkedRefKeyword

// @f4 0x140729600  shared/ai/PackageTarget.cpp:423
struct PackageTarget {
    unsigned char eTargType;
    char m_pad_0x1[0x7];
    void* pObject;
    void* GetTargKeyword();
};

void* PackageTarget::GetTargKeyword() { return eTargType == 7 ? pObject : 0; }

// @f4 0x140729620  shared/ai/PackageTarget.cpp:432
namespace ns_PackageTarget_SetTargType {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729620
void PackageTarget::SetTargType(PACK_TARG_TYPE aeType)
{
    if (eTargType == aeType)
        return;
    eTargType = (uint8_t)aeType;
    switch (eTargType) {
    case 0:
        iRefHandle = 0;
        break;
    case 1:
        pObject = 0;
        break;
    case 2:
        eObjType = (PACKAGE_OBJECT_TYPE)0;
        break;
    case 4:
        uiAliasID = (uint32_t)-1;
        break;
    case 5:
        eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
        break;
    case 6:
        iRefHandle = 0;
        break;
    case 8:
        uiAliasID = 0;
        break;
    }
}
}   // namespace ns_PackageTarget_SetTargType

// @f4 0x1407296a0  shared/ai/PackageTarget.cpp:474
namespace ns_PackageTarget_SetTargReference {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t* out);

struct TESObjectREFR {
    uint8_t unk00[0x28];
    uint32_t m_uiRefCount;
};

extern "C" void PackageTarget_SetTargReference(uint8_t* self, TESObjectREFR* apRef)
{
    uint32_t value;
    if (apRef != nullptr && (apRef->m_uiRefCount & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value);
    }
    if (*self == 0) {
        *(uint32_t *)&((fields::PackageTarget *)self)->eInterruptTarg = value;
    }
}
}   // namespace ns_PackageTarget_SetTargReference

// @f4 0x1407296f0  shared/ai/PackageTarget.cpp:479
// Reasoned: a typed value; stores the 32-bit payload only for type 0.
struct PackageTarget_SetTargReference_BSPointerHandle_Value
{
    void PackageTarget_SetTargReference_BSPointerHandle(const uint32_t& v);

    uint8_t  type;  // 0x00
    uint8_t  unk01[7];
    uint32_t value; // 0x08
};

void PackageTarget_SetTargReference_BSPointerHandle_Value::PackageTarget_SetTargReference_BSPointerHandle(const uint32_t& v)
{
    if (type == 0)
        value = v;
}

// @f4 0x140729710  shared/ai/PackageTarget.cpp:492
// Reasoned: a typed value; the setter only stores when the type is 1.
struct PackageTarget_SetTargObject_Value
{
    void PackageTarget_SetTargObject(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void PackageTarget_SetTargObject_Value::PackageTarget_SetTargObject(void* v)
{
    if (type == 1)
        value = v;
}

// @f4 0x140729730  shared/ai/PackageTarget.cpp:505
namespace ns_PackageTarget_SetTargObjectType {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct PackageTarget
{
	unsigned char eTargType;  // 00
	int unk04;             // 04
	int iRefHandle;           // 08

	void PackageTarget_SetTargObjectType(int a_value);
};

// Stores the value only when the kind is 2.
void PackageTarget::PackageTarget_SetTargObjectType(int aeType)
{
	if (eTargType == 2)
		iRefHandle = aeType;
}
}   // namespace ns_PackageTarget_SetTargObjectType

// @f4 0x140729740  shared/ai/PackageTarget.cpp:517
namespace ns_PackageTarget_SetTargRefAlias {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct PackageTarget
{
	unsigned char eTargType;  // 00
	int unk04;             // 04
	int iRefHandle;           // 08

	void PackageTarget_SetTargRefAlias(unsigned int a_value);
};

// Stores the value only when the kind is 4.
void PackageTarget::PackageTarget_SetTargRefAlias(unsigned int auiAliasID)
{
	if (eTargType == 4)
		iRefHandle = auiAliasID;
}
}   // namespace ns_PackageTarget_SetTargRefAlias

// @f4 0x140729750  shared/ai/PackageTarget.cpp:529
// Reasoned: a typed value; for type 8 stores two 32-bit parts.
struct PackageTarget_SetTargRefCollectionAlias_Value
{
    void PackageTarget_SetTargRefCollectionAlias(uint32_t first, uint32_t second);

    uint8_t  type;    // 0x00
    uint8_t  unk01[7];
    uint32_t first;   // 0x08
    uint32_t unk0C;
    uint32_t second;  // 0x10
};

void PackageTarget_SetTargRefCollectionAlias_Value::PackageTarget_SetTargRefCollectionAlias(uint32_t a, uint32_t b)
{
    if (type == 8)
    {
        first = a;
        second = b;
    }
}

// @f4 0x140729770  shared/ai/PackageTarget.cpp:542
namespace ns_PackageTarget_SetTargInterruptData {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct PackageTarget
{
	unsigned char eTargType;  // 00
	int unk04;             // 04
	int iRefHandle;           // 08

	void PackageTarget_SetTargInterruptData(int a_value);
};

// Stores the value only when the kind is 5.
void PackageTarget::PackageTarget_SetTargInterruptData(int aeTarg)
{
	if (eTargType == 5)
		iRefHandle = aeTarg;
}
}   // namespace ns_PackageTarget_SetTargInterruptData

// @f4 0x140729780  shared/ai/PackageTarget.cpp:553
namespace ns_PackageTarget_SetTargValue {
// Stand-in for the object whose int field at 0x10 is written.
struct PackageTarget {
    uint64_t unk00;
    uint64_t pObject;
    int iValue;
    void SetTargValue(int value);
};

void PackageTarget::SetTargValue(int aiValue)
{
    iValue = aiValue;
}
}   // namespace ns_PackageTarget_SetTargValue

// @f4 0x140729790  shared/ai/PackageTarget.cpp:560
// Reasoned: a typed value; the setter only stores when the type is 3.
struct PackageTarget_SetTargLinkedRefKeyword_Value
{
    void PackageTarget_SetTargLinkedRefKeyword(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void PackageTarget_SetTargLinkedRefKeyword_Value::PackageTarget_SetTargLinkedRefKeyword(void* v)
{
    if (type == 3)
        value = v;
}

// @f4 0x1407297b0  shared/ai/PackageTarget.cpp:568
// Reasoned: a typed value; the setter only stores when the type is 7.
struct PackageTarget_SetTargKeyword_Value
{
    void PackageTarget_SetTargKeyword(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void PackageTarget_SetTargKeyword_Value::PackageTarget_SetTargKeyword(void* v)
{
    if (type == 7)
        value = v;
}

// @f4 0x1407297d0  shared/ai/PackageTarget.cpp:579
namespace ns_PackageTarget_Copy {

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void Copy(PackageTarget* apCopy);

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef)
    {
        if (eTargType == 0)
            iRefHandle = ahRef.m_handle.m_handle;
    }
    void SetTargObject(TESForm* apObject)
    {
        if (eTargType == 1)
            pObject = apObject;
    }
    void SetTargObjectType(PACKAGE_OBJECT_TYPE aeType)
    {
        if (eTargType == 2)
            eObjType = aeType;
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }
    int32_t GetTargValue() const { return iValue; }

    // src: reasoned name (alias target accessors, types 4 and 8)
    uint32_t GetTargAlias() const { return eTargType == 4 ? uiAliasID : (uint32_t)-1; }
    void SetTargAlias(uint32_t auiAliasID)
    {
        if (eTargType == 4)
            uiAliasID = auiAliasID;
    }
    // src: reasoned name (alias collection target with a count, type 8)
    uint32_t GetTargAliasCollection() const { return eTargType == 8 ? uiAliasID : (uint32_t)-1; }
    void SetTargAliasCollection(uint32_t auiAliasID, int32_t aiCount)
    {
        if (eTargType == 8) {
            uiAliasID = auiAliasID;
            iValue = aiCount;
        }
    }
    // src: reasoned name (interrupt target accessors, type 5)
    PACK_INTERRUPT_TARGET GetTargInterrupt() const { return eTargType == 5 ? eInterruptTarg : (PACK_INTERRUPT_TARGET)-1; }
    void SetTargInterrupt(PACK_INTERRUPT_TARGET aeTarget)
    {
        if (eTargType == 5)
            eInterruptTarg = aeTarget;
    }
    // src: reasoned name (reference-or-object target accessors, type 3)
    TESForm* GetTargRefOrObj() const { return eTargType == 3 ? pRefOrObj : 0; }
    void SetTargRefOrObj(TESForm* apForm)
    {
        if (eTargType == 3)
            pRefOrObj = apForm;
    }
    // src: reasoned name (keyword-style object target accessors, type 7)
    TESForm* GetTargKeywordObject() const { return eTargType == 7 ? pObject : 0; }
    void SetTargKeywordObject(TESForm* apForm)
    {
        if (eTargType == 7)
            pObject = apForm;
    }
    // src: reasoned name (object target accessor, type 1)
    TESForm* GetTargObject() const { return eTargType == 1 ? pObject : 0; }
    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:
    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407297d0
void PackageTarget::Copy(PackageTarget* apCopy)
{
    if (!apCopy)
        return;
    SetTargType((PACK_TARG_TYPE)apCopy->eTargType);
    SetTargReference(apCopy->GetTargReference());
    SetTargObject(apCopy->GetTargObject());
    SetTargObjectType(apCopy->GetTargObjectType());
    SetTargAlias(apCopy->GetTargAlias());
    SetTargAliasCollection(apCopy->GetTargAliasCollection(), apCopy->GetTargValue());
    SetTargValue(apCopy->GetTargValue());
    SetTargInterrupt(apCopy->GetTargInterrupt());
    SetTargRefOrObj(apCopy->GetTargRefOrObj());
    SetTargKeywordObject(apCopy->GetTargKeywordObject());
}
}   // namespace ns_PackageTarget_Copy

// @f4 0x1407298c0  shared/ai/PackageTarget.cpp:602
namespace ns_PackageTarget_Compare {

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    bool Compare(PackageTarget* apCompare);

    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407298c0
bool PackageTarget::Compare(PackageTarget* apCompare)
{
    if (!apCompare)
        return true;
    if (eTargType != apCompare->eTargType)
        return true;
    if (GetTargReference() != apCompare->GetTargReference())
        return true;
    if ((eTargType == 1 ? pObject : 0) != (apCompare->eTargType == 1 ? apCompare->pObject : 0))
        return true;
    if (GetTargObjectType() != apCompare->GetTargObjectType())
        return true;
    if ((eTargType == 4 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 4 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if ((eTargType == 8 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 8 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if (iValue != apCompare->iValue)
        return true;
    if ((eTargType == 3 ? pRefOrObj : 0) != (apCompare->eTargType == 3 ? apCompare->pRefOrObj : 0))
        return true;
    if ((eTargType == 7 ? pObject : 0) != (apCompare->eTargType == 7 ? apCompare->pObject : 0))
        return true;
    return false;
}
}   // namespace ns_PackageTarget_Compare

// @f4 0x140729a00  shared/ai/PackageTarget.cpp:696
namespace ns_PackageTarget_InitItem {
class TESFile;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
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
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    // src: reasoned name (slot 57, called on the owner when a target form is missing)
    virtual void MarkMissingForm();

    static TESForm* GetFormByNumericID(uint32_t formID);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    TESFile* GetFile(int32_t index);

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;       // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    explicit BSPointerHandle(T* apPointer);

    Handle m_handle;
};


// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull;
    }
}

// src: symbol map (TESPackage)
class TESPackage : public TESForm
{
public:
    // src: callee placeholder (TESPackage member at 0x140718fa0)
    void QInterruptOverrideType();
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void InitItem(TESForm* apOwner);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729a00
void PackageTarget::InitItem(TESForm* apOwner)
{
    switch (eTargType) {
    case 0:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uitempint));
            if (!ref) {
                if (apOwner)
                    apOwner->MarkMissingForm();
            } else {
                // the game creates the reference's handle once here as well; the result is not used
                BSPointerHandle<TESObjectREFR> check(ref);
            }
            BSPointerHandle<TESObjectREFR> handle(ref);
            iRefHandle = handle.m_handle.m_handle;
        }
        break;
    case 1:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pObject = TESForm::GetFormByNumericID(uitempint);
            if (!pObject && apOwner)
                apOwner->MarkMissingForm();
        }
        break;
    case 3:
    case 7:
        if (iRefHandle) {
            uint32_t uitempint = iRefHandle;
            if (apOwner) {
                TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
                pObject = TESForm::GetFormByNumericID(uitempint);
            }
        }
        break;
    case 5:
        if (apOwner->formType == 0x52)
            static_cast<TESPackage*>(apOwner)->QInterruptOverrideType();
        break;
    }
}
}   // namespace ns_PackageTarget_InitItem

// @f4 0x140729fe0  shared/ai/PackageTarget.cpp:2075
namespace ns_PackageTarget_SaveGame {

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> handle, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729fe0
void PackageTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(eTargType);
    apSaveGameBuffer->Write(iValue);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            apSaveGameBuffer->SaveFormID(handle, 0);
        }
        break;
    case 1:
    case 3:
    case 7:
        apSaveGameBuffer->SaveFormID(pObject, 0);
        break;
    case 4:
    case 8:
        apSaveGameBuffer->Write(uiAliasID);
        break;
    case 2:
    case 5:
        apSaveGameBuffer->SaveDataEndian(&eObjType, 4, 4, 0);
        break;
    }
}
}   // namespace ns_PackageTarget_SaveGame

// @f4 0x14072a110  shared/ai/PackageTarget.cpp:2106
namespace ns_PackageTarget_LoadGame {

// src: symbol map (TESForm)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = 0; }
    Handle m_handle;
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    bool LoadFormID(uint32_t& formID);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x14072a110
void PackageTarget::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&eTargType, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&iValue, 4, 4);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> href;
            apLoadGameBuffer->LoadFormID(href);
            iRefHandle = href.m_handle.m_handle;
        }
        break;
    case 1:
    case 3:
    case 7:
        {
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            pObject = TESForm::GetFormByNumericID(formID);
        }
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        apLoadGameBuffer->LoadDataEndian(&uiAliasID, 4, 4);
        break;
    }
}
}   // namespace ns_PackageTarget_LoadGame

// @f4 0x14072a210  shared/ai/PackageTarget.cpp:340
namespace ns_PackageTarget_GetTargReference {
// Value supplied when a flagged entry does not carry its own value.
extern int32_t BSUntypedPointerHandle_21_5_hNull;

struct FlagValue {
    bool useDefault;
    uint8_t reserved[7];
    int32_t value;
};

// Copies the entry's value (or the shared default) into out and returns out.
int32_t* PackageTarget_GetTargReference(FlagValue* entry, int32_t* out) {
    if (!entry->useDefault) {
        *out = entry->value;
    } else {
        *out = BSUntypedPointerHandle_21_5_hNull;
    }
    return out;
}
}   // namespace ns_PackageTarget_GetTargReference

// @f4 0x14072a230  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int PackageTarget_lambda_2c6b63e3_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14072a260  shared/tesforms/character/BGSBaseAlias.h:166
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
int PackageTarget_lambda_2c6b63e3_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14072a2a0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageTarget_lambda_6d415dce_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14072a320  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageTarget_lambda_b31169c4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageTarget_lambda_b31169c4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageTarget_lambda_b31169c4_operator_call

// @f4 0x14072a3d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageTarget_lambda_0c7e7b2e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PackageTarget_lambda_0c7e7b2e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageTarget_lambda_0c7e7b2e_operator_call

// @f4 0x14072a3f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageTarget_lambda_0c7e7b2e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PackageTarget_lambda_0c7e7b2e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageTarget_lambda_0c7e7b2e_helper_func_cdecl

// @f4 0x14072a440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageTarget_lambda_46ff9643_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageTarget_lambda_46ff9643_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PackageTarget_lambda_46ff9643_operator_call

// @f4 0x14072a490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageTarget_lambda_46ff9643_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageTarget_lambda_46ff9643_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PackageTarget_lambda_46ff9643_helper_func_cdecl

// @f4 0x14072a550  game/ai/AIProcess.h:1441
namespace ns_PackageTarget_lambda_e3fd9796_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PackageTarget_lambda_e3fd9796_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PackageTarget_lambda_e3fd9796_operator_call

// @f4 0x14072a590  game/ai/AIProcess.h:1453
namespace ns_PackageTarget_lambda_f7e52a99_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PackageTarget_lambda_f7e52a99_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PackageTarget_lambda_f7e52a99_operator_call

// @f4 0x14072a5d0  game/ai/AIProcess.h:1441
namespace ns_PackageTarget_lambda_051422f2_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PackageTarget_lambda_051422f2_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PackageTarget_lambda_051422f2_operator_call

// @f4 0x142a63450  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageTarget {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageTarget();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageTarget() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageTarget);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageTarget

// @f4 0x142a63480  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PackageTarget()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a63490  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget

// @f4 0x142a634a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget

// @f4 0x142a634b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget

// @f4 0x142a634c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget

// @f4 0x142a634d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget

// @f4 0x142a634e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget

// @f4 0x142a634f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PackageTarget {
extern float DEG_1_PackageTarget;
extern float DEG_15_PackageTarget;

// Derives one global setting from another at startup.
void init_DEG_15_PackageTarget()
{
    DEG_15_PackageTarget = DEG_1_PackageTarget * 15.0f;
}
}   // namespace ns_init_DEG_15_PackageTarget

// @f4 0x142a63510  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PackageTarget;
extern float DEG_1_PackageTarget;

void init_DEG_1_PackageTarget()
{
    DEG_1_PackageTarget = DEG_TO_RAD_PackageTarget;
}

// @f4 0x142a63530  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PackageTarget[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PackageTarget()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PackageTarget, 0);
}

// @f4 0x142a63540  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PackageTarget {
extern float fHk2BSScaleSC_PackageTarget;
extern float fBS2HkScaleSC_PackageTarget;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PackageTarget()
{
    fBS2HkScaleSC_PackageTarget = 1.0f / fHk2BSScaleSC_PackageTarget;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PackageTarget

// @f4 0x142a63560  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PackageTarget {
extern float DEG_15_PackageTarget;
extern float fMaxAngleToConsiderForwardC_PackageTarget;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PackageTarget()
{
    fMaxAngleToConsiderForwardC_PackageTarget = DEG_15_PackageTarget;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PackageTarget

// @f4 0x142a63580  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageTarget {
extern float DEG_15_PackageTarget;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageTarget;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageTarget()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageTarget = DEG_15_PackageTarget;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageTarget

// @f4 0x142a635a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PackageTarget {
extern float DEG_1_PackageTarget;
extern float fSmallAngleS_PackageTarget;

void init_Movement_Constants_fSmallAngleS_PackageTarget()
{
    fSmallAngleS_PackageTarget = DEG_1_PackageTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PackageTarget

// @f4 0x142a635c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PackageTarget {
extern float DEG_1_PackageTarget;
extern float fSmallAngleSpeedS_PackageTarget;

void init_Movement_Constants_fSmallAngleSpeedS_PackageTarget()
{
    fSmallAngleSpeedS_PackageTarget = DEG_1_PackageTarget;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PackageTarget

// @f4 0x142a635e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PackageTarget {
extern float fBS2HkScaleSC_PackageTarget;
extern float vBS2HkScaleSC_PackageTarget;
extern float vBS2HkScaleSC_m128_f32_1_PackageTarget;
extern float vBS2HkScaleSC_m128_f32_2_PackageTarget;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PackageTarget()
{
    vBS2HkScaleSC_PackageTarget = fBS2HkScaleSC_PackageTarget;
    vBS2HkScaleSC_m128_f32_1_PackageTarget = fBS2HkScaleSC_PackageTarget;
    vBS2HkScaleSC_m128_f32_2_PackageTarget = fBS2HkScaleSC_PackageTarget;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PackageTarget

// @f4 0x142a63610  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_PackageTarget;
extern float vHk2BSScaleSC_PackageTarget;
extern float vHk2BSScaleSC_m128_f32_1_PackageTarget;
extern float vHk2BSScaleSC_m128_f32_2_PackageTarget;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PackageTarget()
{
    vHk2BSScaleSC_PackageTarget = fHk2BSScaleSC_PackageTarget;
    vHk2BSScaleSC_m128_f32_1_PackageTarget = fHk2BSScaleSC_PackageTarget;
    vHk2BSScaleSC_m128_f32_2_PackageTarget = fHk2BSScaleSC_PackageTarget;
}

// @f4 0x142bbce70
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

// @f4 0x142bbced0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageTarget

// @f4 0x142bbcee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageTarget

// @f4 0x142bbcef0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageTarget

// @f4 0x142bbcf00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageTarget

// @f4 0x142bbcf10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageTarget

// @f4 0x142bbcf20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageTarget
