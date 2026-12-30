// Functions of shared/ai/PackageLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <string.h>
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/IAIWorldLocation.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/TESObjectCELL.h"
#include "types/PACK_LOC_FILE.h"
#include "types/TESFaction.h"
#include "types/BGSListForm.h"
#include "types/TESActorBaseData.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocation.h"
#include "types/PackageLocation.h"
#include "enums/BSContainer.h"

// @f4 0x140726450  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageLocation_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageLocation_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageLocation_lambda_3917b636_operator_call

// @f4 0x1407264a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageLocation_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PackageLocation_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PackageLocation_lambda_4b841932_operator_call

// @f4 0x1407264f0  shared/ai/PackageLocation.cpp:118
namespace ns_PackageLocation_ctor {
#pragma pack(push, 1)
struct PackageLocation
{
	void** pVtable;
	unsigned char eLocType;
	char pad09[0x3];
	unsigned __int64 uc;
	char pad14[0x4];
	unsigned __int64 pObject;
};
#pragma pack(pop)
extern void* PackageLocation_vftable[];

PackageLocation* PackageLocation_ctor(PackageLocation* apThis)
{
	apThis->eLocType = 3;
	apThis->pVtable = PackageLocation_vftable;
	apThis->uc = 0;
	apThis->pObject = 0;
	return apThis;
}
}   // namespace ns_PackageLocation_ctor

// @f4 0x140726520  shared/ai/PackageLocation.cpp:127
namespace ns_PackageLocation_ctor_PACK_LOC_FILE {

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};


// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    PackageLocation(PACK_LOC_FILE* apPLFile);
    virtual ~PackageLocation();

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726520
PackageLocation::PackageLocation(PACK_LOC_FILE* apPLFile)
{
    eLocType = apPLFile->eLocType;
    iRad = apPLFile->iRadius;
    uiRefCollectionIndex = apPLFile->uiRefCollectionIndex;
    switch (eLocType) {
    case 1:
        pCell = (TESObjectCELL*)(uintptr_t)apPLFile->iFormID;
        iRad = 0;
        break;
    case 0:
    case 5:
    case 8:
    case 9:
    case 10:
    case 14:
        uiAliasID = apPLFile->iFormID;
        break;
    case 4:
    case 6:
        pObject = (TESForm*)(uintptr_t)apPLFile->iFormID;
        break;
    case 2:
    case 3:
    case 12:
    case 13:
        pObject = 0;
        break;
    case 11:
        uiPackDataUID = (uint8_t)apPLFile->iFormID;
        break;
    }
}
}   // namespace ns_PackageLocation_ctor_PACK_LOC_FILE

// @f4 0x1407265f0  shared/ai/PackageLocation.cpp:186
namespace ns_PackageLocation_dtor {
struct PackageLocation
{
	void** pVtable;
	unsigned char eLocType;
	char pad09[0x3];
	unsigned int iRad;
	char pad10[0x8];
	unsigned __int64 pObject;
};
extern void* IAIWorldLocationHandle_vftable[];

void PackageLocation_dtor(PackageLocation* apThis)
{
	apThis->eLocType = 0xff;
	apThis->iRad = 0;
	apThis->pObject = 0;
	apThis->pVtable = IAIWorldLocationHandle_vftable;
}
}   // namespace ns_PackageLocation_dtor

// @f4 0x140726610  shared/ai/PackageLocation.cpp:651
namespace ns_PackageLocation_GetLocType {
struct PackageLocation {
    uint64_t unk00;
    int8_t eLocType;
    int GetLocType();
};

int PackageLocation::GetLocType() {
    return eLocType;
}
}   // namespace ns_PackageLocation_GetLocType

// @f4 0x140726620  shared/ai/PackageLocation.cpp:664
namespace ns_PackageLocation_SetLocType {
class TESObjectCELL;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};


// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    void SetLocType(PACK_LOC_TYPE aeType);

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726620
void PackageLocation::SetLocType(PACK_LOC_TYPE aeLoctype)
{
    if (aeLoctype == eLocType)
        return;
    eLocType = (char)aeLoctype;
    uiRefCollectionIndex = 0;
    switch (eLocType) {
    case 0:
        iRefHandle = 0;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 12:
        pObject = 0;
        break;
    case 1:
    case 13:
        pObject = 0;
        iRad = 0;
        break;
    case 8:
    case 9:
    case 14:
        uiAliasID = (uint32_t)-1;
        break;
    case 10:
        eInterruptLoc = (PACK_INTERRUPT_LOCATION)-1;
        break;
    case 11:
        uiPackDataUID = (uint8_t)-1;
        break;
    }
}
}   // namespace ns_PackageLocation_SetLocType

// @f4 0x1407266d0  shared/ai/PackageLocation.cpp:740
namespace ns_PackageLocation_SetRadius {
struct PackageLocation {
    uint8_t pad0[0x8];
    int8_t eLocType;
    uint8_t pad9[0x3];
    uint32_t iRad;
    void SetRadius(uint32_t val);
};

void PackageLocation::SetRadius(uint32_t aiRad)
{
    int8_t t = eLocType;
    if (t != -1 && t != 1 && t != 13) {
        iRad = aiRad;
    }
}
}   // namespace ns_PackageLocation_SetRadius

// @f4 0x140726700  shared/ai/PackageLocation.cpp:949
namespace ns_PackageLocation_GetLocReference {
struct RefObject {
    void** vtable;
    volatile long refCount;
};
struct TESObjectREFR {
    uint8_t base[32];
    RefObject refObject;
};
struct PointerHandle { uint32_t handle; };
struct NiPointerRef { TESObjectREFR* ptr; };
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const PointerHandle* aHandle, NiPointerRef* aOut);

struct PackageLocation {
    uint8_t base[8];
    char eLocType;
    uint8_t pad[15];
    uint32_t iRefHandle;
    TESObjectREFR* GetLocReference() const;
};
// src: PC_PDB_2019 0x140726700
TESObjectREFR* PackageLocation::GetLocReference() const
{

    TESObjectREFR* p = nullptr;
    if (eLocType == 0) {
        PointerHandle handle = { iRefHandle };
        NiPointerRef spref = { nullptr };
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &spref);
        p = spref.ptr;
        if (p) {
            RefObject* ro = &p->refObject;
            uint32_t n = (uint32_t)_InterlockedDecrement(&ro->refCount);
            if ((n & 0x3ff) == 0) {
                void** vt = ro->vtable;
                ((void(*)(RefObject*))vt[1])(ro);
            }
        }
    }
    return p;
}
}   // namespace ns_PackageLocation_GetLocReference

// @f4 0x140726790  shared/ai/PackageLocation.cpp:1009
namespace ns_PackageLocation_GetLocCell {
class TESObjectCELL;
struct PackageLocation {
    char m_pad_0x0[0x8];
    unsigned char eLocType;
    char m_pad_0x9[0xf];
    void* pObject;
    void* GetLocCell();
};

void* PackageLocation::GetLocCell() { return eLocType == 1 ? pObject : 0; }
}   // namespace ns_PackageLocation_GetLocCell

