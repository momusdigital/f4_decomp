// Functions of shared/ai/Package in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/TESPackageData.h"
#include "TESObjectREFR.h"
#include "shared/Form.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/PACKAGE_DATA.h"
#include "types/TESTopic.h"
#include "types/BGSKeyword.h"
#include "types/TESFollowPackageData.h"
#include "enums/BSContainer.h"
#include "enums/CALENDAR_MONTH.h"
#include "enums/OBJECT_TYPE.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"
#include "enums/PACK_LOC_TYPE.h"
#include "enums/PACK_TARG_TYPE.h"
#include "enums/PTYPE.h"

// @f4 0x140717500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Package_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Package_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Package_lambda_3917b636_operator_call

// @f4 0x140717550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Package_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Package_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Package_lambda_4b841932_operator_call

// @f4 0x1407175c0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int Package_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x140717620  bsmain/Setting.h:728
// Package_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t Package_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::Package_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x140717660  shared/ai/Package.cpp:593
namespace ns_TESPackage_CreatePackage {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

// src: reasoned name (memory context of this thread)
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (saves the thread's memory context and sets a new one until Restore)
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESObjectCELL;


// src: symbol map (PTYPE)
enum PTYPE
{
};

class TESPackage : public TESForm
{
public:
    static TESPackage* CreatePackage(PTYPE aPackageType);

    // src: symbol map (TESPackage::TESPackage); out of line
    TESPackage* TESPackage_ctor();
    void SetPackType(PTYPE aType);

    uint8_t pad20[0xc8 - 0x20];
};

// src: symbol map (DialoguePackage)
class DialoguePackage : public TESPackage
{
public:
    // src: symbol map (DialoguePackage::DialoguePackage); out of line
    DialoguePackage* DialoguePackage_ctor();

    uint8_t padc8[0xe8 - 0xc8];
};

// src: symbol map (AlarmPackage)
class AlarmPackage : public TESPackage
{
public:
    // src: symbol map (AlarmPackage constructor); out of line
    AlarmPackage* AlarmPackage_ctor();

    uint8_t padc8[0xe0 - 0xc8];
};

// src: symbol map (FleePackage)
class FleePackage : public TESPackage
{
public:
    // src: symbol map (FleePackage::FleePackage); out of line
    FleePackage* FleePackage_ctor(TESObjectREFR* apFleeFrom, TESObjectCELL* apCell, TESObjectREFR* apFleeTo);

    uint8_t padc8[0x100 - 0xc8];
};

// src: symbol map (TrespassPackage)
class TrespassPackage : public TESPackage
{
public:
    // src: symbol map (TrespassPackage::TrespassPackage); out of line
    TrespassPackage* TrespassPackage_ctor();

    uint8_t padc8[0xe8 - 0xc8];
};

// src: symbol map (SpectatorPackage)
class SpectatorPackage : public TESPackage
{
public:
    // src: symbol map (SpectatorPackage::SpectatorPackage); out of line
    SpectatorPackage* SpectatorPackage_ctor();

    uint8_t padc8[0x110 - 0xc8];
};

// src: PC_PDB_2019 0x140717660
TESPackage* TESPackage::CreatePackage(PTYPE aPackageType)
{
    FormTypeScope scope(0x70);
    TESPackage* package = 0;
    switch (aPackageType) {
    case PTYPE_DIALOGUE:
    case PTYPE_IN_GAME_DIALOGUE: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(DialoguePackage));
        package = memory ? static_cast<DialoguePackage*>(memory)->DialoguePackage_ctor() : 0;
        break;
    }
    case PTYPE_ALARM: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(AlarmPackage));
        package = memory ? static_cast<AlarmPackage*>(memory)->AlarmPackage_ctor() : 0;
        break;
    }
    case PTYPE_FLEE: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(FleePackage));
        package = memory ? static_cast<FleePackage*>(memory)->FleePackage_ctor(0, 0, 0) : 0;
        break;
    }
    case PTYPE_TRESPASS: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(TrespassPackage));
        package = memory ? static_cast<TrespassPackage*>(memory)->TrespassPackage_ctor() : 0;
        break;
    }
    case PTYPE_SPECTATOR: {
        void* memory = AllocateDefaultAlignedBytes(sizeof(SpectatorPackage));
        package = memory ? static_cast<SpectatorPackage*>(memory)->SpectatorPackage_ctor() : 0;
        break;
    }
    case PTYPE_NONE:
    case PTYPE_AMBUSH:
    case PTYPE_FIND:
    case PTYPE_COUNT:
        break;
    default: {
        void* memory = GetMemoryManager().Allocate(sizeof(TESPackage), 0, false);
        package = memory ? static_cast<TESPackage*>(memory)->TESPackage_ctor() : 0;
        break;
    }
    }
    if (package)
        package->SetPackType(aPackageType);
    scope.Restore();
    return package;
}
}   // namespace ns_TESPackage_CreatePackage

// @f4 0x140717820  shared/ai/Package.cpp:502
namespace ns_TESPackage_ctor {
struct PackageSchedule
{
	char data[0x10];
};

struct TESCondition
{
	char data[0x18];
};

struct PackageEventAction
{
	char data[0x18];
};

struct Member90
{
	char data[0x18];
};

struct Membera8
{
	char data[0x1c];
};

struct TESPackage
{
	void** pVtable;
	char pad08[0x12];
	unsigned char cFormType;
	char pad1b[0x35];
	PackageSchedule packSched;
	TESCondition packConditions;
	PackageEventAction OnBegin;
	Member90 OnEnd;
	Membera8 OnChange;
	unsigned int uiRefCount;
};
void TESForm_ctor(TESPackage* apThis);
extern void* TESPackage_vftable[];
void PackageSchedule_ctor(void* apThis);
void TESCondition_ctor(void* apThis);
void PackageEventAction_ctor(void* apThis);
void TESPackage_InitializeData(TESPackage* apThis);

TESPackage* TESPackage_ctor(TESPackage* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = TESPackage_vftable;
	PackageSchedule_ctor(&apThis->packSched);
	TESCondition_ctor(&apThis->packConditions);
	PackageEventAction_ctor(&apThis->OnBegin);
	PackageEventAction_ctor(&apThis->OnEnd);
	PackageEventAction_ctor(&apThis->OnChange);
	apThis->uiRefCount = 0;
	apThis->cFormType = 0x52;
	TESPackage_InitializeData(apThis);
	return apThis;
}
}   // namespace ns_TESPackage_ctor

// @f4 0x140717890  shared/ai/Package.cpp:516
namespace ns_TESPackage_dtor {
struct TESPackage;
struct Type;
struct LocalType;

struct PackageSchedule
{
	char data[0x10];
};

struct TESCondition
{
	char data[0x18];
};

struct PackageEventAction
{
	char data[0x18];
};

struct Member90_Object
{
	char data[0x18];
};

struct Membera8_Object
{
	char data[0x1c];
};

struct TESPackage
{
	void** pVtable;
	char pad08[0xc];
	unsigned int iFormID;
	char pad18[0x8];
	unsigned int PackData_iPackFlags;
	unsigned char PackData_cPackType;
	char pad25[0x2b];
	PackageSchedule packSched;
	TESCondition packConditions;
	PackageEventAction OnBegin;
	Member90_Object OnEnd;
	Membera8_Object OnChange;
	unsigned int uiRefCount;
};

struct Type
{
	char pad00[0x100d];
	unsigned char u100d;
};

struct LocalType
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern LocalType* pSaveLoadGame;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern void* TESPackage_vftable[];
void ProcessLists_NullOutActorsPackage(unsigned __int64, TESPackage*);
unsigned char TESDataHandler_IsFormIDCreated(Type*, unsigned int);
void TESPackage_ClearData(TESPackage*);
void PackageEventAction_dtor(void*);
void TESCondition_dtor(void*);
void PackageSchedule_dtor(void*);
void TESForm_dtor(TESPackage*);

void TESPackage_dtor(TESPackage* apThis)
{
	apThis->pVtable = TESPackage_vftable;
	Type* v0;
	v0 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
	if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->u100d)
	{
	++apThis->uiRefCount;
	if (((unsigned char)(pSaveLoadGame->u360 >> 1) & 1) || apThis->PackData_cPackType != 0x1a)
	{
	ProcessLists_NullOutActorsPackage(BSTSingletonSDMBase_pinstanceS_ProcessLists, apThis);
	}
	--apThis->uiRefCount;
	v0 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
	}
	unsigned char u142 = TESDataHandler_IsFormIDCreated(v0, apThis->iFormID);
	if ((unsigned char)u142)
	{
	apThis->PackData_iPackFlags = apThis->PackData_iPackFlags & 0xfffff7ff;
	}
	TESPackage_ClearData(apThis);
	PackageEventAction_dtor(&apThis->OnChange);
	PackageEventAction_dtor(&apThis->OnEnd);
	PackageEventAction_dtor(&apThis->OnBegin);
	TESCondition_dtor(&apThis->packConditions);
	PackageSchedule_dtor(&apThis->packSched);
	TESForm_dtor(apThis);
}
}   // namespace ns_TESPackage_dtor

// @f4 0x140717950  shared/ai/Package.cpp:2903
namespace ns_TESPackage_SetWaiting {
struct FormRegistry;
extern FormRegistry* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
bool TESDataHandler_IsFormIDCreated(FormRegistry* registry, uint32_t formId);

struct TESPackage
{
    virtual void Unknown0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void MarkChanged(uint32_t changeMask);
    virtual void ClearChanged(uint32_t changeMask);

    uintptr_t unknown08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uintptr_t unknown18;
    uint32_t PackData_iPackFlags;

    void TESPackage_SetWaiting(bool enabled);
};

void TESPackage::TESPackage_SetWaiting(bool abVal)
{
    if (abVal)
    {
        PackData_iPackFlags |= 0x10000;
        if (!TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, iFormID))
            MarkChanged(0x40000000);
    }
    else
    {
        PackData_iPackFlags &= ~0x10000u;
        if (!TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, iFormID))
            ClearChanged(0x40000000);
    }
}
}   // namespace ns_TESPackage_SetWaiting

// @f4 0x1407179d0  shared/ai/Package.cpp:8709
struct PackageOptions {
    unsigned char formData[0x20];
    unsigned int flags;
    unsigned short packageType;
    unsigned char preferredSpeed;
    unsigned char interruptOverride;
    unsigned short interruptFlags;
    unsigned char scheduleData[0x3e];
    void* relatedPackage;
};

template<class T>
inline bool PackageFlag(T flags, unsigned int bit)
{
    return ((flags >> bit) & 1) != 0;
}

template<class T>
inline void SetPackageFlag(T& flags, unsigned int bit, bool enabled)
{
    T mask = static_cast<T>(1u << bit);
    if (enabled)
        flags |= mask;
    else
        flags &= static_cast<T>(~mask);
}

inline bool PackageFlagCleared(unsigned int flags, unsigned int bit)
{
    return !PackageFlag(flags, bit);
}

inline void SetInvertedPackageFlag(unsigned int& flags, unsigned int bit, bool enabled)
{
    if (!enabled)
        flags |= 1u << bit;
    else
        flags &= ~(1u << bit);
}

void TESPackage_CopyAllFlags(PackageOptions& destination, const PackageOptions& source)
{
    SetPackageFlag(destination.interruptFlags, 0, PackageFlag(source.interruptFlags, 0));
    SetPackageFlag(destination.interruptFlags, 1, PackageFlag(source.interruptFlags, 1));
    SetPackageFlag(destination.interruptFlags, 2, PackageFlag(source.interruptFlags, 2));
    SetPackageFlag(destination.interruptFlags, 3, PackageFlag(source.interruptFlags, 3));
    SetPackageFlag(destination.interruptFlags, 4, PackageFlag(source.interruptFlags, 4));
    SetPackageFlag(destination.interruptFlags, 5, PackageFlag(source.interruptFlags, 5));
    SetPackageFlag(destination.interruptFlags, 6, PackageFlag(source.interruptFlags, 6));
    SetPackageFlag(destination.interruptFlags, 7, PackageFlag(source.interruptFlags, 7));
    SetPackageFlag(destination.interruptFlags, 8, PackageFlag(source.interruptFlags, 8));
    SetPackageFlag(destination.interruptFlags, 9, PackageFlag(source.interruptFlags, 9));
    SetPackageFlag(destination.interruptFlags, 10, PackageFlag(source.interruptFlags, 10));
    SetPackageFlag(destination.flags, 23, PackageFlag(source.flags, 23));
    SetPackageFlag(destination.flags, 20, PackageFlag(source.flags, 20));
    SetPackageFlag(destination.flags, 21, PackageFlag(source.flags, 21));
    SetPackageFlag(destination.flags, 13, PackageFlag(source.flags, 13));
    SetPackageFlag(destination.flags, 17, PackageFlag(source.flags, 17));
    SetInvertedPackageFlag(destination.flags, 27, PackageFlagCleared(source.flags, 27));
    destination.relatedPackage = source.relatedPackage;
    SetPackageFlag(destination.flags, 26, PackageFlag(source.flags, 26));
    SetPackageFlag(destination.flags, 22, PackageFlag(source.flags, 22));
    SetPackageFlag(destination.flags, 19, PackageFlag(source.flags, 19));
    SetPackageFlag(destination.flags, 18, PackageFlag(source.flags, 18));
    SetInvertedPackageFlag(destination.flags, 28, PackageFlagCleared(source.flags, 28));
    SetPackageFlag(destination.flags, 29, PackageFlag(source.flags, 29));
    destination.preferredSpeed = source.preferredSpeed;
}

// @f4 0x140717c60  shared/ai/Package.cpp:649
namespace ns_TESPackage_GetUnlockDoorsAtStart {
struct TESPackage
{
	char pad00[0x20];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
    bool GetUnlockDoorsAtStart() const;
};

bool TESPackage::GetUnlockDoorsAtStart() const
{
	return ucField;
}
}   // namespace ns_TESPackage_GetUnlockDoorsAtStart

// @f4 0x140717c70  shared/ai/Package.cpp:659
namespace ns_TESPackage_SetUnlockDoorsAtStart {
// TESPackage_SetUnlockDoorsAtStart: sets or clears flag 0x40 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetUnlockDoorsAtStart(bool a_set);
};

void TESPackage::TESPackage_SetUnlockDoorsAtStart(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x40;
    } else {
        PackData_iPackFlags &= ~0x40u;
    }
}
}   // namespace ns_TESPackage_SetUnlockDoorsAtStart

// @f4 0x140717c90  shared/ai/Package.cpp:669
struct FlagHolder {
    int unk00; int unk04; int unk08; int unk0c;
    int unk10; int unk14; int unk18; int unk1c;
    uint8_t : 7;
    uint8_t flag7 : 1;
    bool TESPackage_GetUnlockDoorsAtEnd() const;
};

bool FlagHolder::TESPackage_GetUnlockDoorsAtEnd() const {
    return flag7;
}

// @f4 0x140717ca0  shared/ai/Package.cpp:679
namespace ns_TESPackage_SetUnlockDoorsAtEnd {
// TESPackage_SetUnlockDoorsAtEnd: sets or clears flag 0x80 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetUnlockDoorsAtEnd(bool a_set);
};

void TESPackage::TESPackage_SetUnlockDoorsAtEnd(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x80;
    } else {
        PackData_iPackFlags &= ~0x80u;
    }
}
}   // namespace ns_TESPackage_SetUnlockDoorsAtEnd

// @f4 0x140717cc0  shared/ai/Package.cpp:689
namespace ns_TESPackage_GetOncePerDay {
// src: RTTI
class TESPackage {
public:
    bool GetOncePerDay();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 10 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::GetOncePerDay()
{
    return ((flags >> 10) & 1) ? true : false;
}
}   // namespace ns_TESPackage_GetOncePerDay

// @f4 0x140717cd0  shared/ai/Package.cpp:699
namespace ns_TESPackage_SetOncePerDay {
// TESPackage_SetOncePerDay: sets or clears flag 0x400 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetOncePerDay(bool a_set);
};

void TESPackage::TESPackage_SetOncePerDay(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x400;
    } else {
        PackData_iPackFlags &= ~0x400u;
    }
}
}   // namespace ns_TESPackage_SetOncePerDay

// @f4 0x140717cf0  shared/ai/Package.cpp:2800
namespace ns_TESPackage_GetIsCreated {
// src: RTTI
class TESPackage {
public:
    bool GetIsCreated();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 11 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::GetIsCreated()
{
    return ((flags >> 11) & 1) ? true : false;
}
}   // namespace ns_TESPackage_GetIsCreated

// @f4 0x140717d00  shared/ai/Package.cpp:2810
namespace ns_TESPackage_SetIsCreated {
// The manager the range query runs through.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

extern "C" bool TESDataHandler_IsFormIDCreated(void* pManager, uint32_t uiValue);

// The object whose flag word is updated.  src: reasoned name
struct TESPackage
{
    uint8_t  m_auGap00[0x14];
    uint32_t iFormID;    // +0x14
    uint8_t  m_auGap18[0x08];
    uint32_t PackData_iPackFlags;    // +0x20
    void SetIsCreated(bool bEnable);
};

// Sets or clears the 0x800 flag when the object's id is in the reserved range.
// src: reasoned name
void TESPackage::SetIsCreated(bool abVal)
{
    if (TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, iFormID))
    {
        if (abVal)
            PackData_iPackFlags |= 0x800;
        else
            PackData_iPackFlags &= ~0x800;
    }
}
}   // namespace ns_TESPackage_SetIsCreated

// @f4 0x140717d60  shared/ai/Package.cpp:2825
namespace ns_TESPackage_GetLoadIntoFurniture {
struct Record
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int flags;
};

// src: reasoned - returns the inverse of flag bit twelve.
unsigned char IsTwelfthFlagClear(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 12);
    return static_cast<unsigned char>(static_cast<unsigned char>(~bits) & 1ULL);
}
}   // namespace ns_TESPackage_GetLoadIntoFurniture

// @f4 0x140717d80  shared/ai/Package.cpp:2835
namespace ns_TESPackage_SetLoadIntoFurniture {
struct TESPackage
{
    uint8_t unknown000[0x20];
    uint32_t PackData_iPackFlags;
    void SetLoadIntoFurniture(bool enable);
};

void TESPackage::SetLoadIntoFurniture(bool abVal)
{
    if (abVal)
        PackData_iPackFlags &= 0xffffefff;
    else
        PackData_iPackFlags |= 0x1000;
}
}   // namespace ns_TESPackage_SetLoadIntoFurniture

// @f4 0x140717da0  shared/ai/Package.cpp:2846
namespace ns_TESPackage_IsScriptPackage {
// src: RTTI
class TESPackage {
public:
    bool IsScriptPackage();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 14 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::IsScriptPackage()
{
    return ((flags >> 14) & 1) ? true : false;
}
}   // namespace ns_TESPackage_IsScriptPackage

// @f4 0x140717db0  shared/ai/Package.cpp:2856
namespace ns_TESPackage_SetScriptPackage {
// TESPackage_SetScriptPackage: sets or clears flag 0x4000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetScriptPackage(bool a_set);
};

void TESPackage::TESPackage_SetScriptPackage(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x4000;
    } else {
        PackData_iPackFlags &= ~0x4000u;
    }
}
}   // namespace ns_TESPackage_SetScriptPackage

// @f4 0x140717dd0  shared/ai/Package.cpp:2868
namespace ns_TESPackage_IsNeverToRun {
// src: RTTI
class TESPackage {
public:
    bool IsNeverToRun();

    uint8_t pad00[0x20];
    uint32_t flags;
};

// Bit 15 of the flags at +0x20.  src: modding community (Buffout 4 PDB)
bool TESPackage::IsNeverToRun()
{
    return ((flags >> 15) & 1) ? true : false;
}
}   // namespace ns_TESPackage_IsNeverToRun

// @f4 0x140717ee0  shared/ai/Package.cpp:1688
namespace ns_TESPackage_GetPackageSecondLocation {
class PackageLocation;

struct PACKAGE_DATA {
    uint32_t iPackFlags;        // 0x00
    uint8_t cPackType;          // 0x04
    uint8_t unk05[0xb];
};

class TESPackageDataLocation : public TESPackageData {
public:
    PackageLocation* pLocation;     // 0x08
};

class TESPackageDataSecondLocation : public TESPackageData {
public:
    uint64_t unk08;
    PackageLocation* pLocation;     // 0x10
};

class TESPackageDataTwoLocations : public TESPackageData {
public:
    uint64_t unk08;
    uint64_t unk10;
    PackageLocation* pLocation2;    // 0x18
};

class TESPackage {
public:
    PackageLocation* GetPackageSecondLocation();

    uint8_t unk00[0x20];
    PACKAGE_DATA PackData;          // 0x20
    TESPackageData* pPackData;      // 0x30
};

// src: PC_PDB_2019 0x140717ee0
PackageLocation* TESPackage::GetPackageSecondLocation()
{
    if (pPackData && (PackData.cPackType == 15 || PackData.cPackType == 28))
        return static_cast<TESPackageDataTwoLocations*>(pPackData)->pLocation2;
    if (pPackData && PackData.cPackType == 3)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 2)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 9)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 8)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 1)
        return static_cast<TESPackageDataLocation*>(pPackData)->pLocation;
    if (pPackData && PackData.cPackType == 16)
        return static_cast<TESPackageDataSecondLocation*>(pPackData)->pLocation;
    return 0;
}
}   // namespace ns_TESPackage_GetPackageSecondLocation

// @f4 0x140717f60  shared/ai/Package.cpp:1738
namespace ns_TESPackage_GetPackageSearchLocation {

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: symbol map (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
};


class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    PackageLocation* GetPackageSearchLocation();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
};

// src: PC_PDB_2019 0x140717f60
PackageLocation* TESPackage::GetPackageSearchLocation()
{
    switch (PackData.cPackType) {
    case 0:
    case 12:
    case 17:
    case 28:
        return pPackLoc;
    case 2:
    case 3:
    case 8:
    case 16:
        {
            PackageLocation* location = GetPackageSecondLocation();
            if (location && location->GetLocType() == 7)
                return pPackLoc;
        }
        return GetPackageSecondLocation();
    }
    return 0;
}
}   // namespace ns_TESPackage_GetPackageSearchLocation

// @f4 0x140718000  shared/ai/Package.cpp:1205
namespace ns_TESPackage_GetDialogueTopic {
// The dialogue package data's pointer at +0x10, for package types 0xF and 0x1C only; null otherwise or without data.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};


// src: RTTI (TESDialoguePackageData; TESPackageData first); fields are named by their offset
class TESTopic;
class TESDialoguePackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    TESTopic* ptopic;      // 10
    unsigned char unknown018[0x9];
    uint8_t bDoNotControlTarget;    // 21
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    void* GetDialogueTopic() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

void* TESPackage::GetDialogueTopic() const
{
    void* result = NULL;
    if (data.packType == 0xF || data.packType == 0x1C)
    {
        const TESDialoguePackageData* dialogue = static_cast<const TESDialoguePackageData*>(packData);
        if (dialogue)
            result = dialogue->ptopic;
    }
    return result;
}
}   // namespace ns_TESPackage_GetDialogueTopic

