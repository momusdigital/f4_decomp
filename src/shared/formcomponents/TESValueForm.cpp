// Functions of shared/formcomponents/TESValueForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>
#include "TESForm.h"
#include <stddef.h>
#include <typeinfo>
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include "shared/ManagedObject.h"
#include "BaseFormComponent.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "types/TBO_InstanceData.h"
#include "enums/BSContainer.h"

// @f4 0x140169a30  shared/formcomponents/TESValueForm.cpp:36
extern void* TESValueForm_vftable[];

void** TESValueForm_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = TESValueForm_vftable;
	return apThis;
}

// @f4 0x140169a50  shared/formcomponents/TESValueForm.cpp:43
namespace ns_TESValueForm_dtor {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const BaseFormComponent_vftable[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent(BaseFormComponent* object)
{
    object->vtable = BaseFormComponent_vftable;
}
}   // namespace ns_TESValueForm_dtor

// @f4 0x140169a70  shared/formcomponents/TESValueForm.cpp:51
// src: REASONED sets the field to the observed constant.
void SetDwordAt8To0(uint32_t* fields) {
    fields[2] = 0x0;
}

// @f4 0x140169a80  shared/formcomponents/TESValueForm.cpp:59
// Does nothing (an empty override or callback).
void TESValueForm_ClearDataComponent()
{
}

// @f4 0x140169a90  shared/formcomponents/TESValueForm.cpp:66
namespace ns_TESValueForm_CopyComponent {
// Copies the value of another value component and marks the owning form's value as changed.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.



// src: CommonLibF4 TESForms.h (CHANGE_TYPE)
enum CHANGE_TYPE
{
    kBaseObjectValue = 1u << 1
};

class TESFile;
template <class Key, class Value> class BSTHashMap;


// src: RTTI (TESValueForm), value after CommonLibF4 FormComponents.h
class TESValueForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    int32_t value;   // 08
};

void TESValueForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESValueForm* other = dynamic_cast<TESValueForm*>(apCopyFC);
    if (other)
    {
        value = other->value;
        TESForm* form = dynamic_cast<TESForm*>(this);
        if (form)
            form->AddChange(kBaseObjectValue);
    }
}
}   // namespace ns_TESValueForm_CopyComponent

// @f4 0x140169b10  shared/formcomponents/TESValueForm.cpp:101
namespace ns_TESValueForm_GetFormValue {


// src: PC_PDB_2019 (TESValueForm: the gold value component)
class TESValueForm : public BaseFormComponent
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData);

    int iValue;   // 0x8
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem : public TESForm
{
public:
    float GetCost(Actor* apCaster) const;
};

// src: PC_PDB_2019 (TESObjectARMO: its data's value at 0x298)
class TESObjectARMO : public TESForm
{
public:
    char cData[0x298 - sizeof(TESForm)];
    int iValue;   // 0x298: data.value
};

// src: PC_PDB_2019 (TESObjectWEAP: its data's value at 0x2a4)
class TESObjectWEAP : public TESForm
{
public:
    char cData[0x2a4 - sizeof(TESForm)];
    int iValue;   // 0x2a4: weaponData.value
};

// src: PC_PDB_2019 (BGSConstructibleObject: its required items at 0x50)
class BGSConstructibleObject : public TESForm
{
public:
    // A required item: the component form and how many.
    struct RequiredItem
    {
        TESForm* pForm;
        unsigned int uiCount;
    };

    // The required items (BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>).
    struct RequiredItemArray
    {
        class const_iterator
        {
        public:
            explicit const_iterator(const RequiredItem* apCurrent) : pCurrent(apCurrent) {}
            bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
            const_iterator& operator++() { ++pCurrent; return *this; }
            const RequiredItem* operator->() const { return pCurrent; }

            const RequiredItem* pCurrent;
        };

        const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
        const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }

        RequiredItem* pData;       // 0x0
        unsigned int uiCapacity;   // 0x8
        unsigned int uiPad;
        unsigned int uiSize;       // 0x10
    };

    char cData[0x50 - sizeof(TESForm)];
    RequiredItemArray* pRequiredItems;   // 0x50
};

enum
{
    FORM_TYPE_ARMO = 0x1d,
    FORM_TYPE_WEAP = 0x2b,
    FORM_TYPE_COBJ = 0x8f
};

// The gold value of a form: its instance data's value if it has one, else by the form's type (an armor's or weapon's
// value, a constructible object's components' summed value, a magic item's cost, a value component's value); -1 if none.
// src: PC_PDB_2019 0x140169b10
int TESValueForm::GetFormValue(const TESForm* apForm, const TBO_InstanceData* apData)
{
    int iValue = apData ? apData->GetValue() : -1;
    if (iValue == -1 && apForm)
    {
        switch (apForm->cFormType)
        {
        case FORM_TYPE_ARMO:
            iValue = static_cast<const TESObjectARMO*>(apForm)->iValue;
            break;
        case FORM_TYPE_WEAP:
            iValue = static_cast<const TESObjectWEAP*>(apForm)->iValue;
            break;
        case FORM_TYPE_COBJ:
            {
                const BGSConstructibleObject::RequiredItemArray* pItems = static_cast<const BGSConstructibleObject*>(apForm)->pRequiredItems;
                iValue = 0;
                if (pItems)
                {
                    BGSConstructibleObject::RequiredItemArray::const_iterator it = pItems->begin();
                    const BGSConstructibleObject::RequiredItemArray::const_iterator itEnd = pItems->end();
                    for (; it != itEnd; ++it)
                    {
                        const unsigned int uiCount = it->uiCount;
                        iValue += GetFormValue(it->pForm, 0) * uiCount;
                    }
                }
            }
            break;
        default:
            if (apForm->IsMagicItem())
                iValue = static_cast<int>(static_cast<const MagicItem*>(apForm)->GetCost(0));
            else
            {
                const TESValueForm* pValueForm = dynamic_cast<const TESValueForm*>(apForm);
                if (pValueForm)
                    iValue = pValueForm->iValue;
            }
            break;
        }
    }
    return iValue;
}
}   // namespace ns_TESValueForm_GetFormValue