// @f4 0x1407267b0  shared/ai/PackageLocation.cpp:1037
namespace ns_PackageLocation_GetLocObject {
class TESForm;
struct PackageLocation {
    char m_pad_0x0[0x8];
    unsigned char eLocType;
    char m_pad_0x9[0xf];
    void* pObject;
    void* GetLocObject();
};

void* PackageLocation::GetLocObject() { return eLocType == 4 ? pObject : 0; }
}   // namespace ns_PackageLocation_GetLocObject

// @f4 0x1407267d0  shared/ai/PackageLocation.cpp:1068
// Returns the stored index when the record is of kind 0xA, otherwise -1.
int PackageLocation_GetLocInterruptData(void* apRecord)
{
    if (*((unsigned char*)apRecord + 8) == 0xA)
        return *((int*)((char*)apRecord + 0x18));
    return -1;
}

// @f4 0x1407267f0  shared/ai/PackageLocation.cpp:1091
// Reasoned: a typed value (type at 0x08); the byte payload when the type is 11, else 0xFF.
struct PackageLocation_GetPackageTargetUID_Value
{
    uint8_t PackageLocation_GetPackageTargetUID() const;

    uint64_t unk00;
    uint8_t  type;    // 0x08
    uint8_t  unk09[0xf];
    uint8_t  value;   // 0x18
};

uint8_t PackageLocation_GetPackageTargetUID_Value::PackageLocation_GetPackageTargetUID() const
{
    return type == 11 ? value : 0xFF;
}

// @f4 0x140726810  shared/ai/PackageLocation.cpp:1104
namespace ns_PackageLocation_GetLocObjectType {
struct PackageLocation {
    char m_pad_0x0[0x8];
    unsigned char eLocType;
    char m_pad_0x9[0xf];
    int eObjType;
    int GetLocObjectType();
};

int PackageLocation::GetLocObjectType() { return eLocType == 5 ? eObjType : 0; }
}   // namespace ns_PackageLocation_GetLocObjectType

// @f4 0x140726830  shared/ai/PackageLocation.cpp:1049
namespace ns_PackageLocation_GetLocLinkedRefKeyword {
struct PackageLocation {
    char m_pad_0x0[0x8];
    unsigned char eLocType;
    char m_pad_0x9[0xf];
    void* pObject;
    void* GetLocLinkedRefKeyword();
};

void* PackageLocation::GetLocLinkedRefKeyword() { return eLocType == 6 ? pObject : 0; }
}   // namespace ns_PackageLocation_GetLocLinkedRefKeyword

// @f4 0x140726850  shared/ai/PackageLocation.cpp:967
namespace ns_PackageLocation_SetLocReference {
uint64_t BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

uint32_t PackageLocation_SetLocReference(PackageLocation* self, TESObjectREFR* apRef)
{
    uint32_t outputValue1;
    self->eLocType = 0;
    if (!(reinterpret_cast<uint64_t>(apRef) == 0)) {
        const uint32_t value2 = apRef->m_uiRefCount;
        if (!((value2 & 0x3ff) != 0)) {
            const uint32_t value3 = BSUntypedPointerHandle_21_5_hNull;
            self->eObjType = value3;
            return value3;
        }
        const uint64_t callResult1 = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1));
        const uint32_t value4 = outputValue1;
        self->eObjType = value4;
        return value4;
    }
    const uint64_t callResult1 = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    self->eObjType = value3;
    return value3;
}
}   // namespace ns_PackageLocation_SetLocReference

// @f4 0x1407268b0  shared/ai/PackageLocation.cpp:1024
namespace ns_PackageLocation_SetLocCell {
struct Record
{
    unsigned __int64 field00;
    bool enabled;
    unsigned char field09;
    unsigned short field0a;
    unsigned int field0c;
    unsigned __int64 field10;
    void* object;
};

// src: reasoned - enables the record and assigns its object pointer.
void EnableRecordWithObject(Record* record, void* apCell)
{
    record->enabled = true;
    record->object = apCell;
}
}   // namespace ns_PackageLocation_SetLocCell

// @f4 0x1407268c0  shared/ai/PackageLocation.cpp:1081
namespace ns_PackageLocation_SetLocObject {
struct Record
{
    unsigned __int64 field00;
    unsigned char kind;
    unsigned char field09;
    unsigned short field0a;
    unsigned int field0c;
    unsigned __int64 field10;
    void* object;
};

// src: reasoned - assigns the record's kind tag and object pointer.
void SetRecordKindFour(Record* record, void* apObj)
{
    record->kind = 4;
    record->object = apObj;
}
}   // namespace ns_PackageLocation_SetLocObject

// @f4 0x1407268d0  shared/ai/PackageLocation.cpp:1116
// A typed value: the one-byte kind at 0x08 selects how the value at 0x18 is
// read back. Kind 5 is a 32-bit value.
struct KindValue
{
    uint32_t unk00;
    uint32_t unk04;
    int8_t   unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;

    void PackageLocation_SetLocObjectType(uint32_t value);
};

void KindValue::PackageLocation_SetLocObjectType(uint32_t value)
{
    unk08 = 5;
    unk18 = value;
}

// @f4 0x1407268e0  shared/ai/PackageLocation.cpp:1138
namespace ns_PackageLocation_SetRefAlias {
// Struct: stand-in for an unknown 0x20-byte structure; this member
// marks it (byte at 0x08) and records a value at 0x18.

struct PackageLocation
{
    void PackageLocation_SetRefAlias(unsigned int value);

    void* unk00;
    uint8_t eLocType;
    void* unk10;
    int eObjType;
};

static_assert(offsetof(PackageLocation, eLocType) == 0x08, "");
static_assert(offsetof(PackageLocation, eObjType) == 0x18, "");

void PackageLocation::PackageLocation_SetRefAlias(unsigned int auiAliasID)
{
    eLocType = 8;
    eObjType = auiAliasID;
}
}   // namespace ns_PackageLocation_SetRefAlias

// @f4 0x1407268f0  shared/ai/PackageLocation.cpp:1149
namespace ns_PackageLocation_SetRefCollectionAlias {
struct PackageLocation;

struct PackageLocation
{
	char pad00[0x8];
	unsigned char eLocType;
	char pad09[0x7];
	unsigned int uiRefCollectionIndex;
	char pad14[0x4];
	unsigned int eObjType;
    void SetRefCollectionAlias(unsigned int auiArg1, unsigned int auiArg2);
};

void PackageLocation::SetRefCollectionAlias(unsigned int auiAliasID, unsigned int auiRefCollectionIndex)
{
	eLocType = 0xe;
	eObjType = (unsigned int)auiAliasID;
	uiRefCollectionIndex = (unsigned int)auiRefCollectionIndex;
}
}   // namespace ns_PackageLocation_SetRefCollectionAlias