// @f4 0x140718030  shared/ai/Package.cpp:1259
namespace ns_TESPackage_GetDialogueNoHeadtrack {
struct PACKAGE_DATA { uint32_t iPackFlags; uint8_t cPackType; uint8_t pad[11]; };
struct TESPackageData { uint8_t pad[0x20]; bool bNoHeadtrack; };
class TESPackage { public: uint8_t pad0[0x20]; PACKAGE_DATA PackData; TESPackageData* pPackData; bool GetDialogueNoHeadtrack(); };
// src: PC_PDB_2019 0x140718030
bool TESPackage::GetDialogueNoHeadtrack() {
bool ret = false; if ((PackData.cPackType == 15 || PackData.cPackType == 28) && pPackData) ret = pPackData->bNoHeadtrack; return ret;
}
}   // namespace ns_TESPackage_GetDialogueNoHeadtrack

// @f4 0x140718060  shared/ai/Package.cpp:1286
extern float real_3f800000;

float TESPackage_GetDialogueFOV(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x24);
    const float value2 = real_3f800000;
    if (static_cast<uint8_t>(static_cast<uint32_t>(value1)) == 15) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x30);
        if (value3 == 0) {
            return value2;
        }
        const float value4 = *reinterpret_cast<const float*>(value3 + 0x8);
        return value4;
    }
    if (static_cast<uint8_t>(static_cast<uint32_t>(value1)) != 0x1c) {
        return value2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x30);
    if (value3 == 0) {
        return value2;
    }
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x8);
    return value4;
}

// @f4 0x140718090  shared/ai/Package.cpp:1231
namespace ns_TESPackage_GetDialogueDoNotControlTarget {
// The dialogue package data's byte at +0x21, for package types 0xF and 0x1C only; zero otherwise or without data.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};


// src: RTTI (TESDialoguePackageData; TESPackageData first); fields are named by their offset
class TESTopic;
class TESDialoguePackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    TESTopic* ptopic;      // 10
    unsigned char unknown018[0x9];
    uint8_t bDoNotControlTarget;    // 21
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    uint8_t GetDialogueDoNotControlTarget() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

uint8_t TESPackage::GetDialogueDoNotControlTarget() const
{
    uint8_t result = 0;
    if (data.packType == 0xF || data.packType == 0x1C)
    {
        const TESDialoguePackageData* dialogue = static_cast<const TESDialoguePackageData*>(packData);
        if (dialogue)
            result = dialogue->bDoNotControlTarget;
    }
    return result;
}
}   // namespace ns_TESPackage_GetDialogueDoNotControlTarget

// @f4 0x1407180c0  shared/ai/Package.cpp:1313
namespace ns_TESPackage_GetDialogueSpeakerWalkTalk {
struct PACKAGE_DATA
{
    uint32_t iPackFlags;
    uint8_t cPackType;
    uint8_t pad[11];
};

struct TESPackageData
{
    uint8_t pad[0x22];
    bool bSpeakerWalkTalk;
};

class TESPackage
{
public:
    uint8_t pad0[0x20];
    PACKAGE_DATA PackData;
    TESPackageData* pPackData;

    bool GetDialogueSpeakerWalkTalk();
};

// src: PC_PDB_2019 0x1407180c0
bool TESPackage::GetDialogueSpeakerWalkTalk()
{
    bool ret = false;
    if ((PackData.cPackType == 15 || PackData.cPackType == 28) && pPackData)
    {
        ret = pPackData->bSpeakerWalkTalk;
    }
    return ret;
}
}   // namespace ns_TESPackage_GetDialogueSpeakerWalkTalk

// @f4 0x1407180f0  shared/ai/Package.cpp:1339
// name: form types 0xf/0x1c

struct TESFormRef {
    uint32_t pad0[9];
    uint8_t typeCode;
    uint8_t pad1[0xb];
    void* form;
};

// src: reasoned name (returns the referenced form's value at +0x24, or 0 for other type codes)
float GetReferencedFormFloat(TESFormRef* ref)
{
    uint8_t typeCode = ref->typeCode;
    if (typeCode == 0xf || typeCode == 0x1c) {
        void* form = ref->form;
        if (form) {
            return *(float*)((char*)form + 0x24);
        }
    }
    return 0.0f;
}

// @f4 0x140718120  shared/ai/Package.cpp:1371
namespace ns_TESPackage_GetAcquireRadius {
struct TESPackage {
    char unk00[0x24];
    uint8_t PackData_cPackType;
    bool GetAcquireRadius(int unused, float* result);
};

uint32_t TESPackage_GetLocationRadius(TESPackage* source);

bool TESPackage::GetAcquireRadius(int apActor, float* afResult)
{
    *afResult = 0.0f;
    if (PackData_cPackType == 0xc) {
        uint32_t value = TESPackage_GetLocationRadius(this);
        *afResult = (float)value;
        return true;
    }
    return false;
}
}   // namespace ns_TESPackage_GetAcquireRadius

// @f4 0x140718190  shared/ai/Package.cpp:712
namespace ns_TESPackage_SetPackType {
struct TESPackageData { virtual ~TESPackageData(); };
struct PackageLocation { virtual ~PackageLocation(); };
struct PackageTarget;
struct TESPackage {
    char form[0x20];
    unsigned PackData_iPackFlags;
    signed char PackData_cPackType;
    char scheduling[5];
    unsigned short PackData_iPackageSpecificFlags;
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
    void SetPackType(int kind);
};
extern void* AllocateDefaultAlignedBytes(size_t);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void*, int*);
extern void MemoryManager_Deallocate(void*, void*, bool);
extern PackageLocation* TESPackage_GetPackageSecondLocation(TESPackage*);
extern void TESPackage_SetPackageSecondLocation(TESPackage*, PackageLocation*);
extern PackageLocation* PackageLocation_ctor(void*);
extern PackageTarget* PackageTarget_ctor(void*);
extern void PackageTarget_dtor(PackageTarget*);
extern int PackageTarget_GetTargType(PackageTarget*);
extern void PackageTarget_SetTargType(PackageTarget*, int);
extern TESPackageData* TESAmbushPackageData_ctor(void*);
extern TESPackageData* TESCustomPackageData_ctor(void*);
extern TESPackageData* TESDialoguePackageData_ctor_PackageDataDialogue(void*);
extern TESPackageData* TESEatPackageData_ctor(void*);
extern TESPackageData* TESEscortPackageData_ctor_PackageDataEscort(void*);
extern TESPackageData* TESFollowPackageData_ctor_PackageDataFollow(void*);
extern TESPackageData* TESPatrolPackageData_ctor_PackageDataPatrol(void*);
extern TESPackageData* TESUseItemPackageData_ctor(void*);
extern TESPackageData* TESUseWeaponPackageData_ctor_PackageDataUseWeapon(void*);

// Package data constructor names come from RTTI.
enum PackageKind {
    Find = 0, Follow = 1, Escort = 2, Eat = 3, Sleep = 4, Wander = 5, Travel = 6, Accompany = 7, UseItem = 8, Ambush = 9, Sandbox = 12, Patrol = 13, Guard = 14, Dialogue = 15, UseWeapon = 16, FindAlternate = 17, Custom = 18, CustomAlternate = 19, DialogueAlternate = 28
};
template<class T, size_t Size, T* (*Construct)(void*)>
static T* Create() {
    void* storage = AllocateDefaultAlignedBytes(Size);
    return storage ? Construct(storage) : 0;
}

void TESPackage::SetPackType(int aeType) {
    if (aeType == FindAlternate) aeType = Find;
    if (aeType == PackData_cPackType) return;
    if ((aeType == Custom && PackData_cPackType == CustomAlternate) ||
        (aeType == CustomAlternate && PackData_cPackType == Custom)) {
        PackData_cPackType = static_cast<signed char>(aeType);
        return;
    }
    delete pPackData;
    pPackData = 0;
    switch (aeType) {
    case Sleep: case Wander: case Travel: case Patrol:
        {
            PackageTarget* target = pPackTarg;
            if (target) {
                PackageTarget_dtor(target);
                if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, target, false);
            }
            pPackTarg = 0;
        }
        break;
    case Sandbox:
        {
            PackageTarget* target = pPackTarg;
            if (target) {
                PackageTarget_dtor(target);
                if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, target, false);
            }
            pPackTarg = 0;
        }
        TESPackage_SetPackageSecondLocation(this, 0);
        break;
    case Find: case Follow: case Escort: case UseItem: case Ambush: case PTYPE_FLEE_NON_COMBAT: case PTYPE_CAST_MAGIC:
    case Guard: case UseWeapon:
        TESPackage_SetPackageSecondLocation(this, 0);
        break;
    case Accompany:
        delete pPackLoc;
        pPackLoc = 0;
        break;
    }
    switch (aeType) {
    case Ambush:
        if (!pPackLoc) pPackLoc = Create<PackageLocation, 32, PackageLocation_ctor>();
        pPackData = Create<TESPackageData, 16, TESAmbushPackageData_ctor>();
        break;
    case Escort:
        if (!pPackTarg) pPackTarg = Create<PackageTarget, 24, PackageTarget_ctor>();
        if (!pPackLoc) pPackLoc = Create<PackageLocation, 32, PackageLocation_ctor>();
        pPackData = Create<TESPackageData, 24, TESEscortPackageData_ctor_PackageDataEscort>();
        break;
    case Dialogue: case DialogueAlternate:
        if (!pPackTarg) pPackTarg = Create<PackageTarget, 24, PackageTarget_ctor>();
        pPackData = Create<TESPackageData, 48, TESDialoguePackageData_ctor_PackageDataDialogue>();
        break;
    case Follow:
        pPackData = Create<TESPackageData, 24, TESFollowPackageData_ctor_PackageDataFollow>();
        if (!pPackTarg) pPackTarg = Create<PackageTarget, 24, PackageTarget_ctor>();
        break;
    case Find: case Accompany: case Guard: case FindAlternate:
        if (!pPackTarg) pPackTarg = Create<PackageTarget, 24, PackageTarget_ctor>();
        break;
    case UseItem:
        pPackData = Create<TESPackageData, 16, TESUseItemPackageData_ctor>();
        if (!pPackLoc) pPackLoc = Create<PackageLocation, 32, PackageLocation_ctor>();
        if (!pPackTarg) pPackTarg = Create<PackageTarget, 24, PackageTarget_ctor>();
        break;
    case UseWeapon:
        PackData_iPackFlags |= 0x800000;
        if (!pPackTarg) pPackTarg = Create<PackageTarget, 24, PackageTarget_ctor>();
        pPackData = Create<TESPackageData, 56, TESUseWeaponPackageData_ctor_PackageDataUseWeapon>();
        break;
    case Patrol:
        pPackData = Create<TESPackageData, 16, TESPatrolPackageData_ctor_PackageDataPatrol>();
        if (!pPackLoc) pPackLoc = Create<PackageLocation, 32, PackageLocation_ctor>();
        break;
    case Sleep: case Wander: case Travel: case Sandbox:
        if (!pPackLoc) pPackLoc = Create<PackageLocation, 32, PackageLocation_ctor>();
        break;
    case Eat:
        if (!pPackTarg) pPackTarg = Create<PackageTarget, 24, PackageTarget_ctor>();
        if (!PackageTarget_GetTargType(pPackTarg)) PackageTarget_SetTargType(pPackTarg, PTT_TYPE);
        pPackData = Create<TESPackageData, 16, TESEatPackageData_ctor>();
        if (!pPackLoc) pPackLoc = Create<PackageLocation, 32, PackageLocation_ctor>();
        break;
    case Custom: case CustomAlternate:
        pPackData = Create<TESPackageData, 64, TESCustomPackageData_ctor>();
        break;
    }
    PackData_iPackageSpecificFlags = 0;
    if (aeType == Sandbox) PackData_iPackageSpecificFlags = 0;
    PackData_cPackType = static_cast<signed char>(aeType);
    if (aeType == Ambush && !TESPackage_GetPackageSecondLocation(this)) {
        PackageLocation* location = Create<PackageLocation, 32, PackageLocation_ctor>();
        TESPackage_SetPackageSecondLocation(this, location);
        delete location;
    }
}
}   // namespace ns_TESPackage_SetPackType

// @f4 0x1407186e0  shared/ai/Package.cpp:952
namespace ns_TESPackage_SetPackageLocation {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct PackageLocation
{
    virtual void unk00(int flags);
    virtual void AllocateLocation();
};

struct TESPackage
{
    uint64_t field00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    PackageLocation* pPackLoc;
    void SetPackageLocation(void* arg);
};

PackageLocation* PackageLocation_ctor(void* memory);
void PackageLocation_Copy(PackageLocation* member, void* arg, int mode);

void TESPackage::SetPackageLocation(void* apPackLoc)
{
    if (apPackLoc != 0)
    {
        if (pPackLoc == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            pPackLoc = memory ? PackageLocation_ctor(memory) : 0;
        }
        PackageLocation_Copy(pPackLoc, apPackLoc, 0);
    }
    else
    {
        PackageLocation* member = pPackLoc;
        if (member != 0)
            member->unk00(1);
        pPackLoc = 0;
    }
}
}   // namespace ns_TESPackage_SetPackageLocation

// @f4 0x140718790  shared/ai/Package.cpp:972
namespace ns_TESPackage_SetPackageSecondLocation {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);


// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    // src: symbol map (PackageLocation::Copy)
    void Copy(const PackageLocation* apLoc, bool abCopyAll);

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (TESEatPackageData)
class TESEatPackageData : public TESPackageData
{
public:
    // src: symbol map (TESEatPackageData::TESEatPackageData); out of line
    TESEatPackageData* TESEatPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData
{
public:
    // src: symbol map (TESEscortPackageData::TESEscortPackageData); out of line
    TESEscortPackageData* TESEscortPackageData_ctor_PackageDataEscort();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (TESAmbushPackageData)
class TESAmbushPackageData : public TESPackageData
{
public:
    // src: symbol map (TESAmbushPackageData::TESAmbushPackageData); out of line
    TESAmbushPackageData* TESAmbushPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESFollowPackageData)
class TESFollowPackageData : public TESPackageData
{
public:
    // src: symbol map (TESFollowPackageData::TESFollowPackageData); out of line
    TESFollowPackageData* TESFollowPackageData_ctor_PackageDataFollow();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (TESUseItemPackageData)
class TESUseItemPackageData : public TESPackageData
{
public:
    // src: symbol map (TESUseItemPackageData::TESUseItemPackageData); out of line
    TESUseItemPackageData* TESUseItemPackageData_ctor();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor_PackageDataDialogue();

    uint8_t pad08[0x18 - 0x08];
    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 18
    uint8_t pad20[0x30 - 0x20];
};

// src: symbol map (TESUseWeaponPackageData)
class TESUseWeaponPackageData : public TESPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 10
};

class TESPackage : public TESForm
{
public:
    void SetPackageSecondLocation(PackageLocation* apPackLoc);

    // src: symbol map (TESPackage::GetOrCreateUseWeaponPackageData)
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: reasoned name (stores a copy of the location in the data's second-location slot, or clears it)
template <class T>
__forceinline void SetSecondLocation(T* data, const PackageLocation* apPackLoc)
{
    if (!apPackLoc) {
        delete data->pSecondLocation;
        data->pSecondLocation = 0;
    } else {
        if (!data->pSecondLocation) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(PackageLocation));
            data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
        }
        data->pSecondLocation->Copy(apPackLoc, false);
    }
}

// src: PC_PDB_2019 0x140718790
void TESPackage::SetPackageSecondLocation(PackageLocation* apPackLoc)
{
    const char type = PackData.cPackType;
    if (type == 0xf || type == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor_PackageDataDialogue() : 0;
            pPackData = data;
        }
        if (!apPackLoc) {
            delete data->pSecondLocation;
            data->pSecondLocation = 0;
        } else {
            if (!data->pSecondLocation) {
                void* memory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
                data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            }
            data->pSecondLocation->Copy(apPackLoc, false);
        }
    } else if (type == 3) {
        TESEatPackageData* data = static_cast<TESEatPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESEatPackageData));
            data = memory ? static_cast<TESEatPackageData*>(memory)->TESEatPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 2) {
        TESEscortPackageData* data = static_cast<TESEscortPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESEscortPackageData));
            data = memory ? static_cast<TESEscortPackageData*>(memory)->TESEscortPackageData_ctor_PackageDataEscort() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 9) {
        TESAmbushPackageData* data = static_cast<TESAmbushPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESAmbushPackageData));
            data = memory ? static_cast<TESAmbushPackageData*>(memory)->TESAmbushPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 1) {
        TESFollowPackageData* data = static_cast<TESFollowPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESFollowPackageData));
            data = memory ? static_cast<TESFollowPackageData*>(memory)->TESFollowPackageData_ctor_PackageDataFollow() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 8) {
        TESUseItemPackageData* data = static_cast<TESUseItemPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESUseItemPackageData));
            data = memory ? static_cast<TESUseItemPackageData*>(memory)->TESUseItemPackageData_ctor() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 0x10) {
        TESUseWeaponPackageData* data = GetOrCreateUseWeaponPackageData();
        if (apPackLoc) {
            if (!data->pSecondLocation) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(PackageLocation));
                data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            }
            data->pSecondLocation->Copy(apPackLoc, false);
        } else {
            delete data->pSecondLocation;
            data->pSecondLocation = 0;
        }
    }
}
}   // namespace ns_TESPackage_SetPackageSecondLocation

// @f4 0x140718b30  shared/ai/Package.cpp:1821
namespace ns_TESPackage_SetPackageSchedule {
// Initializes the value.  src: reasoned name
extern "C" void PackageSchedule_ctor(void* aOut);

// Copies the value.  src: reasoned name
extern "C" void PackageSchedule_Copy(void* aOut, const void* aIn);

// Releases the value.  src: reasoned name
extern "C" void PackageSchedule_dtor(void* aValue);

// The 12-byte value.  src: reasoned name
struct PackageSchedule
{
    unsigned int m_u0;     // 0x00
    unsigned char PSData_cMin;    // 0x04
    char pad005[3];
    unsigned int PSData_iDuration;     // 0x08
};

// The object.  src: reasoned name
struct TESPackage
{
    char pad000[0x50];
    void SetPackageSchedule(PackageSchedule* apPackSched);
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void TESPackage::SetPackageSchedule(PackageSchedule* apPackSched)
{
    if (apPackSched != NULL)
    {
        PackageSchedule_Copy((char*)this + 0x50, apPackSched);
    }
    else
    {
        PackageSchedule temp;
        PackageSchedule_ctor(&temp);
        PackageSchedule_Copy((char*)this + 0x50, &temp);
        PackageSchedule_dtor(&temp);
    }
}
}   // namespace ns_TESPackage_SetPackageSchedule

// @f4 0x140718b80  shared/ai/Package.cpp:1839
namespace ns_TESPackage_SetPackageConditions {
// Initializes the value.  src: reasoned name
extern "C" void TESCondition_ctor(void* aOut);

// Copies the value.  src: reasoned name
extern "C" void TESCondition_dtor(void* aValue);

// Assigns the value.  src: reasoned name
extern "C" void TESCondition_Copy(void* aOut, const void* aIn, int aFlags);

// The value.  src: reasoned name
class TESConditionItem;
struct TESCondition
{
    TESConditionItem* pHead;   // 0x00
};

// The object.  src: reasoned name
struct TESPackage
{
    char pad000[0x60];
    void SetPackageConditions(TESCondition* apPackCond);
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void TESPackage::SetPackageConditions(TESCondition* apPackCond)
{
    if (apPackCond != NULL)
    {
        TESCondition_Copy((char*)this + 0x60, apPackCond, 0);
    }
    else
    {
        TESCondition temp;
        TESCondition_ctor(&temp);
        TESCondition_Copy((char*)this + 0x60, &temp, 0);
        TESCondition_dtor(&temp);
    }
}
}   // namespace ns_TESPackage_SetPackageConditions

// @f4 0x140718bd0  shared/ai/Package.cpp:1799
namespace ns_TESPackage_SetPackageIdles {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

struct BGSIdleCollection
{
    virtual void unk00(int flags);
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unk28();
    virtual void unk30(void* value);
};

struct TESPackage
{
    uint64_t field00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    BGSIdleCollection* pIdleCollection;
    void SetPackageIdles(BGSIdleCollection* value);
};

BGSIdleCollection* BGSIdleCollection_ctor(void* memory);

void TESPackage::SetPackageIdles(BGSIdleCollection* apIdles)
{
    if (apIdles != 0)
    {
        if (pIdleCollection == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, false);
            pIdleCollection = memory ? BGSIdleCollection_ctor(memory) : 0;
        }
        pIdleCollection->unk30(apIdles);
    }
    else
    {
        BGSIdleCollection* old = pIdleCollection;
        if (old)
            old->unk00(1);
        pIdleCollection = 0;
    }
}
}   // namespace ns_TESPackage_SetPackageIdles

// @f4 0x140718c80  shared/ai/Package.cpp:1466
namespace ns_TESPackage_SetDialogueTopic {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);


// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESTopic;

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor_PackageDataDialogue();

    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x30 - 0x18];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueTopic(TESTopic* apTopic);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718c80
void TESPackage::SetDialogueTopic(TESTopic* apTopic)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor_PackageDataDialogue() : 0;
            pPackData = data;
        }
        data->pTopic = apTopic;
    }
}
}   // namespace ns_TESPackage_SetDialogueTopic

// @f4 0x140718d10  shared/ai/Package.cpp:1542
namespace ns_TESPackage_SetDialogueNoHeadTrack {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);




// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor_PackageDataDialogue();

    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x20 - 0x18];
    // src: reasoned name (whether the speaker skips head tracking)
    bool bNoHeadTrack;                  // 20
    uint8_t pad21[0x30 - 0x21];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueNoHeadTrack(bool abHead);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718d10
void TESPackage::SetDialogueNoHeadTrack(bool abHead)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor_PackageDataDialogue() : 0;
            pPackData = data;
        }
        data->bNoHeadTrack = abHead;
    }
}
}   // namespace ns_TESPackage_SetDialogueNoHeadTrack

// @f4 0x140718da0  shared/ai/Package.cpp:1580
namespace ns_TESPackage_SetDialogueFOV {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);


// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESTopic;

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* TESDialoguePackageData_ctor_PackageDataDialogue();

    // src: reasoned name (the field of view the speaker uses)
    float fFOV;                         // 08
    uint8_t pad0c[0x10 - 0x0c];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x20 - 0x18];
    // src: reasoned name (whether the speaker skips head tracking)
    bool bNoHeadTrack;                  // 20
    uint8_t pad21[0x30 - 0x21];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueFOV(float afFov);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718da0
void TESPackage::SetDialogueFOV(float afFov)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->TESDialoguePackageData_ctor_PackageDataDialogue() : 0;
            pPackData = data;
        }
        data->fFOV = afFov;
    }
}
}   // namespace ns_TESPackage_SetDialogueFOV

// @f4 0x140718e20  shared/ai/Package.cpp:1505
namespace ns_TESPackage_SetDialogueDoNotControlTarget {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Extra
{
    uint8_t pad[0x21];
    uint8_t value;      // 0x21
};

struct TESPackage
{
    uint8_t pad[0x24];
    uint8_t PackData_cPackType;       // 0x24
    uint8_t pad2[0xb];
    Extra* pPackData;       // 0x30
    void SetDialogueDoNotControlTarget(bool value);
};

Extra* TESDialoguePackageData_ctor_PackageDataDialogue(void* memory) throw();

void TESPackage::SetDialogueDoNotControlTarget(bool abControl)
{
    if (PackData_cPackType == 0xf || PackData_cPackType == 0x1c)
    {
        Extra* e = pPackData;
        if (!e)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
            e = memory ? TESDialoguePackageData_ctor_PackageDataDialogue(memory) : 0;
            pPackData = e;
        }
        e->value = abControl;
    }
}
}   // namespace ns_TESPackage_SetDialogueDoNotControlTarget

// @f4 0x140718eb0  shared/ai/Package.cpp:1428
namespace ns_TESPackage_SetDialogueSayToFlag {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void* HeapAllocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct Extra {
    void* pWeakProxy;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    uint8_t enabled;
};

class TESFileArray;
struct TESPackage {
    void* field00;
    TESFileArray* SourceFiles;
    void* field10;
    void* field18;
    uint32_t PackData_iPackFlags;
    uint8_t PackData_cPackType;
    uint8_t PackData_cInterruptOverrideType;
    uint16_t field26;
    uint32_t field28;
    uint32_t field2c;
    Extra* pPackData;
    void SetDialogueSayToFlag(bool enabled);
};

Extra* TESDialoguePackageData_ctor_PackageDataDialogue(void* memory);

void TESPackage::SetDialogueSayToFlag(bool abSayto)
{
    if (PackData_cPackType == 0xf || PackData_cPackType == 0x1c) {
        Extra* extra = pPackData;
        if (!extra) {
            void* memory = HeapAllocate(0x30);
            if (memory)
                extra = TESDialoguePackageData_ctor_PackageDataDialogue(memory);
            else
                extra = 0;
            pPackData = extra;
        }
        extra->enabled = abSayto;
    }
}
}   // namespace ns_TESPackage_SetDialogueSayToFlag

// @f4 0x140718f40  shared/ai/Package.cpp:8774
namespace ns_TESPackage_GetOnBeginTopicInfo {
struct TESPackage;

struct TESPackage
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
    void GetOnBeginTopicInfo();
};

void PackageEventAction_GetTopicInfo(void*);

void TESPackage::GetOnBeginTopicInfo()
{
    PackageEventAction_GetTopicInfo(&m78);
}
}   // namespace ns_TESPackage_GetOnBeginTopicInfo

// @f4 0x140718f50  shared/ai/Package.cpp:8782
namespace ns_TESPackage_GetOnEndTopicInfo {
struct TESPackage;

struct TESPackage
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
    void GetOnEndTopicInfo();
};

void PackageEventAction_GetTopicInfo(void*);

void TESPackage::GetOnEndTopicInfo()
{
    PackageEventAction_GetTopicInfo(&m90);
}
}   // namespace ns_TESPackage_GetOnEndTopicInfo

// @f4 0x140718f70  shared/ai/Package.cpp:8790
namespace ns_TESPackage_GetOnChangeTopicInfo {
struct TESPackage;

struct TESPackage
{
    uint8_t pad0[0xa8];
    unsigned char m8; // +0x8
    void GetOnChangeTopicInfo();
};

void PackageEventAction_GetTopicInfo(void*);

void TESPackage::GetOnChangeTopicInfo()
{
    PackageEventAction_GetTopicInfo(&m8);
}
}   // namespace ns_TESPackage_GetOnChangeTopicInfo

// @f4 0x140718f90  shared/ai/Package.cpp:8742
namespace ns_TESPackage_SetOwnerQuest {
class TESQuest;
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    uint64_t pIdleCollection;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t packConditions;
    uint64_t pCombatStyle;
    void* pOwnerQuest;
    void SetOwnerQuest(TESQuest* value);
};

void TESPackage::SetOwnerQuest(TESQuest* apQuest) {
    pOwnerQuest = apQuest;
}
}   // namespace ns_TESPackage_SetOwnerQuest

// @f4 0x140718fa0  shared/ai/Package.cpp:8748
namespace ns_TESPackage_QInterruptOverrideType {
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t PackData_iPackFlags;
    uint8_t PackData_cPackType;
    int8_t PackData_cInterruptOverrideType;
    int QInterruptOverrideType();
};

int TESPackage::QInterruptOverrideType() {
    return PackData_cInterruptOverrideType;
}
}   // namespace ns_TESPackage_QInterruptOverrideType

// @f4 0x140718fb0  shared/ai/Package.cpp:8754
namespace ns_TESPackage_SetInterruptOverrideType {
// Stand-in for the object whose byte field at 0x25 is written.
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t PackData_iPackFlags;
    uint8_t PackData_cPackType;
    uint8_t PackData_cInterruptOverrideType;
    void SetInterruptOverrideType(char value);
};

void TESPackage::SetInterruptOverrideType(char aeOverride) {
    PackData_cInterruptOverrideType = aeOverride;
}
}   // namespace ns_TESPackage_SetInterruptOverrideType

// @f4 0x140718fc0  shared/ai/Package.cpp:8760
namespace ns_TESPackage_QMaxSpeed {
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t PackData_iPackFlags;
    uint16_t unk24;
    uint8_t PackData_ucMaxSpeed;
    unsigned int QMaxSpeed();
};

unsigned int TESPackage::QMaxSpeed() {
    return PackData_ucMaxSpeed;
}
}   // namespace ns_TESPackage_QMaxSpeed

// @f4 0x140718fd0  shared/ai/Package.cpp:8766
// Stores a byte at offset 0x26 of the object.
// src: reasoned name from the stored field offset
void TESPackage_SetMaxSpeed(char* object, char value)
{
    object[0x26] = value;
}

// @f4 0x140718fe0  shared/ai/Package.cpp:539
namespace ns_TESPackage_InitializeData {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

// src: reasoned name (thread flag read by InitializeData)
extern __declspec(thread) bool TESDataHandler_bSaveLoad;


// src: symbol map (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t aiFormID);
};
// src: reasoned name (the data handler singleton)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: PC_PDB_2019 (PackageSchedule)
class PackageSchedule
{
public:
    // src: symbol map (PackageSchedule::PackageSchedule); out of line
    PackageSchedule* PackageSchedule_ctor();
    // src: symbol map (PackageSchedule::~PackageSchedule); out of line
    void PackageSchedule_dtor();
    // src: symbol map (PackageSchedule::Copy)
    void Copy(PackageSchedule* apSched);

    uint8_t pad00[0x10];
};

// src: symbol map (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    // src: symbol map (TESCustomPackageData::TESCustomPackageData); out of line
    TESCustomPackageData* TESCustomPackageData_ctor();

    uint8_t pad08[0x40 - 0x08];
};

class PackageLocation;
class PackageTarget;
class BGSIdleCollection;
class TESCombatStyle;
class TESQuest;

class TESConditionItem;
class TESPackage : public TESForm
{
public:
    virtual void InitializeData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    BGSIdleCollection* pIdleCollection; // 48
    PackageSchedule packSched;          // 50
    TESConditionItem* packConditions;               // 60
    TESCombatStyle* pCombatStyle;       // 68
    TESQuest* pOwnerQuest;              // 70
    uint8_t pad78[0xc0 - 0x78];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x140718fe0
void TESPackage::InitializeData()
{
    PackData.wFOBehaviorFlags = 0xffff;
    PackData.wPackageSpecificFlags = 0;
    PackData.iPackFlags = 0;
    pPackLoc = 0;
    pPackTarg = 0;
    pIdleCollection = 0;
    pCombatStyle = 0;
    pOwnerQuest = 0;
    pPackData = 0;
    PackData.cInterruptOverrideType = 0;
    PackData.cMaxSpeed = 2;
    PackageSchedule schedule;
    schedule.PackageSchedule_ctor();
    packSched.Copy(&schedule);
    schedule.PackageSchedule_dtor();
    ePROCEDURE_TYPE = (uint32_t)-1;
    PackData.cPackType = -1;
    if (!TESDataHandler_bSaveLoad) {
        delete pPackData;
        pPackData = 0;
        void* memory = AllocateDefaultAlignedBytes(sizeof(TESCustomPackageData));
        pPackData = memory ? static_cast<TESCustomPackageData*>(memory)->TESCustomPackageData_ctor() : 0;
        PackData.wPackageSpecificFlags = 0;
        PackData.cPackType = 0x12;
    }
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iFormID))
        PackData.iPackFlags &= ~0x800;
}
}   // namespace ns_TESPackage_InitializeData

// @f4 0x1407190d0  shared/ai/Package.cpp:569
namespace ns_TESPackage_ClearData {
struct TESPackage;
class PackageLocation;
class BGSIdleCollection;
class TESPackageData;

struct TESCondition
{
	char data[0x8];
};

struct TESPackage
{
	char pad00[0x30];
	TESPackageData* pPackData;
	PackageLocation* pPackLoc;
	unsigned __int64 pPackTarg;
	BGSIdleCollection* pIdleCollection;
	char pad50[0x10];
	TESCondition packConditions;
};

class PackageLocation
{

public:
	virtual void V0(unsigned int);
};

class BGSIdleCollection
{

public:
	virtual void V0(unsigned int);
};

class TESPackageData
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void PackageTarget_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void TESCondition_ClearAllConditionItems(void*);
void TESForm_ClearData(TESPackage*);

void TESPackage_ClearData(TESPackage* apThis)
{
	PackageLocation* p382 = apThis->pPackLoc;
	if (p382)
	{
	p382->V0(1);
	}
	unsigned __int64 u402 = apThis->pPackTarg;
	if (u402)
	{
	PackageTarget_dtor(u402);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u402, false);
	}
	BGSIdleCollection* p482 = apThis->pIdleCollection;
	if (p482)
	{
	p482->V0(1);
	}
	TESPackageData* p302 = apThis->pPackData;
	if (p302)
	{
	p302->V0(1);
	}
	TESCondition_ClearAllConditionItems(&apThis->packConditions);
	TESForm_ClearData(apThis);
}
}   // namespace ns_TESPackage_ClearData

// @f4 0x140719c30  shared/ai/Package.cpp:2599
namespace ns_TESPackage_InitItemImpl {
class TESFile;

// src: symbol map (operator new)
void* operator_new(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* GetFormByNumericID(uint32_t formID);
    // src: symbol map (TESForm::GetFile)
    TESFile* GetFile(int32_t index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    // src: symbol map (TESForm::SetInitialized)
    void SetInitialized(bool initialized);

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESQuest : public TESForm
{
};

class TESCombatStyle : public TESForm
{
};


// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    virtual ~PackageLocation();

    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    // src: symbol map (PackageLocation::SetLocType)
    void SetLocType(uint32_t type);
    // src: symbol map (PackageLocation::InitItem)
    void InitItem(TESForm* owner);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: symbol map (PackageTarget::PackageTarget); out of line
    PackageTarget* PackageTarget_ctor();
    // src: symbol map (PackageTarget::SetTargType)
    void SetTargType(uint32_t type);
    // src: symbol map (PackageTarget::InitItem)
    void InitItem(TESForm* owner);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (BGSIdleCollection)
class BGSIdleCollection
{
public:
    virtual ~BGSIdleCollection();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    // src: reasoned name (slot 4, resolves the idle form IDs for the owner)
    virtual void InitItem(TESForm* owner);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy();
    virtual void Compare();
    // src: reasoned name (slot 3, resolves the data's form IDs for the owner)
    virtual void InitItem(TESForm* owner);
};

// src: PC_PDB_2019 (TESCondition)
class TESConditionItem;
class TESCondition
{
public:
    // src: symbol map (TESCondition::InitItem)
    void InitItem(TESForm* owner);

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 (PackageEventAction)
class TESIdleForm;
struct PackageEventAction
{
    // src: symbol map (PackageEventAction::InitItem)
    void InitItem(TESForm* owner);

    TESIdleForm* pIdle;            // 00
    uint32_t eType;         // 08
    uint8_t pad0c[0x18 - 0x0c];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];

    // src: reasoned name (tests one bit of the type-specific package flags)
    bool GetPackageSpecificFlag(uint32_t bit) const { return (wPackageSpecificFlags >> bit) & 1; }
};

class TESPackage : public TESForm
{
public:
    virtual void InitItemImpl();

    // src: symbol map (TESPackage::GetPackageSecondLocation)
    PackageLocation* GetPackageSecondLocation();
    // src: symbol map (TESPackage::SetPackageLocation)
    void SetPackageLocation(const PackageLocation* location);
    // src: symbol map (TESPackage::SetPackageTarget)
    void SetPackageTarget(PackageTarget* target);
    // src: symbol map (TESPackage::CalculateProcedureType)
    void CalculateProcedureType(TESObjectREFR* ref);

    // src: reasoned name
    TESCondition* GetConditions() { return &packConditions; }

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    BGSIdleCollection* pIdleCollection; // 48
    uint8_t packSched[0x10];            // 50
    TESCondition packConditions;        // 60
    TESCombatStyle* pCombatStyle;       // 68
    TESQuest* pOwnerQuest;              // 70
    PackageEventAction OnBegin;         // 78
    PackageEventAction OnEnd;           // 90
    PackageEventAction OnChange;        // a8
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x140719c30
void TESPackage::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitempInt = (uint32_t)(uintptr_t)pOwnerQuest;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        TESForm* form = GetFormByNumericID(uitempInt);
        if (form && form->m_formType == 0x50)
            pOwnerQuest = static_cast<TESQuest*>(form);
        else
            pOwnerQuest = 0;
    }
    if (pPackLoc)
        pPackLoc->InitItem(this);
    if (GetPackageSecondLocation())
        GetPackageSecondLocation()->InitItem(this);
    if (pPackTarg)
        pPackTarg->InitItem(this);
    if (GetConditions())
        GetConditions()->InitItem(this);
    if (pIdleCollection)
        pIdleCollection->InitItem(this);
    if (pPackData)
        pPackData->InitItem(this);
    uitempInt = (uint32_t)(uintptr_t)pCombatStyle;
    if (uitempInt) {
        AddCompileIndex(uitempInt, GetFile(-1));
        pCombatStyle = dynamic_cast<TESCombatStyle*>(GetFormByNumericID(uitempInt));
    }
    OnBegin.eType = 0;
    OnEnd.eType = 1;
    OnChange.eType = 2;
    OnBegin.InitItem(this);
    OnEnd.InitItem(this);
    OnChange.InitItem(this);
    switch (PackData.cPackType) {
    case 9:
        if (PackData.GetPackageSpecificFlag(1))
            pPackLoc->SetLocType(PLT_LINKEDREF);
        break;
    case 12:
        if (PackData.GetPackageSpecificFlag(6))
            pPackLoc->SetLocType(PLT_LINKEDREF);
        break;
    case 13:
        if (!pPackLoc) {
            void* memory = operator_new(sizeof(PackageLocation));
            PackageLocation* location = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            location->SetLocType(PLT_LINKEDREF);
            SetPackageLocation(location);
            delete location;
        }
        break;
    case 14:
        if (PackData.GetPackageSpecificFlag(1)) {
            if (!pPackTarg) {
                void* memory = operator_new(sizeof(PackageTarget));
                SetPackageTarget(memory ? static_cast<PackageTarget*>(memory)->PackageTarget_ctor() : 0);
            }
            pPackTarg->SetTargType(PTT_LINKEDREF);
        }
        break;
    }
    SetInitialized(true);
    CalculateProcedureType(0);
}
}   // namespace ns_TESPackage_InitItemImpl

// @f4 0x140719e90  shared/ai/Package.cpp:2109
namespace ns_TESPackage_IsReadyToRun {
struct ConditionForm;
struct Reference;
int32_t PackageLocation_GetLocType(ConditionForm* form);
Reference* TESObjectREFR_GetLinkedRef(Reference* reference, bool resolve);

class TESPackageData;
struct TESPackage
{
    void* dispatch;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t PackData_iPackFlags;
    int8_t PackData_cPackType;
    uint8_t PackData_cInterruptOverrideType;
    uint8_t PackData_ucMaxSpeed;
    uint8_t unk27;
    uint8_t unk28;
    uint8_t unk29;
    uint16_t PackData_iPackageSpecificFlags;
    uint32_t unk2C;
    TESPackageData* pPackData;
    ConditionForm* pPackLoc;

    // Bit 6 of the flags word: the condition always needs the reference.
    bool UsesReference() const { return (PackData_iPackageSpecificFlags >> 6) & 1; }
    bool IsReadyToRun(Reference* reference);
};

// Returns false only when the condition needs a reference (its form kind is 6,
// or the flag forces it) and the reference does not resolve.
bool TESPackage::IsReadyToRun(Reference* apActor)
{
    switch (PackData_cPackType)
    {
    case 6:
    case 13:
        return PackageLocation_GetLocType(pPackLoc) != 6 || TESObjectREFR_GetLinkedRef(apActor, false) != 0;
    case 12:
        return (!UsesReference() && (!pPackLoc || PackageLocation_GetLocType(pPackLoc) != 6)) ||
               TESObjectREFR_GetLinkedRef(apActor, false) != 0;
    default:
        return true;
    }
}
}   // namespace ns_TESPackage_IsReadyToRun

// @f4 0x140719f30  shared/ai/Package.cpp:1623
namespace ns_TESPackage_GetOrCreateUseWeaponPackageData {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);


// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: symbol map (TESUseWeaponPackageData)
class TESUseWeaponPackageData : public TESPackageData
{
public:
    // src: symbol map (TESUseWeaponPackageData::TESUseWeaponPackageData); out of line
    TESUseWeaponPackageData* TESUseWeaponPackageData_ctor_PackageDataUseWeapon();

    uint8_t pad08[0x38 - 0x08];
};

class TESPackage : public TESForm
{
public:
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140719f30
TESUseWeaponPackageData* TESPackage::GetOrCreateUseWeaponPackageData()
{
    TESUseWeaponPackageData* data = static_cast<TESUseWeaponPackageData*>(pPackData);
    if (!data) {
        void* memory = GetMemoryManager().Allocate(sizeof(TESUseWeaponPackageData), 0, false);
        data = memory ? static_cast<TESUseWeaponPackageData*>(memory)->TESUseWeaponPackageData_ctor_PackageDataUseWeapon() : 0;
        pPackData = data;
    }
    return data;
}
}   // namespace ns_TESPackage_GetOrCreateUseWeaponPackageData

// @f4 0x140719fa0  shared/ai/Package.cpp:1645
namespace ns_TESPackage_GetOrCreatePatrolPackageData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

// src: RTTI (class name)
class TESPatrolPackageData
{
public:
    TESPatrolPackageData() throw();
    virtual ~TESPatrolPackageData();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    uint64_t data08;
};

class TESPackage
{
public:
    TESPatrolPackageData* TESPackage_GetOrCreatePatrolPackageData();

    char pad00[0x30];
    TESPatrolPackageData* pPackData;
};

TESPatrolPackageData* TESPackage::TESPackage_GetOrCreatePatrolPackageData()
{
    TESPatrolPackageData* data = pPackData;
    if (!data)
    {
        data = new TESPatrolPackageData();
        pPackData = data;
    }
    return data;
}
}   // namespace ns_TESPackage_GetOrCreatePatrolPackageData

// @f4 0x14071a010  shared/ai/Package.cpp:1667
namespace ns_TESPackage_GetOrCreateEscortPackageData {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct Created;
Created* TESEscortPackageData_ctor_PackageDataEscort(void* memory) throw();

struct TESPackage
{
    char pad00[0x30];
    Created* pPackData;     // 0x30

    Created* TESPackage_GetOrCreateEscortPackageData() throw();
};

Created* TESPackage::TESPackage_GetOrCreateEscortPackageData() throw()
{
    Created* result = pPackData;
    if (!result)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
        result = memory ? TESEscortPackageData_ctor_PackageDataEscort(memory) : 0;
        pPackData = result;
    }
    return result;
}
}   // namespace ns_TESPackage_GetOrCreateEscortPackageData

// @f4 0x14071a080  shared/ai/Package.cpp:9052
namespace ns_TESPackage_GetCustomPackageData {
// The package's own data, for package types 0x12 and 0x13 only; null for the others.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};


// src: RTTI (TESPackageData)

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    TESPackageData* GetCustomPackageData() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

TESPackageData* TESPackage::GetCustomPackageData() const
{
    if (data.packType != 0x12 && data.packType != 0x13)
        return NULL;
    return packData;
}
}   // namespace ns_TESPackage_GetCustomPackageData

// @f4 0x14071a0a0  shared/ai/Package.cpp:6116
namespace ns_TESPackage_ComputeInitialTarget {
class TESPackage;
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
    Handle m_handle;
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

class TESFile;


class BGSKeyword;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

class Actor : public TESObjectREFR
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};


// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: symbol map (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;

public:
    PACK_TARG_TYPE GetTargType() const;
};

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    TESObjectREFR* ComputeInitialTarget(Actor* apMob);

    uint8_t pad20[0x40 - 0x20];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x14071a0a0
TESObjectREFR* TESPackage::ComputeInitialTarget(Actor* apMob)
{
    TESObjectREFR* ref = 0;
    if (pPackTarg) {
        switch (pPackTarg->GetTargType()) {
        case 0: {
            NiPointer<TESObjectREFR> spref = GetRefFromHandle(pPackTarg->GetTargReference());
            ref = spref.m_pObject;
            if (ref)
                ref->DecRefHandle();
            break;
        }
        case 3:
            ref = apMob->GetLinkedRef(0);
            break;
        case 6:
            ref = apMob;
            break;
        }
    }
    return ref;
}
}   // namespace ns_TESPackage_ComputeInitialTarget

// @f4 0x14071a3c0  shared/ai/Package.cpp:6228
namespace ns_TESPackage_GetLocationCell {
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
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefHandle() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;


class BGSKeyword;
class TESPackage;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
    // src: symbol map (TESObjectREFR::GetPackageStartLocationInteriorCell)
    TESObjectCELL* GetPackageStartLocationInteriorCell() const;

    uint8_t pad30[0xb8 - 0x30];
    TESObjectCELL* parentCell;  // b8
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* GetPackageThatIsRunning() const;
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;
};

class Actor : public TESObjectREFR
{
public:
    TESObjectCELL* GetEditorLocationInteriorCell();

    uint8_t padc0[0x300 - 0xc0];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefHandle();
    }

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
    // src: symbol map (PackageLocation::GetLocObject)
    TESForm* GetLocCell() const;
};

class TESPackage : public TESForm
{
public:
    // src: PC_PDB_2019 (TESPackage::GetLocationCell); the shared symbol map binds that name to 0x14071aed0
    TESObjectCELL* GetLocationCell(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071a3c0 (TESPackage::GetLocationCell)
TESObjectCELL* TESPackage::GetLocationCell(Actor* apActor)
{
    TESObjectCELL* pCell = 0;
    PackageLocation* pLoc = pPackLoc;
    if (pLoc && pLoc->GetLocType() != 2) {
        TESObjectREFR* ref = 0;
        switch (pLoc->GetLocType()) {
            case 1:
                pCell = (TESObjectCELL*)pLoc->GetLocCell();
                break;
            case 0:
                if (pLoc->GetLocReference())
                    pCell = pLoc->GetLocReference()->parentCell;
                break;
            case 6:
                if (apActor && apActor->GetLinkedRef(0))
                    pCell = apActor->GetLinkedRef(0)->parentCell;
                break;
            case 3:
            case 13:
                if (apActor)
                    pCell = apActor->GetEditorLocationInteriorCell();
                break;
            case 4:
            case 5:
                if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->GetPackageThatIsRunning() == this) {
                    NiPointer<TESObjectREFR> spref = GetRefFromHandle(apActor->pCurrentProcess->GetGenericLocation());
                    TESObjectREFR* pGeneric = spref.m_pObject;
                    if (pGeneric) {
                        pCell = pGeneric->parentCell;
                        pGeneric->DecRefHandle();
                    } else {
                        pCell = apActor->parentCell;
                    }
                }
                break;
            case 8:
            case 9: {
                NiPointer<TESObjectREFR> spref = GetLocationReference(apActor);
                if (spref.m_pObject)
                    pCell = spref.m_pObject->parentCell;
                else
                    pCell = apActor->parentCell;
                ref = spref.m_pObject;
                break;
            }
            case 14: {
                NiPointer<TESObjectREFR> spref = GetLocationReference(apActor);
                if (spref.m_pObject)
                    pCell = spref.m_pObject->parentCell;
                else
                    pCell = apActor->parentCell;
                ref = spref.m_pObject;
                break;
            }
        }
        if (ref)
            ref->DecRefHandle();
    } else if (apActor) {
        pCell = apActor->GetPackageStartLocationInteriorCell();
        if (!pCell)
            pCell = apActor->parentCell;
    }
    return pCell;
}
}   // namespace ns_TESPackage_GetLocationCell

// @f4 0x14071a5e0  shared/ai/Package.cpp:6303
namespace ns_TESPackage_GetLocationCoord {
class BGSKeyword;
class BGSLocation;
class DoorTeleportData;
class TESPackage;
class TESObjectREFR;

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


// src: PC_PDB_2019 (TESForm; 0x20 bytes, the members of TESPackage start at 20)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    // Q14: the copy is written out member by member; with the implicit copy TESPackage::GetLocationCoord copies
    // its start value with integer moves, saves one register less and keeps its values in other saved registers
    // (different code, 4 bytes longer).
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    // Q14: the assignment is written out member by member; with the implicit assignment
    // TESPackage::GetLocationCoord compiles to the same instructions, but keeps the package location and this in
    // other saved registers.
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    TESObjectREFR* GetFirstRefr();                       // src: PC_PDB_2019 0x1403e3270
    void GetWorldXandY(float& arX, float& arY) const;    // src: PC_PDB_2019 0x1403b10f0

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetStartingLocation is slot 106, hexadecimal 6a, of the primary virtual
    // table; the slots before it, TESForm's and this class's own, are not used here and carry their number)
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69();
    virtual NiPoint3 GetStartingLocation() const;                // 6a

    DoorTeleportData* GetTeleport() const;                       // src: PC_PDB_2019 0x14047fc20
    // src: PC_PDB_2019 0x14047fc40 (TESObjectREFR::GetLinkedDoorTeleportRotation)
    // It returns the teleport position of the door this one is linked to, or NiPoint3_ZERO without one.
    const NiPoint3& GetLinkedDoorTeleportPosition();
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);          // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();              // src: PC_PDB_2019 0x140482e70

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetGenericLocation() const;   // src: PC_PDB_2019 0x140e2b870
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* GetPackageThatIsRunning();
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
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t pSinksA_pBuffer;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t pPendingRegistersA_pBuffer;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t pPendingUnregistersA_pBuffer;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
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
    uint64_t unk298;                        // 298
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
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added, or adds one of its own to an object handed
// over as a plain pointer, and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    explicit BSScopedHandleRef(T* apObject)
    {
        this->m_pObject = apObject;
        if (apObject)
            apObject->IncRefCount();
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

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* GetLocCell() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0)
class TESPackageData;
class TESPackage : public TESForm
{
public:
    const NiPoint3 GetLocationCoord(Actor* apActor);
    TESObjectREFR* GetLocationReference(Actor* apActor);   // src: PC_PDB_2019 0x14071aa30

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members)
    TESPackageData* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
};

// src: modding-community layout (the pointer to the player character)
extern Actor* pPlayer_2;

// src: reasoned name (the point the result starts as: an object in the part of the engine's data that is zero
// when the program starts, taken to be the engine's zero point)
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14071a5e0
const NiPoint3 TESPackage::GetLocationCoord(Actor* apActor)
{
    // The package's location, and the result with its start value.
    PackageLocation* pLocation = pPackLoc;
    NiPoint3 result(NiPoint3_ZERO);
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a location, or near the package start: the point the actor started its package at.
        if (apActor)
            result = apActor->GetPackageStartLocationCoord();
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code (4 bytes longer).
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL: {
            // The location's object is the cell: the position of its first reference or, for an exterior cell
            // without one, the cell's world X and Y at height 0.
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pLocation->GetLocCell());
            if (pCell) {
                TESObjectREFR* pFirstRef = pCell->GetFirstRefr();
                if (pFirstRef) {
                    result = pFirstRef->location;
                } else if (!pCell->IsInterior()) {
                    // Q14: the cell is fetched from the location a second time; calling through pCell compiles
                    // to different code (one call less, 8 bytes shorter).
                    static_cast<TESObjectCELL*>(pLocation->GetLocCell())->GetWorldXandY(result.x, result.y);
                    result.z = 0.0f;
                }
            }
            break;
        }
        case PACK_LOC_NEAR_REFERENCE: {
            // The position of the location's reference; for the player, when that reference has teleport
            // data, the teleport position of the door it is linked to instead.
            TESObjectREFR* pRef = pLocation->GetLocReference();
            if (pRef) {
                result = pRef->location;
                if (apActor == pPlayer_2 && pRef->GetTeleport())
                    result = pRef->GetLinkedDoorTeleportPosition();
            }
            break;
        }
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The position of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                result = apActor->GetLinkedRef(0)->location;
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The point the actor was placed at (Actor's version of this virtual function returns
            // EditorLocCoord).
            if (apActor)
                result = apActor->GetStartingLocation();
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            // While the actor runs this package: the position of the object its process picked as the
            // location, else the actor's own position.
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->GetPackageThatIsRunning() == this) {
                // Q14: the pointer is looked up through the helper, held without ownership and handed to the
                // owning holder inside the found branch. Looked up without the helper, the pointer is zeroed
                // before the handle is fetched, not after it; with one owning holder declared before the test,
                // the release code shared with the alias case moves into this case (4 bytes longer).
                NiPointer<TESObjectREFR> spfound(
                    LookupRefByHandle(apActor->pCurrentProcess->GetGenericLocation()));
                if (spfound) {
                    BSScopedHandleRef<TESObjectREFR> spref(spfound);
                    result = spref->location;
                } else {
                    result = apActor->location;
                }
            }
            break;
        case PACK_LOC_ALIAS_REFERENCE:
        case PACK_LOC_ALIAS_LOCATION:
        case PACK_LOC_ALIAS_REF_COLLECTION: {
            // The position of the package's location reference, which is held counted meanwhile, else the
            // actor's own position.
            // Q14: this case picks the position with a conditional expression and the case above with if/else;
            // if/else here compiles to different code (48 bytes shorter), and so does a conditional expression
            // there (16 bytes shorter).
            BSScopedHandleRef<TESObjectREFR> spref(GetLocationReference(apActor));
            result = spref ? spref->location : apActor->location;
            break;
        }
        }
    }
    return result;
}
}   // namespace ns_TESPackage_GetLocationCoord

// @f4 0x14071a8e0  shared/ai/Package.cpp:6502
namespace ns_TESPackage_GetLocationBoundingRadius {
struct TESPackage;
struct Result0;
struct Type2_e0;

struct TESPackage
{
	char pad00[0x38];
	unsigned __int64 pPackLoc;
    unsigned int GetLocationBoundingRadius();
};

struct Result0
{
	char pad00[0xe0];
	Type2_e0* pe0;
};

struct Type2_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

Result0* PackageLocation_GetRunningPackageLocReference(unsigned __int64);
float TESBoundObject_GetBoundSize(Type2_e0*);
unsigned int PackageLocation_GetRadius(unsigned __int64);

unsigned int TESPackage::GetLocationBoundingRadius()
{
	unsigned __int64 u382 = pPackLoc;
	if (u382)
	{
	Result0* runningPackageLocReference = PackageLocation_GetRunningPackageLocReference(u382);
	if (runningPackageLocReference)
	{
	Type2_e0* pe02 = runningPackageLocReference->pe0;
	if (runningPackageLocReference->pe0->u1a == 0x1b)
	{
	float boundSize = TESBoundObject_GetBoundSize(pe02);
	return (unsigned int)(__int64)(boundSize);
	}
	}
	return PackageLocation_GetRadius(u382);

	}
	return 0;
}
}   // namespace ns_TESPackage_GetLocationBoundingRadius

// @f4 0x14071b0e0  shared/ai/Package.cpp:5881
namespace ns_TESPackage_GetSecondLocationCoord {
class BGSKeyword;
class BGSLocation;
class TESPackage;
class TESObjectREFR;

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


// src: PC_PDB_2019 (TESForm; 0x20 bytes, the members of TESPackage start at 20)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (NiPoint3)
// Q14: the copy constructor and the assignment are written out member by member. With the implicit assignment
// TESPackage::GetSecondLocationCoord compiles to the same instructions, but the actor and the result trade their
// saved registers; with the implicit copy constructor its start value is copied through an integer register, one
// saved register less is used and it is 16 bytes longer.
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: RTTI (TESObjectCELL: TESForm at 0, TESFullName at 20)
// src: modding-community layout (the name string at 28 and the cell flags at 40)
class TESObjectCELL : public TESForm
{
public:
    // src: reasoned name (bit 0 of the cell flags marks an interior cell)
    bool IsInterior() const { return (cellFlags & 1) != 0; }

    TESObjectREFR* GetFirstRefr();                       // src: PC_PDB_2019 0x1403e3270
    void GetWorldXandY(float& arX, float& arY) const;    // src: PC_PDB_2019 0x1403b10f0

    void* fullNameComponent;    // 20  TESFullName (its virtual table pointer)
    void* fullName;             // 28  TESFullName (its string)
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint16_t cellFlags;         // 40
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetStartingLocation is slot 106, hexadecimal 6a, of the primary virtual
    // table, the slot in front of SetStartingPosition; the slots before it, TESForm's and this class's own, are
    // not called here and carry their number)
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0a();
    virtual void Unk0b(); virtual void Unk0c(); virtual void Unk0d(); virtual void Unk0e(); virtual void Unk0f();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1a(); virtual void Unk1b(); virtual void Unk1c(); virtual void Unk1d(); virtual void Unk1e();
    virtual void Unk1f(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2a(); virtual void Unk2b(); virtual void Unk2c(); virtual void Unk2d();
    virtual void Unk2e(); virtual void Unk2f(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3a(); virtual void Unk3b(); virtual void Unk3c();
    virtual void Unk3d(); virtual void Unk3e(); virtual void Unk3f(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4a(); virtual void Unk4b();
    virtual void Unk4c(); virtual void Unk4d(); virtual void Unk4e(); virtual void Unk4f(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5a();
    virtual void Unk5b(); virtual void Unk5c(); virtual void Unk5d(); virtual void Unk5e(); virtual void Unk5f();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual NiPoint3 GetStartingLocation() const;        // 6a

    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);  // src: PC_PDB_2019 0x140481000
    const NiPoint3& GetPackageStartLocationCoord();      // src: PC_PDB_2019 0x140482e70

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes: the first base sub-object of Actor after it starts at 110)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    uint64_t spExtraList_pPtr;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> GetSecondGenericLocation() const;   // src: PC_PDB_2019 0x140e2b8e0
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* GetPackageThatIsRunning();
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
    uint64_t unk1a8;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t pSinksA_pBuffer;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t pPendingRegistersA_pBuffer;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t pPendingUnregistersA_pBuffer;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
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
    uint64_t unk298;                        // 298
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
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);         // src: PC_PDB_2019 0x14000ab60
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
    // The same for a handle that is not const, which the engine looks up with a function of its own.
    explicit BSScopedHandleRef(BSPointerHandle<T>& handle)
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

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;          // src: PC_PDB_2019 0x140726610
    TESObjectREFR* GetLocReference() const;    // src: PC_PDB_2019 0x140726700
    // src: PC_PDB_2019 0x140726790 (PackageLocation::GetLocObject)
    TESForm* GetLocCell() const;
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0; 0xc8 bytes)
class TESPackageData;
class PackageTarget;
class BGSIdleCollection;
class TESConditionItem;
class TESCombatStyle;
class TESQuest;
class TESPackage : public TESForm
{
public:
    const NiPoint3 GetSecondLocationCoord(Actor* apActor);
    PackageLocation* GetPackageSecondLocation();   // src: PC_PDB_2019 0x140717ee0

    // src: PC_PDB_2019 (PACKAGE_DATA PackData, 20 to 30)
    // src: modding-community layout (the package flags at 20 and the package type at 24)
    uint32_t packFlags;             // 20
    uint8_t packType;               // 24
    uint8_t PackData_cInterruptOverrideType;                  // 25
    uint16_t unk26;                 // 26
    uint64_t unk28;                 // 28
    // src: PC_PDB_2019 (the members; the member structures are written as plain words)
    TESPackageData* pPackData;                // 30  TESPackageData
    PackageLocation* pPackLoc;      // 38
    PackageTarget* pPackTarg;                // 40  PackageTarget
    BGSIdleCollection* pIdleCollection;          // 48  BGSIdleCollection
    uint64_t packSched;             // 50  PackageSchedule, 50 to 60
    uint64_t unk58;                 // 58
    TESConditionItem* packConditions;           // 60  TESCondition
    TESCombatStyle* pCombatStyle;             // 68  TESCombatStyle
    TESQuest* pOwnerQuest;              // 70  TESQuest
    uint64_t OnBegin;               // 78  PackageEventAction, 78 to 90
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t OnEnd;                 // 90  PackageEventAction, 90 to a8
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t OnChange;              // a8  PackageEventAction, a8 to c0
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint32_t ePROCEDURE_TYPE;       // c0
    uint32_t uiRefCount;            // c4
};

// src: RTTI (DialoguePackage, a package class of the game with members of its own behind TESPackage's)
// src: reasoned name (the members; a package of type 0x1c is taken to be of this class, and the reference handle
// read at cc to be the reference the conversation is with)
class DialoguePackage : public TESPackage
{
public:
    uint32_t hTalkingActor_iBits;                             // c8
    BSPointerHandle<TESObjectREFR> hTarget;     // cc
};

// src: modding-community layout (the pointer to the player character)
extern Actor* pPlayer_2;

// src: reasoned name (the point the answer starts as: an object in the part of the engine's data that is zero
// when the program starts, taken to be the engine's zero point)
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x14071b0e0
const NiPoint3 TESPackage::GetSecondLocationCoord(Actor* apActor)
{
    PackageLocation* pLocation = GetPackageSecondLocation();
    // The answer starts as the point declared above and stays that when nothing below applies.
    NiPoint3 result(NiPoint3_ZERO);
    if (!pLocation || pLocation->GetLocType() == PACK_LOC_NEAR_PACKAGE_START) {
        // Without a second location, or near the package start: the point kept as the actor's package start
        // location.
        if (apActor)
            result = apActor->GetPackageStartLocationCoord();
    } else {
        // Q14: the cases stand in the order of the compiled code; in ascending order of the location type the
        // function compiles to different code, 4 bytes longer.
        switch (pLocation->GetLocType()) {
        case PACK_LOC_IN_CELL: {
            // The location's object is the cell: the position of its first reference or, for an exterior cell
            // without one, the cell's world X and Y at height zero.
            TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pLocation->GetLocCell());
            if (pCell) {
                TESObjectREFR* pFirstRef = pCell->GetFirstRefr();
                if (pFirstRef) {
                    result = pFirstRef->location;
                } else if (!pCell->IsInterior()) {
                    // Q14: the cell is fetched from the location a second time; calling through pCell compiles
                    // to different code (one call less, 4 bytes shorter).
                    static_cast<TESObjectCELL*>(pLocation->GetLocCell())->GetWorldXandY(result.x, result.y);
                    result.z = 0.0f;
                }
            }
            break;
        }
        case PACK_LOC_NEAR_REFERENCE:
            // The position of the location's reference.
            if (pLocation->GetLocReference())
                result = pLocation->GetLocReference()->location;
            break;
        case PACK_LOC_NEAR_LINKED_REFERENCE:
            // The position of the actor's linked reference.
            if (apActor && apActor->GetLinkedRef(0))
                result = apActor->GetLinkedRef(0)->location;
            break;
        case PACK_LOC_NEAR_EDITOR_LOCATION:
        case PACK_LOC_NEAR_EDITOR_LOCATION_CELL:
            // The point the actor was placed at: for an actor this virtual gives its EditorLocCoord.
            if (apActor)
                result = apActor->GetStartingLocation();
            break;
        case PACK_LOC_OBJECT_ID:
        case PACK_LOC_OBJECT_TYPE:
            if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->GetPackageThatIsRunning() == this) {
                // While the actor runs this package: the position of the object its process picked as the second
                // location, else the actor's own position.
                BSScopedHandleRef<TESObjectREFR> spref(
                    apActor->pCurrentProcess->GetSecondGenericLocation());
                if (spref)
                    result = spref->location;
                else
                    result = apActor->location;
            } else if (apActor == pPlayer_2 && packType == 0x1c) {
                // The player in a package of type 0x1c, taken to be a conversation package: the position of
                // the reference that package holds.
                BSScopedHandleRef<TESObjectREFR> spgenericsecondloc(static_cast<DialoguePackage*>(this)->hTarget);
                if (spgenericsecondloc)
                    result = spgenericsecondloc->location;
            }
            break;
        }
    }
    return result;
}
}   // namespace ns_TESPackage_GetSecondLocationCoord

// @f4 0x14071b380  shared/ai/Package.cpp:5979
namespace ns_TESPackage_GetSecondLocationReference {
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
    Handle m_handle;
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (adds one reference)
    void IncRefHandle() { _InterlockedIncrement(&m_uiRefCount); }

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESFile;


class TESPackage;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* GetPackageThatIsRunning() const;
    BSPointerHandle<TESObjectREFR> GetSecondGenericLocation() const;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pad30[0x300 - 0x30];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetLocReference() const;
};

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    TESObjectREFR* GetSecondLocationReference(Actor* apActor);
};

// src: PC_PDB_2019 0x14071b380
TESObjectREFR* TESPackage::GetSecondLocationReference(Actor* apActor)
{
    PackageLocation* pLoc = GetPackageSecondLocation();
    TESObjectREFR* pRef = 0;
    if (pLoc && pLoc->GetLocType() != 2) {
        switch (pLoc->GetLocType()) {
            case 0:
                if (pLoc->GetLocReference())
                    pRef = pLoc->GetLocReference();
                break;
            case 6:
                if (apActor && apActor->GetLinkedRef(0))
                    pRef = apActor->GetLinkedRef(0);
                break;
            case 3:
            case 13:
                if (apActor)
                    pRef = apActor;
                break;
            case 4:
            case 5:
                if (apActor && apActor->pCurrentProcess && apActor->pCurrentProcess->GetPackageThatIsRunning() == this) {
                    NiPointer<TESObjectREFR> spref = GetRefFromHandle(apActor->pCurrentProcess->GetSecondGenericLocation());
                    TESObjectREFR* pGeneric = spref.m_pObject;
                    if (pGeneric) {
                        pRef = pGeneric;
                        pGeneric->DecRefHandle();
                    } else {
                        pRef = apActor;
                    }
                }
                break;
        }
    } else if (apActor) {
        pRef = apActor;
    }
    return pRef;
}
}   // namespace ns_TESPackage_GetSecondLocationReference

// @f4 0x14071b530  shared/ai/Package.cpp:6038
namespace ns_TESPackage_GetSearchLocationCell {
struct TESPackage;

struct TESPackage
{
	char pad00[0x38];
	unsigned __int64 pPackLoc;
    void GetSearchLocationCell(unsigned __int64 auiArg1);
};

unsigned __int64 TESPackage_GetPackageSearchLocation();
void TESPackage_GetLocationCell(TESPackage*, unsigned __int64);
void TESPackage_GetSecondLocationCell(TESPackage*, unsigned __int64);

void TESPackage::GetSearchLocationCell(unsigned __int64 apActor)
{
	unsigned __int64 packageSearchLocation = TESPackage_GetPackageSearchLocation();
	if (packageSearchLocation == pPackLoc)
	{
	TESPackage_GetLocationCell(this, apActor);
	return;
	}
	TESPackage_GetSecondLocationCell(this, apActor);
}
}   // namespace ns_TESPackage_GetSearchLocationCell

// @f4 0x14071b580  shared/ai/Package.cpp:6047
namespace ns_TESPackage_GetSearchLocationCoord {
struct Arg1;
struct Object;
struct Localm28;
struct Result2;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
};

struct Memberc_Localm28
{
	char data[0x8];
};

struct Localm28
{
	char pad00[0xc];
	Memberc_Localm28 kc;
	char pad14[0xc];
};

struct Result2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

unsigned __int64 TESPackage_GetPackageSearchLocation();
unsigned __int64 TESPackage_GetLocationCoord(Object*, void*, unsigned __int64);
Result2* TESPackage_GetSecondLocationCoord(Object*, void*, unsigned __int64);

Arg1* TESPackage_GetSearchLocationCoord(Object* apThis, Arg1* apArg1, unsigned __int64 apActor)
{
	Localm28 kLocalm28;
	unsigned __int64 packageSearchLocation = TESPackage_GetPackageSearchLocation();
	Result2* v0;
	if (packageSearchLocation == apThis->u38)
	{
	unsigned __int64 locationCoord = TESPackage_GetLocationCoord(apThis, &kLocalm28, apActor);
	v0 = (Result2*)locationCoord;
	}
	else
	{
	Result2* secondLocationCoord = TESPackage_GetSecondLocationCoord(apThis, &kLocalm28.kc, apActor);
	v0 = secondLocationCoord;
	}
	apArg1->u0 = v0->u0;
	apArg1->u4 = v0->u4;
	apArg1->u8 = v0->u8;
	return apArg1;
}
}   // namespace ns_TESPackage_GetSearchLocationCoord

// @f4 0x14071b5f0  shared/ai/Package.cpp:6057
namespace ns_TESPackage_GetSearchLocationRadius {
class Actor;
// TESPackage::GetSearchLocationRadius  // src: PDB 1.10.155
// Returns the radius of the package's current search location, or that of
// the secondary location when the primary one is not active.

extern void* TESPackage_GetPackageSearchLocation(void* aPackage);        // TESPackage::GetPackageSearchLocation  // src: PDB 1.10.155
extern void* TESPackage_GetPackageSecondLocation(void* aPackage);        // TESPackage::GetPackageSecondLocation  // src: PDB 1.10.155
extern unsigned int TESPackage_GetLocationRadius(void* aPackage, void* aActor); // TESPackage::GetLocationRadius  // src: PDB 1.10.155
extern unsigned int PackageLocation_GetRadius(void* aLocation); // PackageLocation::GetRadius  // src: PDB 1.10.155

// Layout of TESPackage up to the active search-location pointer. // src: PDB 1.10.155
class PackageLocation;
struct TESPackage
{
    char Reserved[0x38];
    PackageLocation* pPackLoc;
    unsigned int GetSearchLocationRadius(Actor* aActor);
};

unsigned int TESPackage::GetSearchLocationRadius(Actor* apActor)
{
    if (TESPackage_GetPackageSearchLocation(this) == pPackLoc)
        return TESPackage_GetLocationRadius(this, apActor);

    void* secondLocation = TESPackage_GetPackageSecondLocation(this);
    if (secondLocation != nullptr)
        return PackageLocation_GetRadius(secondLocation);
    return 0;
}
}   // namespace ns_TESPackage_GetSearchLocationRadius

// @f4 0x14071b650  shared/ai/Package.cpp:6069
namespace ns_TESPackage_GetUseWeaponPackageData {
class TESUseWeaponPackageData;
class TESPackageData;
struct TESPackage {
    char m_pad_0x0[0x24];
    unsigned char PackData_cPackType;
    char m_pad_0x25[0xb];
    TESPackageData* pPackData;
    void* GetUseWeaponPackageData();
};

void* TESPackage::GetUseWeaponPackageData() { return PackData_cPackType == 16 ? pPackData : 0; }
}   // namespace ns_TESPackage_GetUseWeaponPackageData

// @f4 0x14071b670  shared/ai/Package.cpp:6079
namespace ns_TESPackage_GetPatrolPackageData {
class TESPatrolPackageData;
class TESPackageData;
struct TESPackage {
    char m_pad_0x0[0x24];
    unsigned char PackData_cPackType;
    char m_pad_0x25[0xb];
    TESPackageData* pPackData;
    void* GetPatrolPackageData();
};

void* TESPackage::GetPatrolPackageData() { return PackData_cPackType == 13 ? pPackData : 0; }
}   // namespace ns_TESPackage_GetPatrolPackageData

// @f4 0x14071b690  shared/ai/Package.cpp:6088
struct TESPackage {
    char m_pad_0x0[0x24];
    unsigned char PackData_cPackType;
    char m_pad_0x25[0xb];
    TESPackageData* pPackData;
    void* GetFollowPackageData();
};

void* TESPackage::GetFollowPackageData() { return PackData_cPackType == 1 ? pPackData : 0; }

// @f4 0x14071b6b0  shared/ai/Package.cpp:6097
namespace ns_TESPackage_GetGuardPackageData {
class GuardPackageData;
class TESPackageData;
struct TESPackage {
    char m_pad_0x0[0x24];
    unsigned char PackData_cPackType;
    char m_pad_0x25[0xb];
    TESPackageData* pPackData;
    void* GetGuardPackageData();
};

void* TESPackage::GetGuardPackageData() { return PackData_cPackType == 14 ? pPackData : 0; }
}   // namespace ns_TESPackage_GetGuardPackageData

// @f4 0x14071b6d0  shared/ai/Package.cpp:6106
namespace ns_TESPackage_GetEscortPackageData {
class TESEscortPackageData;
class TESPackageData;
struct TESPackage {
    char m_pad_0x0[0x24];
    unsigned char PackData_cPackType;
    char m_pad_0x25[0xb];
    TESPackageData* pPackData;
    void* GetEscortPackageData();
};

void* TESPackage::GetEscortPackageData() { return PackData_cPackType == 2 ? pPackData : 0; }
}   // namespace ns_TESPackage_GetEscortPackageData

// @f4 0x14071c730  shared/ai/Package.cpp:1393
struct Info {
    int PackageTarget_GetTargType();
    int PackageTarget_GetTargValue();
};
struct Pkg {
    char pad[0x40]; Info* info; char pad2[0x78]; int type;
    int TESPackage_GetInitialTargetCount();
};
int Pkg::TESPackage_GetInitialTargetCount() {
    Info* i = info;
    if (!i) return 0;
    if (i->PackageTarget_GetTargType() == 0 || i->PackageTarget_GetTargType() == 3 || i->PackageTarget_GetTargType() == 6) return 1;
    int n = i->PackageTarget_GetTargValue();
    if (n > 0) return n;
    if (type == 0x1a) return 1;
    if (type == 2 || type == 3 || type == 0x18) return 0x7fffffff;
    return 0;
}

// @f4 0x14071c7d0  shared/ai/Package.cpp:7743
namespace ns_TESPackage_IsInterruptPackage {
// A package's data block.  src: reasoned name
struct PACKAGE_DATA {
    uint8_t m_pad000[4];
    int8_t type;   // +0x04
};

// A package (an AI behaviour).  src: PC_PDB_2019 0x14071c7d0
class TESPackage {
public:
    // Whether this package interrupts the current one.  src: PC_PDB_2019 0x14071c7d0
    bool IsInterruptPackage();

    uint8_t m_pad000[0x20];
    PACKAGE_DATA PackData;   // +0x20
};

// Every package type in the interrupt range is an interrupt package except 26
// and 30.
bool TESPackage::IsInterruptPackage()
{
    bool result = false;

    switch (PackData.type)
    {
    case 20: case 21: case 22: case 23: case 24: case 25:
    case 27: case 28: case 29:
    case 31: case 32: case 33: case 34: case 35: case 36: case 37: case 38:
        result = true;
        break;
    case 26:
    case 30:
        break;
    }

    return result;
}
}   // namespace ns_TESPackage_IsInterruptPackage

// @f4 0x14071c830  shared/ai/Package.cpp:7241
namespace ns_TESPackage_CalculateProcedureType {
// src: TESPackage::CalculateProcedureType, reasoned from the New Vegas twin (same switch on package type)

enum
{
    kACTI = 0x1B,
    kCONT = 0x1F,
    kDOOR = 0x20,
    kSTAT = 0x24,
    kSCOL = 0x25,
    kTREE = 0x28,
    kFLOR = 0x29,
    kFURN = 0x2A,
    kNPC_ = 0x2D,
    kTERM = 0x37
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* initState);
void* AllocateDefaultAlignedBytes(size_t size);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern "C" const char str_Package_s_is_not_a_valid_package_because[];

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    uint32_t refCount;        // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement((long*)&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    void* unk30; void* unk38; void* unk40; void* pIdleCollection; void* unk50; void* unk58;
    void* unk60; void* unk68; void* unk70; void* OnBegin_pIdle; void* unk80; void* unk88;
    void* unk90; void* unk98; void* unkA0; void* OnChange_pIdle; void* unkB0; void* unkB8;
    void* unkC0; void* unkC8; void* unkD0; void* unkD8;
    TESForm* baseForm;        // E0
};

class RefPointer
{
public:
    RefPointer() : ptr(0) {}
    void Release() { ptr->DecRefHandle(); }
    TESObjectREFR* ptr;
};

class ObjectRefHandle;
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, RefPointer& out);
static inline RefPointer LookupRef(const ObjectRefHandle& handle)
{
    RefPointer ref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, ref);
    return ref;
}

class ObjectRefHandle
{
public:
    ObjectRefHandle(uint32_t h) : handle(h) {}
    uint32_t handle;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, RefPointer& out);

class PackageLocation
{
public:
    int PackageTarget_GetTargType();
    TESForm* PackageTarget_GetTargObject();
    int PackageTarget_GetTargObjectType();
    ObjectRefHandle PackageTarget_GetTargReference();
};
void PackageTarget_dtor(PackageLocation* loc);

class PackageTarget
{
public:
    uint64_t unk00;
    uint32_t eInterruptTarg;
    int32_t unk0C;
};
PackageTarget* PackageLocation_ctor(void* mem);

class TESPackageData
{
public:
    virtual ~TESPackageData();
};

class PackageProcedure;
int PackageLocation_GetLocType(PackageProcedure* p);
void* PackageLocation_GetLocReference(PackageProcedure* p);
void* PackageLocation_GetLocObject(PackageProcedure* p);
int PackageLocation_GetLocObjectType(PackageProcedure* p);

class TESFileArray;
class BGSIdleCollection;
class TESIdleForm;
class TESPackage
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID();

    TESFileArray* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
    uint8_t unk1B;            // 1B
    uint32_t unk1C;           // 1C
    uint32_t packFlags;       // 20
    int8_t type;              // 24
    uint8_t interruptOverride;// 25
    uint8_t preferredSpeed;   // 26
    uint16_t foBehaviorFlags; // 28
    uint16_t typeSpecificFlags; // 2A
    TESPackageData* data;        // 30
    PackageTarget* target;    // 38
    PackageLocation* location;// 40
    BGSIdleCollection* pIdleCollection; void* unk50; void* unk58; void* unk60; void* unk68; void* unk70;
    TESIdleForm* OnBegin_pIdle; void* unk80; void* unk88; void* unk90; void* unk98; void* unkA0;
    TESIdleForm* OnChange_pIdle; void* unkB0; void* unkB8;
    int32_t procedureType;    // C0

    PackageProcedure* GetPackageSecondLocation();
    void CalculateProcedureType(TESObjectREFR* actor);
};

static inline void FreeHeap(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

void TESPackage::CalculateProcedureType(TESObjectREFR* apLinkedRef)
{
    switch (type)
    {
    case 18:
    case 19:
        procedureType = 0x2E;
        break;
    case 5:
        procedureType = 1;
        break;
    case 6:
        procedureType = 0;
        break;
    case 0:
        if (!location)
        {
            PackageTarget* t = target;
            if (t && t->unk0C != 0)
                procedureType = 1;
            else
                procedureType = 0;
            break;
        }
        else
        {
            bool isObject = false;
            if (location->PackageTarget_GetTargReference().handle == 0 && !location->PackageTarget_GetTargObject() && !location->PackageTarget_GetTargObjectType())
                break;
            switch (location->PackageTarget_GetTargType())
            {
            case 0:
                {
                    RefPointer sptarg = LookupRef(location->PackageTarget_GetTargReference());
                    if (sptarg.ptr)
                    {
                        switch (sptarg.ptr->baseForm->cFormType)
                        {
                        case kNPC_:
                            procedureType = 0x14;
                            sptarg.Release();
                            return;
                        case kACTI: case kCONT: case kDOOR: case kSTAT: case kSCOL:
                        case kTREE: case kFLOR: case kFURN: case kTERM:
                            isObject = true;
                            break;
                        }
                        sptarg.Release();
                    }
                }
                break;
            case 3:
                if (apLinkedRef)
                {
                    switch (apLinkedRef->baseForm->cFormType)
                    {
                    case kNPC_:
                        procedureType = 0x14;
                        return;
                    case kACTI: case kCONT: case kDOOR: case kSTAT: case kSCOL:
                    case kTREE: case kFLOR: case kFURN: case kTERM:
                        isObject = true;
                        break;
                    }
                }
                break;
            case 1:
                switch (location->PackageTarget_GetTargObject()->cFormType)
                {
                default:
                    procedureType = 0x18;
                    return;
                case kNPC_:
                    procedureType = 0x14;
                    return;
                case kACTI: case kDOOR: case kSTAT: case kSCOL:
                case kTREE: case kFLOR: case kFURN: case kTERM:
                    isObject = true;
                    break;
                }
                break;
            case 2:
                switch (location->PackageTarget_GetTargObjectType())
                {
                case 25:
                    procedureType = 0x14;
                    return;
                case 1: case 5: case 9: case 10: case 26: case 27:
                    isObject = true;
                    break;
                default:
                    procedureType = 0x18;
                    return;
                }
                break;
            }
            if (isObject)
                procedureType = 2;
            else
                procedureType = 3;
        }
        break;
    case 3:
        procedureType = 5;
        break;
    case 4:
        procedureType = 4;
        break;
    case 1:
        if (location)
        {
            PackageProcedure* p = GetPackageSecondLocation();
            if (p && (PackageLocation_GetLocType(p) == 6 || PackageLocation_GetLocReference(p) || PackageLocation_GetLocObject(p) || PackageLocation_GetLocObjectType(p)))
                procedureType = 7;
            else
                procedureType = 0x2B;
        }
        else
            procedureType = -1;
        break;
    case 15:
    case 28:
        procedureType = 0xA;
        break;
    case 2:
        {
            bool isNPC = false;
            if (location)
            {
                switch (location->PackageTarget_GetTargType())
                {
                case 0:
                    {
                        RefPointer sptarg = LookupRef(location->PackageTarget_GetTargReference());
                        if (sptarg.ptr)
                        {
                            TESForm* base = sptarg.ptr->baseForm;
                            if (base && base->cFormType == kNPC_)
                                isNPC = true;
                            sptarg.Release();
                        }
                    }
                    break;
                case 1:
                    if (location->PackageTarget_GetTargObject() && location->PackageTarget_GetTargObject()->cFormType == kNPC_)
                        isNPC = true;
                    break;
                case 2:
                    if (location->PackageTarget_GetTargObjectType() == 25)
                        isNPC = true;
                    break;
                case 3:
                    if (apLinkedRef && apLinkedRef->baseForm && apLinkedRef->baseForm->cFormType == kNPC_)
                        isNPC = true;
                    break;
                }
                if (isNPC)
                    procedureType = 8;
                else
                    procedureType = 9;
            }
            else
                procedureType = -1;
        }
        break;
    case 20: procedureType = 0xC; break;
    case 21: procedureType = 0xB; break;
    case 23: procedureType = 0x12; break;
    case 26: procedureType = 0x13; break;
    case 27: procedureType = 0x17; break;
    case 7: procedureType = 0x19; break;
    case 8: procedureType = 0x1A; break;
    case 16: procedureType = 0x2A; break;
    case 9: procedureType = 0x1C; break;
    case 29: procedureType = 0x1D; break;
    case 22: procedureType = 0x11; break;
    case 10: procedureType = 0x1E; break;
    case 24: procedureType = 0xE; break;
    case 30: procedureType = 0x1F; break;
    case 31: procedureType = 0x22; break;
    case 12: procedureType = 0x23; break;
    case 13: procedureType = 0x24; break;
    case 32: procedureType = 0x25; break;
    case 33: procedureType = 0x26; break;
    case 14: procedureType = 0x27; break;
    case 34: procedureType = 0x28; break;
    case 35: procedureType = 0x29; break;
    case 36: procedureType = 0x2C; break;
    case 39: procedureType = 0x2F; break;
    case 41: procedureType = 0x15; break;
    case 42: procedureType = 0x16; break;
    case 43: procedureType = 0x20; break;
    case 44: procedureType = 0x33; break;
    default:
        procedureType = -1;
        break;
    }

    if (procedureType == -1)
    {
        char message[260];
        FormatTextBuffer(message, sizeof(message), str_Package_s_is_not_a_valid_package_because, GetFormEditorID());
        procedureType = 0;
        if (type != 6)
        {
            delete data;
            data = 0;
            PackageLocation* loc = location;
            if (loc)
            {
                PackageTarget_dtor(loc);
                FreeHeap(loc);
            }
            location = 0;
            if (!target)
            {
                void* mem = AllocateDefaultAlignedBytes(0x20);
                target = mem ? PackageLocation_ctor(mem) : 0;
            }
            typeSpecificFlags = 0;
            type = 6;
        }
    }
}
}   // namespace ns_TESPackage_CalculateProcedureType

// @f4 0x14071d430  shared/ai/Package.cpp:7670
namespace ns_TESPackage_GetEscortFollowDistance {
// The escort package's value at +0x10 of its data, or 256 for a package of another type (type 2 is escort).
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};


// src: RTTI (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    uint32_t iFollowPackRadius;   // 10
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    uint32_t GetEscortFollowDistance() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

uint32_t TESPackage::GetEscortFollowDistance() const
{
    if (data.packType != 2)
        return 256;
    return static_cast<TESEscortPackageData*>(packData)->iFollowPackRadius;
}
}   // namespace ns_TESPackage_GetEscortFollowDistance

// @f4 0x14071d450  shared/ai/Package.cpp:7683
namespace ns_TESPackage_EvaluateEscortReference {
class TESBoundObject;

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
    // src: reasoned name (slot 46, whether the form is a bound object)
    virtual bool IsBoundObject();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESBoundObject : public TESForm
{
};

class TESObjectREFR : public TESForm
{
public:

    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vfa032();
    virtual void vfa033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vfa04c();
    virtual void vfa04d();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vfa070();
    virtual void vfa071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vfa08b();
    virtual void vfa08c();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vfa0a1();
    virtual void vfa0a2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vfa0b3();
    virtual void vfa0b4();
    virtual void vfa0b5();
    virtual void vfa0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    // src: reasoned name (slot 192, whether the actor is dead)
    virtual bool IsDead(bool abNotEssential);

    bool GetIsOfType(TESBoundObject* apObject);
};

class TESPackage;

class Actor : public TESObjectREFR
{
public:
    TESPackage* GetCurrentPackage() const;
    bool HasFollower(Actor* apFollower);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: reasoned name (the escort reference search passes this through aiEnumData)
struct EscortReferenceSearch
{
    TESBoundObject* pObject;    // 00
    Actor* pEscorter;           // 08
    bool bCheckFollowers;       // 10
};

// src: reasoned name (the reference the escort search found)
extern TESObjectREFR* pTempTarget;

class TESPackage : public TESForm
{
public:
    static bool EvaluateEscortReference(TESObjectREFR* apRef, __int64 aiEnumData);

    PACKAGE_DATA PackData;              // 20
};

// src: PC_PDB_2019 0x14071d450
bool TESPackage::EvaluateEscortReference(TESObjectREFR* apRef, __int64 aiEnumData)
{
    EscortReferenceSearch* search = (EscortReferenceSearch*)aiEnumData;
    if (!search)
        return false;
    TESBoundObject* object = search->pObject;
    const bool checkFollowers = search->bCheckFollowers;
    Actor* escorter = search->pEscorter;
    if (object->IsBoundObject() && apRef->GetIsOfType(object) && !apRef->IsDeleted()) {
        Actor* actor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
        if (actor) {
            if (actor == escorter || actor->IsDead(true))
                return false;
            if (checkFollowers) {
                TESPackage* package = actor->GetCurrentPackage();
                if (package && package->PackData.cPackType == 1)
                    return false;
                if (escorter->HasFollower(actor))
                    return false;
            }
        }
        pTempTarget = apRef;
        return true;
    }
    return false;
}
}   // namespace ns_TESPackage_EvaluateEscortReference

// @f4 0x14071d5b0  shared/ai/Package.cpp:8005
namespace ns_TESPackage_ComparePackageSchedules {
struct PackageSchedule
{
    signed char month;       // 0x00: 0 is any
    signed char dayOfWeek;   // 0x01: -1 is any
    signed char date;        // 0x02
    signed char hour;        // 0x03: -1 is any
};

class TESPackage : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48;
    PackageSchedule schedule;   // 0x50
};

// src: reasoned name (sorts the array of TESPackage pointers in AIProcess::UpdateMissedPackages)
// Orders the packages by the start in their schedule; a package that starts at any time goes last.
int ComparePackageSchedules(TESPackage* apPack1, TESPackage* apPack2)
{
    int result = 0;
    if (apPack1 && apPack2) {
        if ((apPack1->schedule.month == MONTH_NONE && apPack2->schedule.month == MONTH_NONE) || apPack1->schedule.month == apPack2->schedule.month) {
            if ((apPack1->schedule.date == 0 && apPack2->schedule.date == -1) || apPack1->schedule.date == apPack2->schedule.date) {
                if ((apPack1->schedule.dayOfWeek == -1 && apPack2->schedule.dayOfWeek == -1) || apPack1->schedule.dayOfWeek == apPack2->schedule.dayOfWeek) {
                    if (!((apPack1->schedule.hour == -1 && apPack2->schedule.hour == -1) || apPack1->schedule.hour == apPack2->schedule.hour))
                        result = (apPack1->schedule.hour != -1 && (apPack2->schedule.hour == -1 || apPack1->schedule.hour < apPack2->schedule.hour)) ? -1 : 1;
                } else {
                    result = (apPack1->schedule.dayOfWeek != -1 && (apPack2->schedule.dayOfWeek == -1 || apPack1->schedule.dayOfWeek < apPack2->schedule.dayOfWeek)) ? -1 : 1;
                }
            } else {
                result = (apPack1->schedule.date != -1 && (apPack2->schedule.date == -1 || apPack1->schedule.date < apPack2->schedule.date)) ? -1 : 1;
            }
        } else {
            result = (apPack1->schedule.month != MONTH_NONE && (apPack2->schedule.month == MONTH_NONE || apPack1->schedule.month < apPack2->schedule.month)) ? -1 : 1;
        }
    }
    return result;
}
}   // namespace ns_TESPackage_ComparePackageSchedules

// @f4 0x14071d660  shared/ai/Package.cpp:8016
namespace ns_TESPackage_GetShouldReserveTarget {
struct TESPackage
{
    uint8_t unknown000[0xc0];
    int32_t ePROCEDURE_TYPE;
    bool GetShouldReserveTarget() const;
};

bool TESPackage::GetShouldReserveTarget() const
{
    int64_t index = ePROCEDURE_TYPE;
    return (uint32_t)index <= 0x31 &&
           (0x340000100003cULL & (1ULL << index)) != 0;
}
}   // namespace ns_TESPackage_GetShouldReserveTarget

