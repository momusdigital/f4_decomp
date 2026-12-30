// Functions of game/ai/custompackages/CustomPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSTArray.h"
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "fields/CustomActorPackageData.h"
#include "shared/BGSPackageDataList.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/CustomActorPackageData.h"
#include "enums/BSContainer.h"
#include "enums/PTYPE.h"

// @f4 0x140f51e40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CustomPackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CustomPackage_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CustomPackage_lambda_3917b636_operator_call

// @f4 0x140f51e90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CustomPackage_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CustomPackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CustomPackage_lambda_4b841932_operator_call

// @f4 0x140f51ee0  game/ai/custompackages/CustomPackage.cpp:33
namespace ns_CustomActorPackageData_ctor {
extern void* CustomActorPackageData_vftable[]; // ??_7CustomActorPackageData@@6B@

struct BGSPackageDataList
{
    void BGSPackageDataList_ctor();                                         // constructor
    void BGSPackageDataList_Copy(const BGSPackageDataList* other); // copies
    uint8_t data[0x18];
};

struct CustomActorPackageData_Source
{
    uint64_t                    unk00;
    BGSPackageDataList data; // 0x08
};

struct CustomActorPackageData_Package;
CustomActorPackageData_Source* TESPackage_GetCustomPackageData(CustomActorPackageData_Package* package); // the package's data

// src: RTTI
class IProcedureTreeExecState;
class CustomActorPackageData
{
public:
    CustomActorPackageData* CustomActorPackageData_ctor(CustomActorPackageData_Package* package);

    void**                      vtable; // 0x00
    BGSPackageDataList data;   // 0x08
    IProcedureTreeExecState*                       pProcedureExecState;  // 0x20
};

// Constructor: copies the package's data when there is some.
CustomActorPackageData* CustomActorPackageData::CustomActorPackageData_ctor(CustomActorPackageData_Package* apPackage)
{
    vtable = CustomActorPackageData_vftable;
    data.BGSPackageDataList_ctor();
    pProcedureExecState = NULL;
    if (apPackage)
    {
        CustomActorPackageData_Source* source = TESPackage_GetCustomPackageData(apPackage);
        if (source)
            data.BGSPackageDataList_Copy(&source->data);
    }
    return this;
}
}   // namespace ns_CustomActorPackageData_ctor

// @f4 0x140f51f50  game/ai/custompackages/CustomPackage.cpp:47
namespace ns_CustomActorPackageData_dtor {

struct CustomActorPackageData
{
	void** pVtable;
	BGSPackageDataList PackageData;
};
extern void* CustomActorPackageData_vftable[];
void CustomActorPackageData_ClearProcedureExecState(CustomActorPackageData* apThis);
void BGSPackageDataList_dtor(void* apThis);
void ActorPackageData_dtor(CustomActorPackageData* apThis);

void CustomActorPackageData_dtor(CustomActorPackageData* apThis)
{
	apThis->pVtable = CustomActorPackageData_vftable;
	CustomActorPackageData_ClearProcedureExecState(apThis);
	BGSPackageDataList_dtor(&apThis->PackageData);
	ActorPackageData_dtor(apThis);
}
}   // namespace ns_CustomActorPackageData_dtor