// @f4 0x140726910  shared/ai/PackageLocation.cpp:1127
namespace ns_PackageLocation_SetLocAlias {
// PackageLocation_SetLocAlias: placeholder name (no provenance found). Sets the byte at
// offset 0x08 of its first argument to 9 and stores its second argument in
// the 32-bit field at offset 0x18.
struct PackageLocation {
    int unk00;
    int unk04;
    unsigned char eLocType;
    int iRad;
    int uiRefCollectionIndex;
    int unk14;
    int eObjType;
    void SetLocAlias(unsigned int v);
};

static_assert(offsetof(PackageLocation, eLocType) == 0x08, "");
static_assert(offsetof(PackageLocation, eObjType) == 0x18, "");

void PackageLocation::SetLocAlias(unsigned int auiAliasID) {
    eLocType = 9;
    eObjType = auiAliasID;
}
}   // namespace ns_PackageLocation_SetLocAlias

// @f4 0x140726920  shared/ai/PackageLocation.cpp:1159
// Stand-in for the object PackageLocation_SetInterruptLoc writes into; named fields mark the
// offsets it touches (a byte state tag at +8, a value at +0x18).
struct St {
  int unk00;
  int unk04;
  unsigned char unk08;
  int unk0c;
  int unk10;
  int unk14;
  int unk18;
};

// src: no RTTI, string, or community name; the function sets a small
// two-argument state tag and stores the second argument, so it stays a
// placeholder (Q9).
void PackageLocation_SetInterruptLoc(St* a, int b) {
  a->unk08 = 0xa;
  a->unk18 = b;
}

// @f4 0x140726930  shared/ai/PackageLocation.cpp:1168
// src: unknown; stores the type tag 11 and a one-byte value into a tagged value record.
struct TaggedByteValue
{
    uint64_t header;    // +0x00
    uint8_t  type;      // +0x08
    uint8_t  pad09[7];
    uint64_t reserved;  // +0x10
    uint8_t  value;     // +0x18
};

void PackageLocation_SetPackageTargetUID(TaggedByteValue* record, uint8_t value)
{
    record->type = 11;
    record->value = value;
}

// @f4 0x140726940  shared/ai/PackageLocation.cpp:1058
// Reasoned: a typed value (type at 0x08); stores the pointer only for type 6.
struct PackageLocation_SetLocLinkedRefKeyword_Value
{
    void PackageLocation_SetLocLinkedRefKeyword(void* value);

    uint64_t unk00;
    uint8_t  type;   // 0x08
    uint8_t  unk09[0xf];
    void*    object; // 0x18
};

void PackageLocation_SetLocLinkedRefKeyword_Value::PackageLocation_SetLocLinkedRefKeyword(void* value)
{
    if (type == 6)
        object = value;
}

// @f4 0x140726960  shared/ai/PackageLocation.cpp:1179
namespace ns_PackageLocation_Copy {
class AIWorldLocationContext;
class TESObjectCELL;
class BGSKeyword;
class PackageLocation;

// src: PDB 1.10.155
enum PACK_LOC_TYPE
{
	PLT_NONE = -1,
	PLT_REFERENCE = 0,
	PLT_CELL = 1,
	PLT_CURRLOC = 2,
	PLT_EDITORLOC = 3,
	PLT_OBJECT = 4,
	PLT_TYPE = 5,
	PLT_LINKEDREF = 6,
	PLT_FIRSTLOC = 7,
	PLT_REF_ALIAS = 8,
	PLT_LOC_ALIAS = 9,
	PLT_INTERRUPT_DATA = 10,
	PLT_PACK_DATA_TARGET = 11,
	PLT_SELF = 12,
	PLT_EDITOR_CELL = 13,
	PLT_REF_COLLECTION = 14
};

// src: PDB 1.10.155
enum PACKAGE_OBJECT_TYPE
{
	POTYPE_NONE = 0
};

// src: PDB 1.10.155
enum PACK_INTERRUPT_LOCATION
{
	PIL_NONE = -1
};


// src: PDB 1.10.155
class PackageLocation : public IAIWorldLocationHandle
{
public:
	void Copy(const PackageLocation* apCopy, bool abNoneOK);
	void SetLocType(PACK_LOC_TYPE aeLocType);
	unsigned int GetRadius() const;
	void SetRadius(unsigned int aiRad);
	unsigned int GetLocRefHandle() const;
	TESObjectCELL* GetLocCell() const;
	TESForm* GetLocObject() const;
	PACKAGE_OBJECT_TYPE GetLocObjectType() const;
	BGSKeyword* GetLocLinkedRefKeyword() const;
	void SetLocRefHandle(unsigned int aiRefHandle);
	void SetLocCell(TESObjectCELL* apCell);
	void SetLocObject(TESForm* apObject);
	void SetLocObjectType(PACKAGE_OBJECT_TYPE aeObjType);
	void SetLocLinkedRefKeyword(BGSKeyword* apKeyword);

	char eLocType;
	unsigned int iRad;
	unsigned int uiRefCollectionIndex;
	union
	{
		TESForm* pObject;
		PACKAGE_OBJECT_TYPE eObjType;
		unsigned int iRefHandle;
		TESObjectCELL* pCell;
		TESForm* pLocForm;
		unsigned int uiAliasID;
		PACK_INTERRUPT_LOCATION eInterruptLoc;
		unsigned char uiPackDataUID;
	};
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

unsigned int PackageLocation::GetRadius() const
{
	switch (eLocType)
	{
	case PLT_NONE:
	case PLT_CELL:
	case PLT_EDITOR_CELL:
		return 0;
	default:
		return iRad;
	}
}

void PackageLocation::SetRadius(unsigned int aiRad)
{
	switch (eLocType)
	{
	case PLT_NONE:
	case PLT_CELL:
	case PLT_EDITOR_CELL:
		break;
	default:
		iRad = aiRad;
		break;
	}
}

unsigned int PackageLocation::GetLocRefHandle() const
{
	if (eLocType == PLT_REFERENCE)
		return iRefHandle;
	return BSUntypedPointerHandle_21_5_hNull;
}

TESObjectCELL* PackageLocation::GetLocCell() const
{
	return eLocType == PLT_CELL ? pCell : nullptr;
}

TESForm* PackageLocation::GetLocObject() const
{
	return eLocType == PLT_OBJECT ? pObject : nullptr;
}

PACKAGE_OBJECT_TYPE PackageLocation::GetLocObjectType() const
{
	return eLocType == PLT_TYPE ? eObjType : POTYPE_NONE;
}

BGSKeyword* PackageLocation::GetLocLinkedRefKeyword() const
{
	return eLocType == PLT_LINKEDREF ? (BGSKeyword*)pLocForm : nullptr;
}

void PackageLocation::SetLocRefHandle(unsigned int aiRefHandle)
{
	eLocType = PLT_REFERENCE;
	iRefHandle = aiRefHandle;
}

void PackageLocation::SetLocCell(TESObjectCELL* apCell)
{
	eLocType = PLT_CELL;
	pCell = apCell;
}

void PackageLocation::SetLocObject(TESForm* apObject)
{
	eLocType = PLT_OBJECT;
	pObject = apObject;
}

void PackageLocation::SetLocObjectType(PACKAGE_OBJECT_TYPE aeObjType)
{
	eLocType = PLT_TYPE;
	eObjType = aeObjType;
}

void PackageLocation::SetLocLinkedRefKeyword(BGSKeyword* apKeyword)
{
	if (eLocType == PLT_LINKEDREF)
		pLocForm = (TESForm*)apKeyword;
}

// src: PC_PDB_2019 0x140726960
void PackageLocation::Copy(const PackageLocation* apCopy, bool abNoneOK)
{
	if (apCopy != nullptr && (abNoneOK || apCopy->eLocType != PLT_NONE))
	{
		SetLocType((PACK_LOC_TYPE)apCopy->eLocType);
		uiRefCollectionIndex = apCopy->uiRefCollectionIndex;
		switch (eLocType)
		{
		case PLT_REFERENCE:
		{
			SetRadius(apCopy->GetRadius());
			unsigned int refHandle = BSUntypedPointerHandle_21_5_hNull;
			if (apCopy->eLocType == PLT_REFERENCE)
				refHandle = apCopy->iRefHandle;
			SetLocRefHandle(refHandle);
			break;
		}
		case PLT_CELL:
			SetLocCell(apCopy->GetLocCell());
			break;
		case PLT_OBJECT:
			SetRadius(apCopy->GetRadius());
			SetLocObject(apCopy->GetLocObject());
			break;
		case PLT_TYPE:
			SetRadius(apCopy->GetRadius());
			SetLocObjectType(apCopy->GetLocObjectType());
			break;
		case PLT_LINKEDREF:
			SetLocLinkedRefKeyword(apCopy->GetLocLinkedRefKeyword());
		case PLT_CURRLOC:
		case PLT_EDITORLOC:
		case PLT_FIRSTLOC:
		case PLT_SELF:
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_REF_ALIAS:
		case PLT_LOC_ALIAS:
		case PLT_INTERRUPT_DATA:
		case PLT_REF_COLLECTION:
			iRefHandle = apCopy->iRefHandle;
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_PACK_DATA_TARGET:
			uiPackDataUID = apCopy->uiPackDataUID;
			SetRadius(apCopy->GetRadius());
			break;
		case PLT_EDITOR_CELL:
			pCell = nullptr;
			break;
		}
	}
}
}   // namespace ns_PackageLocation_Copy

// @f4 0x140726b70  shared/ai/PackageLocation.cpp:1242
namespace ns_PackageLocation_Compare {
class TESObjectCELL;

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

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    bool Compare(PackageLocation* apCompare);

