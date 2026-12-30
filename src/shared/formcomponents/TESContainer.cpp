// Functions of shared/formcomponents/TESContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <atomic>
#include <ctype.h>
#include <string.h>
#include "shared/ManagedObject.h"
#include "shared/Vector3.h"
#include "TESFileContainer.h"
#include "BSFixedString.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSPreloadable.h"
#include "shared/BGSOpenCloseForm.h"
#include "IKeywordFormBase.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiPoint3A.h"
#include "types/ContainerItemExtra.h"
#include "types/ContainerObject.h"
#include "types/BGSTransform.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSEquipType.h"
#include "types/BGSKeyword.h"
#include "types/BGSKeywordForm.h"
#include "types/TESObject.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ScrapHeap.h"

// @f4 0x14014e1a0  bsmain/BSModelDB.h:365
namespace ns_TESContainer_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESContainer_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_TESContainer_lambda_3763db3e_ctor

// @f4 0x14014e1c0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESContainer_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESContainer_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14014e200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESContainer_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESContainer_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_TESContainer_lambda_3917b636_ctor

// @f4 0x14014e210  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESContainer_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESContainer_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESContainer_lambda_3917b636_operator_call

// @f4 0x14014e260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESContainer_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESContainer_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESContainer_lambda_4b841932_operator_call

// @f4 0x14014e2b0  shared/formcomponents/TESContainer.cpp:59
namespace ns_ContainerObject_dtor {
struct MemoryManager;
struct OwnedRecord;

class TESBoundObject;
struct ContainerObject
{
    void* owner;
    TESBoundObject* pObj;
    OwnedRecord* pItemExtra;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void ContainerItemExtra_dtor(OwnedRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void ContainerObject_dtor(ContainerObject* holder)
{
    OwnedRecord* record = holder->pItemExtra;
    if (record)
    {
        ContainerItemExtra_dtor(record);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
    }
}
}   // namespace ns_ContainerObject_dtor

// @f4 0x14014e310  shared/formcomponents/TESContainer.cpp:218
namespace ns_ContainerObject_InitItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t ContainerItemExtra_InitItem(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_6c)(uint64_t);

extern unsigned char TESBoundObject_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void ContainerObject_InitItem(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    outputValue1 = value101;
    const uint64_t callResult291 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult291);
    const uint32_t value471 = outputValue1;
    const uint64_t callResult511 = TESForm_GetFormByNumericID(value471);
    const uint64_t callResult831 = RTDynamicCast(callResult511, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESBoundObject_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = callResult831;
    if (!(callResult831 != 0)) {
        if (!(apOwner == 0)) {
            const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(apOwner);
            (*reinterpret_cast<const MemberCallback_6c*>(value1021 + 0x1c8))(apOwner);
        }
    }
    const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1141 == 0)) {
        ContainerItemExtra_InitItem(value1141, apOwner);
    }
}
}   // namespace ns_ContainerObject_InitItem