// @f4 0x14071d690  shared/ai/Package.cpp:8098
namespace ns_TESPackage_IsTargetAnActor {
class TESPackage;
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
    Handle m_handle;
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

class TESFile;

class TESForm
{
public:
    uint8_t GetFormType() const { return cFormType; }

    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void vf05();
    virtual void vf06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm();
    // src: reasoned name (slot 13, sets change flags)
    virtual void AddChange(uint32_t aiChangeFlags);
    // src: reasoned name (slot 14, clears change flags)
    virtual void RemoveChange(uint32_t aiChangeFlags);

    uint8_t pad08[0x14 - 0x08];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class BGSKeyword;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);
};

class Actor : public TESObjectREFR
{
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: symbol map (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR> GetTargReference() const;

public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    // src: reasoned name (PackageTarget::GetTargObject, out of line)
    TESForm* GetTargObject() const;
};

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class TESPackage : public TESForm
{
public:
    bool IsTargetAnActor(Actor* apActor);

    uint8_t pad20[0x40 - 0x20];
    PackageTarget* pPackTarg;           // 40
};

// src: PC_PDB_2019 0x14071d690
bool TESPackage::IsTargetAnActor(Actor* apActor)
{
    bool result = false;
    PackageTarget* target = pPackTarg;
    if (!target)
        return false;
    switch (target->GetTargType()) {
        case 3:
            if (apActor->GetLinkedRef(0)) {
                TESObjectREFR* linked = apActor->GetLinkedRef(0);
                result = (linked->GetFormType() == 0x41 ? linked : 0) != 0;
            }
            break;
        case 2:
            target->GetTargObjectType();
        case 6:
            result = true;
            break;
        case 1:
            if (target->GetTargObject()->GetFormType() == 0x2d)
                result = true;
            break;
        case 0: {
            NiPointer<TESObjectREFR> sptarg = GetRefFromHandle(target->GetTargReference());
            TESObjectREFR* ref = sptarg.m_pObject;
            if (ref) {
                if ((ref->GetFormType() == 0x41 ? ref : 0) != 0)
                    result = true;
                ref->DecRefHandle();
            }
            break;
        }
    }
    return result;
}
}   // namespace ns_TESPackage_IsTargetAnActor

// @f4 0x14071d7f0  shared/ai/Package.cpp:8032
namespace ns_TESPackage_IsitDayofTheWeek {
// src: PC_PDB_2019 (DAYS_OF_THE_WEEK)
enum DAYS_OF_THE_WEEK
{
    DAY_SUNDAY = 0,
    DAY_MONDAY = 1,
    DAY_TUESDAY = 2,
    DAY_WEDNESDAY = 3,
    DAY_THURSDAY = 4,
    DAY_FRIDAY = 5,
    DAY_SATURDAY = 6
};

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    DAYS_OF_THE_WEEK GetDayOfTheWeek() const;
};

// src: symbol map (Calendar::pinstanceS)
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;

// src: reasoned name (the package schedule's day field values)
enum PACKAGE_SCHEDULE_DAY
{
    SCHED_SUNDAY = 0,
    SCHED_MONDAY = 1,
    SCHED_TUESDAY = 2,
    SCHED_WEDNESDAY = 3,
    SCHED_THURSDAY = 4,
    SCHED_FRIDAY = 5,
    SCHED_SATURDAY = 6,
    SCHED_WEEKDAYS = 7,
    SCHED_WEEKENDS = 8,
    SCHED_MWF = 9,
    SCHED_TT = 10
};

// src: PC_PDB_2019 (PACK_SCHED_DATA)
struct PACK_SCHED_DATA
{
    char cMonth;        // 00
    char cDayOfWeek;    // 01
    char cDate;         // 02
    char cTime;         // 03
    char cMinute;       // 04
    uint8_t pad05[3];
    int32_t iDuration;  // 08
    uint8_t pad0c[4];
};

// src: PC_PDB_2019 (PackageSchedule)
class PackageSchedule
{
public:
    PACK_SCHED_DATA SchedData;  // 00
};


class TESPackage : public TESForm
{
public:
    bool IsitDayofTheWeek(bool bTestPreviousDay);

    uint8_t pad20[0x50 - 0x20];
    PackageSchedule packSched;  // 50
};

// src: PC_PDB_2019 0x14071d7f0
bool TESPackage::IsitDayofTheWeek(bool bTestPreviousDay)
{
    char cDay = (char)BSTSingletonSDMBase_pinstanceS_Calendar->GetDayOfTheWeek();
    if (bTestPreviousDay) {
        --cDay;
        if (cDay < 0)
            cDay = DAY_SATURDAY;
    }
    bool bResult = false;
    switch (packSched.SchedData.cDayOfWeek) {
        case SCHED_SUNDAY:
            if (cDay == DAY_SUNDAY)
                bResult = true;
            break;
        case SCHED_MONDAY:
            if (cDay == DAY_MONDAY)
                bResult = true;
            break;
        case SCHED_TUESDAY:
            if (cDay == DAY_TUESDAY)
                bResult = true;
            break;
        case SCHED_WEDNESDAY:
            if (cDay == DAY_WEDNESDAY)
                bResult = true;
            break;
        case SCHED_THURSDAY:
            if (cDay == DAY_THURSDAY)
                bResult = true;
            break;
        case SCHED_FRIDAY:
            if (cDay == DAY_FRIDAY)
                bResult = true;
            break;
        case SCHED_SATURDAY:
            if (cDay == DAY_SATURDAY)
                bResult = true;
            break;
        case SCHED_WEEKDAYS:
            bResult = true;
            if (cDay == DAY_SUNDAY || cDay == DAY_SATURDAY)
                bResult = false;
            break;
        case SCHED_WEEKENDS:
            if (cDay == DAY_SUNDAY || cDay == DAY_SATURDAY)
                bResult = true;
            break;
        case SCHED_MWF:
            if (cDay == DAY_MONDAY || cDay == DAY_WEDNESDAY || cDay == DAY_FRIDAY)
                bResult = true;
            break;
        case SCHED_TT:
            if (cDay == DAY_TUESDAY || cDay == DAY_THURSDAY)
                bResult = true;
            break;
    }
    return bResult;
}
}   // namespace ns_TESPackage_IsitDayofTheWeek

// @f4 0x14071d990  shared/ai/Package.cpp:8154
namespace ns_TESPackage_SaveGame {

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t formID);
};

// src: symbol map (TESDataHandler::pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;


// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value)
    {
        if (sizeof(T) > 8) {
            SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
        } else {
            const T copy = value;
            const uint32_t size = m_size + sizeof(T);
            if (size > m_capacity)
                ExpandBuffer(size);
            *(T*)(m_buffer + m_size) = copy;
            m_size = size;
        }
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
    uint8_t pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy();
    virtual void Compare();
    virtual void InitItem();
    // src: reasoned name (slot 4, writes the data to the save)
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071d990
void TESPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iFormID))
        return;
    apSaveGameBuffer->SaveDataEndian(&PackData, 12, 1, 0);
    char csavedDataFlags = 0;
    if (pPackLoc)
        csavedDataFlags = 1;
    if (pPackTarg)
        csavedDataFlags |= 2;
    if (pPackData)
        csavedDataFlags |= 4;
    apSaveGameBuffer->Write(csavedDataFlags);
    if (pPackLoc)
        pPackLoc->SaveGame(apSaveGameBuffer);
    if (pPackTarg)
        pPackTarg->SaveGame(apSaveGameBuffer);
    if (pPackData)
        pPackData->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&ePROCEDURE_TYPE, 4, 4, 0);
}
}   // namespace ns_TESPackage_SaveGame

// @f4 0x14071dab0  shared/ai/Package.cpp:8186
namespace ns_TESPackage_LoadGame {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}



// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t formID);
};

// src: symbol map (TESDataHandler::pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    bool GetChangeFlag30() const { return (uiChangeFlags >> 30) & 1; }

    uint8_t pad08[0x40 - 0x08];
    uint32_t uiChangeFlags;     // 40
    uint8_t pad44[0x50 - 0x44];
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: symbol map (PackageTarget::PackageTarget); out of line
    PackageTarget* PackageTarget_ctor();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void Copy();
    virtual void Compare();
    virtual void InitItem();
    virtual void SaveGame();
    // src: reasoned name (slot 5, reads the data from the save)
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071dab0
void TESPackage::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!BSTSingletonSDMBase_pinstanceS_TESDataHandler->IsFormIDCreated(iFormID)) {
        if (apLoadGameBuffer->uiChangeFlags & 0x80000000)
            PackData.iPackFlags |= 0x8000;
        if (apLoadGameBuffer->GetChangeFlag30())
            PackData.iPackFlags |= 0x10000;
    } else {
        apLoadGameBuffer->LoadDataEndian(&PackData, 12, 1);
        char csavedDataFlags = 0;
        apLoadGameBuffer->LoadDataEndian(&csavedDataFlags, 1, 1);
        if (csavedDataFlags & 1) {
            void* memory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
            pPackLoc = memory ? static_cast<PackageLocation*>(memory)->PackageLocation_ctor() : 0;
            pPackLoc->LoadGame(apLoadGameBuffer);
        }
        if (csavedDataFlags & 2) {
            void* memory = GetMemoryManager().Allocate(sizeof(PackageTarget), 0, false);
            pPackTarg = memory ? static_cast<PackageTarget*>(memory)->PackageTarget_ctor() : 0;
            pPackTarg->LoadGame(apLoadGameBuffer);
        }
        if (csavedDataFlags & 4)
            pPackData->LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&ePROCEDURE_TYPE, 4, 4);
    }
}
}   // namespace ns_TESPackage_LoadGame

// @f4 0x14071dc40  shared/ai/Package.cpp:8229
namespace ns_TESPackage_Revert {
struct TESPackage;
struct BGSLoadFormBuffer;

struct TESPackage
{
	char pad00[0x14];
	unsigned int iFormID;
	char pad18[0x8];
	unsigned int PackData_iPackFlags;
};

struct BGSLoadFormBuffer
{
	char pad00[0x44];
	unsigned int iOldChangeFlags;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_TESDataHandler;
unsigned char TESDataHandler_IsFormIDCreated(unsigned __int64, unsigned int);

void TESPackage_Revert(TESPackage* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
	unsigned char u142 = TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apThis->iFormID);
	if (!(unsigned char)u142)
	{
	if ((apLoadGameBuffer->iOldChangeFlags & 0x80000000))
	{
	apThis->PackData_iPackFlags = apThis->PackData_iPackFlags & 0xffff7fff;
	}
	unsigned int v0 = apLoadGameBuffer->iOldChangeFlags >> 0x1e;
	if (((unsigned char)(v0) & 1))
	{
	apThis->PackData_iPackFlags = apThis->PackData_iPackFlags & 0xfffeffff;
	}
	}
}
}   // namespace ns_TESPackage_Revert

// @f4 0x14071dfa0  shared/ai/Package.cpp:8368
namespace ns_TESPackage_InitializeChosenPackage {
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
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    Handle m_handle;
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

class TESFile;


class BGSKeyword;
class TESPackage;
class Actor;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void RemoveFollower(BSPointerHandle<Actor> ahFollower);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);

    uint8_t pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;  // 100
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetIdleTarget)
    BSPointerHandle<TESObjectREFR> GetTarget() const;
    void ChangePackage(Actor* apActor, TESPackage* apPackage);
    void SetPackageDoneOnce(bool abDone);
};

class Actor : public TESObjectREFR
{
public:
    TESPackage* GetCurrentPackage() const;
    BSPointerHandle<Actor> GetActorHandle();

    uint8_t pad108[0x300 - 0x108];
    AIProcess* pCurrentProcess; // 300
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

class TESPackage : public TESForm
{
public:
    void CalculateProcedureType(TESObjectREFR* apRef);
    void InitializeChosenPackage(Actor* apActor);

    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0xc0 - 0x30];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071dfa0
void TESPackage::InitializeChosenPackage(Actor* apActor)
{
    TESPackage* pCurrent;
    NiPointer<TESObjectREFR> spref;
    TESObjectREFR* ref;
    Actor* pLeader;
    ExtraDataList* pList;
    if (ePROCEDURE_TYPE == (uint32_t)-1)
        CalculateProcedureType(apActor->GetLinkedRef(0));
    if (apActor) {
        pCurrent = apActor->GetCurrentPackage();
        if (pCurrent && pCurrent != this) {
            if (pCurrent->PackData.cPackType == 1) {
                spref = GetRefFromHandle(apActor->pCurrentProcess->GetTarget());
                ref = spref.m_pObject;
                if (ref) {
                    pLeader = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
                    if (pLeader) {
                        pList = pLeader->pExtraList;
                        pList->RemoveFollower(apActor->GetActorHandle());
                    }
                    ref->DecRefHandle();
                }
            }
            apActor->pCurrentProcess->ChangePackage(apActor, pCurrent);
            apActor->pCurrentProcess->SetPackageDoneOnce(false);
        }
    }
}
}   // namespace ns_TESPackage_InitializeChosenPackage

// @f4 0x14071e420  shared/ai/Package.cpp:8397
struct InventoryForm;
struct FormMethods {
  void *preceding[113];
  bool (*isSpecial)(InventoryForm *);
};
struct InventoryForm {
  FormMethods *methods;
  char recordHeader[0x12];
  unsigned char type;
};
struct LinkedForm : InventoryForm {
  char recordData[0xc8 - sizeof(InventoryForm)];
  void *payload;
};
struct WeaponForm : InventoryForm {
  char weaponData[0x2cf - sizeof(InventoryForm)];
  signed char weaponType;
  bool isCategory19() const {
    return static_cast<unsigned>(weaponType + 1) <= 7;
  }
  bool isCategory20() const {
    switch (weaponType) {
    case 7:
    case 8:
    case 9:
      return true;
    default:
      return false;
    }
  }
};

extern bool TESFormUtils_IsSpellForm(InventoryForm *form);

unsigned TESPackage_GetObjectTypeFromForm(InventoryForm *form) {
  unsigned category = 0;
  if (form) {
    switch (form->type) {
    case 27:
      category = 1;
      break;
    case 30:
      category = 3;
      break;
    case 31:
      category = 4;
      break;
    case 32:
      category = 5;
      break;
    case 34:
      category = 7;
      break;
    case 35:
    case 143:
      category = 8;
      break;
    case 40:
      if (static_cast<LinkedForm *>(form)->payload)
        category = 9;
      break;
    case 41:
      category = 9;
      break;
    case 42:
    case 55:
      category = 10;
      break;
    case 45:
      category = 25;
      break;
    case 47:
      category = 13;
      break;
    case 48:
      category = form->methods->isSpecial(form) ? 15 : 14;
      break;
    case 33:
      category = form->methods->isSpecial(form) ? 15 : 6;
      break;
    case 29:
      category = 2;
      break;
    case 43: {
      const WeaponForm *weapon = static_cast<const WeaponForm *>(form);
      category = 11;
      if (weapon->isCategory19())
        category = 19;
      else if (weapon->isCategory20())
        category = 20;
    } break;
    case 44:
      category = 12;
      break;
    case 123:
      category = 28;
      break;
    default:
      if (TESFormUtils_IsSpellForm(form))
        category = 21;
    }
  }
  return category;
}

// @f4 0x14071e670  shared/ai/Package.cpp:8978
namespace ns_TESPackage_GetObjectTypeName {
// The name of the package's type, from the table of package type names.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern const char* PackageTypeNames[];   // the package type names

// PACKAGE_DATA after CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESPackage); data after CommonLibF4 TESPackages.h
class TESPackage
{
public:
    virtual ~TESPackage();
    const char* GetObjectTypeName() const;

    unsigned char unknown008[0x18];
    PACKAGE_DATA data;   // 020
};

const char* TESPackage::GetObjectTypeName() const
{
    return PackageTypeNames[data.packType];
}
}   // namespace ns_TESPackage_GetObjectTypeName

// @f4 0x14071e690  shared/ai/Package.cpp:7780
namespace ns_TESPackage_GetPackageRadiusActorToLocation {
class TESPackage;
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
    virtual bool IsHeadingMarker() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;      // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* pXMarker;

// src: symbol map (TESObjectREFR)
class TESObjectREFR : public TESForm
{
public:
    bool IsFurniture() const;
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float TESObjectREFR_GetModelBoundSize();

    uint8_t pad20[0xe0 - 0x20];
    TESForm* pObjectReference;  // e0
};

// src: PC_PDB_2019 (SIT_SLEEP_STATE)
enum SIT_SLEEP_STATE
{
};

// src: symbol map (ActorState)
class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01();
    virtual void vs02();
    virtual void vs03();
    virtual void vs04();
    virtual void vs05();
    virtual void vs06();
    virtual void vs07();
    virtual void vs08();
    virtual void vs09();
    virtual void vs0a();
    virtual void vs0b();
    virtual void vs0c();
    virtual void vs0d();
    virtual void vs0e();
    virtual void vs0f();
    virtual void vs10();
    virtual void vs11();
    virtual void vs12();
    virtual void vs13();
    virtual void vs14();
    virtual void vs15();
    virtual void vs16();
    virtual void vs17();
    virtual void vs18();
    virtual void vs19();
    virtual void vs1a();
    virtual void vs1b();
    virtual void vs1c();
    virtual void vs1d();
    virtual void vs1e();
    virtual void vs1f();
    virtual void vs20();
    virtual void vs21();
    virtual void vs22();
    virtual void vs23();

    SIT_SLEEP_STATE GetSitSleepState() const { return DoGetSitSleepState(); }

protected:
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;   // slot 36
};

class Actor : public TESObjectREFR
{
public:
    uint8_t pade8[0x128 - 0xe8];
    ActorState actorState;  // 128
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    PACK_LOC_TYPE GetLocType() const;
    TESObjectREFR* GetRunningPackageLocReference(Actor* apActor);

private:
    uint32_t GetRadius() const;

    friend class TESPackage;
};

class TESPackage : public TESForm
{
public:
    PackageLocation* GetPackageSecondLocation();
    float GetPackageRadiusActorToLocation(Actor* apMobileObject, bool abSecondLoc);

    uint8_t pad20[0x38 - 0x20];
    PackageLocation* pPackLoc;  // 38
};

// src: PC_PDB_2019 0x14071e690
float TESPackage::GetPackageRadiusActorToLocation(Actor* apMobileObject, bool abSecondLoc)
{
    PackageLocation* pLoc;
    if (abSecondLoc)
        pLoc = GetPackageSecondLocation();
    else
        pLoc = pPackLoc;
    if (pLoc) {
        float fRadius = (float)pLoc->GetRadius();
        int iRadius = pLoc->GetRadius();
        if (!iRadius) {
            TESObjectREFR* pRef = pLoc->GetRunningPackageLocReference(apMobileObject);
            if (pRef) {
                Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
                if (pRef->IsFurniture())
                    iRadius = 10;
                else if (pActor) {
                    if (pActor->actorState.GetSitSleepState() == 7)
                        iRadius = 90;
                    else
                        iRadius = (int)pRef->TESObjectREFR_GetModelBoundSize() + 20;
                } else if (pRef->pObjectReference->IsHeadingMarker() || pRef->pObjectReference == pXMarker)
                    iRadius = 20;
                else
                    iRadius = (int)pRef->TESObjectREFR_GetModelBoundSize() + 20;
                if (iRadius < 0)
                    iRadius = 0;
            } else if (pLoc->GetLocType() == 3) {
                iRadius = 10;
            }
        }
        if (iRadius)
            fRadius = (float)iRadius;
        else
            fRadius = 100.0f;
        return fRadius;
    }
    return 0.0f;
}
}   // namespace ns_TESPackage_GetPackageRadiusActorToLocation

// @f4 0x14071e7e0  shared/ai/Package.cpp:7836
namespace ns_TESPackage_GetPackageRadiusActorToRefTarget {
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
    Handle m_handle;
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

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void vf05();
    virtual void vf06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame();
    virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType();
    virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual bool IsHeadingMarker() const;

    uint8_t pad08[0x1a - 0x08];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

// src: reasoned name (a base object the packages give the default radius, compared by pointer)
extern TESForm* pXMarker;

class TESPackage;
class PackageTarget;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESPackage* GetPackageExtra() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void vr1f();
    virtual void vr20();
    virtual void vr21();
    virtual void vr22();
    virtual void vr23();
    virtual void vr24();
    virtual void vr25();
    virtual void vr26();
    virtual void vr27();
    virtual void vr28();
    virtual void vr29();
    virtual void vr2a();
    virtual void vr2b();
    virtual void vr2c();
    virtual void vr2d();
    virtual void vr2e();
    virtual void vr2f();
    virtual void vr30();
    virtual void vr31();
    virtual void vr32();
    virtual void vr33();
    virtual void vr34();
    virtual void vr35();
    virtual void vr36();
    virtual void vr37();
    virtual void vr38();
    virtual void vr39();
    virtual void vr3a();
    virtual void vr3b();
    virtual void vr3c();
    virtual void vr3d();
    virtual void vr3e();
    virtual void vr3f();
    virtual void vr40();
    virtual void vr41();
    virtual void vr42();
    virtual void vr43();
    virtual void vr44();
    virtual void vr45();
    virtual void vr46();
    virtual void vr47();
    virtual void vr48();
    virtual void vr49();
    virtual void vr4a();
    virtual void vr4b();
    virtual void vr4c();
    virtual void vr4d();
    virtual void vr4e();
    virtual void vr4f();
    virtual void vr50();
    virtual void vr51();
    virtual void vr52();
    virtual void vr53();
    virtual void vr54();
    virtual void vr55();
    virtual void vr56();
    virtual void vr57();
    virtual void vr58();
    virtual void vr59();
    virtual void vr5a();
    virtual void vr5b();
    virtual void vr5c();
    virtual void vr5d();
    virtual void vr5e();
    virtual void vr5f();
    virtual void vr60();
    virtual void vr61();
    virtual void vr62();
    virtual void vr63();
    virtual void vr64();
    virtual void vr65();
    virtual void vr66();
    virtual void vr67();
    virtual void vr68();
    virtual void vr69();
    virtual void vr6a();
    virtual void vr6b();
    virtual void vr6c();
    virtual void vr6d();
    virtual void vr6e();
    virtual void vr6f();
    virtual void vr70();
    virtual void vr71();
    virtual void vr72();
    virtual void vr73();
    virtual void vr74();
    virtual void vr75();
    virtual void vr76();
    virtual void vr77();
    virtual void vr78();
    virtual void vr79();
    virtual void vr7a();
    virtual void vr7b();
    virtual void vr7c();
    virtual void vr7d();
    virtual void vr7e();
    virtual void vr7f();
    virtual void vr80();
    virtual void vr81();
    virtual void vr82();
    virtual void vr83();
    virtual void vr84();
    virtual void vr85();
    virtual void vr86();
    virtual void vr87();
    virtual void vr88();
    virtual void vr89();
    virtual void vr8a();
    virtual void vr8b();
    virtual void vr8c();
    virtual void vr8d();
    virtual void vr8e();
    virtual void vr8f();
    virtual void vr90();
    virtual void vr91();
    virtual void vr92();
    virtual void vr93();
    // src: reasoned name (slot 148, the top corner of the reference's bound box)
    virtual NiPoint3 GetBoundMax() const;

    bool IsFurniture() const;
    // src: symbol map (TESObjectREFR::GetModelBoundXYSize)
    float TESObjectREFR_GetModelBoundSize();

    uint8_t pad30[0xc0 - 0x30];
    NiPoint3 angle;             // c0
    uint8_t padcc[0xd0 - 0xcc];
    NiPoint3 location;          // d0
    uint8_t paddc[0xe0 - 0xdc];
    TESForm* pObjectReference;  // e0
    uint8_t pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;  // 100
};

class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetCurrentTarget();
    float GetReach() const;
    float GetEyeLevel() const;
};

// src: symbol map (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& pointer);

// src: reasoned name (looks a reference up by handle, adding a reference)
inline NiPointer<TESObjectREFR> GetRefFromHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    int GetTargValue() const;
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    uint8_t pad05[0x10 - 0x05];
};

class TESPackage : public TESForm
{
public:
    float GetPackageRadiusActorToRefTarget(Actor* apMobileObject, bool);

    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0x40 - 0x30];
    PackageTarget* pPackTarg;           // 40
    uint8_t pad48[0xc0 - 0x48];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x14071e7e0
float TESPackage::GetPackageRadiusActorToRefTarget(Actor* apMobileObject, bool)
{
    Actor* pActor = apMobileObject->cFormType == 0x41 ? apMobileObject : 0;
    NiPointer<TESObjectREFR> sptargref = GetRefFromHandle(apMobileObject->GetCurrentTarget());
    NiPointer<TESObjectREFR> spref = sptargref;
    int iRadius = 0;
    if (spref.m_pObject) {
        if (spref.m_pObject->IsFurniture()) {
            iRadius = 10;
        } else if (spref.m_pObject->pObjectReference->IsHeadingMarker() || spref.m_pObject->pObjectReference == pXMarker) {
            iRadius = 20;
        } else {
            TESPackage* pPackage = pActor->pExtraList->GetPackageExtra();
            if (PackData.cPackType == 0x1c && pPackage && pPackage->pPackTarg)
                iRadius = pPackage->pPackTarg->GetTargValue();
            else if (pPackTarg && ePROCEDURE_TYPE != 0x18)
                iRadius = pPackTarg->GetTargValue();
            if (!iRadius) {
                Actor* pTargActor = spref.m_pObject->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
                if (!pTargActor) {
                    iRadius = (int)spref.m_pObject->TESObjectREFR_GetModelBoundSize();
                    const int type = spref.m_pObject->pObjectReference->cFormType;
                    if (type != 0x1b && type != 0x1f && type != 0x24 && type != 0x25) {
                        float fReach = pActor->GetReach();
                        iRadius += (int)fReach;
                        float fHeight = pActor->GetEyeLevel() + pActor->location.z - fReach;
                        if (fHeight > spref.m_pObject->location.z) {
                            fHeight -= spref.m_pObject->location.z;
                            if (!(fHeight >= apMobileObject->GetBoundMax().z * 0.5f))
                                iRadius += (int)(apMobileObject->GetBoundMax().z * 0.5f);
                        }
                    }
                }
            }
        }
    }
    float fRadius;
    if (iRadius)
        fRadius = (float)iRadius;
    else
        fRadius = 100.0f;
    if (spref.m_pObject)
        spref.m_pObject->DecRefHandle();
    return fRadius;
}
}   // namespace ns_TESPackage_GetPackageRadiusActorToRefTarget

// @f4 0x14071ea00  shared/ai/Package.cpp:7918
namespace ns_TESPackage_GetPackageRadiusTargetToLocation {
class Actor;
struct TypedValueSource;

extern float fAIDistanceRadiusMinLocation_uValue_str;
uint32_t TESPackage_GetLocationRadius(TypedValueSource*);
void* TESPackage_GetPackageSecondLocation(void* subject);
void* PackageLocation_GetRunningPackageLocReference(void* value, void* arg);
bool TESObjectREFR_IsFurniture(void* value);
float TESObjectREFR_GetModelBoundSize(void* value);

class PackageLocation;
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    PackageLocation* pPackLoc;
    float GetPackageRadiusTargetToLocation(Actor* arg, bool flag);
};

float TESPackage::GetPackageRadiusTargetToLocation(Actor* apMobileObject, bool abSecondLoc)
{
    int value = TESPackage_GetLocationRadius((TypedValueSource*)this);
    if (value == 0) {
        void* current;
        if (abSecondLoc)
            current = TESPackage_GetPackageSecondLocation(this);
        else
            current = pPackLoc;

        if (current == 0)
            return fAIDistanceRadiusMinLocation_uValue_str;

        current = PackageLocation_GetRunningPackageLocReference(current, apMobileObject);
        if (current == 0)
            return fAIDistanceRadiusMinLocation_uValue_str;

        if (TESObjectREFR_IsFurniture(current)) {
            __m128i ten = _mm_cvtsi32_si128(10);
            return _mm_cvtss_f32(_mm_cvtepi32_ps(ten));
        }

        value = (int)TESObjectREFR_GetModelBoundSize(current);
    }

    if (value > 0)
        return (float)value;

    return fAIDistanceRadiusMinLocation_uValue_str;
}
}   // namespace ns_TESPackage_GetPackageRadiusTargetToLocation

// @f4 0x14071eac0  shared/ai/Package.cpp:9495
namespace ns_TESPackage_RebuildProcedureTypeIfNecessary {
struct TESPackage
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60, field68, field70, field78, field80, field88, field90, field98, fielda0, fielda8, fieldb0, fieldb8;
    int ePROCEDURE_TYPE;
};
extern void TESPackage_CalculateProcedureType(TESPackage* record, void* context);

// src: reasoned - invokes initialization when the cached state has the uninitialized sentinel.
void InitializeStateIfNeeded(TESPackage* record, void* apLinkedRef)
{
    if (record->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_NONE)
        TESPackage_CalculateProcedureType(record, apLinkedRef);
}
}   // namespace ns_TESPackage_RebuildProcedureTypeIfNecessary

// @f4 0x14071eae0  shared/ai/Package.cpp:5966
namespace ns_TESPackage_GetSecondLocationRadius {
void* TESPackage_GetPackageSecondLocation(void);
void PackageLocation_GetRadius(void*);

void TESPackage_GetSecondLocationRadius(void)
{
    void* result = TESPackage_GetPackageSecondLocation();
    if (result != 0)
    {
        PackageLocation_GetRadius(result);
    }
}
}   // namespace ns_TESPackage_GetSecondLocationRadius

// @f4 0x14071eb10  shared/ai/Package.cpp:9505
uint64_t TESPackage_FormMatchesPackageObjectType(uint64_t, uint32_t);
uint64_t BGSInventoryItem_SumStackCounts(uint64_t);

uint32_t GetObjectbyPackObjTypeFunctor_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = TESPackage_FormMatchesPackageObjectType(value2, value1);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value4;
        const uint64_t callResult2 = BGSInventoryItem_SumStackCounts(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = static_cast<uint32_t>(callResult2);
        return 0;
    }
    return 1;
}

// @f4 0x14071eb80  game/ai/AIProcess.h:1380
namespace ns_Package_lambda_e75f9ae4_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t Package_lambda_e75f9ae4_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_Package_lambda_e75f9ae4_operator_call

// @f4 0x14071ebb0  game/ai/AIProcess.h:1395
namespace ns_Package_lambda_5246dfff_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t Package_lambda_5246dfff_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_Package_lambda_5246dfff_operator_call

// @f4 0x14071ebd0  shared/tesforms/character/BGSBaseAlias.h:166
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
int Package_lambda_7c768cf6_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14071ec00  shared/tesforms/character/BGSBaseAlias.h:166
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
int Package_lambda_7c768cf6_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14071ec80  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* Package_lambda_9ca21981_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14071ec90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Package_lambda_9ca21981_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Package_lambda_9ca21981_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Package_lambda_9ca21981_operator_call

// @f4 0x14071ed10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Package_lambda_1659cfbd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Package_lambda_1659cfbd_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Package_lambda_1659cfbd_operator_call

// @f4 0x14071ed90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Package_lambda_978cb94d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Package_lambda_978cb94d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_Package_lambda_978cb94d_operator_call

// @f4 0x14071ee40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Package_lambda_71833390_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool Package_lambda_71833390_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Package_lambda_71833390_operator_call

// @f4 0x14071ee60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Package_lambda_71833390_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool Package_lambda_71833390_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_Package_lambda_71833390_helper_func_cdecl

// @f4 0x14071ee90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Package_lambda_ad61be8c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Package_lambda_ad61be8c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_Package_lambda_ad61be8c_operator_call

// @f4 0x14071eee0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Package_lambda_ad61be8c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14071efa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Package_lambda_a6d31c02_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool Package_lambda_a6d31c02_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_Package_lambda_a6d31c02_operator_call

// @f4 0x14071eff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Package_lambda_a6d31c02_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool Package_lambda_a6d31c02_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_Package_lambda_a6d31c02_helper_func_cdecl

// @f4 0x14071f070  game/ai/AIProcess.h:1441
namespace ns_Package_lambda_7aca7f65_operator_call {
// src: modding community (TESForm, formType at 0x1A)
struct TESForm
{
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t Package_lambda_7aca7f65_operator_call(const FormTypeFilter* filter, TESForm* const& arEquippedItem)
{
    if (arEquippedItem->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_Package_lambda_7aca7f65_operator_call

// @f4 0x14071f0b0  game/ai/AIProcess.h:1453
namespace ns_Package_lambda_a86ae0e6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int Package_lambda_a86ae0e6_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_Package_lambda_a86ae0e6_operator_call

// @f4 0x14071f0f0  game/ai/AIProcess.h:1441
namespace ns_Package_lambda_f61600cd_operator_call {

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

uint32_t Package_lambda_f61600cd_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_Package_lambda_f61600cd_operator_call

// @f4 0x14071f130  game/ai/custompackages/DialoguePackage.h:41
namespace ns_DialoguePackage_ctor {
// src: PC_PDB_2019 0x14071f130 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TESPackage
{
protected:
    TESPackage();
    virtual ~TESPackage();
    uint8_t pad08[0xc0];
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4
{
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4() : unk00(0) {}

    uint32_t unk00;   // 00
};

class DialoguePackage : public TESPackage
{
public:
    DialoguePackage();

    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d hTalkingActor;   // C8 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_1da9 hGenericSecondLoc;   // CC BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D0 hActor;   // D0 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    BSPointerHandle_Actor_BSUntypedPointerHandle_21__f75d_D4 hTargetActor;   // D4 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
    bool bActorHeadTrack;   // D8
    bool bCreatedPack;   // D9
    float fEventWaitTimer;   // DC
    float fListenTimer;   // E0
    bool bSceneGenerated;   // E4
};

DialoguePackage::DialoguePackage()
    : TESPackage(), hTalkingActor(), hGenericSecondLoc(), hActor(), hTargetActor(), bActorHeadTrack(true), bCreatedPack(false), fEventWaitTimer(0.0f), fListenTimer(0.0f)
{
}
}   // namespace ns_DialoguePackage_ctor

// @f4 0x14071f190  shared/ai/Package.cpp:121
namespace ns_PackageCreator_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char PackageCreator_vftable[];

uint64_t PackageCreator_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(PackageCreator_vftable);
    IFormFactory_RegisterFormFactory(0x52, self);
    return self;
}
}   // namespace ns_PackageCreator_ctor

// @f4 0x14071f1c0  shared/ai/Package.cpp:122
namespace ns_PackageCreator_dtor {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char PackageCreator_vftable[];

uint64_t PackageCreator_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(PackageCreator_vftable);
    IFormFactory_UnregisterFormFactory(0x52);
    return IFormFactory_dtor(self);
}
}   // namespace ns_PackageCreator_dtor

// @f4 0x14071f1f0
namespace ns_DialoguePackage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DialoguePackage_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialoguePackage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DialoguePackage_dtor(apArg1, apArg2);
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
}   // namespace ns_DialoguePackage_scalar_deleting_dtor

// @f4 0x14071f250
namespace ns_PackageCreator_scalar_deleting_dtor {
struct PackageCreator;

struct PackageCreator
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char PackageCreator_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* IFormFactory_dtor(void*);
void* IFormFactory_UnregisterFormFactory(unsigned char, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PackageCreator_scalar_deleting_dtor(PackageCreator* apArg1, int apArg2)
{
    apArg1->m0 = PackageCreator_vftable;
    IFormFactory_UnregisterFormFactory(0x52, apArg2);
    IFormFactory_dtor(apArg1);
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
}   // namespace ns_PackageCreator_scalar_deleting_dtor

// @f4 0x14071f2c0
namespace ns_TESPackage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESPackage_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESPackage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESPackage_dtor(apArg1, apArg2);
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
}   // namespace ns_TESPackage_scalar_deleting_dtor

// @f4 0x14071f330  shared/ai/Package.cpp:124
namespace ns_PackageCreator_Create {
class MemoryManager;
class TESPackage;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESPackage* TESPackage_ctor(void* storage);

class PackageCreator {
public:
    virtual ~PackageCreator();
    virtual TESPackage* Create();
};

// src: RTTI identifies PackageCreator and TESPackage. Create describes the guarded construction.
TESPackage* PackageCreator::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0xc8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return TESPackage_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_PackageCreator_Create

// @f4 0x14071f4c0  shared/ai/Package.cpp:126
namespace ns_PackageCreator_GetFormID {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t GetFormID();  // vtable slot 3
    virtual uint32_t GetObjectType();  // vtable slot 5
    virtual uint32_t GetObjectCategory();  // vtable slot 6
};

// Returns the constant 82 for this class.
uint32_t PackageCreator::GetFormID()
{
    return PACK_ID;
}
}   // namespace ns_PackageCreator_GetFormID

// @f4 0x14071f4d0  shared/ai/Package.cpp:125
namespace ns_PackageCreator_GetFormName {
class PackageCreator {
public:
    virtual const char* GetFormName() const;
};

// src: RTTI identifies the factory. The form factory interface defines the name accessor.
const char* PackageCreator::GetFormName() const
{
    return "Package";
}
}   // namespace ns_PackageCreator_GetFormName

// @f4 0x14071f4e0  shared/ai/Package.h:161
namespace ns_TESPackage_GetGuardWarnBehavior {
struct Record
{
    unsigned __int64 field00, field08, field10, field18;
    unsigned int flags;
};

// src: reasoned - returns the inverse of flag bit twenty-eight.
unsigned char IsFlagTwentyEightClear(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 28);
    return static_cast<unsigned char>(static_cast<unsigned char>(~bits) & 1ULL);
}
}   // namespace ns_TESPackage_GetGuardWarnBehavior

// @f4 0x14071f4f0  shared/ai/Package.cpp:128
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t GetFormID();  // vtable slot 3
    virtual uint32_t GetObjectType();  // vtable slot 5
    virtual uint32_t GetObjectCategory();  // vtable slot 6
};

// Returns the constant 5 for this class.
uint32_t PackageCreator::GetObjectCategory()
{
    return 5;
}

// @f4 0x14071f500  shared/ai/Package.cpp:129
namespace ns_PackageCreator_GetObjectName {
class PackageCreator {
public:
    virtual const char* GetObjectName() const;
};

// src: RTTI identifies the factory. The form factory interface defines the name accessor.
const char* PackageCreator::GetObjectName() const
{
    return "Package";
}
}   // namespace ns_PackageCreator_GetObjectName

// @f4 0x14071f510  shared/ai/Package.cpp:127
namespace ns_PackageCreator_GetObjectType {
// src: RTTI .?AVPackageCreator@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class PackageCreator {
public:
    virtual uint32_t GetFormID();  // vtable slot 3
    virtual uint32_t GetObjectType();  // vtable slot 5
    virtual uint32_t GetObjectCategory();  // vtable slot 6
};

// Returns the constant 47 for this class.
uint32_t PackageCreator::GetObjectType()
{
    return OBJECT_PACKAGE;
}
}   // namespace ns_PackageCreator_GetObjectType

// @f4 0x14071f520  shared/ai/Package.h:277
namespace ns_TESPackage_GetPackageConditions {
class TESCondition;
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    uint64_t pIdleCollection;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    void* GetPackageConditions();
};

void* TESPackage::GetPackageConditions() {
    return &unk60;
}
}   // namespace ns_TESPackage_GetPackageConditions

// @f4 0x14071f530  shared/ai/Package.h:272
namespace ns_TESPackage_GetPackageLocation {
class PackageLocation;
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    PackageLocation* pPackLoc;
    PackageLocation* GetPackageLocation();
};

PackageLocation* TESPackage::GetPackageLocation() {
    return pPackLoc;
}
}   // namespace ns_TESPackage_GetPackageLocation

// @f4 0x14071f540  shared/ai/Package.h:275
namespace ns_TESPackage_GetPackageTarget {
class PackageTarget;
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    PackageTarget* pPackTarg;
    PackageTarget* GetPackageTarget();
};

PackageTarget* TESPackage::GetPackageTarget() {
    return pPackTarg;
}
}   // namespace ns_TESPackage_GetPackageTarget

// @f4 0x14071f550  shared/ai/Package.h:489
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    unsigned char padc0;
    unsigned char padc1;
    unsigned char padc2;
    unsigned char padc3;
    unsigned int unkc4;
};

unsigned int TESPackage_GetRefCount(C* self)
{
    return self->unkc4;
}

// @f4 0x14071f560  shared/ai/PackageSchedule.h:120
namespace ns_PackageSchedule_GetStartDate {
struct PackageSchedule {
    uint16_t unk00;
    uint8_t PSData_cDate;
    unsigned int GetStartDate();
};

unsigned int PackageSchedule::GetStartDate() {
    return PSData_cDate;
}
}   // namespace ns_PackageSchedule_GetStartDate

// @f4 0x14071f570  shared/ai/PackageSchedule.h:113
namespace ns_PackageSchedule_GetStartDayOfWeek {
struct PackageSchedule {
    uint8_t PSData_eMonth;
    int8_t PSData_eDayOfWeek;
    int GetStartDayOfWeek();
};

int PackageSchedule::GetStartDayOfWeek() {
    return PSData_eDayOfWeek;
}
}   // namespace ns_PackageSchedule_GetStartDayOfWeek

// @f4 0x14071f580  shared/ai/PackageSchedule.h:106
// src: reasoned name: reads a signed byte and widens it to int.
int ReadSignedByte(const signed char *value) { return *value; }