    PACKAGE_OBJECT_TYPE GetLocObjectType() const { return eLocType == 5 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }
    // src: reasoned name (cell location accessor, type 1)
    TESObjectCELL* GetLocCell() const { return eLocType == 1 ? pCell : 0; }
    // src: reasoned name (object location accessor, type 4)
    TESForm* GetLocObject() const { return eLocType == 4 ? pObject : 0; }
    // src: reasoned name (interrupt location accessor, type 10)
    PACK_INTERRUPT_LOCATION GetLocInterrupt() const { return eLocType == 10 ? eInterruptLoc : (PACK_INTERRUPT_LOCATION)-1; }
    // src: reasoned name (package data location accessor, type 11)
    uint8_t GetLocPackDataUID() const { return eLocType == 11 ? uiPackDataUID : (uint8_t)-1; }
    // src: reasoned name (location form accessor, type 6)
    TESForm* GetLocForm() const { return eLocType == 6 ? pLocForm : 0; }

private:
    uint32_t GetRadius() const
    {
        switch (eLocType) {
        case -1:
        case 1:
        case 13:
            return 0;
        }
        return iRad;
    }

    // src: reasoned name (reference handle of a near-reference location, type 0)
    BSPointerHandle<TESObjectREFR> GetLocReferenceHandle() const
    {
        BSPointerHandle<TESObjectREFR> handle;
        if (eLocType == 0)
            handle.m_handle.m_handle = iRefHandle;
        return handle;
    }

public:
    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726b70
bool PackageLocation::Compare(PackageLocation* apCompare)
{
    if (!apCompare)
        return true;
    if (eLocType != apCompare->eLocType)
        return true;
    if (GetRadius() != apCompare->GetRadius())
        return true;
    if (GetLocReferenceHandle() != apCompare->GetLocReferenceHandle())
        return true;
    if (GetLocCell() != apCompare->GetLocCell())
        return true;
    if (GetLocObject() != apCompare->GetLocObject())
        return true;
    if (GetLocObjectType() != apCompare->GetLocObjectType())
        return true;
    if (eLocType == 8 || eLocType == 9 || eLocType == 14) {
        if (uiAliasID != apCompare->uiAliasID)
            return true;
        if (eLocType == 14 && uiRefCollectionIndex != apCompare->uiRefCollectionIndex)
            return true;
    }
    if (GetLocInterrupt() != apCompare->GetLocInterrupt())
        return true;
    if (GetLocPackDataUID() != apCompare->GetLocPackDataUID())
        return true;
    if (GetLocForm() != apCompare->GetLocForm())
        return true;
    return false;
}
}   // namespace ns_PackageLocation_Compare

// @f4 0x140726d10  shared/ai/PackageLocation.cpp:1341
namespace ns_PackageLocation_InitItem {
class TESFile;

class TESForm // src: RTTI
{
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    virtual void UnknownVirtual32();
    virtual void UnknownVirtual33();
    virtual void UnknownVirtual34();
    virtual void UnknownVirtual35();
    virtual void UnknownVirtual36();
    virtual void UnknownVirtual37();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual39();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual41();
    virtual void UnknownVirtual42();
    virtual void UnknownVirtual43();
    virtual void UnknownVirtual44();
    virtual void UnknownVirtual45();
    virtual void UnknownVirtual46();
    virtual void UnknownVirtual47();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual49();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual51();
    virtual void UnknownVirtual52();
    virtual void UnknownVirtual53();
    virtual void UnknownVirtual54();
    virtual void UnknownVirtual55();
    virtual void UnknownVirtual56();
    virtual void ReportUnresolvedReference(); // src: reasoned name from failed form resolution

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    enum FormType : uint8_t
    {
        kPackage = 0x52
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESObjectCELL : public TESForm // src: RTTI
{
};


struct ObjectRefHandle // src: reasoned name from reference-to-handle conversion
{
    uint32_t value;
};

class PackageLocation // src: RTTI
{
public:
    virtual void Destroy();

    enum Type : int8_t
    {
        kNearReference = 0,
        kInCell = 1,
        kObjectID = 4,
        kObjectType = 5,
        kLinkedReference = 6,
        kReferenceAlias = 8,
        kLocationAlias = 9,
        kPackageData = 10
    };

    void ResolveLocationForms(TESForm* owner);

private:
    Type type;
    uint32_t radius;
    uint64_t locationFlags;
    union
    {
        uint32_t formID;
        TESForm* form;
        ObjectRefHandle reference;
    } location;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
ObjectRefHandle& BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(ObjectRefHandle& handle, TESObjectREFR* reference);
void TESPackage_QInterruptOverrideType(TESForm* owner);
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name from resolving serialized location form IDs
void PackageLocation::ResolveLocationForms(TESForm* apOwner)
{
    const uint8_t locationType = static_cast<uint8_t>(type);
    if (locationType == kObjectType || locationType == kReferenceAlias ||
        locationType == kLocationAlias || locationType == 11 ||
        locationType == 13 || locationType == 14)
        return;

    uint32_t tempint = location.formID;
    TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));

    switch (type)
    {
        case kNearReference:
        {
            TESObjectREFR* reference = dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(tempint));
            if (reference)
            {
                ObjectRefHandle handle;
                const ObjectRefHandle& referenceHandle = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(handle, reference);
                type = kNearReference;
                location.reference = referenceHandle;
            }
            else
            {
                apOwner->ReportUnresolvedReference();
                const ObjectRefHandle invalidReference = BSUntypedPointerHandle_21_5_hNull;
                type = kNearReference;
                location.reference = invalidReference;
            }
            return;
        }
        case kInCell:
        {
            TESObjectCELL* cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(tempint));
            if (cell)
            {
                type = kInCell;
                location.form = cell;
            }
            else
            {
                apOwner->ReportUnresolvedReference();
                type = kInCell;
                location.form = nullptr;
            }
            return;
        }
        case kObjectID:
        {
            TESForm* form = TESForm_GetFormByNumericID(tempint);
            if (form)
            {
                type = kObjectID;
                location.form = form;
            }
            else
            {
                apOwner->ReportUnresolvedReference();
                type = kObjectID;
                location.form = nullptr;
            }
            return;
        }
        case kLinkedReference:
            if (tempint)
            {
                tempint = location.formID;
                if (tempint && apOwner)
                {
                    TESForm::AddCompileIndex(tempint, apOwner->GetFile(-1));
                    location.form = TESForm_GetFormByNumericID(tempint);
                }
            }
            return;
        case kPackageData:
            if (apOwner->formType == TESForm::kPackage)
                TESPackage_QInterruptOverrideType(apOwner);
            return;
    }
}
}   // namespace ns_PackageLocation_InitItem