// @f4 0x14014e3b0  shared/formcomponents/TESContainer.cpp:266
namespace ns_ContainerObject_Compare {
struct Arg1;
struct ContainerObject;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct ContainerObject
{
	unsigned int i_count;
	char pad04[0x4];
	unsigned __int64 pObj;
	unsigned __int64 pItemExtra;
    unsigned char Compare(Arg1* apArg1);
};

unsigned char ContainerItemExtra_IsDefault(unsigned __int64);
unsigned char ContainerItemExtra_Compare(unsigned __int64, unsigned __int64);

unsigned char ContainerObject::Compare(Arg1* apCompare)
{
	if (!apCompare)
	{
	return 1;
	}
	if (i_count != apCompare->u0)
	{
	return 1;
	}
	if (pObj != apCompare->u8)
	{
	return 1;
	}
	unsigned __int64 u102 = pItemExtra;
	if (u102)
	{
	unsigned char r0 = ContainerItemExtra_IsDefault(u102);
	if (!(unsigned char)r0)
	{
	if (!apCompare->u10)
	{
	return 1;
	}
	}
	}
	if (!pItemExtra)
	{
	unsigned __int64 u103 = apCompare->u10;
	if (u103)
	{
	unsigned char r1 = ContainerItemExtra_IsDefault(u103);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	}
	}
	unsigned __int64 u104 = pItemExtra;
	if (u104)
	{
	unsigned __int64 u105 = apCompare->u10;
	if (u105)
	{
	unsigned char compare = ContainerItemExtra_Compare(u104, u105);
	if ((unsigned char)compare)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_ContainerObject_Compare

// @f4 0x14014e520  shared/formcomponents/TESContainer.cpp:758
namespace ns_TESContainer_ctor {
struct TESContainer
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* TESContainer_vftable[];

TESContainer* TESContainer_ctor(TESContainer* apThis)
{
	apThis->pVtable = TESContainer_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_TESContainer_ctor

// @f4 0x14014e540  shared/formcomponents/TESContainer.cpp:768
namespace ns_TESContainer_dtor {
// TESContainer destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct TESContainer;

void TESContainer_FreeObjectList(TESContainer* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct TESContainer : BaseFormComponent
{
    ~TESContainer();
};

TESContainer::~TESContainer()
{
    TESContainer_FreeObjectList(this);
}
}   // namespace ns_TESContainer_dtor

// @f4 0x14014e570  shared/formcomponents/TESContainer.cpp:789
// Does nothing (an empty override or callback).
void TESContainer_InitializeDataComponent()
{
}

// @f4 0x14014e580  shared/formcomponents/TESContainer.cpp:796
namespace ns_TESContainer_ClearDataComponent {
// src: PC_PDB_2019 0x14014e580
class TESContainer : public BaseFormComponent
{
public:
    virtual void ClearDataComponent() override;
    void FreeObjectList();
};

// src: PC_PDB_2019 0x14014e580
void TESContainer::ClearDataComponent()
{
    FreeObjectList();
}
}   // namespace ns_TESContainer_ClearDataComponent

// @f4 0x14014e700  shared/formcomponents/TESContainer.cpp:1004
// TESContainer::InitComponent  // src: PDB 1.10.155

extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // dynamic-initialization guard
extern "C" unsigned char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern "C" unsigned MemoryManager_Instance_uiinitFence;                 // MemoryManager initFence

extern "C" void ContainerObject_InitItem(void* object, void* owner);                  // ContainerObject::InitItem  // src: PDB 1.10.155
extern "C" void ContainerItemExtra_dtor(void* extra);                                // ContainerItemExtra destructor  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* fence);                  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* object, int zero);       // MemoryManager::Deallocate  // src: PDB 1.10.155

class TESBoundObject;

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

struct __declspec(align(8)) TESContainer { // src: PDB 1.10.155
    void* vtable;
    ContainerObject** pContainerObjectsA;  // 0x8
    unsigned int uiNumContainerObjects;    // 0x10
    void InitComponent(void* apOwner);     // TESContainer::InitComponent  // src: PDB 1.10.155
};

void TESContainer::InitComponent(void* apOwner)
{
    AllocationTagScope scope(98);

    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* item = pContainerObjectsA[i];
        if (item != nullptr)
        {
            ContainerObject_InitItem(item, apOwner);
            if (item->pObj != nullptr)
                continue;
        }

        unsigned int slot = i;
        if (i < uiNumContainerObjects - 1)
        {
            do
            {
                unsigned int next = slot + 1;
                pContainerObjectsA[slot] = pContainerObjectsA[next];
                slot = next;
            } while (slot < uiNumContainerObjects - 1);
        }
        --uiNumContainerObjects;
        --i;

        if (item != nullptr)
        {
            void* extra = item->pItemExtra;
            if (extra != nullptr)
            {
                ContainerItemExtra_dtor(extra);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, extra, 0);
            }
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, item, 0);
        }
    }

    if (uiNumContainerObjects == 0)
    {
        ContainerObject** objects = pContainerObjectsA;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, objects, 0);
    }

    etMemContextS = scope.saved;
}

// @f4 0x14014ee70  shared/formcomponents/TESContainer.cpp:818
namespace ns_TESContainer_RemoveContainerObject {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    int32_t saved;
};

void ContainerItemExtra_dtor(ContainerItemExtra* extra);

class TESBoundObject;
struct ContainerObject {
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};


class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    void RemoveContainerObject(ContainerObject* apCObj);
};

// src: PC_PDB_2019 0x14014ee70
void TESContainer::RemoveContainerObject(ContainerObject* apCObj)
{
    MemoryContextScope scope(0x62);
    if (apCObj) {
        for (unsigned int i = 0; i < uiNumContainerObjects; i++) {
            if (pContainerObjectsA[i] == apCObj) {
                for (; i < uiNumContainerObjects - 1; i++) {
                    pContainerObjectsA[i] = pContainerObjectsA[i + 1];
                }
                unsigned int c = uiNumContainerObjects;
                uiNumContainerObjects = c - 1;
                i = c;
            }
        }
        ContainerItemExtra* extra = apCObj->pItemExtra;
        if (extra) {
            ContainerItemExtra_dtor(extra);
            GetMemoryManager().Deallocate(extra, false);
        }
        GetMemoryManager().Deallocate(apCObj, false);
    }
    scope.Restore();
}
}   // namespace ns_TESContainer_RemoveContainerObject

// @f4 0x14014eff0  shared/formcomponents/TESContainer.cpp:1128
namespace ns_TESContainer_HasObject_TESObject {

struct ContainerObject
{
    uint8_t unknown000[0x8];
    TESObject* pObj;
};

struct TESContainer
{
    uint8_t unknown000[0x8];
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    bool HasObject(TESObject* target);
};

bool TESContainer::HasObject(TESObject* apObj)
{
    if (apObj != 0)
    {
        uint32_t count = uiNumContainerObjects;
        uint32_t wanted = apObj->iFormID;
        bool found = false;
        for (uint32_t index = 0; index < count; ++index)
        {
            ContainerObject* wrapper = pContainerObjectsA[index];
            if (wrapper->pObj->iFormID == wanted)
            {
                found = true;
                index = count;
            }
        }
        return found;
    }
    return false;
}
}   // namespace ns_TESContainer_HasObject_TESObject

// @f4 0x14014f040  shared/formcomponents/TESContainer.cpp:1135
namespace ns_TESContainer_HasObject_uint {
struct KeyedEntry {
    uint8_t unk00[0x08];
    void* data;
};

struct TESContainer {
    uint8_t unk00[0x08];
    void** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    bool HasObject(uint32_t key);
};

struct DataWithKey {
    uint8_t unk00[0x14];
    uint32_t key;
};

bool TESContainer::HasObject(uint32_t aiFormID)
{
    bool found = false;
    uint32_t i = 0;
    if (uiNumContainerObjects != 0) {
        do {
            KeyedEntry* entry = (KeyedEntry*)pContainerObjectsA[i];
            DataWithKey* data = (DataWithKey*)entry->data;
            if (data->key == aiFormID) {
                found = true;
                i = uiNumContainerObjects;
            }
            ++i;
        } while (i < uiNumContainerObjects);
    }
    return found;
}
}   // namespace ns_TESContainer_HasObject_uint

// @f4 0x14014f090  shared/formcomponents/TESContainer.cpp:1113
namespace ns_TESContainer_GetContainerWeight {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
};

float TESWeightForm_GetFormWeight(TESForm* form, void* unused);

struct ContainerObject {
    int32_t i_count;
    uint32_t unk04;
    TESForm* pObj;
};

struct TESContainer {
    uint64_t unk00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    float GetContainerWeight();
};

// The total weight of the list: each live form's value times its absolute count.
float TESContainer::GetContainerWeight() {
    float total = 0.0f;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* entry = pContainerObjectsA[i];
        if (!entry->pObj->IsDeleted()) {
            total += TESWeightForm_GetFormWeight(entry->pObj, 0) * static_cast<float>(abs(entry->i_count));
        }
    }
    return total;
}
}   // namespace ns_TESContainer_GetContainerWeight