// @f4 0x14071f590  shared/ai/Package.h:522
namespace ns_TESPackage_GetUsePrefSpeed {
struct TESPackage
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int PackData_iPackFlags;
    unsigned char GetUsePrefSpeed() const;
};
unsigned char TESPackage::GetUsePrefSpeed() const
{
    unsigned char bits = static_cast<unsigned char>(PackData_iPackFlags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESPackage_GetUsePrefSpeed

// @f4 0x14071f5a0  shared/ai/Package.h:527
namespace ns_TESPackage_GetWearSleepOutfit {
struct TESPackage
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int PackData_iPackFlags;
    unsigned char GetWearSleepOutfit() const;
};
unsigned char TESPackage::GetWearSleepOutfit() const
{
    unsigned char bits = static_cast<unsigned char>(PackData_iPackFlags >> 29);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESPackage_GetWearSleepOutfit

// @f4 0x14071f5b0  shared/ai/Package.h:207
namespace ns_TESPackage_GuardGetTargetIsLinkedRef {
struct TESPackage
{
	char pad00[0x2a];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool GuardGetTargetIsLinkedRef() const;
};

bool TESPackage::GuardGetTargetIsLinkedRef() const
{
	return ucField;
}
}   // namespace ns_TESPackage_GuardGetTargetIsLinkedRef

// @f4 0x14071f5c0  game/ai/Actor.h:1169
// Reasoned: bit 3 of the flags at 0x43c.
struct Actor_IsMountDismount_Object
{
    bool Actor_IsMountDismount() const;
    bool IsBit() const { return bit3 ? true : false; }

    uint8_t  unk00[0x43c];
    uint32_t unkLow : 3; // 0x43c
    uint32_t bit3 : 1;
    uint32_t unkHigh : 28;
};

bool Actor_IsMountDismount_Object::Actor_IsMountDismount() const
{
    return IsBit();
}

// @f4 0x14071f5d0  shared/ai/Package.h:493
namespace ns_TESPackage_IsPackageOwner {
class TESPackage;

bool TESPackage_IsPackageOwner(const TESPackage*)
{
    return true;
}
}   // namespace ns_TESPackage_IsPackageOwner

// @f4 0x14071f5e0  shared/ai/PackageLocation.h:159
namespace ns_PackageLocation_IsRadiusNonZero {
// PackageLocation_IsRadiusNonZero: whether the 32-bit value at +0x0C is not zero.
// src: reasoned (name unknown)
struct PackageLocation {
    uint64_t unk00;  // 00
    uint32_t unk08;  // 08
    uint32_t iRad;  // 0C

    bool PackageLocation_IsRadiusNonZero();
};

bool PackageLocation::PackageLocation_IsRadiusNonZero()
{
    return iRad != 0;
}
}   // namespace ns_PackageLocation_IsRadiusNonZero

// @f4 0x14071f5f0  shared/ai/Package.h:167
namespace ns_TESPackage_QIgnoreCombat {
struct TESPackage
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int PackData_iPackFlags;
    unsigned char QIgnoreCombat() const;
};
unsigned char TESPackage::QIgnoreCombat() const
{
    unsigned char bits = static_cast<unsigned char>(PackData_iPackFlags >> 20);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESPackage_QIgnoreCombat

// @f4 0x14071f600  shared/ai/Package.h:278
namespace ns_TESPackage_QPackageConditionsConst {
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    uint64_t pIdleCollection;
    uint64_t unk50;
    uint64_t unk58;
    uint8_t unk60;
    void* QPackageConditionsConst();
};

void* TESPackage::QPackageConditionsConst() {
    return &unk60;
}
}   // namespace ns_TESPackage_QPackageConditionsConst

// @f4 0x14071f610  shared/ai/PackageLocation.h:136
namespace ns_PackageLocation_QRefCollectionIndex {
// Stand-in for the object whose 32-bit field at 0x10 is read.
struct PackageLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t uiRefCollectionIndex;
    uint32_t QRefCollectionIndex();
};

uint32_t PackageLocation::QRefCollectionIndex()
{
    return uiRefCollectionIndex;
}
}   // namespace ns_PackageLocation_QRefCollectionIndex

// @f4 0x14071f620  shared/ai/PackageSchedule.h:127
namespace ns_PackageSchedule_QStartHour {
struct PackageSchedule {
    uint16_t unk00;
    uint8_t PSData_cDate;
    uint8_t PSData_cHour;
    unsigned int QStartHour();
};

unsigned int PackageSchedule::QStartHour() {
    return PSData_cHour;
}
}   // namespace ns_PackageSchedule_QStartHour

// @f4 0x14071f630  shared/ai/Package.h:216
namespace ns_TESPackage_SandboxGetLocationIsLinkedRef {
struct TESPackage
{
	char pad00[0x2a];
	unsigned char ucLow : 6;
	unsigned char ucField : 1;
    bool SandboxGetLocationIsLinkedRef() const;
};

bool TESPackage::SandboxGetLocationIsLinkedRef() const
{
	return ucField;
}
}   // namespace ns_TESPackage_SandboxGetLocationIsLinkedRef

// @f4 0x14071f640  shared/ai/Package.h:227
namespace ns_TESPackage_SandboxSetAllowConversation {
struct TESPackage;

struct TESPackage
{
	char pad00[0x2a];
	unsigned short PackData_iPackageSpecificFlags;
    void SandboxSetAllowConversation(bool auiArg1);
};

void TESPackage::SandboxSetAllowConversation(bool abVal)
{
	if ((unsigned char)abVal)
	{
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags & 0xfffb;
	return;
	}
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags | 4;
}
}   // namespace ns_TESPackage_SandboxSetAllowConversation

// @f4 0x14071f660  shared/ai/Package.h:225
namespace ns_TESPackage_SandboxSetAllowEating {
struct TESPackage;

struct TESPackage
{
	char pad00[0x2a];
	unsigned short PackData_iPackageSpecificFlags;
    void SandboxSetAllowEating(bool auiArg1);
};

void TESPackage::SandboxSetAllowEating(bool abVal)
{
	if ((unsigned char)abVal)
	{
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags & 0xfffe;
	return;
	}
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags | 1;
}
}   // namespace ns_TESPackage_SandboxSetAllowEating

// @f4 0x14071f680  shared/ai/Package.h:229
namespace ns_TESPackage_SandboxSetAllowFurniture {
struct TESPackage;

struct TESPackage
{
	char pad00[0x2a];
	unsigned short PackData_iPackageSpecificFlags;
    void SandboxSetAllowFurniture(bool auiArg1);
};

void TESPackage::SandboxSetAllowFurniture(bool abVal)
{
	if ((unsigned char)abVal)
	{
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags & 0xffef;
	return;
	}
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags | 0x10;
}
}   // namespace ns_TESPackage_SandboxSetAllowFurniture

// @f4 0x14071f6a0  shared/ai/Package.h:228
namespace ns_TESPackage_SandboxSetAllowIdleMarkers {
struct TESPackage;

struct TESPackage
{
	char pad00[0x2a];
	unsigned short PackData_iPackageSpecificFlags;
    void SandboxSetAllowIdleMarkers(bool auiArg1);
};

void TESPackage::SandboxSetAllowIdleMarkers(bool abVal)
{
	if ((unsigned char)abVal)
	{
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags & 0xfff7;
	return;
	}
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags | 8;
}
}   // namespace ns_TESPackage_SandboxSetAllowIdleMarkers

// @f4 0x14071f6c0  shared/ai/Package.h:226
namespace ns_TESPackage_SandboxSetAllowSleeping {
struct TESPackage;

struct TESPackage
{
	char pad00[0x2a];
	unsigned short PackData_iPackageSpecificFlags;
    void SandboxSetAllowSleeping(bool auiArg1);
};

void TESPackage::SandboxSetAllowSleeping(bool abVal)
{
	if ((unsigned char)abVal)
	{
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags & 0xfffd;
	return;
	}
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags | 2;
}
}   // namespace ns_TESPackage_SandboxSetAllowSleeping

// @f4 0x14071f6e0  shared/ai/Package.h:230
namespace ns_TESPackage_SandboxSetAllowWandering {
struct TESPackage;

struct TESPackage
{
	char pad00[0x2a];
	unsigned short PackData_iPackageSpecificFlags;
    void SandboxSetAllowWandering(bool auiArg1);
};

void TESPackage::SandboxSetAllowWandering(bool abVal)
{
	if ((unsigned char)abVal)
	{
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags & 0xffdf;
	return;
	}
	PackData_iPackageSpecificFlags = PackData_iPackageSpecificFlags | 0x20;
}
}   // namespace ns_TESPackage_SandboxSetAllowWandering

// @f4 0x14071f700  shared/ai/Package.h:224
namespace ns_TESPackage_SandboxSetLocationIsLinkedRef {
// TESPackage_SandboxSetLocationIsLinkedRef: sets or clears flag 0x40 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28
    uint16_t PackData_iPackageSpecificFlags;  // 2A

    void TESPackage_SandboxSetLocationIsLinkedRef(bool a_set);
};

void TESPackage::TESPackage_SandboxSetLocationIsLinkedRef(bool abVal)
{
    if (abVal) {
        PackData_iPackageSpecificFlags |= 0x40;
    } else {
        PackData_iPackageSpecificFlags &= ~0x40;
    }
}
}   // namespace ns_TESPackage_SandboxSetLocationIsLinkedRef

// @f4 0x14071f720  shared/ai/Package.h:153
namespace ns_TESPackage_SetAllowFalls {
// TESPackage_SetAllowFalls: sets or clears flag 0x80000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetAllowFalls(bool a_set);
};

void TESPackage::TESPackage_SetAllowFalls(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x80000;
    } else {
        PackData_iPackFlags &= ~0x80000u;
    }
}
}   // namespace ns_TESPackage_SetAllowFalls

// @f4 0x14071f740  shared/ai/Package.h:128
namespace ns_TESPackage_SetAllowsSwim {
// TESPackage_SetAllowsSwim: sets or clears flag 0x40000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetAllowsSwim(bool a_set);
};

void TESPackage::TESPackage_SetAllowsSwim(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x40000;
    } else {
        PackData_iPackFlags &= ~0x40000u;
    }
}
}   // namespace ns_TESPackage_SetAllowsSwim

// @f4 0x14071f760  shared/ai/Package.h:127
namespace ns_TESPackage_SetAlwaysSneak {
// TESPackage_SetAlwaysSneak: sets or clears flag 0x20000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetAlwaysSneak(bool a_set);
};

void TESPackage::TESPackage_SetAlwaysSneak(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x20000;
    } else {
        PackData_iPackFlags &= ~0x20000u;
    }
}
}   // namespace ns_TESPackage_SetAlwaysSneak

// @f4 0x14071f780  shared/ai/Package.h:129
namespace ns_TESPackage_SetCombatAlert {
struct TESPackage
{
    uint8_t unknown000[0x20];
    uint32_t PackData_iPackFlags;
    void SetCombatAlert(bool enabled);
};

void TESPackage::SetCombatAlert(bool abVal)
{
    if (!abVal)
        PackData_iPackFlags |= 0x8000000;
    else
        PackData_iPackFlags &= 0xf7ffffff;
}
}   // namespace ns_TESPackage_SetCombatAlert

// @f4 0x14071f7a0  shared/ai/Package.h:312
namespace ns_TESPackage_SetCombatStyle {
class TESCombatStyle;
struct TESPackage {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t pPackData;
    uint64_t pPackLoc;
    uint64_t pPackTarg;
    uint64_t pIdleCollection;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t packConditions;
    void* pCombatStyle;
    void SetCombatStyle(TESCombatStyle* value);
};

void TESPackage::SetCombatStyle(TESCombatStyle* apStyle) {
    pCombatStyle = apStyle;
}
}   // namespace ns_TESPackage_SetCombatStyle

// @f4 0x14071f7b0  shared/ai/Package.h:159
namespace ns_TESPackage_SetContinueDuringCombat {
// TESPackage_SetContinueDuringCombat: sets or clears flag 0x4000000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetContinueDuringCombat(bool a_set);
};

void TESPackage::TESPackage_SetContinueDuringCombat(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x4000000;
    } else {
        PackData_iPackFlags &= ~0x4000000u;
    }
}
}   // namespace ns_TESPackage_SetContinueDuringCombat

// @f4 0x14071f7d0  shared/ai/Package.h:147
namespace ns_TESPackage_SetDefensive {
// TESPackage_SetDefensive: sets or clears flag 0x400000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetDefensive(bool a_set);
};

void TESPackage::TESPackage_SetDefensive(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x400000;
    } else {
        PackData_iPackFlags &= ~0x400000u;
    }
}
}   // namespace ns_TESPackage_SetDefensive

// @f4 0x14071f7f0  shared/ai/Package.h:130
namespace ns_TESPackage_SetDrawWeaponFlag {
// TESPackage_SetDrawWeaponFlag: sets or clears flag 0x800000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetDrawWeaponFlag(bool a_set);
};

void TESPackage::TESPackage_SetDrawWeaponFlag(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x800000;
    } else {
        PackData_iPackFlags &= ~0x800000u;
    }
}
}   // namespace ns_TESPackage_SetDrawWeaponFlag

// @f4 0x14071f810  shared/ai/Package.h:181
namespace ns_TESPackage_SetFOEnableAggroRadiusBehavior {
// TESPackage_SetFOEnableAggroRadiusBehavior: sets or clears flag 0x40 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableAggroRadiusBehavior(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableAggroRadiusBehavior(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x40;
    } else {
        PackData_iFOBehaviorFlags &= ~0x40;
    }
}
}   // namespace ns_TESPackage_SetFOEnableAggroRadiusBehavior

// @f4 0x14071f830  shared/ai/Package.h:183
namespace ns_TESPackage_SetFOEnableAvoidRadiationBehavior {
// TESPackage_SetFOEnableAvoidRadiationBehavior: sets or clears flag 0x100 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableAvoidRadiationBehavior(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableAvoidRadiationBehavior(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x100;
    } else {
        PackData_iFOBehaviorFlags &= ~0x100;
    }
}
}   // namespace ns_TESPackage_SetFOEnableAvoidRadiationBehavior

// @f4 0x14071f850  shared/ai/Package.h:180
namespace ns_TESPackage_SetFOEnableFriendlyFireComments {
// TESPackage_SetFOEnableFriendlyFireComments: sets or clears flag 0x20 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableFriendlyFireComments(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableFriendlyFireComments(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x20;
    } else {
        PackData_iFOBehaviorFlags &= ~0x20;
    }
}
}   // namespace ns_TESPackage_SetFOEnableFriendlyFireComments

// @f4 0x14071f870  shared/ai/Package.h:178
namespace ns_TESPackage_SetFOEnableGreetCorpseBehavior {
// TESPackage_SetFOEnableGreetCorpseBehavior: sets or clears flag 0x8 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableGreetCorpseBehavior(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableGreetCorpseBehavior(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x8;
    } else {
        PackData_iFOBehaviorFlags &= ~0x8;
    }
}
}   // namespace ns_TESPackage_SetFOEnableGreetCorpseBehavior

// @f4 0x14071f890  shared/ai/Package.h:175
void TESPackage_SetFOEnableHellosToPlayer(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}

// @f4 0x14071f8b0  shared/ai/Package.h:182
namespace ns_TESPackage_SetFOEnableIdleChatterBehavior {
// TESPackage_SetFOEnableIdleChatterBehavior: sets or clears flag 0x80 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableIdleChatterBehavior(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableIdleChatterBehavior(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x80;
    } else {
        PackData_iFOBehaviorFlags &= ~0x80;
    }
}
}   // namespace ns_TESPackage_SetFOEnableIdleChatterBehavior

// @f4 0x14071f8d0  shared/ai/Package.h:185
struct Obj_TESPackage_SetFOEnableIdleChatterOffforScene {
    char pad[0x28];
    uint16_t flags;
};

void TESPackage_SetFOEnableIdleChatterOffforScene(Obj_TESPackage_SetFOEnableIdleChatterOffforScene* self, bool set) {
    if (set)
        self->flags |= 0x400;
    else
        self->flags &= ~0x400;
}

// @f4 0x14071f8f0  shared/ai/Package.h:177
namespace ns_TESPackage_SetFOEnableObserveCombatBehavior {
// TESPackage_SetFOEnableObserveCombatBehavior: sets or clears flag 0x4 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableObserveCombatBehavior(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableObserveCombatBehavior(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x4;
    } else {
        PackData_iFOBehaviorFlags &= ~0x4;
    }
}
}   // namespace ns_TESPackage_SetFOEnableObserveCombatBehavior

// @f4 0x14071f910  shared/ai/Package.h:176
namespace ns_TESPackage_SetFOEnableRandomConversations {
// TESPackage_SetFOEnableRandomConversations: sets or clears flag 0x2 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableRandomConversations(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableRandomConversations(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x2;
    } else {
        PackData_iFOBehaviorFlags &= ~0x2;
    }
}
}   // namespace ns_TESPackage_SetFOEnableRandomConversations

// @f4 0x14071f930  shared/ai/Package.h:179
namespace ns_TESPackage_SetFOEnableReactionToPlayerActions {
// TESPackage_SetFOEnableReactionToPlayerActions: sets or clears flag 0x10 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableReactionToPlayerActions(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableReactionToPlayerActions(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x10;
    } else {
        PackData_iFOBehaviorFlags &= ~0x10;
    }
}
}   // namespace ns_TESPackage_SetFOEnableReactionToPlayerActions

// @f4 0x14071f950  shared/ai/Package.h:184
namespace ns_TESPackage_SetFOEnableWorldInteractions {
// TESPackage_SetFOEnableWorldInteractions: sets or clears flag 0x200 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28

    void TESPackage_SetFOEnableWorldInteractions(bool a_set);
};

void TESPackage::TESPackage_SetFOEnableWorldInteractions(bool abVal)
{
    if (abVal) {
        PackData_iFOBehaviorFlags |= 0x200;
    } else {
        PackData_iFOBehaviorFlags &= ~0x200;
    }
}
}   // namespace ns_TESPackage_SetFOEnableWorldInteractions

// @f4 0x14071f970  shared/ai/Package.h:131
namespace ns_TESPackage_SetForceUnequipWeapon {
// TESPackage_SetForceUnequipWeapon: sets or clears flag 0x200000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetForceUnequipWeapon(bool a_set);
};

void TESPackage::TESPackage_SetForceUnequipWeapon(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x200000;
    } else {
        PackData_iPackFlags &= ~0x200000u;
    }
}
}   // namespace ns_TESPackage_SetForceUnequipWeapon

// @f4 0x14071f990  shared/ai/Package.h:162
namespace ns_TESPackage_SetGuardWarnBehavior {
struct TESPackage
{
    uint8_t unknown000[0x20];
    uint32_t PackData_iPackFlags;
    void SetGuardWarnBehavior(bool enabled);
};

void TESPackage::SetGuardWarnBehavior(bool abVal)
{
    if (!abVal)
        PackData_iPackFlags |= 0x10000000;
    else
        PackData_iPackFlags &= 0xefffffff;
}
}   // namespace ns_TESPackage_SetGuardWarnBehavior

// @f4 0x14071f9b0  shared/ai/Package.h:168
namespace ns_TESPackage_SetIgnoreCombat {
// TESPackage_SetIgnoreCombat: sets or clears flag 0x100000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetIgnoreCombat(bool a_set);
};

void TESPackage::TESPackage_SetIgnoreCombat(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x100000;
    } else {
        PackData_iPackFlags &= ~0x100000u;
    }
}
}   // namespace ns_TESPackage_SetIgnoreCombat

// @f4 0x14071f9d0  shared/ai/PackageEventAction.h:67
namespace ns_PackageEventAction_SetType {
// Stand-in for the object whose 32-bit field at 0x8 is written.
struct PackageEventAction {
    uint64_t pIdle;
    uint32_t eType;
    void SetType(uint32_t value);
};

void PackageEventAction::SetType(uint32_t aeType)
{
    eType = aeType;
}
}   // namespace ns_PackageEventAction_SetType

// @f4 0x14071f9e0  shared/ai/Package.h:126
namespace ns_TESPackage_SetUseMaxSpeed {
struct TESPackage
{
    void TESPackage_SetUseMaxSpeed(bool set);

    uint8_t  unk00[0x20];
    uint32_t PackData_iPackFlags; // 0x20
};

// Sets or clears flag 0x2000.
void TESPackage::TESPackage_SetUseMaxSpeed(bool abVal)
{
    if (abVal)
    {
        PackData_iPackFlags |= 0x2000;
    }
    else
    {
        PackData_iPackFlags &= ~0x2000u;
    }
}
}   // namespace ns_TESPackage_SetUseMaxSpeed

// @f4 0x14071fa00  shared/ai/Package.h:132
namespace ns_TESPackage_SetWearSleepOutfit {
// TESPackage_SetWearSleepOutfit: sets or clears flag 0x20000000 of the flags at +0x20.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t PackData_iPackFlags;  // 20

    void TESPackage_SetWearSleepOutfit(bool a_set);
};

void TESPackage::TESPackage_SetWearSleepOutfit(bool abVal)
{
    if (abVal) {
        PackData_iPackFlags |= 0x20000000;
    } else {
        PackData_iPackFlags &= ~0x20000000u;
    }
}
}   // namespace ns_TESPackage_SetWearSleepOutfit

// @f4 0x142a626d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Package {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Package();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Package() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Package);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Package

// @f4 0x142a62700  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Package()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a62710  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package

// @f4 0x142a62720  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package

// @f4 0x142a62730  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package

// @f4 0x142a62740  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package

// @f4 0x142a62750  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Package();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Package()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Package);
}

// @f4 0x142a62760  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Package {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Package();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Package()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Package);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Package

// @f4 0x142a62770  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package

// @f4 0x142a62790  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package

// @f4 0x142a627b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package

// @f4 0x142a627d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package

// @f4 0x142a627f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package

// @f4 0x142a62810  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package

// @f4 0x142a62830  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package

// @f4 0x142a62850  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package

// @f4 0x142a62870  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package

// @f4 0x142a62890  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package

// @f4 0x142a628b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package

// @f4 0x142a628d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package

// @f4 0x142a628f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package

// @f4 0x142a62910  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Package {
extern float DEG_1_Package;
extern float DEG_15_Package;

// Derives one global setting from another at startup.
void init_DEG_15_Package()
{
    DEG_15_Package = DEG_1_Package * 15.0f;
}
}   // namespace ns_init_DEG_15_Package

// @f4 0x142a62930  bscore/bscoremath.h:44
extern float DEG_TO_RAD_Package;
extern float DEG_1_Package;

void init_DEG_1_Package()
{
    DEG_1_Package = DEG_TO_RAD_Package;
}

// @f4 0x142a62950  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Package[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Package()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Package, 0);
}

// @f4 0x142a62960  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_Package {
extern float fHk2BSScaleSC_Package;
extern float fBS2HkScaleSC_Package;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_Package()
{
    fBS2HkScaleSC_Package = 1.0f / fHk2BSScaleSC_Package;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_Package

// @f4 0x142a62980  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Package {
extern float DEG_15_Package;
extern float fMaxAngleToConsiderForwardC_Package;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_Package()
{
    fMaxAngleToConsiderForwardC_Package = DEG_15_Package;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_Package

// @f4 0x142a629a0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Package {
extern float DEG_15_Package;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_Package;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Package()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_Package = DEG_15_Package;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_Package

// @f4 0x142a629c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_Package {
extern float DEG_1_Package;
extern float fSmallAngleS_Package;

void init_Movement_Constants_fSmallAngleS_Package()
{
    fSmallAngleS_Package = DEG_1_Package;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Package

// @f4 0x142a629e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Package {
extern float DEG_1_Package;
extern float fSmallAngleSpeedS_Package;

void init_Movement_Constants_fSmallAngleSpeedS_Package()
{
    fSmallAngleSpeedS_Package = DEG_1_Package;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Package

// @f4 0x142a62cb0  shared/ai/Package.cpp:135
namespace ns_init_sPackageFactory {
extern unsigned char sPackageFactory[];
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sPackageFactory();

void init_sPackageFactory()
{
    IFormFactory_RegisterFormFactory(0x52, sPackageFactory);
    atexit_atonexit(atexit_sPackageFactory);
}
}   // namespace ns_init_sPackageFactory

// @f4 0x142a62ce0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_Package {
extern float fBS2HkScaleSC_Package;
extern float vBS2HkScaleSC_Package;
extern float vBS2HkScaleSC_m128_f32_1_Package;
extern float vBS2HkScaleSC_m128_f32_2_Package;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Package()
{
    vBS2HkScaleSC_Package = fBS2HkScaleSC_Package;
    vBS2HkScaleSC_m128_f32_1_Package = fBS2HkScaleSC_Package;
    vBS2HkScaleSC_m128_f32_2_Package = fBS2HkScaleSC_Package;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Package

// @f4 0x142a62d10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_Package {
extern float fHk2BSScaleSC_Package;
extern float vHk2BSScaleSC_Package;
extern float vHk2BSScaleSC_m128_f32_1_Package;
extern float vHk2BSScaleSC_m128_f32_2_Package;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_Package()
{
    vHk2BSScaleSC_Package = fHk2BSScaleSC_Package;
    vHk2BSScaleSC_m128_f32_1_Package = fHk2BSScaleSC_Package;
    vHk2BSScaleSC_m128_f32_2_Package = fHk2BSScaleSC_Package;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Package

// @f4 0x142bbc7b0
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

// @f4 0x142bbc810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Package

// @f4 0x142bbc820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Package

// @f4 0x142bbc830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Package

// @f4 0x142bbc840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Package

// @f4 0x142bbc850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Package {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Package()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Package

// @f4 0x142bbc860
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_Package()
{
}

// @f4 0x142bbc870
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_Package

// @f4 0x142bbc880
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureHoldPositionParamTypes_Package

// @f4 0x142bbc890
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_Package

// @f4 0x142bbc8a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureHoldPositionExecState_Package

// @f4 0x142bbc8b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_Package

// @f4 0x142bbc8c0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_Package

// @f4 0x142bbc8d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_Package

// @f4 0x142bbc8e0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_Package

// @f4 0x142bbc8f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_Package

// @f4 0x142bbc900
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_Package

// @f4 0x142bbc910
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_Package

// @f4 0x142bbc920
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_Package

// @f4 0x142bbc930
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_Package

// @f4 0x142bbcb00
namespace ns_atexit_sPackageFactory {
extern unsigned char PackageCreator_vftable[];
extern void* sPackageFactory;
void IFormFactory_dtor(void*);
void IFormFactory_UnregisterFormFactory(unsigned char);

void atexit_sPackageFactory()
{
    sPackageFactory = PackageCreator_vftable;
    IFormFactory_UnregisterFormFactory(0x52);
    IFormFactory_dtor(&sPackageFactory);
}
}   // namespace ns_atexit_sPackageFactory