// @f4 0x140726f10  shared/ai/PackageLocation.cpp:2753
namespace ns_PackageLocation_IsLocationGeneric {
// src: PC_PDB_2019 0x140726f10
// PackageLocation::IsLocationGeneric: whether the location is one of the two generic kinds (types 4 and 5).

class PackageLocation : public IAIWorldLocationHandle
{
public:
    enum PACKAGE_LOCATION_TYPE
    {
        PL_NEAR_REFERENCE = 0,
        PL_GENERIC_A = 4,
        PL_GENERIC_B = 5
    };

    PACKAGE_LOCATION_TYPE GetLocType() const { return (PACKAGE_LOCATION_TYPE)eLocType; }
    bool IsLocationGeneric();

    char eLocType;
};

bool PackageLocation::IsLocationGeneric()
{
    bool bGeneric = false;
    switch (GetLocType())
    {
    case PL_GENERIC_A:
    case PL_GENERIC_B:
        bGeneric = true;
        break;
    }
    return bGeneric;
}
}   // namespace ns_PackageLocation_IsLocationGeneric

// @f4 0x140726f30  shared/ai/PackageLocation.cpp:2796
namespace ns_PackageLocation_GetIsValidLocation {
class TESObjectREFR;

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

// src: symbol map (NiPointer<TESObjectREFR>); stand-in without destructor, released by hand as in the original
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (HandleManager)

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};


class TESObjectREFR : public TESForm
{
public:
    BSHandleRefObject handleRefObject;  // 20
};


class TESNPC : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
    TESActorBaseData actorData;     // 68
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_LOCATION)
enum PACK_INTERRUPT_LOCATION
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    bool GetIsValidLocation(TESForm* apForm) const;

    // src: reasoned name (cell location accessor, type 1)
    TESObjectCELL* GetLocCell() const { return eLocType == 1 ? pCell : 0; }
    // src: reasoned name (object location accessor, type 4)
    TESForm* GetLocObject() const { return eLocType == 4 ? pObject : 0; }

    // src: reasoned name (reference handle of a near-reference location, type 0)
    BSPointerHandle<TESObjectREFR> GetLocReferenceHandle() const
    {
        BSPointerHandle<TESObjectREFR> handle;
        if (eLocType == 0)
            handle.m_handle.m_handle = iRefHandle;
        return handle;
    }

    char eLocType;                  // 08
    uint32_t iRad;                  // 0c
    uint32_t uiRefCollectionIndex;  // 10
    union {
        TESForm* pObject;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t iRefHandle;
        TESObjectCELL* pCell;
        TESForm* pLocForm;
        uint32_t uiAliasID;
        PACK_INTERRUPT_LOCATION eInterruptLoc;
        uint8_t uiPackDataUID;
    };                              // 18
};