// @f4 0x14014f110  shared/formcomponents/TESContainer.cpp:1311
namespace ns_TESContainer_GetObjectCount {
struct ItemForm;

struct ContainerObject
{
    int32_t count;
    const ItemForm* pObj;
};

struct TESContainer
{
    void* allocator;
    ContainerObject** pContainerObjectsA;
    uint32_t count;

    int32_t TESContainer_GetObjectCount(const ItemForm* form) const;
};

int32_t TESContainer::TESContainer_GetObjectCount(const ItemForm* apObject) const
{
    const uint32_t size = count;
    int32_t total = 0;
    if (size)
    {
        ContainerObject* const* entry = pContainerObjectsA;
        size_t remaining = size;
        do
        {
            const ContainerObject* item = *entry;
            if (item && item->pObj == apObject)
            {
                total += item->count;
            }
            ++entry;
        } while (--remaining);
    }
    return total;
}
}   // namespace ns_TESContainer_GetObjectCount

// @f4 0x14014f150  shared/formcomponents/TESContainer.cpp:1166
namespace ns_TESContainer_Compare {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk1B[0x2cf - 0x1b];
    int8_t sortPriority;  // 2CF
};

struct ContainerObject
{
    void* unk00;
    TESForm* pObj;  // 08
};

struct TESContainer
{
    int8_t TESContainer_Compare(ContainerObject* a, ContainerObject* b) const;
};

// Orders two inventory entries: armour, then weapons and ammunition, then the rest by form type.
int8_t TESContainer::TESContainer_Compare(ContainerObject* obj1, ContainerObject* obj2) const
{
    if (!obj1 || !obj2)
        return 0;
    int8_t result = 1;
    uint8_t firstType = obj1->pObj->formType;
    uint8_t secondType = obj2->pObj->formType;
    switch (firstType)
    {
    default:
        if (secondType == 0x1d || secondType == 0x2b || secondType == 0x2c || secondType > firstType)
            result = -1;
        else if (secondType == firstType)
            result = 0;
        break;
    case 0x1d:
        if (secondType == 0x2b || secondType == 0x2c)
            result = -1;
        break;
    case 0x2b:
        switch (secondType)
        {
        case 0x2b:
            {
                int firstPriority = obj1->pObj->sortPriority;
                int secondPriority = obj2->pObj->sortPriority;
                if (secondPriority > firstPriority)
                    result = -1;
                else if (secondPriority == firstPriority)
                    result = 0;
            }
            break;
        case 0x2c:
            result = -1;
            break;
        }
        break;
    }
    return result;
}
}   // namespace ns_TESContainer_Compare

// @f4 0x14014f1f0  shared/formcomponents/TESContainer.cpp:1237
namespace ns_TESContainer_ContainerCanHoldType {
// True for the value kinds 26, 29, 30, 33, 34, 35, 43, 44, 47, 48, 50, 54, 56 and 143. Real name and enum unknown.

bool TESContainer_ContainerCanHoldType(int32_t aType)
{
    switch (aType) {
    case SCRL_ID:
    case ARMO_ID:
    case BOOK_ID:
    case INGR_ID:
    case LIGH_ID:
    case MISC_ID:
    case WEAP_ID:
    case AMMO_ID:
    case KEYM_ID:
    case ALCH_ID:
    case NOTE_ID:
    case SLGM_ID:
    case LVLI_ID:
    case COBJ_ID:
        return true;
    default:
        return false;
    }
}
}   // namespace ns_TESContainer_ContainerCanHoldType

// @f4 0x14014f2a0  shared/formcomponents/TESContainer.cpp:1266
namespace ns_TESContainer_ContainerCanHoldForm {
class TESFileArray;
enum ENUM_FORM_ID { kLIGH = 34, kPROJ = 51 };
class TESObjectREFR;
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    const TESObjectREFR* AsReference() const {
        // The const reference query in TESForm's primary virtual table.
        typedef const TESObjectREFR* (*AsReferenceFn)(const TESForm*);
        enum { kAsReferenceSlot = 0x32 };
        return (*reinterpret_cast<const AsReferenceFn* const*>(this))[kAsReferenceSlot](this);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent { BSTArray<Item*> items; };
} }
struct BOUND_DATA {
    int16_t boundMin[3];
    int16_t boundMax[3];
};
class TESBoundObject : public TESObject {
    BOUND_DATA boundData;
    BGSMod::Template::Items templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};
class TESBoundAnimObject : public TESBoundObject {};

class TESFullName : public BaseFormComponent { BGSLocalizedString fullName; };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};
class TESTexture : public BaseFormComponent { BSFixedString textureName; };
class TESIcon : public TESTexture {};
class TESWeightForm : public BaseFormComponent { float weight; };
class TESValueForm : public BaseFormComponent { int value; };
struct DestructibleObjectData;
template <class K, class V> struct BSTTuple { K first; V second; };
namespace BGSTypedFormValuePair { union SharedVal { uint32_t integer; float real; }; }
class BGSPropertySheet : public BaseFormComponent {
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* properties;
};
class TBO_InstanceData;

struct OBJ_LIGH {
    enum { kCanCarry = 1 << 1 };
    int32_t time;
    uint32_t radius, color, flags;
};
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon,
    public BGSMessageIcon, public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm,
    public BGSEquipType, public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    OBJ_LIGH data;
};
struct BGSProjectileData {
    enum { kCanBePickedUp = 1 << 6 };
    uint32_t flags;
};
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel,
    public BGSPreloadable, public BGSDestructibleObjectForm {
public:
    BGSProjectileData Data;
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class TESObjectCELL;
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* form);
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

// src: PC_PDB_2019 0x14014f2a0
bool TESContainer::ContainerCanHoldForm(const TESForm* apForm)
{
    bool canHold = false;
    if (apForm) {
        if (const TESObjectREFR* reference = apForm->AsReference())
            canHold = ContainerCanHoldForm(reference->data.objectReference);
        else if (apForm->GetFormType() == kLIGH)
            canHold = (static_cast<const TESObjectLIGH*>(apForm)->data.flags & OBJ_LIGH::kCanCarry) != 0;
        else if (apForm->GetFormType() == kPROJ)
            canHold = (static_cast<const BGSProjectile*>(apForm)->Data.flags & BGSProjectileData::kCanBePickedUp) != 0;
        else
            canHold = ContainerCanHoldType(apForm->GetFormType());
    }
    return canHold;
}
}   // namespace ns_TESContainer_ContainerCanHoldForm

// @f4 0x14014f320  shared/formcomponents/TESContainer.cpp:1153

// True for an object of kind 15.
bool TESContainer_IsGold(const TESObject* object)
{
    return object && object->iFormID == 15;
}

// @f4 0x14014f340  shared/formcomponents/TESContainer.cpp:2925
namespace ns_TESContainer_GetFilteredObjects {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class TESBoundObject;


// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x14014f340 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};



// src: PC_PDB_2019 TESContainer
class TESContainer : public BaseFormComponent {
public:
    void GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const;

    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// src: PC_PDB_2019 0x14014f340
void TESContainer::GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        for (uint32_t j = 0; i < arDestArray.size; ++j) {
            if (pContainerObjectsA[i]->pObj == arDestArray[j]->pObj) {
                j = arDestArray.size;
            }
        }
        arDestArray.Add(pContainerObjectsA[i]);
    }
}
}   // namespace ns_TESContainer_GetFilteredObjects