// @f4 0x140f51f90  game/ai/custompackages/CustomPackage.cpp:85
namespace ns_CustomActorPackageData_SaveGame {
struct BGSSaveFormBuffer;
struct PackageData;
struct IProcedureTreeExecState;

struct BGSSaveFormBuffer
{
    virtual void s0();
    virtual void* s1();
    char* Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

struct PackageData
{
    uint8_t pad0[0x8];
    unsigned int m8;
    uint8_t padc[0x2c];
    unsigned short m38;
};

struct IProcedureTreeExecState
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void* s5();
    virtual void s6(void*, void*);
};

struct VersionSink
{
    volatile unsigned int value;
};

extern unsigned char str_empty[];

unsigned char TESForm_IsCreated(void*);
void BGSPackageDataList_SaveGame(void*, void*, void*);
void BGSPackageDataList_SaveGameAllData(void*, void*);
void* TESPackage_GetCustomPackageData(void*);
void BGSSaveGameBuffer_SaveString(void*, const char*, unsigned int);
void BGSSaveGameBuffer_ExpandBuffer(void*, unsigned int);
void* BSFixedString_QString(void*);

void CustomActorPackageData_SaveGame(char* thisPtr, BGSSaveFormBuffer* apSaveGameBuffer)
{
    void* form = apSaveGameBuffer->s1();
    PackageData* pkg = (PackageData*)TESPackage_GetCustomPackageData(form);
    unsigned int uiversion = pkg->m38;
    VersionSink sink;
    sink.value = uiversion;
    unsigned int size = apSaveGameBuffer->iBufferPosition + 4;
    if (size > apSaveGameBuffer->iBufferSize)
    {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, size);
    }
    unsigned int offset = apSaveGameBuffer->iBufferPosition;
    char* data = apSaveGameBuffer->Buffer;
    *(unsigned int*)(data + offset) = uiversion;
    apSaveGameBuffer->iBufferPosition = size;
    if (TESForm_IsCreated(form))
    {
        BGSPackageDataList_SaveGameAllData(thisPtr + 8, apSaveGameBuffer);
    }
    else
    {
        BGSPackageDataList_SaveGame(thisPtr + 8, apSaveGameBuffer, (char*)pkg + 8);
    }
    if (*(void* *)&((fields::CustomActorPackageData *)thisPtr)->pProcedureExecState != 0)
    {
        void* name = ((IProcedureTreeExecState*)*(void* *)&((fields::CustomActorPackageData *)thisPtr)->pProcedureExecState)->s5();
        const char* str = (const char*)BSFixedString_QString(name);
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, str, 0);
        ((IProcedureTreeExecState*)*(void* *)&((fields::CustomActorPackageData *)thisPtr)->pProcedureExecState)->s6(apSaveGameBuffer, thisPtr);
    }
    else
    {
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, (const char*)str_empty, 0);
    }
}
}   // namespace ns_CustomActorPackageData_SaveGame

// @f4 0x140f52210  game/ai/custompackages/CustomPackage.cpp:155
namespace ns_CustomActorPackageData_InitLoadGame {
// CustomActorPackageData::InitLoadGame
// src: PDB 1.10.155

struct LinkedNode;

struct VTable
{
    void* fn[0x60];
};

struct LinkedNodeValue
{
    VTable* vtable;  // 0x00
};

struct LinkedNode
{
};

class TESCustomPackageData : public LinkedNode
{
public:
    void BuildKeepAnEyeOnProcedureTree();
    void BuildWarnToLeaveProcedureTree();
    void BuildWaitForDialogueProcedureTree();
};

struct TESForm
{
    VTable* vtable;        // 0x00
    uint8_t pad_08[0x0C];  // 0x08
    uint32_t formID;       // 0x14
    uint8_t pad_18[0xA8];  // 0x18
    uint32_t type;         // 0xC0

    bool IsCreated() const;
};

class TESPackage : public TESForm
{
public:
    TESCustomPackageData* GetCustomPackageData() const;
};

class IProcedureTreeExecState
{
public:
    VTable* vtable;  // 0x00
};

class BGSProcedureTreeExecStateFactory
{
public:
    static void DestroySafe(IProcedureTreeExecState* state);
};

class CustomActorPackageData
{
public:
    VTable* vtable;                      // 0x00
    uint8_t pad_08[0x18];                // 0x08
    IProcedureTreeExecState* execState;  // 0x20
};

struct ActorPackageLoadFormBuffer
{
    TESForm* pBuffer;        // 0x00
    TESPackage* pPackage;  // 0x08
};

extern const char str_Resetting_out_of_date_exec_state_data_fr[];

void* LinkedNode_GetFinalValue(LinkedNode* node);
void SaveGameWarning(const char* fmt, ...);

typedef void (*SetFormFn)(void* object, TESForm* form);
typedef bool (*AcceptStateFn)(void* object, IProcedureTreeExecState* state);
typedef const char* (*GetFormNameFn)(void* object);

void CustomActorPackageData_InitLoadGame(CustomActorPackageData* self, ActorPackageLoadFormBuffer* apCustomLoadGameBuffer)
{
    TESPackage* package = apCustomLoadGameBuffer->pPackage;
    TESCustomPackageData* custom = package ? package->GetCustomPackageData() : 0;

    if (package->type == 0x30)
        custom->BuildKeepAnEyeOnProcedureTree();
    else if (package->type == 0x31)
        custom->BuildWarnToLeaveProcedureTree();
    else if (package->type == 0x21)
        custom->BuildWaitForDialogueProcedureTree();

    if (self->execState)
    {
        ((SetFormFn)self->execState->vtable->fn[8])(self->execState, apCustomLoadGameBuffer->pBuffer);

        if (!package->IsCreated() && custom && LinkedNode_GetFinalValue(custom))
        {
            LinkedNodeValue* value = (LinkedNodeValue*)LinkedNode_GetFinalValue(custom);
            if (!((AcceptStateFn)value->vtable->fn[17])(value, self->execState))
            {
                uint32_t formID = package->formID;
                SaveGameWarning(str_Resetting_out_of_date_exec_state_data_fr,
                                ((GetFormNameFn)package->vtable->fn[58])(package), formID);
                BGSProcedureTreeExecStateFactory::DestroySafe(self->execState);
                self->execState = 0;
                ((SetFormFn)self->vtable->fn[8])(self, package);
            }
        }
    }
}
}   // namespace ns_CustomActorPackageData_InitLoadGame

// @f4 0x140f52320  game/ai/custompackages/CustomPackage.cpp:194
namespace ns_CustomActorPackageData_ResetPackData {
uint64_t TESPackage_GetCustomPackageData(uint64_t);
uint64_t BGSPackageDataList_Copy(uint64_t, uint64_t);

void CustomActorPackageData_ResetPackData(uint64_t self, uint64_t apPack)
{
    if (!(apPack == 0)) {
        const uint64_t callResult161 = TESPackage_GetCustomPackageData(apPack);
        if (!(callResult161 == 0)) {
            BGSPackageDataList_Copy(self + 0x8, callResult161 + 0x8);
        }
    }
}
}   // namespace ns_CustomActorPackageData_ResetPackData

// @f4 0x140f52360  game/ai/custompackages/CustomPackage.cpp:53

IProcedureTreeExecState* CustomActorPackageData_GetProcedureExecState(CustomActorPackageData* self) {
    return self->pProcedureExecState;
}

// @f4 0x140f52370  game/ai/custompackages/CustomPackage.cpp:59
namespace ns_CustomActorPackageData_SetProcedureExecState {
struct CustomActorPackageData {
    uint64_t unk00;
    uint64_t PackageData_pDataA;
    uint64_t PackageData_pUIDsA;
    uint64_t unk18;
    void* pProcedureExecState;
};

void CustomActorPackageData_SetProcedureExecState(CustomActorPackageData* self, void* apProcedureExecState) {
    self->pProcedureExecState = apProcedureExecState;
}
}   // namespace ns_CustomActorPackageData_SetProcedureExecState

// @f4 0x140f52380  game/ai/custompackages/CustomPackage.cpp:64
namespace ns_CustomActorPackageData_ClearProcedureExecState {
// src: reasoned layout from this function: the package data's object (slot 5 gives its type key)
class IProcedureTreeExecState {
public:
    virtual void v00(); virtual void CleanUp(); virtual void RecycleChildren(); virtual void GetDialogueTopicSelection(); virtual void GetHoldPositionLocation();
    virtual void* QType();
};

// src: reasoned layout from this function: the handler for that type (slot 2 takes the object)
class CustomPackageHandler {
public:
    virtual void v00(); virtual void Create();
    virtual void Destroy(IProcedureTreeExecState* object);
};

class CustomPackageRegistry;
CustomPackageRegistry* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();                                          // the handler registry
CustomPackageHandler* BSTFactoryManager_GetFactory_IProcedureTreeExecState(CustomPackageRegistry* registry, void* key);  // finds the handler for a key

// src: RTTI (.?AVCustomActorPackageData@@); fields from this function
struct CustomActorPackageData {
    uint8_t unk00[0x20];
    IProcedureTreeExecState* pProcedureExecState;   // 20
};

// src: RTTI (slot 4 of CustomActorPackageData's vtable); the function's name is not known. Hands the object at
// +0x20 to the registry's handler for its type (slot 5 key), then clears the pointer.
void CustomActorPackageData_ClearProcedureExecState(CustomActorPackageData* data)
{
    IProcedureTreeExecState* object = data->pProcedureExecState;
    if (object) {
        void* key = object->QType();
        CustomPackageHandler* handler = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), key);
        if (handler) {
            handler->Destroy(object);
        }
    }
    data->pProcedureExecState = 0;
}
}   // namespace ns_CustomActorPackageData_ClearProcedureExecState

// @f4 0x140f52410  game/ai/AIProcess.h:1380
namespace ns_CustomPackage_lambda_d0851694_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CustomPackage_lambda_d0851694_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CustomPackage_lambda_d0851694_operator_call

// @f4 0x140f52440  game/ai/AIProcess.h:1395
namespace ns_CustomPackage_lambda_82631637_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CustomPackage_lambda_82631637_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CustomPackage_lambda_82631637_operator_call

// @f4 0x140f52470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CustomPackage_lambda_9f491239_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CustomPackage_lambda_9f491239_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CustomPackage_lambda_9f491239_operator_call

// @f4 0x140f524f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CustomPackage_lambda_07d9a14d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CustomPackage_lambda_07d9a14d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CustomPackage_lambda_07d9a14d_operator_call

// @f4 0x140f52580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CustomPackage_lambda_6d721d22_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CustomPackage_lambda_6d721d22_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CustomPackage_lambda_6d721d22_operator_call

// @f4 0x140f525d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CustomPackage_lambda_6d721d22_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CustomPackage_lambda_6d721d22_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CustomPackage_lambda_6d721d22_helper_func_cdecl

// @f4 0x140f52650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CustomPackage_lambda_c50e543d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CustomPackage_lambda_c50e543d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CustomPackage_lambda_c50e543d_operator_call

// @f4 0x140f52670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CustomPackage_lambda_c50e543d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CustomPackage_lambda_c50e543d_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CustomPackage_lambda_c50e543d_helper_func_cdecl

// @f4 0x140f526e0  game/ai/AIProcess.h:1441
namespace ns_CustomPackage_lambda_ba67d884_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int CustomPackage_lambda_ba67d884_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_CustomPackage_lambda_ba67d884_operator_call

// @f4 0x140f52720  game/ai/AIProcess.h:1453
namespace ns_CustomPackage_lambda_705d8f51_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CustomPackage_lambda_705d8f51_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CustomPackage_lambda_705d8f51_operator_call

// @f4 0x140f52760  game/ai/AIProcess.h:1441
namespace ns_CustomPackage_lambda_f1ff24dc_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t CustomPackage_lambda_f1ff24dc_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CustomPackage_lambda_f1ff24dc_operator_call

// @f4 0x140f52790
namespace ns_CustomActorPackageData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct CustomActorPackageData
{
	void** pVtable;
	BGSPackageDataList PackageData;
};
extern void* CustomActorPackageData_vftable[];
void CustomActorPackageData_ClearProcedureExecState(CustomActorPackageData* apThis);
void BGSPackageDataList_dtor(void* apThis);
void ActorPackageData_dtor(CustomActorPackageData* apThis);

CustomActorPackageData* CustomActorPackageData_scalar_deleting_dtor(CustomActorPackageData* apThis, unsigned int auiFlags)
{
	apThis->pVtable = CustomActorPackageData_vftable;
	CustomActorPackageData_ClearProcedureExecState(apThis);
	BGSPackageDataList_dtor(&apThis->PackageData);
	ActorPackageData_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CustomActorPackageData_scalar_deleting_dtor

// @f4 0x140f52800  game/ai/custompackages/CustomPackage.h:53
namespace ns_CustomActorPackageData_GetPackageType {
class CustomActorPackageData;

unsigned int CustomActorPackageData_GetPackageType(const CustomActorPackageData*)
{
    return PTYPE_CUSTOM;
}
}   // namespace ns_CustomActorPackageData_GetPackageType

// @f4 0x140f52810  shared/ai/PackageDataCustom.h:89
struct TESCustomPackageData {
    uint64_t unk00;
    uint64_t Data_pDataA;
    uint64_t Data_pUIDsA;
    uint64_t unk18;
    uint64_t pProcedureTree;
    uint64_t spNameMap;
    uint64_t pTemplateParent;
    uint16_t iVersion;
    unsigned int QVersion();
};

unsigned int TESCustomPackageData::QVersion() {
    return iVersion;
}

// @f4 0x142ab1920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage

// @f4 0x142ab1930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage

// @f4 0x142ab1940  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CustomPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CustomPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CustomPackage);
}

// @f4 0x142ab1950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage

// @f4 0x142ab1960  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CustomPackage {
extern float DEG_1_CustomPackage;
extern float DEG_15_CustomPackage;

// Derives one global setting from another at startup.
void init_DEG_15_CustomPackage()
{
    DEG_15_CustomPackage = DEG_1_CustomPackage * 15.0f;
}
}   // namespace ns_init_DEG_15_CustomPackage

// @f4 0x142ab1980  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CustomPackage {
extern float DEG_TO_RAD_CustomPackage;
extern float DEG_1_CustomPackage;

void init_DEG_1_CustomPackage()
{
    DEG_1_CustomPackage = DEG_TO_RAD_CustomPackage;
}
}   // namespace ns_init_DEG_1_CustomPackage

// @f4 0x142ab19a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CustomPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CustomPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CustomPackage, 0);
}

// @f4 0x142ab19b0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CustomPackage {
extern float DEG_15_CustomPackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CustomPackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CustomPackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CustomPackage = DEG_15_CustomPackage;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CustomPackage

// @f4 0x142be6630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CustomPackage

// @f4 0x142be6640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CustomPackage

// @f4 0x142be6650
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CustomPackage()
{
}

// @f4 0x142be6660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CustomPackage