// src: PC_PDB_2019 0x140726f30
bool PackageLocation::GetIsValidLocation(TESForm* apForm) const
{
    bool result = false;
    if (apForm) {
        switch (eLocType) {
        case 1:
            if (apForm->cFormType == 0x3f && apForm == GetLocCell())
                result = true;
            break;
        case 0:
            if (apForm->cFormType == 0x40) {
                const BSPointerHandle<TESObjectREFR> handle = GetLocReferenceHandle();
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
                result = apForm == spref.m_pObject;
                TESObjectREFR* ref = spref.m_pObject;
                if (ref)
                    ref->handleRefObject.DecRefHandle();
            }
            break;
        case 4: {
            TESForm* object = GetLocObject();
            if (object) {
                if (object == apForm)
                    result = true;
                else if (object->cFormType == 0x5e)     // list form: it may hold the form itself
                    result = static_cast<BGSListForm*>(object)->GetItemIndex(apForm) >= 0;
                else if (object->cFormType == 0xe      // faction: the actor may be a member
                         && apForm->cFormType == 0x2d)
                    result = static_cast<TESNPC*>(apForm)->actorData.GetFactionRank(static_cast<TESFaction*>(object), false) > -1;
            }
            break;
        }
        case 5:
            if (apForm->cFormType == 5)
                result = true;
            break;
        case 3:
            result = true;
            break;
        case 6:
            result = true;
            break;
        case 12:
            result = true;
            break;
        case 13:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace ns_PackageLocation_GetIsValidLocation

// @f4 0x1407270d0  shared/ai/PackageLocation.cpp:2772
namespace ns_PackageLocation_GetAsInteriorCell {
class TESObjectCELL {
public:
    enum { kInterior = 1 };

    char unknown00[0x40];
    unsigned char cellFlags;
};

class Actor {
public:
    TESObjectCELL* GetEditorLocationInteriorCell();
};

enum PACK_LOC_TYPE : signed char {
    kInCell = 1,
    kEditorLocation = 13
};

class PackageLocation {
public:
    TESObjectCELL* GetAsInteriorCell(Actor& actor) const;

private:
    char unknown00[0x08];
    PACK_LOC_TYPE locationType;
    char unknown09[0x0F];
    TESObjectCELL* cell;
};

// src: PC_PDB_2019 0x1407270d0
TESObjectCELL* PackageLocation::GetAsInteriorCell(Actor& arActor) const {
    TESObjectCELL* result = 0;
    switch (locationType) {
    case kInCell:
        if (cell) {
            result = (cell->cellFlags & TESObjectCELL::kInterior) != 0 ? cell : 0;
        }
        break;
    case kEditorLocation:
        return arActor.GetEditorLocationInteriorCell();
    }
    return result;
}
}   // namespace ns_PackageLocation_GetAsInteriorCell

// @f4 0x140728190  shared/ai/PackageLocation.cpp:888
namespace ns_PackageLocation_GetRunningPackageLocReference {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;   // src: PC_PDB_2019 0x140e2b870
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t pSinksA_pBuffer;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t unk280;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by its handle and holds it: the lookup adds a reference to an object it
// finds, and the holder drops that reference when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
// src: modding-community facts (the values, named after the editor's list of package location types)
enum PACK_LOC_TYPE
{
    PACK_LOC_NEAR_REFERENCE = 0,
    PACK_LOC_IN_CELL = 1,
    PACK_LOC_NEAR_PACKAGE_START = 2,
    PACK_LOC_NEAR_EDITOR_LOCATION = 3,
    PACK_LOC_OBJECT_ID = 4,
    PACK_LOC_OBJECT_TYPE = 5,
    PACK_LOC_NEAR_LINKED_REFERENCE = 6,
    PACK_LOC_AT_PACKAGE_LOCATION = 7,
    PACK_LOC_ALIAS_REFERENCE = 8,
    PACK_LOC_ALIAS_LOCATION = 9,
    PACK_LOC_TARGET = 10,
    PACK_LOC_TARGET_LOCATION = 11,
    PACK_LOC_NEAR_SELF = 12,
    PACK_LOC_NEAR_EDITOR_LOCATION_CELL = 13,
    PACK_LOC_ALIAS_REF_COLLECTION = 14
};

// src: reasoned name (the handle that stands for no reference, kept by the game as a data object of its own)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (PackageLocation, 0x20 bytes; its IAIWorldLocationHandle base, which owns the virtual table
// pointer, is folded in)
class PackageLocation
{
public:
    virtual ~PackageLocation();   // src: PC_PDB_2019 0x1407265f0

    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

    // src: reasoned name (the handle a location of the near-reference type keeps; a location of any other type
    // keeps something else in that place and gives the handle that stands for no reference)
    BSPointerHandle<TESObjectREFR> GetLocRefHandle() const
    {
        BSPointerHandle<TESObjectREFR> hRef(BSUntypedPointerHandle_21_5_hNull);
        if (eLocType == PACK_LOC_NEAR_REFERENCE)
            hRef.m_handle.m_handle = iRefHandle;
        return hRef;
    }

    // src: PC_PDB_2019 (the members; what is kept at 18 depends on the location type)
    char eLocType;                      // 08  a PACK_LOC_TYPE value
    uint32_t iRad;                      // 0c
    uint32_t uiRefCollectionIndex;      // 10
    union
    {
        TESForm* pObject;               // 18
        uint32_t iRefHandle;            // 18
    };
};

// src: PC_PDB_2019 0x140728190
TESObjectREFR* PackageLocation::GetRunningPackageLocReference(Actor* apActor)
{
    TESObjectREFR* pRef = 0;
    // Q14: the near-package-start type is tested by itself and the switch stands in the first branch. With the
    // package-start branch first the function compiles to different code, 8 bytes shorter (that branch then
    // stands at the top with a return of its own); as a case of the switch it is 12 or 16 bytes shorter (the
    // type is then not compared by itself ahead of the switch).
    if (eLocType != PACK_LOC_NEAR_PACKAGE_START) {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 4 bytes shorter.
        switch (eLocType) {
        case PACK_LOC_NEAR_REFERENCE: {
            // The reference the location names. The reference the lookup added is dropped again before the
            // pointer is returned.
            BSScopedHandleRef<TESObjectREFR> spref(GetLocRefHandle());
            pRef = spref;
            break;
        }
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The linked reference of the actor; it is asked for a second time once it is known to exist.
            if (apActor && apActor->GetLinkedRef(0))
                pRef = apActor->GetLinkedRef(0);
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The actor itself, when there is one.
            if (apActor)
                pRef = apActor;
            break;
        case PACK_LOC_NEAR_SELF:
            // The actor itself, null or not.
            pRef = apActor;
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE: {
            // The object the process of the actor picked as the location, else the actor itself.
            BSScopedHandleRef<TESObjectREFR> spref(apActor->pCurrentProcess->GetGenericLocation());
            if (spref)
                pRef = spref;
            else
                pRef = apActor;
            break;
        }
        }
    } else {
        // Near the package start: the actor itself, when there is one.
        if (apActor)
            pRef = apActor;
    }
    return pRef;
}
}   // namespace ns_PackageLocation_GetRunningPackageLocReference

// @f4 0x140728300  shared/ai/PackageLocation.cpp:865
namespace ns_PackageLocation_IsRefAtLocationTrigger {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct Actor {
    uint8_t unk00[0xe0];
    TESForm* baseForm;
};

struct Arg;
uint32_t* TESObjectREFR_GetHandle(void* object, uint32_t* handle);
void* TESTrapListener_GetListener(Actor* actor);
bool ActiveTriggers_IsRefInTrigger(uint32_t* first, uint32_t* second);

struct PackageLocation {
    bool PackageLocation_IsRefAtLocationTrigger(Arg* arg, TESObjectREFR* other, bool* result);
    Actor* PackageLocation_GetRunningPackageLocReference(Arg* arg);
};

// Evaluates the relation between the resolved actor and other.
bool PackageLocation::PackageLocation_IsRefAtLocationTrigger(Arg* apPackOwner, TESObjectREFR* apRef, bool* result) {
    *result = false;
    Actor* actor = PackageLocation_GetRunningPackageLocReference(apPackOwner);
    if (!actor) {
        return false;
    }
    if (actor->baseForm->formType != 0x1b) {
        return false;
    }
    if (TESTrapListener_GetListener(actor)) {
        uint32_t actorHandle;
        uint32_t otherHandle;
        *result = ActiveTriggers_IsRefInTrigger(TESObjectREFR_GetHandle(apRef, &otherHandle), TESObjectREFR_GetHandle(actor, &actorHandle));
    }
    return true;
}
}   // namespace ns_PackageLocation_IsRefAtLocationTrigger

// @f4 0x1407286c0  shared/ai/PackageLocation.cpp:2867
// A save-game buffer: its bytes at +0x08, capacity at +0x10 and used size at +0x14.
struct TargetSaveBuffer {
    void* unk00;        // 00
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

// A packed target: its kind at +0x08, a value at +0x0C, a second value at +0x10 and the kind's data at +0x18.
struct SavedTarget {
    char unk00[0x08];       // 00
    int8_t kind;            // 08
    char unk09[0x03];       // 09
    uint32_t value;         // 0C
    uint32_t extra;         // 10
    char unk14[0x04];       // 14
    union {
        uint32_t number;    // kinds 0, 5, 8, 9, 10, 14
        void* form;         // kinds 1-4, 13
        uint8_t byte;       // kind 11
    };                      // 18
};

void BGSSaveGameBuffer_ExpandBuffer(TargetSaveBuffer* buffer, uint32_t size);                                         // grows the buffer
void BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(TargetSaveBuffer* buffer, uint32_t* handle, uint32_t unk);                        // writes a reference handle
void BGSSaveGameBuffer_SaveFormID_TESForm(TargetSaveBuffer* buffer, void* form, uint32_t unk);                              // writes a form
void BGSSaveGameBuffer_SaveDataEndian(TargetSaveBuffer* buffer, const void* data, uint32_t size, uint32_t count, uint32_t unk);  // writes raw data

// Appends a value to a save buffer.
template <class T>
__forceinline void TargetSaveWrite(TargetSaveBuffer* buffer, T value)
{
    const uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: reasoned name (saves a packed target; the real name is not known yet).
// Writes the kind and value, then the kind's data: a reference handle (kind 0), a form (kinds 1-4, 13), four raw bytes
// (kinds 5, 10), a number (kinds 8, 9), a number and the second value (kind 14) or a byte (kind 11).
void PackageLocation_SaveGame(SavedTarget* target, TargetSaveBuffer* buffer)
{
    TargetSaveWrite(buffer, static_cast<uint8_t>(target->kind));
    TargetSaveWrite(buffer, target->value);
    switch (target->kind) {
    case 0: {
        uint32_t handle = target->number;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(buffer, &handle, 0);
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 13:
        BGSSaveGameBuffer_SaveFormID_TESForm(buffer, target->form, 0);
        break;
    case 5:
    case 10:
        BGSSaveGameBuffer_SaveDataEndian(buffer, &target->number, 4, 4, 0);
        break;
    case 8:
    case 9:
        TargetSaveWrite(buffer, target->number);
        break;
    case 14:
        TargetSaveWrite(buffer, target->number);
        TargetSaveWrite(buffer, target->extra);
        break;
    case 11:
        TargetSaveWrite(buffer, target->byte);
        break;
    }
}

// @f4 0x140728860  shared/ai/PackageLocation.cpp:2922
namespace ns_PackageLocation_LoadGame {
class L8860Loader;

// A form as this fixup reads it: its type at +0x1A; slot 51 (vtable offset 0x198) gives its reference.
class BF40Form {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void* GetReference();  // 51

    char unk08[0x12];        // 08
    uint8_t formType;        // 1A
};

// A typed value loaded from a save: its type at +0x08, a value at +0x0C and its payload at +0x10/+0x18.
struct PackageLocation {
    char unk00[0x08];        // 00
    int8_t eLocType;             // 08
    char unk09[0x03];        // 09
    uint32_t iRad;          // 0C
    uint32_t uiRefCollectionIndex;          // 10
    char unk14[0x04];        // 14
    union {
        uint32_t handle;     // 18 (type 0)
        void* pObject;          // 18 (types 1-4 and 13)
        uint32_t eObjType;     // 18 (types 5, 8-10, 14)
        uint8_t uiPackDataUID;        // 18 (type 11)
    };
    void LoadGame(L8860Loader* loader);
};

void BGSLoadGameBuffer_LoadDataEndian(L8860Loader* loader, void* value, uint32_t size, uint32_t count);  // reads raw values
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(L8860Loader* loader, uint32_t* handle);                           // reads a reference handle
void BGSLoadGameBuffer_LoadFormID(L8860Loader* loader, uint32_t* formID);                           // reads a form id
BF40Form* TESForm_GetFormByNumericID(uint32_t formID);                             // looks a form up

// src: reasoned name (loads a typed value; the real name is not known yet).
// Reads the value's type and header, then its payload as the type asks: a reference handle, a form (by id), a
// number, two numbers or a byte.
void PackageLocation::LoadGame(L8860Loader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eLocType, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iRad, 4, 4);
    switch (eLocType) {
    case 0: {
        uint32_t handle = 0;
        BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &handle);
        this->handle = handle;
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4:
    case 13: {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
        pObject = TESForm_GetFormByNumericID(formID);
        break;
    }
    case 5:
    case 8:
    case 9:
    case 10:
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eObjType, 4, 4);
        break;
    case 14:
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eObjType, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiRefCollectionIndex, 4, 4);
        break;
    case 11:
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiPackDataUID, 1, 1);
        break;
    }
}
}   // namespace ns_PackageLocation_LoadGame

// @f4 0x1407289b0  shared/ai/PackageLocation.cpp:720
namespace ns_PackageLocation_GetRadius {
struct PackageLocation {
    uint8_t pad0[0x8];
    int8_t eLocType;
    uint8_t pad9[0x3];
    uint32_t iRad;
    uint32_t GetRadius();
};

uint32_t PackageLocation::GetRadius()
{
    switch (eLocType) {
    case -1:
    case 1:
    case 0xd:
        return 0;
    default:
        return iRad;
    }
}
}   // namespace ns_PackageLocation_GetRadius

// @f4 0x1407289e0  game/ai/AIProcess.h:1380
void* PackageLocation_lambda_90df34cf_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1407289f0  game/ai/AIProcess.h:1380
namespace ns_PackageLocation_lambda_90df34cf_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PackageLocation_lambda_90df34cf_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PackageLocation_lambda_90df34cf_operator_call

// @f4 0x140728a20  game/ai/AIProcess.h:1395
namespace ns_PackageLocation_lambda_7776a817_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PackageLocation_lambda_7776a817_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PackageLocation_lambda_7776a817_operator_call

// @f4 0x140728a40  shared/tesforms/character/BGSBaseAlias.h:166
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
int PackageLocation_lambda_00f37fc2_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x140728a70  shared/tesforms/character/BGSBaseAlias.h:166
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
int PackageLocation_lambda_00f37fc2_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140728ab0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageLocation_lambda_9cef43e3_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageLocation_lambda_9cef43e3_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageLocation_lambda_9cef43e3_operator_call

// @f4 0x140728b30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageLocation_lambda_b3fac105_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageLocation_lambda_b3fac105_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageLocation_lambda_b3fac105_operator_call

// @f4 0x140728be0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageLocation_lambda_3335e704_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PackageLocation_lambda_3335e704_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageLocation_lambda_3335e704_operator_call

// @f4 0x140728c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageLocation_lambda_3335e704_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PackageLocation_lambda_3335e704_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageLocation_lambda_3335e704_helper_func_cdecl

// @f4 0x140728c50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageLocation_lambda_33c21ba5_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PackageLocation_lambda_33c21ba5_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PackageLocation_lambda_33c21ba5_operator_call

// @f4 0x140728ca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageLocation_lambda_33c21ba5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageLocation_lambda_33c21ba5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PackageLocation_lambda_33c21ba5_helper_func_cdecl

// @f4 0x140728d60  game/ai/AIProcess.h:1441
namespace ns_PackageLocation_lambda_fc19cf8f_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PackageLocation_lambda_fc19cf8f_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PackageLocation_lambda_fc19cf8f_operator_call

// @f4 0x140728da0  game/ai/AIProcess.h:1453
namespace ns_PackageLocation_lambda_0d38383c_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PackageLocation_lambda_0d38383c_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PackageLocation_lambda_0d38383c_operator_call

// @f4 0x140728de0  game/ai/AIProcess.h:1441
namespace ns_PackageLocation_lambda_5be484ed_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PackageLocation_lambda_5be484ed_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PackageLocation_lambda_5be484ed_operator_call

// @f4 0x140728e10
namespace ns_PackageLocation_scalar_deleting_dtor {
extern "C" void* IAIWorldLocationHandle_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

struct IAIWorldLocationHandle {
    void* vtable;
    uint8_t unk08;
    uint8_t unk_field_1[3];
    uint32_t unk0c;
    uint32_t pad10;
    uint64_t unk18;
};

extern "C" IAIWorldLocationHandle* PackageLocation_scalar_deleting_dtor(IAIWorldLocationHandle* self, uint32_t flags)
{
    self->unk08 = 0xFF;
    self->unk0c = 0;
    self->unk18 = 0;
    self->vtable = &IAIWorldLocationHandle_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_PackageLocation_scalar_deleting_dtor

// @f4 0x140728e70  shared/ai/PackageLocation.h:163
namespace ns_PackageLocation_GetAsPackageLocation {
class PackageLocation;

PackageLocation* PackageLocation_GetAsPackageLocation(PackageLocation* self)
{
    return self;
}
}   // namespace ns_PackageLocation_GetAsPackageLocation

// @f4 0x140728e80  shared/ai/IAIWorldLocation.h:106
struct AIWorldLocationContext {
    uint64_t rUser;
    void* rPackageData;
    void* QPackageData();
};

void* AIWorldLocationContext::QPackageData() {
    return rPackageData;
}

// @f4 0x142a631e0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageLocation {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageLocation();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageLocation() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageLocation);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageLocation

// @f4 0x142a63210  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PackageLocation()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a63220  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageLocation);
}

// @f4 0x142a63230  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation

// @f4 0x142a63240  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation

// @f4 0x142a63250  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation

// @f4 0x142a63260  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation

// @f4 0x142a63270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation

// @f4 0x142a63280  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation()
{
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation

// @f4 0x142a632a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation {
// Static initializer: constructs the global at BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName and registers its teardown to run at exit.

struct GlobalObject
{
	void BSFixedString_ctor();

	uint64_t unk00;  // 00
};

extern GlobalObject BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation();
int atexit_atonexit(void (*a_func)());

void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation()
{
	BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName.BSFixedString_ctor();
	atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation

// @f4 0x142a632c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_PackageLocation {
// Registers one factory with the runtime, then hands its teardown record to the
// exit table. Both records are process-wide globals.
void BSFixedString_ctor(void* factory);
void atexit_atonexit(void* teardown);

extern unsigned char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName[];
extern unsigned char atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_PackageLocation[];

// src: reasoned name (dynamic initializer that registers a factory object and
// its process-exit teardown record)
void RegisterFactoryAndTeardown()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_PackageLocation);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_PackageLocation

// @f4 0x142a632e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation()
{
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation

// @f4 0x142a63300  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PackageLocation {
extern float DEG_15_PackageLocation;
extern float DEG_1_PackageLocation;

void init_DEG_15_PackageLocation()
{
    const float scale = 15.0f;
    DEG_15_PackageLocation = DEG_1_PackageLocation * scale;
}
}   // namespace ns_init_DEG_15_PackageLocation

// @f4 0x142a63320  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PackageLocation {
extern float DEG_TO_RAD_PackageLocation;
extern float DEG_1_PackageLocation;

void init_DEG_1_PackageLocation()
{
    DEG_1_PackageLocation = DEG_TO_RAD_PackageLocation;
}
}   // namespace ns_init_DEG_1_PackageLocation

// @f4 0x142a63340  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PackageLocation[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PackageLocation()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PackageLocation, 0);
}

// @f4 0x142a63350  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PackageLocation {
extern float fHk2BSScaleSC_PackageLocation;
extern float fBS2HkScaleSC_PackageLocation;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PackageLocation()
{
    fBS2HkScaleSC_PackageLocation = 1.0f / fHk2BSScaleSC_PackageLocation;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PackageLocation

// @f4 0x142a63370  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PackageLocation {
extern float DEG_15_PackageLocation;
extern float fMaxAngleToConsiderForwardC_PackageLocation;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PackageLocation()
{
    fMaxAngleToConsiderForwardC_PackageLocation = DEG_15_PackageLocation;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PackageLocation

// @f4 0x142a63390  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageLocation {
extern float DEG_15_PackageLocation;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageLocation;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageLocation()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageLocation = DEG_15_PackageLocation;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageLocation

// @f4 0x142a633b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PackageLocation {
extern float DEG_1_PackageLocation;
extern float fSmallAngleS_PackageLocation;

void init_Movement_Constants_fSmallAngleS_PackageLocation()
{
    fSmallAngleS_PackageLocation = DEG_1_PackageLocation;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PackageLocation

// @f4 0x142a633d0  bspathfinding/MovementDefines.h:208
extern float DEG_1_PackageLocation;
extern float fSmallAngleSpeedS_PackageLocation;

void init_Movement_Constants_fSmallAngleSpeedS_PackageLocation()
{
    fSmallAngleSpeedS_PackageLocation = DEG_1_PackageLocation;
}

// @f4 0x142a633f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PackageLocation {
extern float fBS2HkScaleSC_PackageLocation;
extern float vBS2HkScaleSC_PackageLocation;
extern float vBS2HkScaleSC_m128_f32_1_PackageLocation;
extern float vBS2HkScaleSC_m128_f32_2_PackageLocation;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PackageLocation()
{
    vBS2HkScaleSC_PackageLocation = fBS2HkScaleSC_PackageLocation;
    vBS2HkScaleSC_m128_f32_1_PackageLocation = fBS2HkScaleSC_PackageLocation;
    vBS2HkScaleSC_m128_f32_2_PackageLocation = fBS2HkScaleSC_PackageLocation;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PackageLocation

// @f4 0x142a63420  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PackageLocation {
extern float fHk2BSScaleSC_PackageLocation;
extern float vHk2BSScaleSC_PackageLocation;
extern float vHk2BSScaleSC_m128_f32_1_PackageLocation;
extern float vHk2BSScaleSC_m128_f32_2_PackageLocation;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PackageLocation()
{
    vHk2BSScaleSC_PackageLocation = fHk2BSScaleSC_PackageLocation;
    vHk2BSScaleSC_m128_f32_1_PackageLocation = fHk2BSScaleSC_PackageLocation;
    vHk2BSScaleSC_m128_f32_2_PackageLocation = fHk2BSScaleSC_PackageLocation;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PackageLocation

// @f4 0x142bbcd70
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

// @f4 0x142bbcdd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageLocation

// @f4 0x142bbcde0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageLocation

// @f4 0x142bbcdf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageLocation

// @f4 0x142bbce00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageLocation

// @f4 0x142bbce10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageLocation

// @f4 0x142bbce20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageLocation

// @f4 0x142bbce30
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_PackageLocation

// @f4 0x142bbce40
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_PackageLocation

// @f4 0x142bbce50
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_PackageLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_PackageLocation() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_PackageLocation

// @f4 0x142bbce60
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_PackageLocation