// @f4 0x14014f520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESContainer_lambda_3be4ff46_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESContainer_lambda_3be4ff46_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESContainer_lambda_3be4ff46_operator_call

// @f4 0x14014f5a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESContainer_lambda_de910118_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESContainer_lambda_de910118_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESContainer_lambda_de910118_operator_call

// @f4 0x14014f630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESContainer_lambda_84d1e04d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESContainer_lambda_84d1e04d_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESContainer_lambda_84d1e04d_operator_call

// @f4 0x14014f650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESContainer_lambda_84d1e04d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESContainer_lambda_84d1e04d_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESContainer_lambda_84d1e04d_helper_func_cdecl

// @f4 0x14014f6a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESContainer_lambda_dd1f5248_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESContainer_lambda_dd1f5248_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESContainer_lambda_dd1f5248_operator_call

// @f4 0x14014f6f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESContainer_lambda_dd1f5248_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESContainer_lambda_dd1f5248_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESContainer_lambda_dd1f5248_helper_func_cdecl

// @f4 0x14014f7b0
namespace ns_ContainerItemExtra_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ContainerItemExtra_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ContainerItemExtra_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ContainerItemExtra_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ContainerItemExtra_scalar_deleting_dtor

// @f4 0x14014f810
namespace ns_ContainerObject_scalar_deleting_dtor {
struct ContainerObject;

struct ContainerObject
{
    uint8_t pad0[0x10];
    ContainerItemExtra* pItemExtra; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ContainerItemExtra_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

ContainerObject* ContainerObject_scalar_deleting_dtor(ContainerObject* apArg1, int apArg2)
{
    void* value5 = apArg1->pItemExtra;
    if (apArg1->pItemExtra != 0)
    {
        void* value = apArg1->pItemExtra;
        ContainerItemExtra_dtor(apArg1->pItemExtra, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        value5 = value;
    }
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
}   // namespace ns_ContainerObject_scalar_deleting_dtor

// @f4 0x14014f8b0
namespace ns_TESContainer_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char TESContainer_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void TESContainer_FreeObjectList(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct TESContainer_scalar_deleting_dtor {
    void* vptr;

    TESContainer_scalar_deleting_dtor(int flag);
};

TESContainer_scalar_deleting_dtor::TESContainer_scalar_deleting_dtor(int flag)
{
    vptr = TESContainer_vftable;
    TESContainer_FreeObjectList(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_TESContainer_scalar_deleting_dtor

// @f4 0x14014f920  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_ContainerObject_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}

// @f4 0x14014f980  bscore/BSTArray.inl:731
namespace ns_BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14014f9e0  shared/formcomponents/TESContainer.h:113
namespace ns_TESContainer_GetFormComponentType {
class TESContainer;

unsigned int TESContainer_GetFormComponentType(const TESContainer*)
{
    return 0x544e4343u;
}
}   // namespace ns_TESContainer_GetFormComponentType

// @f4 0x14014f9f0  shared/tesforms/objects/BGSProjectile.h:262
namespace ns_BGSProjectile_IsFlagSet {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtC0HasMaskBits(const uint32_t* fields, uint32_t aeFlag) {
    return (fields[48] & aeFlag) != 0;
}
}   // namespace ns_BGSProjectile_IsFlagSet

// @f4 0x1429abbf0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer

// @f4 0x1429abc20  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESContainer(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429abc30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer

// @f4 0x1429abc40  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer);
}

// @f4 0x1429abc50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer

// @f4 0x1429abc60  shared/formcomponents/TESContainer.cpp:53
namespace ns_init_ClipboardContainer {
void atexit_ClipboardContainer();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ClipboardContainer is statically initialised with the TESContainer vtable)
// Registers the exit-time destructor of that TESContainer object.
int RegisterExitDestructor_TESContainer()
{
    return atexit_atonexit(atexit_ClipboardContainer);
}
}   // namespace ns_init_ClipboardContainer

// @f4 0x1429abc70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESContainer {
extern float DEG_1_TESContainer;
extern float DEG_15_TESContainer;

// Derives one global setting from another at startup.
void init_DEG_15_TESContainer()
{
    DEG_15_TESContainer = DEG_1_TESContainer * 15.0f;
}
}   // namespace ns_init_DEG_15_TESContainer

// @f4 0x1429abc90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESContainer {
extern float DEG_TO_RAD_TESContainer;
extern float DEG_1_TESContainer;

void init_DEG_1_TESContainer()
{
    DEG_1_TESContainer = DEG_TO_RAD_TESContainer;
}
}   // namespace ns_init_DEG_1_TESContainer

// @f4 0x1429abcb0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer {
extern unsigned char EmptyIdentifierSC_TESContainer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESContainer, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer

// @f4 0x1429abcc0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESContainer {
extern float fHk2BSScaleSC_TESContainer;
extern float fBS2HkScaleSC_TESContainer;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESContainer()
{
    fBS2HkScaleSC_TESContainer = 1.0f / fHk2BSScaleSC_TESContainer;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESContainer

// @f4 0x1429abce0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer {
extern float DEG_15_TESContainer;
extern float fMaxAngleToConsiderForwardC_TESContainer;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer()
{
    fMaxAngleToConsiderForwardC_TESContainer = DEG_15_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer

// @f4 0x1429abd00  bspathfinding/MovementDefines.h:205
extern float DEG_1_TESContainer;
extern float fSmallAngleS_TESContainer;

void init_Movement_Constants_fSmallAngleS_TESContainer()
{
    fSmallAngleS_TESContainer = DEG_1_TESContainer;
}

// @f4 0x1429abd20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESContainer {
extern float DEG_1_TESContainer;
extern float fSmallAngleSpeedS_TESContainer;

void init_Movement_Constants_fSmallAngleSpeedS_TESContainer()
{
    fSmallAngleSpeedS_TESContainer = DEG_1_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESContainer

// @f4 0x1429abd40  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESContainer {
extern "C" float fBS2HkScaleSC_TESContainer;
extern "C" float vBS2HkScaleSC_TESContainer;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESContainer;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESContainer;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESContainer()
{
    float v = fBS2HkScaleSC_TESContainer;
    vBS2HkScaleSC_TESContainer = v;
    vBS2HkScaleSC_m128_f32_1_TESContainer = v;
    vBS2HkScaleSC_m128_f32_2_TESContainer = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESContainer

// @f4 0x1429abd70  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESContainer {
extern float fHk2BSScaleSC_TESContainer;
extern Vector3 vHk2BSScaleSC_TESContainer;

void init_bhkConvert_vHk2BSScaleSC_TESContainer()
{
    const float component = fHk2BSScaleSC_TESContainer;
    vHk2BSScaleSC_TESContainer.x = component;
    vHk2BSScaleSC_TESContainer.y = component;
    vHk2BSScaleSC_TESContainer.z = component;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESContainer

// @f4 0x142b57ab0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer

// @f4 0x142b57b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer

// @f4 0x142b57b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer

// @f4 0x142b57b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer

// @f4 0x142b57b40
namespace ns_atexit_ClipboardContainer {
extern void* ClipboardContainer;
extern void* TESContainer_vftable[];
extern void* BaseFormComponent_vftable[];
void TESContainer_FreeObjectList(void* apThis);

void atexit_ClipboardContainer()
{
	ClipboardContainer = TESContainer_vftable;
	TESContainer_FreeObjectList(&ClipboardContainer);
	ClipboardContainer = BaseFormComponent_vftable;
}
}   // namespace ns_atexit_ClipboardContainer