// @f4 0x140169c70  shared/formcomponents/TESValueForm.cpp:139
namespace ns_TESValueForm_SetFormValue {
// Stand-in for the form base: the value dword sits right behind the table pointer, and the
// virtual used at the end is the fourteenth slot.
class TESForm
{
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(int32_t arg);

    uint32_t unk08;
};

class TESValueForm : public TESForm
{
public:
    virtual void UnkOwn();
public:
    void SetFormValue(int32_t value);
};

void* RTDynamicCast(void* object, int32_t vfDelta, const void* sourceType, const void* targetType, int32_t isReference);

// Records the value and, when the object really is a form, asks it to refresh in mode 2.
void TESValueForm::SetFormValue(int32_t aiValue)
{
    unk08 = aiValue;
    TESForm* form = (TESForm*)RTDynamicCast(this, 0, &typeid(TESValueForm), &typeid(TESForm), 0);
    if (form)
        form->AddChange(2);
}
}   // namespace ns_TESValueForm_SetFormValue

// @f4 0x140169cc0  shared/formcomponents/TESValueForm.cpp:268
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

void TESValueForm_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x1b);
    if (!((static_cast<uint8_t>((value61 >> 1)) & 1) == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(self + 0x8);
        const uint32_t value311 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
        if (!((value311 + 4) <= value371)) {
            BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value311 + 4));
        }
        const uint32_t value521 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
        *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value521) + value551) = value231;
        *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value311 + 4);
    }
}

// @f4 0x140169d20  shared/formcomponents/TESValueForm.cpp:276
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

void TESValueForm_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apLoadGameBuffer + 0x40);
    if ((static_cast<uint8_t>((value1 >> 1)) & 1) == 0) {
        return;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x8, 4, 4);
    return;
}

// @f4 0x140169d50  shared/formcomponents/TESValueForm.cpp:120
void* TESValueForm_lambda_829165e5_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140169d60  shared/formcomponents/TESValueForm.cpp:117
namespace ns_TESValueForm_lambda_829165e5_operator_call {
extern "C" uint32_t TESValueForm_GetFormValue(void* self, uint32_t arg);

extern "C" uint32_t TESValueForm_lambda_829165e5_operator_call(uint32_t** self, void* apForm, uint32_t auiCount)
{
    uint32_t* counter = *self;
    uint32_t value = TESValueForm_GetFormValue(apForm, 0);
    counter[0] += value * auiCount;
    return BSContainer::Continue;
}
}   // namespace ns_TESValueForm_lambda_829165e5_operator_call

// @f4 0x140169db0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESValueForm_lambda_5005d6f1_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140169e30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESValueForm_lambda_e6f4af5b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESValueForm_lambda_e6f4af5b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESValueForm_lambda_e6f4af5b_operator_call

// @f4 0x140169ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESValueForm_lambda_63bf4ea8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESValueForm_lambda_63bf4ea8_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESValueForm_lambda_63bf4ea8_operator_call

// @f4 0x140169ee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESValueForm_lambda_63bf4ea8_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESValueForm_lambda_63bf4ea8_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESValueForm_lambda_63bf4ea8_helper_func_cdecl

// @f4 0x140169f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESValueForm_lambda_4257305c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESValueForm_lambda_4257305c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESValueForm_lambda_4257305c_operator_call

// @f4 0x140169f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESValueForm_lambda_4257305c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESValueForm_lambda_4257305c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESValueForm_lambda_4257305c_helper_func_cdecl

// @f4 0x140169fc0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_829165e5 {
// addr: 0x140169fc0
// src: reasoned

struct Entry {
    void* object;
    int32_t count;
    int32_t pad;
};

struct Entries : BSTArrayHeapAllocator, BSTArrayBase {
    Entry* Begin() {
        Entry* p = 0;
        if (size)
            p = static_cast<Entry*>(data);
        return p;
    }
    Entry* End() {
        Entry* p = 0;
        if (size)
            p = static_cast<Entry*>(data) + size;
        return p;
    }
};

struct Sum {
    int32_t* total;
    void BGSTypedFormValuePair_ForEachPair_lambda_829165e5(Entries* entries);
};

int32_t TESValueForm_GetFormValue(void* object, uint32_t flags);

void Sum::BGSTypedFormValuePair_ForEachPair_lambda_829165e5(Entries* apPairs)
{
    if (!apPairs)
        return;
    Entry* it = apPairs->Begin();
    Entry* end = apPairs->End();
    for (; it != end; ++it) {
        int32_t count = it->count;
        auto t1 = it->object;
        int32_t* sum = total;
        uint32_t value = TESValueForm_GetFormValue(t1, 0);
        *sum += value * count;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_829165e5

// @f4 0x14016a050
namespace ns_TESValueForm_scalar_deleting_dtor {
struct BaseFormComponent
{
    const void* vtable;
};


extern const void* BaseFormComponent_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BaseFormComponent* TESValueForm_scalar_deleting_dtor(BaseFormComponent* component, uint8_t deletionFlags)
{
    component->vtable = BaseFormComponent_vftable;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, component, false);
    }
    return component;
}
}   // namespace ns_TESValueForm_scalar_deleting_dtor

// @f4 0x1429aced0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESValueForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESValueForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESValueForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESValueForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESValueForm

// @f4 0x1429acee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm

// @f4 0x142b584d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESValueForm()
{
}

// @f4 0x142b584e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESValueForm
