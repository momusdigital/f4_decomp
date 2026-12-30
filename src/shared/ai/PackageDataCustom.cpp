// Functions of shared/ai/PackageDataCustom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include <new>
#include <string.h>
#include "shared/BGSPackageDataList.h"
#include "shared/Form.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeItem.h"
#include "shared/InternedString.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/RefCountedBlock.h"
#include "shared/TESPackageData.h"
#include "TESForm.h"
#include "shared/IBSTCreator.h"
#include "shared/IAIWorldLocation.h"
#include "types/PACKAGE_DATA.h"
#include "types/BGSPackageDataNameMap.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/TESPackage.h"
#include "types/TESCustomPackageData.h"
#include "enums/BSContainer.h"

// @f4 0x14071fe20  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* PackageDataCustom_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14071fe40  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PackageDataCustom_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PackageDataCustom_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14071fe80  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* PackageDataCustom_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14071fe90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageDataCustom_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageDataCustom_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageDataCustom_lambda_3917b636_operator_call

// @f4 0x14071fee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataCustom_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageDataCustom_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PackageDataCustom_lambda_4b841932_operator_call

// @f4 0x14071ff40  game/ai/AIProcess.h:1380
namespace ns_PackageDataCustom_lambda_dc787cb0_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t PackageDataCustom_lambda_dc787cb0_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_PackageDataCustom_lambda_dc787cb0_operator_call

// @f4 0x14071ff70  game/ai/AIProcess.h:1395
namespace ns_PackageDataCustom_lambda_2228d060_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t PackageDataCustom_lambda_2228d060_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_PackageDataCustom_lambda_2228d060_operator_call

// @f4 0x14071fff0  shared/ai/PackageDataCustom.cpp:373
namespace ns_TESCustomPackageData_ctor_TESFile {
class TESFile;
class TESPackage;

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// The form type being loaded, per thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's current form type and remembers the previous one.  src: reasoned name
struct FormTypeScope {
    FormTypeScope(uint32_t auiFormType) : uiSaved(etMemContextS) { etMemContextS = auiFormType; }
    void Restore() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);               // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* apBase);                             // BSTArrayBase::BSTArrayBase

// src: modding community
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    // The inlined constructor.
    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019
class BGSPackageDataNameMap {
public:
    // src: PC_PDB_2019
    struct NameMapData {
        const char* pName;
        uint8_t uiUID;
    };

    // The inlined constructor, on allocated memory.
    BGSPackageDataNameMap* Construct()
    {
        uiRefCount = 0;
        NameMapDataArray.Initialize();
        return this;
    }
    void Load(TESFile* apFile);

    uint32_t uiRefCount;
    BSTArray<NameMapData> NameMapDataArray;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: modding community
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPointer);

    T* pPointer;
};

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    BGSPackageDataList* BGSPackageDataList_ctor();                               // constructor
    void Load(TESFile* apFile, uint32_t auiCount);

    void* pData[3];
};

// src: PC_PDB_2019
struct PACK_CUSTOM_DATA {
    uint32_t iPackageDataCount;
    uint32_t iTemplateParentFormID;
    uint32_t iVersion;
};

IProcedureTreeItem* LoadProcedureTreeItem(TESFile* apFile);

// src: PC_PDB_2019
class TESPackageData {
public:
    virtual void InitItem(TESForm* apOwner);
};

// src: PC_PDB_2019
class TESCustomPackageData : public TESPackageData {
public:
    TESCustomPackageData(TESFile* apFile, PACK_CUSTOM_DATA aCustomData);
    virtual void InitItem(TESForm* apOwner);

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x14071fff0
TESCustomPackageData::TESCustomPackageData(TESFile* apFile, PACK_CUSTOM_DATA aCustomData)
{
    Data.BGSPackageDataList_ctor();
    pProcedureTree = 0;
    spNameMap.pPointer = 0;
    pTemplateParent = 0;
    bAlwaysRecheckConditions = false;

    FormTypeScope scope(0x70);
    iVersion = (uint16_t)aCustomData.iVersion;
    Data.Load(apFile, aCustomData.iPackageDataCount);
    pTemplateParent = (TESPackage*)(uintptr_t)aCustomData.iTemplateParentFormID;
    if (!aCustomData.iTemplateParentFormID) {
        pProcedureTree = LoadProcedureTreeItem(apFile);
        void* pMemory = GetMemoryManager().Allocate(sizeof(BGSPackageDataNameMap), 0, false);
        spNameMap = pMemory ? ((BGSPackageDataNameMap*)pMemory)->Construct() : 0;
        spNameMap.pPointer->Load(apFile);
    }
    scope.Restore();
}
}   // namespace ns_TESCustomPackageData_ctor_TESFile

// @f4 0x140720130  shared/ai/PackageDataCustom.cpp:406
namespace ns_TESCustomPackageData_dtor {
struct TESCustomPackageData;
class IProcedureTreeItem;
struct BGSPackageDataNameMap;

struct BGSPackageDataList
{
	char data[0x18];
};

struct TESCustomPackageData
{
	void** pVtable;
	BGSPackageDataList Data;
	IProcedureTreeItem* pProcedureTree;
	BGSPackageDataNameMap* spNameMap;
	unsigned __int64 pTemplateParent;
};

class IProcedureTreeItem
{

public:
	virtual void V0(unsigned int);
};

struct BGSPackageDataNameMap
{
	volatile long u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* TESCustomPackageData_vftable[];
extern void* TESPackageData_vftable[];
void BGSPackageDataNameMap_dtor(BGSPackageDataNameMap*);
void MemoryManager_UpdateInitState(void*, void*);
void BGSPackageDataList_dtor(void*);

void TESCustomPackageData_dtor(TESCustomPackageData* apThis)
{
	apThis->pVtable = TESCustomPackageData_vftable;
	if (!apThis->pTemplateParent)
	{
	IProcedureTreeItem* p202 = apThis->pProcedureTree;
	if (p202)
	{
	p202->V0(1);
	}
	}
	BGSPackageDataNameMap* p282 = apThis->spNameMap;
	if (p282)
	{
	if (!_InterlockedDecrement(&p282->u0))
	{
	BGSPackageDataNameMap_dtor(p282);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p282, false);
	}
	}
	BGSPackageDataList_dtor(&apThis->Data);
	apThis->pVtable = TESPackageData_vftable;
}
}   // namespace ns_TESCustomPackageData_dtor

// @f4 0x1407203c0  shared/ai/PackageDataCustom.cpp:436
namespace ns_TESCustomPackageData_InitItem {
class TESFile;
class TESCustomPackageData;
class IProcedureTreeVisitor;


// src: PC_PDB_2019
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    // src: modding community (form flag 3 = initialized)
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    void InitItem();
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};


// src: PC_PDB_2019
class TESPackage : public TESForm {
public:
    TESCustomPackageData* GetCustomPackageData() const;

    PACKAGE_DATA PackData;
};

// src: PC_PDB_2019
class IProcedureTreeItem {
public:
    virtual ~IProcedureTreeItem();
    virtual void Copy();
    virtual void InitItem(TESForm* apOwner);
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual void GetCanSucceed();
    virtual void GetAllowPreferredSpeed();
    virtual void Visit(IProcedureTreeVisitor& arVisitor) const;
};

// src: RTTI
class IProcedureTreeVisitor {
public:
    virtual void VisitTreeNode();
    virtual void EndVisitTreeNode();
    virtual void VisitProcedure();
    virtual void IsDone();
};

namespace CustomUtils {
    // Finds a ForceGreet procedure in a tree.  src: RTTI
    class HasForceGreetVisitor : public IProcedureTreeVisitor {
    public:
        HasForceGreetVisitor() : bHasForceGreet(false) {}
        virtual void VisitTreeNode();
        virtual void vf01();
        virtual void VisitProcedure();
        virtual void vf03();

        bool bHasForceGreet;
    };
}

// src: PC_PDB_2019
class BGSPackageDataList {
public:
    void InitItems(TESForm* apOwner);

    void* pData[3];
};

struct BSTSmartPointerIntrusiveRefCount;

// src: modding community
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPointer);

    T* pPointer;
};


// src: PC_PDB_2019
class TESCustomPackageData : public TESPackageData {
public:
    virtual void InitItem(TESForm* apOwner);

    const IProcedureTreeItem* GetProcedureTree() const
    {
        const IProcedureTreeItem* pTree = pProcedureTree;
        if (pTemplateParent) pTree = pTemplateParent->GetCustomPackageData()->GetProcedureTree();
        return pTree;
    }

    BGSPackageDataList Data;
    IProcedureTreeItem* pProcedureTree;
    BSTSmartPointer<BGSPackageDataNameMap> spNameMap;
    TESPackage* pTemplateParent;
    uint16_t iVersion;
    bool bAlwaysRecheckConditions;
};

// src: PC_PDB_2019 0x1407203c0
void TESCustomPackageData::InitItem(TESForm* apOwner)
{
    Data.InitItems(apOwner);
    TESPackage* pParent = pTemplateParent;
    if (pParent) {
        pTemplateParent = 0;
        uint32_t uid = (uint32_t)(uintptr_t)pParent;
        TESForm::AddCompileIndex(uid, apOwner->GetFile(-1));
        TESForm* pForm = TESForm::GetFormByNumericID(uid);
        if (pForm && pForm->cFormType == 0x52 && ((TESPackage*)pForm)->PackData.cPackType == 0x13) {
            TESCustomPackageData* pParentData = ((TESPackage*)pForm)->GetCustomPackageData();
            if (pParentData) {
                pTemplateParent = (TESPackage*)pForm;
                if (!pForm->IsInitialized()) pForm->InitItem();
                if (iVersion < pParentData->iVersion) pProcedureTree = 0;
                else pProcedureTree = pParentData->pProcedureTree;
                spNameMap = pParentData->spNameMap;
            }
        }
    }
    if (pProcedureTree && !pTemplateParent) pProcedureTree->InitItem(apOwner);

    CustomUtils::HasForceGreetVisitor hasForceGreet;
    const IProcedureTreeItem* pTree = GetProcedureTree();
    if (pTree) {
        pTree->Visit(hasForceGreet);
        if (hasForceGreet.bHasForceGreet) bAlwaysRecheckConditions = true;
    }
    GetProcedureTree();
}
}   // namespace ns_TESCustomPackageData_InitItem

// @f4 0x140720520  shared/ai/PackageDataCustom.cpp:686
namespace ns_TESCustomPackageData_GetProcedureTree {
class IProcedureTreeItem;
class TESPackage;
struct TESCustomPackageData
{
    char reserved00[0x20];
    IProcedureTreeItem* pProcedureTree;
    char reserved28[8];
    TESPackage* pTemplateParent;
};

TESCustomPackageData* TESPackage_GetCustomPackageData(void* link);
void* TESCustomPackageData_GetProcedureTree(TESCustomPackageData* node);

// src: reasoned name (follows the link at +0x30 through its resolver to the last node, returns that node's value at +0x20)
void* LinkedNode_GetFinalValue(TESCustomPackageData* node)
{
    void* value = node->pProcedureTree;
    if (node->pTemplateParent)
        return TESCustomPackageData_GetProcedureTree(TESPackage_GetCustomPackageData(node->pTemplateParent));
    return value;
}
}   // namespace ns_TESCustomPackageData_GetProcedureTree

// @f4 0x140720550  shared/ai/PackageDataCustom.cpp:1060
namespace ns_TESCustomPackageData_GetName {
extern "C" uint8_t BGSPackageDataList_GetUIDForData(void* self);
extern "C" const char* BGSPackageDataNameMap_GetName(void* self, uint8_t index);
extern "C" const char str_unknown[];

extern "C" const char* TESCustomPackageData_GetName(void* self)
{
    uint8_t index = BGSPackageDataList_GetUIDForData(reinterpret_cast<uint8_t*>(self) + 8);
    if (index != 0xFF) {
        void* table = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
        if (table != nullptr) {
            return BGSPackageDataNameMap_GetName(table, index);
        }
    }
    return str_unknown;
}
}   // namespace ns_TESCustomPackageData_GetName

// @f4 0x140720590  shared/ai/PackageDataCustom.cpp:701
namespace ns_TESCustomPackageData_SetName {
class IPackageData;
// Looks up a value in the sub-object.  src: reasoned name
extern "C" unsigned char BGSPackageDataList_GetUIDForData(void* aSub, void* a2, void* a3);

// Applies the looked-up value.  src: reasoned name
extern "C" void BGSPackageDataNameMap_SetName(void* aTarget, unsigned char aValue, void* a3);

// The owner.  src: reasoned name
class BGSPackageDataNameMap;
struct TESCustomPackageData
{
    char pad000[0x08];
    char m_sub08[0x20];  // 0x08
    BGSPackageDataNameMap* spNameMap;         // 0x28
    void SetName(void* apPackData, void* acName);
};

// Looks up and applies the value.
// src: reasoned name
void TESCustomPackageData::SetName(void* apPackData, void* acName)
{
    unsigned char value = BGSPackageDataList_GetUIDForData((char*)this + 8, apPackData, acName);
    if (value != 0xff)
    {
        void* target = spNameMap;
        if (target != NULL)
            BGSPackageDataNameMap_SetName(target, value, acName);
    }
}
}   // namespace ns_TESCustomPackageData_SetName

// @f4 0x1407205e0  shared/ai/PackageDataCustom.cpp:423
namespace ns_TESCustomPackageData_IsVersionCurrent {
extern "C" void* TESPackage_GetCustomPackageData(void* self);

class TESPackage;

extern "C" bool TESCustomPackageData_IsVersionCurrent(const TESCustomPackageData* self, uint32_t auiVersion)
{
    uint32_t count = self->iVersion;
    void* p = self->pTemplateParent;
    if (p != nullptr) {
        void* r = TESPackage_GetCustomPackageData(p);
        if (r != nullptr) {
            count = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(r) + 0x38);
        }
    }
    return auiVersion >= count;
}
}   // namespace ns_TESCustomPackageData_IsVersionCurrent

// @f4 0x140720620  shared/ai/PackageDataCustom.cpp:3613
namespace ns_TESCustomPackageData_SaveGame {
// src: RTTI .?AVTESCustomPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESCustomPackageData {
public:
    virtual void SaveGame();  // vtable slot 4
    virtual void LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESCustomPackageData::SaveGame()
{
}
}   // namespace ns_TESCustomPackageData_SaveGame

// @f4 0x140720630  shared/ai/PackageDataCustom.cpp:3619
namespace ns_TESCustomPackageData_LoadGame {
// src: RTTI .?AVTESCustomPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESCustomPackageData {
public:
    virtual void SaveGame();  // vtable slot 4
    virtual void LoadGame();  // vtable slot 5
};

// Does nothing in this class.
void TESCustomPackageData::LoadGame()
{
}
}   // namespace ns_TESCustomPackageData_LoadGame

// @f4 0x140720640  shared/ai/PackageDataCustom.cpp:720
namespace ns_TESCustomPackageData_BuildKeepAnEyeOnProcedureTree {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor_char(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};


class TESFile;

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual void GetCanSucceed();
    virtual void GetAllowPreferredSpeed();
    virtual void ReceiveVisitor();
    virtual void GetFlagOverrides();
    virtual void SetFlagOverrides();
    virtual void CanHaveFlagOverrides();
    virtual void ValidateExecState();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeProcedure;     // a procedure leaf

class TESPackage;

// src: PC_PDB_2019 (TESCustomPackageData)
class BGSPackageDataNameMap;
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildKeepAnEyeOnProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    BGSPackageDataNameMap* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140720640
void TESCustomPackageData::BuildKeepAnEyeOnProcedureTree()
{
    BSFixedString strPursue;
    IProcedure* pPursue = CreateProcedure(*strPursue.BSFixedString_ctor_char("Pursue"));
    strPursue.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName_BGSProcedureTreeProcedure));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pPursue);
    pProcedureTree = pItem;
    pPursue->SetFlag0(true);
    BGSProcedureBase* pPursueBase = static_cast<BGSProcedureBase*>(pPursue);
    pPursueBase->Parameters.SetIndexMode(Data);
    pPursueBase->Parameters.SetParamByUID(0, 0);
    pPursueBase->Parameters.SetParamByUID(1, 1);
    pPursueBase->Parameters.SetParamByUID(2, 2);
    pPursueBase->Parameters.SetParamByUID(3, 3);
}
}   // namespace ns_TESCustomPackageData_BuildKeepAnEyeOnProcedureTree

// @f4 0x1407209f0  shared/ai/PackageDataCustom.cpp:780
namespace ns_TESCustomPackageData_BuildWarnToLeaveProcedureTree {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor_char(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};


class TESFile;

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual void GetCanSucceed();
    virtual void GetAllowPreferredSpeed();
    virtual void ReceiveVisitor();
    virtual void GetFlagOverrides();
    virtual void SetFlagOverrides();
    virtual void CanHaveFlagOverrides();
    virtual void ValidateExecState();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeProcedure;     // a procedure leaf

class TESPackage;

// src: PC_PDB_2019 (TESCustomPackageData)
class BGSPackageDataNameMap;
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildWarnToLeaveProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    BGSPackageDataNameMap* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x1407209f0
void TESCustomPackageData::BuildWarnToLeaveProcedureTree()
{
    BSFixedString strPursue;
    IProcedure* pPursue = CreateProcedure(*strPursue.BSFixedString_ctor_char("Pursue"));
    strPursue.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName_BGSProcedureTreeProcedure));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pPursue);
    pProcedureTree = pItem;
    pPursue->SetFlag0(true);
    BGSProcedureBase* pPursueBase = static_cast<BGSProcedureBase*>(pPursue);
    pPursueBase->Parameters.SetIndexMode(Data);
    pPursueBase->Parameters.SetParamByUID(0, 0);
    pPursueBase->Parameters.SetParamByUID(1, 1);
    pPursueBase->Parameters.SetParamByUID(3, 2);
}
}   // namespace ns_TESCustomPackageData_BuildWarnToLeaveProcedureTree

// @f4 0x140720b50  shared/ai/PackageDataCustom.cpp:804
namespace ns_TESCustomPackageData_InitWarnToLeavePackageData {
class TESFile;

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    const char* pData;   // name is a guess
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);

    // Fixed strings are pooled, so the key is the string pointer itself.
    inline void GenerateCRC(unsigned int& arCRC, const BSFixedString& arKey, unsigned int auiStart)
    {
        GenerateCRC(arCRC, (unsigned __int64)arKey.pData, auiStart);
    }
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {};

class IPackageData
{
public:
    virtual ~IPackageData();
    virtual void UnknownVirtual08();   // unused here
    virtual void Load(TESFile* apFile);
    virtual void CopyFrom(IPackageData* apOther);
    virtual bool Compare(const IPackageData* apOther) const;
    virtual void UnknownVirtual28();   // unused here
    virtual void UnknownVirtual30();   // unused here
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void UnknownVirtual40();   // unused here
    virtual void UnknownVirtual48();   // unused here
    virtual void UnknownVirtual50();   // unused here
    virtual const BSFixedString& GetTypeName() const;
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};

class IAITarget : public IAIWorldLocationHandle, public IPackageData {};

enum PACK_TARG_TYPE
{
    PTT_REFERENCE = 0   // name is a guess
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

class BGSPackageDataRef : public IAITarget
{
public:
    uint64_t uiUnknown10;      // meaning unknown
    PackageTarget* pTarget;    // name is a guess
};

class BGSPackageDataBool : public IPackageData
{
public:
    uint64_t uiFlags;          // bit 1 holds the value; name is a guess
};

class BGSPackageDataList
{
public:
    void DeleteData();
    unsigned char Add(IPackageData* apData, unsigned char aucIndex);
};

template <class T> struct IBSTCreator
{
    typedef T Product;

    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};


// Fixed-capacity hash map of creators keyed by type name.
template <class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, akKey, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == akKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template <class K, class C, int N, template <class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    const C* GetFactory(const K& akKey);

    // Builds a new object with the creator registered under akKey (name is a guess).
    typename C::Product* Create(const K& akKey)
    {
        typename C::Product* pObject = 0;
        const C* creator;
        if (creators.GetAt(akKey, creator) && creator)
            pObject = creator->Create();
        return pObject;
    }

    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};

class TESPackageData
{
public:
    uint64_t uiUnknown00;   // meaning unknown
};

class TESCustomPackageData : public TESPackageData
{
public:
    void InitWarnToLeavePackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc);

    BGSPackageDataList Data;
};

extern const BSFixedString kPackageDataRef2TypeName_2;   // type name of BGSPackageDataRef (kPackageDataRef2TypeName)
extern const BSFixedString kPackageDataBoolTypeName;   // type name of BGSPackageDataBool

// src: PC_PDB_2019 0x140720b50
void TESCustomPackageData::InitWarnToLeavePackageData(Actor* apActorToPursue, const IPackageDataAIWorldLocationHandle* apWhileWithinLoc)
{
    typedef IBSTCreator<IPackageData> Creator;
    typedef BSTFactoryManager<BSFixedString, Creator, 256, BSTSingletonImplicit> Factory;

    BGSPackageDataRef* pursueTarget = static_cast<BGSPackageDataRef*>(Factory::QInstance().Create(kPackageDataRef2TypeName_2));
    PackageTarget* target = pursueTarget->pTarget;
    target->SetTargType(PTT_REFERENCE);
    target->SetTargReference(apActorToPursue->GetHandle());

    const BSFixedString& locationType = apWhileWithinLoc->GetTypeName();
    IPackageData* location = 0;
    const Creator* locCreator = Factory::QInstance().GetFactory(locationType);
    if (locCreator)
        location = locCreator->Create();
    location->CopyFrom(const_cast<IPackageDataAIWorldLocationHandle*>(apWhileWithinLoc));

    BGSPackageDataBool* exitFlag = static_cast<BGSPackageDataBool*>(Factory::QInstance().Create(kPackageDataBoolTypeName));
    exitFlag->uiFlags |= 2;

    Data.DeleteData();
    Data.Add(pursueTarget, 0);
    Data.Add(location, 1);
    Data.Add(exitFlag, 2);
}
}   // namespace ns_TESCustomPackageData_InitWarnToLeavePackageData

// @f4 0x140720d40  shared/ai/PackageDataCustom.cpp:833
namespace ns_TESCustomPackageData_BuildWaitForDialogueProcedureTree {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor_char(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};


class TESFile;

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    virtual void vp11();
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetIndexMode(const BGSPackageDataList& arData);
        void SetParamByUID(uint32_t auiIndex, uint8_t auiUID);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

// src: symbol map (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch : public IProcedureTreeItem
{
public:
    virtual void Copy();
    virtual void InitItem();
    virtual void Load();
    virtual void Process();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void CreateExecState();
    virtual void GetSuccessCompletesPackage();
    virtual void GetCombatProcedure();
    virtual void Validate();
    virtual void GetCanSucceed();
    virtual void GetAllowPreferredSpeed();
    virtual void ReceiveVisitor();
    virtual void GetFlagOverrides();
    virtual void SetFlagOverrides();
    virtual void CanHaveFlagOverrides();
    virtual void ValidateExecState();
    virtual void AddChild(IProcedureTreeItem* apChild);    // slot 18
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// the registered type names of the procedure tree items
extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeProcedure;     // a procedure leaf
extern const BSFixedString BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;     // a branch

class TESPackage;

// src: PC_PDB_2019 (TESCustomPackageData)
class BGSPackageDataNameMap;
class TESCustomPackageData : public TESPackageData
{
public:
    void BuildWaitForDialogueProcedureTree();

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    BGSPackageDataNameMap* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140720d40
void TESCustomPackageData::BuildWaitForDialogueProcedureTree()
{
    BSFixedString strWait;
    IProcedure* pWait = CreateProcedure(*strWait.BSFixedString_ctor_char("Wait"));
    strWait.BSFixedString_dtor();
    BSFixedString strTravel;
    IProcedure* pTravel = CreateProcedure(*strTravel.BSFixedString_ctor_char("Travel"));
    strTravel.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pWaitItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName_BGSProcedureTreeProcedure));
    BGSProcedureTreeProcedure* pTravelItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName_BGSProcedureTreeProcedure));
    BGSProcedureTreeBranch* pRoot = static_cast<BGSProcedureTreeBranch*>(CreateProcedureTreeItem(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName));
    pTemplateParent = 0;
    iVersion = 0;
    pTravelItem->SetProcedure(pTravel);
    pWaitItem->SetProcedure(pWait);
    pProcedureTree = pRoot;
    pTravel->SetFlag0(true);
    pRoot->AddChild(pWaitItem);
    pRoot->AddChild(pTravelItem);
    BGSProcedureBase* pWaitBase = static_cast<BGSProcedureBase*>(pWait);
    pWaitBase->Parameters.SetIndexMode(Data);
    pWaitBase->Parameters.SetParamByUID(0, 0);
    pWaitBase->Parameters.SetParamByUID(1, 1);
    BGSProcedureBase* pTravelBase = static_cast<BGSProcedureBase*>(pTravel);
    pTravelBase->Parameters.SetIndexMode(Data);
    pTravelBase->Parameters.SetParamByUID(0, 2);
}
}   // namespace ns_TESCustomPackageData_BuildWaitForDialogueProcedureTree

// @f4 0x140721020  shared/ai/PackageDataCustom.cpp:865
namespace ns_TESCustomPackageData_InitWaitForDialoguePackageData {
// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

// src: reasoned name (the memory manager singleton, created on first use)
__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// stand-in: the first package data type of the template (a 32-bit value at +0x10)
class PackageDataValue : public IPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    uint32_t uiValue;                   // 10
};

// stand-in: the second package data type of the template (flag bits at +0x08)
class PackageDataFlags : public IPackageData
{
public:
    uint64_t uiFlags;                   // 08
};

class PackageLocation;

// stand-in: the base ahead of the location data's IPackageData part
class BGSPackageDataLocationBase
{
public:
    virtual ~BGSPackageDataLocationBase();
};

// stand-in: the location package data (IPackageData part at +0x08, the location at +0x18)
class BGSPackageDataLocation : public BGSPackageDataLocationBase, public IPackageData
{
public:
    uint8_t pad10[0x18 - 0x10];
    PackageLocation* pLocation;         // 18
};

// src: PC_PDB_2019 (PACK_LOC_TYPE)
enum PACK_LOC_TYPE
{
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* PackageLocation_ctor();
    void SetLocType(PACK_LOC_TYPE aeType);

    uint8_t pad00[0x20];
};


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 256, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (creates an object of the type registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1820
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: reasoned name (creates a package data object of a registered type)
inline IPackageData* CreatePackageData(const BSFixedString& arTypeName)
{
    IPackageData* pData = 0;
    IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pData = pCreator->Create();
    return pData;
}

// the registered type names of the three package data objects
extern const BSFixedString kPackageDataFloatTypeName;
extern const BSFixedString kPackageDataBoolTypeName;
extern const BSFixedString kPackageDataLocationTypeName;


// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void InitWaitForDialoguePackageData();

    BGSPackageDataList Data;            // 08
    IProcedureTreeItem* pProcedureTree;               // 20
    BGSPackageDataNameMap* spNameMap;                    // 28
    TESPackage* pTemplateParent;              // 30
    uint16_t iVersion;                  // 38
    bool bAlwaysRecheckConditions;      // 3a
};

// src: PC_PDB_2019 0x140721020
void TESCustomPackageData::InitWaitForDialoguePackageData()
{
    PackageDataValue* pValue = static_cast<PackageDataValue*>(CreatePackageData(kPackageDataFloatTypeName));
    pValue->uiValue = 0;
    PackageDataFlags* pFlags = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pFlags->uiFlags |= 2;
    BGSPackageDataLocation* pLocationData = static_cast<BGSPackageDataLocation*>(CreatePackageData(kPackageDataLocationTypeName));
    void* pMemory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
    PackageLocation* pLocation = pMemory ? static_cast<PackageLocation*>(pMemory)->PackageLocation_ctor() : 0;
    pLocation->SetLocType((PACK_LOC_TYPE)2);
    pLocationData->pLocation = pLocation;
    Data.DeleteData();
    Data.Add(pValue, 0);
    Data.Add(pFlags, 1);
    Data.Add(pLocationData, 2);
}
}   // namespace ns_TESCustomPackageData_InitWaitForDialoguePackageData

// @f4 0x140721260  shared/ai/PackageDataCustom.cpp:900
namespace ns_TESCustomPackageData_CreateEscortFollowerPackage {
// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    // src: symbol map (BSFixedString::BSFixedString(const char*)); out of line
    BSFixedString* BSFixedString_ctor_char(const char* apString);
    // src: symbol map (BSFixedString::~BSFixedString); out of line
    void BSFixedString_dtor();

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, N, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    // src: symbol map (BSTFactoryManager::GetFactory)
    const Creator* GetFactory(const Key& key);

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 20 + N * 0x18
};

// src: symbol map (BSTSingletonImplicit<T>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};


// stand-in: a package data holding a float at +0x10 (the radii)
class PackageDataFloat : public IPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    float fValue;                       // 10
};

// stand-in: a package data holding flag bits at +0x08
class PackageDataFlags : public IPackageData
{
public:
    uint64_t uiFlags;                   // 08
};

class TESObjectREFR;
class Actor;
class TESQuest;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_handle(other.m_handle) {}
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

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

// stand-in: the base ahead of the target package data's IPackageData part
class PackageDataTargetBase
{
public:
    virtual ~PackageDataTargetBase();
};

// stand-in: the target package data (IPackageData part at +0x08, the target at +0x18)
class PackageDataTarget : public PackageDataTargetBase, public IPackageData
{
public:
    uint8_t pad10[0x18 - 0x10];
    PackageTarget* pTarget;             // 18
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;                // 00
    char cPackType;                     // 04
    uint8_t pad05[0x10 - 0x05];
};

// src: PC_PDB_2019 (TESPackage)
class TESPackage
{
public:
    uint8_t pad00[0x20];
    PACKAGE_DATA PackData;              // 20
    uint8_t pad30[0x70 - 0x30];
    TESQuest* pOwnerQuest;              // 70
};

// stand-in: the running package instance data (its data list at +0x08)
class ActorPackageData
{
public:
    virtual ~ActorPackageData();
    BGSPackageDataList Data;            // 08
};

// src: symbol map (AIProcess)
class AIProcess
{
public:
    // src: symbol map (AIProcess::GetPackageThatIsRunning)
    TESPackage* GetPackageThatIsRunning();
    ActorPackageData* GetInstanceDataThatIsRunning();
};

// src: symbol map (TESObjectREFR)
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    uint8_t pad00[0x300];
    AIProcess* pCurrentProcess;         // 300
};

// src: symbol map (AIWorldLocationContext)
class AIWorldLocationContext
{
public:

    Actor* pActor;                      // 00
    const BGSPackageDataList* pData;    // 08
    TESQuest* pQuest;                   // 10
};

// src: symbol map (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& arContext) const;
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

// src: symbol map (BGSPackageDataLocationWrapper)
class BGSPackageDataLocationWrapper : public IPackageDataAIWorldLocationHandle
{
public:
    // src: symbol map (BGSPackageDataLocationWrapper::BGSPackageDataLocationWrapper); out of line
    BGSPackageDataLocationWrapper* BGSPackageDataLocationWrapper_ctor(const IAIWorldLocation* apLocation);

    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (operator new)
void* operator_new(size_t size);

// src: symbol map (IProcedure)
class IProcedure
{
public:
    virtual ~IProcedure();
    virtual void vp01();
    virtual void vp02();
    virtual void vp03();
    virtual void vp04();
    virtual void vp05();
    virtual void vp06();
    virtual void vp07();
    virtual void vp08();
    virtual void vp09();
    virtual void vp0a();
    virtual void vp0b();
    virtual void vp0c();
    virtual void vp0d();
    virtual void vp0e();
    virtual void vp0f();
    virtual void vp10();
    // src: reasoned name (slot 17, the number of parameters of the procedure)
    virtual uint32_t GetParameterCount() const;
    virtual void vp12();
    virtual void vp13();
    virtual void vp14();
    virtual void vp15();
    virtual void vp16();
    virtual void vp17();
    virtual void vp18();
    virtual void vp19();
    virtual void vp1a();
    virtual void vp1b();
    virtual void vp1c();
    virtual void vp1d();
    virtual void vp1e();
    virtual void vp1f();
    virtual void vp20();
    virtual void vp21();
    // src: reasoned name (slot 34, sets or clears flag bit 0 at +0x28)
    virtual void SetFlag0(bool abSet);
};

// src: symbol map (BGSProcedureBase)
class BGSProcedureBase : public IProcedure
{
public:
    // src: symbol map (BGSProcedureBase::ParameterArray)
    class ParameterArray
    {
    public:
        void SetPointerMode(const BGSPackageDataList& arData);
        void SetIndexMode(const BGSPackageDataList& arData);
        void PresizeAndNull(uint32_t auiSize);
        void SetParam(uint32_t auiIndex, IPackageData* apData);

        uint8_t pad00[0x18];
    };

    ParameterArray Parameters;          // 08
};

// src: symbol map (BGSProcedureFollowTo)
class BGSProcedureFollowTo : public BGSProcedureBase
{
public:
    uint8_t pad20[0x38 - 0x20];
    bool bProtectLeader;                // 38
};

// src: symbol map (BGSProcedureTreeProcedure)
class BGSProcedureTreeProcedure : public IProcedureTreeItem
{
public:
    void SetProcedure(IProcedure* apProcedure);
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, BSTSingletonImplicit> ProcedureTreeItemFactory;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

// src: reasoned name (creates a procedure of a registered type)
inline IProcedure* CreateProcedure(const BSFixedString& arTypeName)
{
    IProcedure* pProcedure = 0;
    const IBSTCreator<IProcedure>* pCreator = BSTSingletonImplicit<ProcedureFactory>::QInstance().GetFactory(arTypeName);
    if (pCreator)
        pProcedure = pCreator->Create();
    return pProcedure;
}

// src: reasoned name (creates a procedure tree item of a registered type)
inline IProcedureTreeItem* CreateProcedureTreeItem(const BSFixedString& arTypeName)
{
    IProcedureTreeItem* pItem = 0;
    IBSTCreator<IProcedureTreeItem>* pCreator = BSTSingletonImplicit<ProcedureTreeItemFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pItem = pCreator->Create();
    return pItem;
}

// src: reasoned name (creates a package data object of a registered type)
inline IPackageData* CreatePackageData(const BSFixedString& arTypeName)
{
    IPackageData* pData = 0;
    IBSTCreator<IPackageData>* pCreator = BSTSingletonImplicit<PackageDataFactory>::QInstance().GetCreator(arTypeName);
    if (pCreator)
        pData = pCreator->Create();
    return pData;
}

// the registered type names of the tree item and package data objects
extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureTreeProcedure;     // a procedure leaf
extern const BSFixedString kPackageDataRef2TypeName_2;     // target data
extern const BSFixedString kPackageDataFloatTypeName;     // float data
extern const BSFixedString kPackageDataBoolTypeName;     // flag data

// src: PC_PDB_2019 (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    void CreateEscortFollowerPackage(Actor& arLeader, const IPackageDataAIWorldLocationHandle* apDestination, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader);

    BGSPackageDataList Data;                // 08
    IProcedureTreeItem* pProcedureTree;     // 20
    BGSPackageDataNameMap* spNameMap;                        // 28
    TESPackage* pTemplateParent;            // 30
    uint16_t iVersion;                      // 38
    bool bAlwaysRecheckConditions;          // 3a
};

// src: PC_PDB_2019 0x140721260
void TESCustomPackageData::CreateEscortFollowerPackage(Actor& arLeader, const IPackageDataAIWorldLocationHandle* apDestination, float afMinRadius, float afMaxRadius, bool abRideHorse, bool abProtectLeader)
{
    BSFixedString strFollowTo;
    IProcedure* pFollowTo = CreateProcedure(*strFollowTo.BSFixedString_ctor_char("FollowTo"));
    strFollowTo.BSFixedString_dtor();
    BGSProcedureTreeProcedure* pItem = static_cast<BGSProcedureTreeProcedure*>(CreateProcedureTreeItem(BGSTypedItem_TypeName_BGSProcedureTreeProcedure));
    pTemplateParent = 0;
    iVersion = 0;
    pItem->SetProcedure(pFollowTo);
    pProcedureTree = pItem;
    pFollowTo->SetFlag0(true);

    PackageDataTarget* pTargetData = static_cast<PackageDataTarget*>(CreatePackageData(kPackageDataRef2TypeName_2));
    PackageTarget* pTarget = pTargetData->pTarget;
    pTarget->SetTargType((PACK_TARG_TYPE)0);
    pTarget->SetTargReference(arLeader.GetHandle());
    Data.Add(pTargetData, 0xFF);

    BGSPackageDataLocationWrapper* pDestination = 0;
    if (apDestination) {
        AIProcess* pProcess = arLeader.pCurrentProcess;
        if (pProcess) {
            TESPackage* pPackage = pProcess->GetPackageThatIsRunning();
            if (pPackage && pPackage->PackData.cPackType == 0x12) {
                ActorPackageData* pInstance = pProcess->GetInstanceDataThatIsRunning();
                AIWorldLocationContext locContext;
                locContext.pActor = &arLeader;
                locContext.pData = &pInstance->Data;
                locContext.pQuest = pPackage->pOwnerQuest;
                const IAIWorldLocation* pLocation = apDestination->AllocateLocation(locContext);
                void* pMemory = operator_new(sizeof(BGSPackageDataLocationWrapper));
                if (pMemory)
                    pDestination = static_cast<BGSPackageDataLocationWrapper*>(pMemory)->BGSPackageDataLocationWrapper_ctor(pLocation);
                Data.Add(pDestination, 0xFF);
            }
        }
    }

    PackageDataFloat* pMinRadius = static_cast<PackageDataFloat*>(CreatePackageData(kPackageDataFloatTypeName));
    pMinRadius->fValue = afMinRadius;
    Data.Add(pMinRadius, 0xFF);
    PackageDataFloat* pMaxRadius = static_cast<PackageDataFloat*>(CreatePackageData(kPackageDataFloatTypeName));
    pMaxRadius->fValue = afMaxRadius;
    Data.Add(pMaxRadius, 0xFF);
    PackageDataFlags* pFlags1 = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pFlags1->uiFlags &= ~2;
    Data.Add(pFlags1, 0xFF);
    PackageDataFlags* pRideHorse = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pRideHorse->uiFlags = abRideHorse ? (pRideHorse->uiFlags | 2) : (pRideHorse->uiFlags & ~2);
    Data.Add(pRideHorse, 0xFF);
    PackageDataFlags* pFlags3 = static_cast<PackageDataFlags*>(CreatePackageData(kPackageDataBoolTypeName));
    pFlags3->uiFlags &= ~2;
    Data.Add(pFlags3, 0xFF);

    BGSProcedureFollowTo* pProcedure = static_cast<BGSProcedureFollowTo*>(pFollowTo);
    pProcedure->bProtectLeader = abProtectLeader;
    pProcedure->Parameters.SetPointerMode(Data);
    pProcedure->Parameters.PresizeAndNull(pFollowTo->GetParameterCount());
    pProcedure->Parameters.SetParam(0, pTargetData);
    pProcedure->Parameters.SetParam(1, pDestination);
    pProcedure->Parameters.SetParam(2, pMinRadius);
    pProcedure->Parameters.SetParam(3, pMaxRadius);
    pProcedure->Parameters.SetParam(4, pFlags1);
    pProcedure->Parameters.SetParam(5, pRideHorse);
    pProcedure->Parameters.SetParam(6, pFlags3);
    pProcedure->Parameters.SetIndexMode(Data);
}
}   // namespace ns_TESCustomPackageData_CreateEscortFollowerPackage

// @f4 0x1407218e0  shared/ai/PackageDataCustom.cpp:989
namespace ns_TESCustomPackageData_BuildFleeProcedureTree {
// A package: slot 17 (vtable offset 0x88) gives its type value, slot 34 (vtable offset 0x110) initialises it.
class F18E0Package {
public:
    virtual void Unk00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual void CheckGuardWarnTargets();
    virtual void GetWarningToLeave();
    virtual uint32_t GetTypeValue();  // 17
    virtual void QExpectedParamType();
    virtual void QExpectedParamName();
    virtual void GetParamRequired();
    virtual void GetCanSucceed();
    virtual void GetSuccessCompletesPackage();
    virtual void GetContinueWhenDone();
    virtual void GetSandbox();
    virtual void GetCombatProcedure();
    virtual void IsForceGreet();
    virtual void GetAllowPreferredSpeed();
    virtual void GetFlagOverrides();
    virtual void SetFlagOverrides();
    virtual void SetParameterListToPointerMode();
    virtual void QType();
    virtual void GetMentalOnly();
    virtual void CanHaveFlagOverrides();
    virtual void Initialize(bool unk);  // 34

    char data[0x08];   // 08 (the package data)
};

// A package factory: slot 1 makes a package.
class F18E0PackageFactory {
public:
    virtual void Unk00();
    virtual F18E0Package* Create();  // 1
};

// A procedure object made by a factory.
class F18E0Procedure;

// A procedure factory: slot 1 makes a procedure.
class F18E0ProcedureFactory {
public:
    virtual void Unk00();
    virtual F18E0Procedure* Create();  // 1
};

// One procedure registry entry (24 bytes): its key, factory and chain link.
struct F18E0Entry {
    const void* key;                   // 00
    F18E0ProcedureFactory* factory;    // 08
    F18E0Entry* next;                  // 10
};

// The procedure registry: a scatter table with inline storage.
struct F18E0Registry {
    char unk000[0x0C];          // 000
    uint32_t capacity;          // 00C
    char unk010[0x08];          // 010
    F18E0Entry* sentinel;       // 018
    char unk020[0x300];         // 020
    F18E0Entry* entries;        // 320
};

// A pooled name.
struct F18E0Name {
    const void* data;
};

// A pooled string handle (BSFixedString).
struct BSFixedString {
    void* pData;   // 00
};

// The flee procedure holder.
class TESPackage;
struct TESCustomPackageData {
    char unk00[0x20];               // 00
    F18E0Procedure* pProcedureTree;      // 20
    char unk28[0x08];               // 28
    TESPackage* pTemplateParent;                    // 30
    uint16_t iVersion;                 // 38
    void BuildFleeProcedureTree();
};

extern F18E0Name BGSTypedItem_TypeName_BGSProcedureTreeProcedure;  // the flee procedure's registered name

BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);  // BSFixedString's constructor from text
void BSFixedString_dtor(BSFixedString* string);                             // BSFixedString's destructor
void* BSTSingletonImplicit_QInstance_IProcedure();                                                           // the package factory registry
F18E0PackageFactory* BSTFactoryManager_GetFactory_IProcedure(void* registry, const BSFixedString& name);       // the package factory for a name
F18E0Registry* BSTSingletonImplicit_QInstance_IProcedureTreeItem();                                                  // the procedure registry
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);           // hashes a key
void BGSProcedureTreeProcedure_SetProcedure(F18E0Procedure* procedure, F18E0Package* package);            // sets the procedure's package
void BGSProcedureBase_ParameterArray_PresizeAndNull(void* data, uint32_t typeValue);                              // sets up the package data
void BGSProcedureBase_ParameterArray_SetParamByUID(void* data, uint32_t index, uint8_t slot);                    // maps a data entry to a slot

// Makes a package with the factory registered under a name, or returns NULL.
inline F18E0Package* F18E0MakePackage(const BSFixedString& name)
{
    F18E0Package* package = NULL;
    F18E0PackageFactory* factory = BSTFactoryManager_GetFactory_IProcedure(BSTSingletonImplicit_QInstance_IProcedure(), name);
    if (factory) {
        package = factory->Create();
    }
    return package;
}

// The registry entry filed under a key, or NULL.
__forceinline F18E0Entry* F18E0Find(F18E0Registry* registry, const F18E0Name& key)
{
    F18E0Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
    F18E0Entry* entries = registry->entries;
    if (entries) {
        F18E0Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key.data) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes a procedure through the factory registered under a name, or returns NULL.
__forceinline F18E0Procedure* F18E0MakeProcedure(const F18E0Name& name)
{
    F18E0Procedure* procedure = NULL;
    F18E0Entry* entry = F18E0Find(BSTSingletonImplicit_QInstance_IProcedureTreeItem(), name);
    if (entry && entry->factory) {
        procedure = entry->factory->Create();
    }
    return procedure;
}

// src: reasoned name (sets up the flee procedure; the real name is not known yet).
// Makes a "Flee" package and the flee procedure, ties them together and maps the package's data entries 0, 3, 4, 5,
// 8 and 10 to slots 0 to 5.
void TESCustomPackageData::BuildFleeProcedureTree()
{
    BSFixedString name;
    F18E0Package* package = F18E0MakePackage(*BSFixedString_ctor_char(&name, "Flee"));
    BSFixedString_dtor(&name);
    F18E0Procedure* procedure = F18E0MakeProcedure(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    pTemplateParent = NULL;
    iVersion = 0;
    BGSProcedureTreeProcedure_SetProcedure(procedure, package);
    pProcedureTree = procedure;
    package->Initialize(true);
    BGSProcedureBase_ParameterArray_PresizeAndNull(package->data, package->GetTypeValue());
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 0, 0);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 3, 1);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 4, 2);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 5, 3);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 8, 4);
    BGSProcedureBase_ParameterArray_SetParamByUID(package->data, 10, 5);
}
}   // namespace ns_TESCustomPackageData_BuildFleeProcedureTree

// @f4 0x140721a80  shared/ai/PackageDataCustom.cpp:1012
namespace ns_TESCustomPackageData_InitFleePackageData {
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// GetHandle fills the caller's handle and returns its address for SetTargReference.
extern ReferenceHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ReferenceHandle *);

enum PACK_TARG_TYPE { kReference = 0 };
class PackageTarget {
public:
  void SetTargType(PACK_TARG_TYPE aeType);
};

class IPackageData;
class BGSPackageDataList {
public:
  void DeleteData();
  unsigned char Add(IPackageData *apData, unsigned char aiUID);
  char data[24];
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned __int64 flags;
};
class IAITarget {
public:
  virtual ~IAITarget();
};
class BGSPackageDataRef : public IAITarget, public IPackageData {
public:
  PackageTarget* Pointer;
};
class BGSPackageDataFloat : public IPackageData {
public:
  float Data;
};
class BGSPackageDataBool : public IPackageData {
public:
  void Set(bool value) {
    flags = value ? flags | 2ULL : flags & ~2ULL;
  }
};

// The handle argument arrives indirectly in the return slot of GetHandle.
extern void PackageTarget_SetTargReference_BSPointerHandle(PackageTarget *self, const ReferenceHandle *ahRef);

template<class Key, class Creator, unsigned Count, template<class> class Singleton>
class BSTFactoryManager {
public:
  struct Entry {
    Key key;
    Creator *value;
    Entry *next;
  };
  void* allocator;
  unsigned reserved;
  unsigned capacity;
  unsigned freeCount, freeIndex;
  Entry *sentinel;
  Entry localBuckets[Count];
  Entry *entries;

  Entry *Find(const Key &name) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(name.pData), 0);
    Entry *const &table = entries;
    Entry *found = 0;
    if (table) {
      Entry *e = table + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.pData == name.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
};

extern const BSFixedString kPackageDataFloatTypeName;
extern const BSFixedString kPackageDataRef2TypeName_2;
extern const BSFixedString kPackageDataBoolTypeName;
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> DataFactory;

class TESCustomPackageData {
public:
  virtual ~TESCustomPackageData();
  BGSPackageDataList Data;
  void InitFleePackageData(TESObjectREFR* apFleeFromRef, float afFleeDist, float afGoalRadius,
                           float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget);
};

template<class T> __forceinline T* CreatePackageData(const BSFixedString &key) {
  IPackageData *result = 0;
  DataFactory &factory = BSTSingletonImplicit<DataFactory>::QInstance();
  DataFactory::Entry *entry = factory.Find(key);
  if (entry && entry->value)
    result = entry->value->Create();
  return static_cast<T*>(result);
}

// src: PC_PDB_2019 0x140721a80
void TESCustomPackageData::InitFleePackageData(TESObjectREFR* apFleeFromRef, float afFleeDist, float afGoalRadius,
                           float afAvoidNodeRadius, bool abQuiet, bool abFaceFleeTarget) {
  BGSPackageDataRef* target = CreatePackageData<BGSPackageDataRef>(kPackageDataRef2TypeName_2);
  BGSPackageDataFloat* distance = CreatePackageData<BGSPackageDataFloat>(kPackageDataFloatTypeName);
  BGSPackageDataFloat* goal = CreatePackageData<BGSPackageDataFloat>(kPackageDataFloatTypeName);
  BGSPackageDataFloat* avoid = CreatePackageData<BGSPackageDataFloat>(kPackageDataFloatTypeName);
  BGSPackageDataBool* quiet = CreatePackageData<BGSPackageDataBool>(kPackageDataBoolTypeName);
  BGSPackageDataBool* face = CreatePackageData<BGSPackageDataBool>(kPackageDataBoolTypeName);

  PackageTarget* pTarget = target->Pointer;
  pTarget->SetTargType(kReference);
  ReferenceHandle handle;
  PackageTarget_SetTargReference_BSPointerHandle(pTarget, TESObjectREFR_GetHandle(apFleeFromRef, &handle));
  distance->Data = afFleeDist;
  goal->Data = afGoalRadius;
  avoid->Data = afAvoidNodeRadius;
  quiet->Set(abQuiet);
  face->Set(abFaceFleeTarget);

  Data.DeleteData();
  Data.Add(target, 0);
  Data.Add(goal, 1);
  Data.Add(avoid, 2);
  Data.Add(distance, 3);
  Data.Add(quiet, 4);
  Data.Add(face, 5);
}
}   // namespace ns_TESCustomPackageData_InitFleePackageData

// @f4 0x140721ee0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageDataCustom_lambda_5ee6b090_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageDataCustom_lambda_5ee6b090_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageDataCustom_lambda_5ee6b090_operator_call

// @f4 0x140721f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageDataCustom_lambda_3bba2379_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageDataCustom_lambda_3bba2379_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PackageDataCustom_lambda_3bba2379_operator_call

// @f4 0x140722050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataCustom_lambda_742ddbc3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PackageDataCustom_lambda_742ddbc3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageDataCustom_lambda_742ddbc3_operator_call

// @f4 0x140722070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataCustom_lambda_742ddbc3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PackageDataCustom_lambda_742ddbc3_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageDataCustom_lambda_742ddbc3_helper_func_cdecl

// @f4 0x1407220c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataCustom_lambda_1d025aa7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageDataCustom_lambda_1d025aa7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PackageDataCustom_lambda_1d025aa7_operator_call

// @f4 0x140722110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataCustom_lambda_1d025aa7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageDataCustom_lambda_1d025aa7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PackageDataCustom_lambda_1d025aa7_helper_func_cdecl

// @f4 0x140722190  game/ai/AIProcess.h:1441
namespace ns_PackageDataCustom_lambda_6b253a03_operator_call {
// Base of every game form; the form type is at 0x1a.
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct FormList;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormList* list, TESForm* const* form);

// Visitor result: keep going.
enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

// Visitor that collects the forms of one type into a list.
struct CollectFormsOfType
{
    const uint8_t* formType;
    FormList** list;  // 0x08

    VisitResult PackageDataCustom_lambda_6b253a03_operator_call(TESForm* const* form);
};

// Adds the form to the list when its type matches.
VisitResult CollectFormsOfType::PackageDataCustom_lambda_6b253a03_operator_call(TESForm* const* arEquippedItem)
{
    if ((*arEquippedItem)->formType == *formType)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*list, arEquippedItem);
    return kContinue;
}
}   // namespace ns_PackageDataCustom_lambda_6b253a03_operator_call

// @f4 0x1407221d0  game/ai/AIProcess.h:1453
namespace ns_PackageDataCustom_lambda_5b7eddbe_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PackageDataCustom_lambda_5b7eddbe_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PackageDataCustom_lambda_5b7eddbe_operator_call

// @f4 0x140722210  game/ai/AIProcess.h:1441
namespace ns_PackageDataCustom_lambda_294508c2_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PackageDataCustom_lambda_294508c2_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PackageDataCustom_lambda_294508c2_operator_call

// @f4 0x140722240  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_ctor

// @f4 0x140722270
namespace ns_BGSPackageDataNameMap_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The names of a package's data, by index.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSPackageDataNameMap {
public:
    BGSPackageDataNameMap();

    uint32_t count;
    BSTArray names;
};

// src: modding community (Buffout 4 PDB)
BGSPackageDataNameMap::BGSPackageDataNameMap() : count(0)
{
}
}   // namespace ns_BGSPackageDataNameMap_ctor

// @f4 0x1407222e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_dtor {
extern void BSFixedString_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedString_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BGSPackageDataNameMap_NameMapData_BSTArrayHeapAllocator_dtor

// @f4 0x140722350  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BGSPackageDataNameMap {
struct OwnedObject;

// Allocator instance used for the block and the lock word that guards it.
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BGSPackageDataNameMap_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BGSPackageDataNameMap(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    BGSPackageDataNameMap_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((uint64_t*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate((uint64_t*)&MemoryManager_Instance_cbuffer, (OwnedObject*)object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BGSPackageDataNameMap

// @f4 0x1407223b0
namespace ns_BGSPackageDataNameMap_dtor {
// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct NameMapData
{
    BSFixedString name;
    uint64_t value;
};

class NameMapArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~NameMapArray() throw()
    {
        if (data)
        {
            uint32_t n = size;
            if (n != 0)
            {
                NameMapData* e = (NameMapData*)data;
                uint64_t i = n;
                do {
                    e->name.~BSFixedString();
                    ++e;
                    --i;
                } while (i != 0);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BGSPackageDataNameMap
{
public:
    ~BGSPackageDataNameMap() throw();

    uint64_t refCount;                 // 0x00
    NameMapArray NameMap;    // 0x08
};

// src: PC_PDB_2019 0x1407223b0
BGSPackageDataNameMap::~BGSPackageDataNameMap() throw()
{
}
}   // namespace ns_BGSPackageDataNameMap_dtor

// @f4 0x140722420  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PackageDataCustom {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BGSPackageDataNameMap_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_PackageDataCustom(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BGSPackageDataNameMap_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PackageDataCustom

// @f4 0x1407224a0  bssystem/BSTSmartPointer.h:175
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BGSPackageDataNameMap_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_PackageDataCustom_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BGSPackageDataNameMap_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}

// @f4 0x140722560
namespace ns_BGSPackageDataNameMap_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSPackageDataNameMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSPackageDataNameMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSPackageDataNameMap_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSPackageDataNameMap_scalar_deleting_dtor

// @f4 0x1407225c0
namespace ns_TESCustomPackageData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESCustomPackageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESCustomPackageData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESCustomPackageData_dtor(apArg1, apArg2);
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
}   // namespace ns_TESCustomPackageData_scalar_deleting_dtor

// @f4 0x140722630  shared/ai/IProcedureTreeItem.h:93
// Does nothing (an empty override or callback).
void IProcedureTreeVisitor_EndVisitTreeNode()
{
}

// @f4 0x140722640  shared/ai/PackageDataCustom.h:73
namespace ns_TESCustomPackageData_GetNameMap {
struct TESCustomPackageData {
    char m_pad_0[0x28];
    char m_arr[1];
    void GetNameMap(unsigned __int64 a);
};

extern "C" void BSTSmartPointer_operator_assign_PackageDataCustom(unsigned __int64, void*);
void TESCustomPackageData::GetNameMap(unsigned __int64 arspNameMap) { BSTSmartPointer_operator_assign_PackageDataCustom(arspNameMap, m_arr); }
}   // namespace ns_TESCustomPackageData_GetNameMap

// @f4 0x140722650  shared/ai/PackageDataCustom.cpp:328
namespace ns_CustomUtils_HasForceGreetVisitor_IsDone {
struct HasForceGreetVisitor {
    uint64_t unk00;
    uint8_t bHasForceGreet;
};

unsigned int CustomUtils_HasForceGreetVisitor_IsDone(HasForceGreetVisitor* self) {
    return self->bHasForceGreet;
}
}   // namespace ns_CustomUtils_HasForceGreetVisitor_IsDone

// @f4 0x140722660  shared/ai/IProcedureTreeItem.h:95
namespace ns_IProcedureTreeVisitor_IsDone {
class IProcedureTreeVisitor;

bool IProcedureTreeVisitor_IsDone(const IProcedureTreeVisitor*)
{
    return false;
}
}   // namespace ns_IProcedureTreeVisitor_IsDone

// @f4 0x140722670  shared/ai/PackageDataCustom.h:75
namespace ns_TESCustomPackageData_QData {
struct TESCustomPackageData {
    uint64_t unk00;
    uint8_t unk08;
    void* QData();
};

void* TESCustomPackageData::QData() {
    return &unk08;
}
}   // namespace ns_TESCustomPackageData_QData

// @f4 0x140722680  shared/ai/BGSProcedure.h:289
namespace ns_BGSProcedureBase_QParameters {
struct BGSProcedureBase {
    uint64_t unk00;
    uint8_t unk08;
    void* QParameters();
};

void* BGSProcedureBase::QParameters() {
    return &unk08;
}
}   // namespace ns_BGSProcedureBase_QParameters

// @f4 0x140722690  shared/ai/PackageDataCustom.cpp:326
namespace ns_CustomUtils_HasForceGreetVisitor_QResult {
struct HasForceGreetVisitor {
    uint64_t unk00;
    uint8_t bHasForceGreet;
    unsigned int QResult();
};

unsigned int HasForceGreetVisitor::QResult() {
    return bHasForceGreet;
}
}   // namespace ns_CustomUtils_HasForceGreetVisitor_QResult

// @f4 0x1407226a0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BGSPackageDataNameMap_Release {
struct BGSPackageDataNameMap
{
    volatile long referenceCount;
};

struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BGSPackageDataNameMap_dtor(BGSPackageDataNameMap* data);
void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* allocation, bool aligned);

void BSTSmartPointerIntrusiveRefCount_BGSPackageDataNameMap_Release(BGSPackageDataNameMap* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->referenceCount) == 0)
    {
        BGSPackageDataNameMap_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BGSPackageDataNameMap_Release

// @f4 0x140722720  shared/ai/PackageDataCustom.cpp:327
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CustomUtils_HasForceGreetVisitor_VisitProcedure(uint64_t self, uint64_t apProcedure)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(apProcedure)->Invoke();
    *reinterpret_cast<uint8_t*>(self + 0x8) = static_cast<uint8_t>(callResult1);
    return callResult1;
}

// @f4 0x140722740  shared/ai/IProcedureTreeItem.h:94
namespace ns_IProcedureTreeVisitor_VisitProcedure {
// src: RTTI .?AVIProcedureTreeVisitor@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class IProcedureTreeVisitor {
public:
    virtual void VisitProcedure();  // vtable slot 2
    virtual bool IProcedureTreeVisitor_IsDone();  // vtable slot 3
};

// Does nothing in this class.
void IProcedureTreeVisitor::VisitProcedure()
{
}
}   // namespace ns_IProcedureTreeVisitor_VisitProcedure

// @f4 0x140722750  shared/ai/IProcedureTreeItem.h:92
// Does nothing (an empty override or callback).
void IProcedureTreeVisitor_VisitTreeNode()
{
}

// @f4 0x142a62d40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataCustom {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataCustom();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataCustom() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataCustom);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataCustom

// @f4 0x142a62d70  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PackageDataCustom()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a62d80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom

// @f4 0x142a62d90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom

// @f4 0x142a62da0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom

// @f4 0x142a62db0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom

// @f4 0x142a62dc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom

// @f4 0x142a62dd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom

// @f4 0x142a62de0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom

// @f4 0x142a62e00  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom

// @f4 0x142a62e20  shared/ai/BGSProcedure.h:361
struct GlobalObject;
extern GlobalObject BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_PackageDataCustom()
{
    BSFixedString_ctor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes);
    return atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_PackageDataCustom);
}

// @f4 0x142a62e40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_PackageDataCustom

// @f4 0x142a62e60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureFollowExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureFollowExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom

// @f4 0x142a62e80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom

// @f4 0x142a62ea0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom

// @f4 0x142a62ec0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom

// @f4 0x142a62ee0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom

// @f4 0x142a62f00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom

// @f4 0x142a62f20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom {
extern InternedString BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom();

InternedString* BSFixedString_ctor(InternedString* string);
int atexit_atonexit(void (*cleanup)());

int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom

// @f4 0x142a62f40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom

// @f4 0x142a62f60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    return atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom

// @f4 0x142a62f80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom {
struct GlobalObject;
extern GlobalObject BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_ctor(GlobalObject* object);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom

// @f4 0x142a62fa0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PackageDataCustom {
extern float DEG_1_PackageDataCustom;
extern float DEG_15_PackageDataCustom;

// Derives one global setting from another at startup.
void init_DEG_15_PackageDataCustom()
{
    DEG_15_PackageDataCustom = DEG_1_PackageDataCustom * 15.0f;
}
}   // namespace ns_init_DEG_15_PackageDataCustom

// @f4 0x142a62fc0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PackageDataCustom {
extern float DEG_TO_RAD_PackageDataCustom;
extern float DEG_1_PackageDataCustom;

void init_DEG_1_PackageDataCustom()
{
    DEG_1_PackageDataCustom = DEG_TO_RAD_PackageDataCustom;
}
}   // namespace ns_init_DEG_1_PackageDataCustom

// @f4 0x142a62fe0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PackageDataCustom[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PackageDataCustom()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PackageDataCustom, 0);
}

// @f4 0x142a62ff0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PackageDataCustom {
extern float fHk2BSScaleSC_PackageDataCustom;
extern float fBS2HkScaleSC_PackageDataCustom;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PackageDataCustom()
{
    fBS2HkScaleSC_PackageDataCustom = 1.0f / fHk2BSScaleSC_PackageDataCustom;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PackageDataCustom

// @f4 0x142a63010  bspathfinding/MovementDefines.h:247
extern float DEG_15_PackageDataCustom;
extern float fMaxAngleToConsiderForwardC_PackageDataCustom;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PackageDataCustom()
{
    fMaxAngleToConsiderForwardC_PackageDataCustom = DEG_15_PackageDataCustom;
}

// @f4 0x142a63030  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataCustom {
extern float DEG_15_PackageDataCustom;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataCustom;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataCustom()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataCustom = DEG_15_PackageDataCustom;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataCustom

// @f4 0x142a63050  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PackageDataCustom {
extern float DEG_1_PackageDataCustom;
extern float fSmallAngleS_PackageDataCustom;

void init_Movement_Constants_fSmallAngleS_PackageDataCustom()
{
    fSmallAngleS_PackageDataCustom = DEG_1_PackageDataCustom;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PackageDataCustom

// @f4 0x142a63070  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PackageDataCustom {
extern float DEG_1_PackageDataCustom;
extern float fSmallAngleSpeedS_PackageDataCustom;

void init_Movement_Constants_fSmallAngleSpeedS_PackageDataCustom()
{
    fSmallAngleSpeedS_PackageDataCustom = DEG_1_PackageDataCustom;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PackageDataCustom

// @f4 0x142a63090  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PackageDataCustom {
extern float fBS2HkScaleSC_PackageDataCustom;
extern float vBS2HkScaleSC_PackageDataCustom;
extern float vBS2HkScaleSC_m128_f32_1_PackageDataCustom;
extern float vBS2HkScaleSC_m128_f32_2_PackageDataCustom;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PackageDataCustom()
{
    vBS2HkScaleSC_PackageDataCustom = fBS2HkScaleSC_PackageDataCustom;
    vBS2HkScaleSC_m128_f32_1_PackageDataCustom = fBS2HkScaleSC_PackageDataCustom;
    vBS2HkScaleSC_m128_f32_2_PackageDataCustom = fBS2HkScaleSC_PackageDataCustom;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PackageDataCustom

// @f4 0x142a630c0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PackageDataCustom {
extern float fHk2BSScaleSC_PackageDataCustom;
extern float vHk2BSScaleSC_PackageDataCustom;
extern float vHk2BSScaleSC_m128_f32_1_PackageDataCustom;
extern float vHk2BSScaleSC_m128_f32_2_PackageDataCustom;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PackageDataCustom()
{
    vHk2BSScaleSC_PackageDataCustom = fHk2BSScaleSC_PackageDataCustom;
    vHk2BSScaleSC_m128_f32_1_PackageDataCustom = fHk2BSScaleSC_PackageDataCustom;
    vHk2BSScaleSC_m128_f32_2_PackageDataCustom = fHk2BSScaleSC_PackageDataCustom;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PackageDataCustom

// @f4 0x142bbcb30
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

// @f4 0x142bbcb90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataCustom

// @f4 0x142bbcba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PackageDataCustom

// @f4 0x142bbcbb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataCustom

// @f4 0x142bbcbc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataCustom

// @f4 0x142bbcbd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PackageDataCustom

// @f4 0x142bbcbe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataCustom

// @f4 0x142bbcbf0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_PackageDataCustom

// @f4 0x142bbcc00
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowParamTypes_PackageDataCustom

// @f4 0x142bbcc10
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_PackageDataCustom() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureFollowToParamTypes_PackageDataCustom

// @f4 0x142bbcc20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }

// @f4 0x142bbcc30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureFollowExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFollowExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_PackageDataCustom

// @f4 0x142bbcc40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_PackageDataCustom

// @f4 0x142bbcc50
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_PackageDataCustom

// @f4 0x142bbcc60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_PackageDataCustom

// @f4 0x142bbcc70
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_PackageDataCustom

// @f4 0x142bbcc80
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_PackageDataCustom

// @f4 0x142bbcc90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_PackageDataCustom

// @f4 0x142bbcca0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_PackageDataCustom

// @f4 0x142bbccb0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_PackageDataCustom

// @f4 0x142bbccc0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_PackageDataCustom
