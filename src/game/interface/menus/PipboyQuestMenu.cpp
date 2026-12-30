// Functions of game/interface/menus/PipboyQuestMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSIntToType.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/VtableObject.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/PipboyValue.h"
#include "enums/QUEST_TYPE.h"

// @f4 0x140b994a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyQuestMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyQuestMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyQuestMenu_lambda_3917b636_operator_call

// @f4 0x140b994f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyQuestMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyQuestMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyQuestMenu_lambda_4b841932_operator_call

// @f4 0x140b99540  game/interface/menus/PipboyQuestMenu.cpp:38
extern char PipboyQuestMenu_vftable;

void PipboySubMenu_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PipboyQuestMenu_ctor(VtableObject* object)
{
    PipboySubMenu_ctor(object);
    object->vtable = &PipboyQuestMenu_vftable;
    return object;
}

// @f4 0x140b99570  game/interface/menus/PipboyQuestMenu.cpp:44
namespace ns_PipboyQuestMenu_UpdateData {
struct PipboyQuestMenu;
struct Value;
struct Object3;
struct Object4;
struct Object5;

struct PipboyQuestMenu
{
    uint8_t pad0[0x8];
    Value* rDataObj;
};

struct Value
{
    void* pObjectInterface;
    volatile uint32_t m8;
    int8_t padc[0x4];
    void* mValue;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object4
{
    char pad0[0x5a0];
    Object5* m5a0;
};

struct Object5
{
    uint8_t pad0[0x18];
    void* m18;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

struct StackObj40
{
    Object3* m0;
    volatile uint32_t m8;
    uint8_t padc[0x4];
    void* m10;
};

extern char str_QuestsList;
extern void* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
void* PipboyQuestMenu_lambda_28924bb7_operator_call(void*, void*);
unsigned int PipboyArray_GetSize(void*);
void* Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, const char*, void*, unsigned char);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*) throw();
void* Scaleform_GFx_Value_ObjectInterface_RemoveElements(void*, void*, int, int);

void PipboyQuestMenu_UpdateData(PipboyQuestMenu* apThis)
{
    StackObj40 sfQuestArray;
    void* tmp2;
    StackObj30 tmp3;
    Value* value = apThis->rDataObj;
    sfQuestArray.m0 = 0;
    sfQuestArray.m8 = 0;
    Scaleform_GFx_Value_ObjectInterface_GetMember(value->pObjectInterface, value->mValue, &str_QuestsList, &sfQuestArray, (unsigned char)((value->m8 & 0x8f) == 0xau));
    uint32_t value11 = 0;
    if ((0x8f & sfQuestArray.m8) == 9)
    {
        tmp2 = sfQuestArray.m0->m8;
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(sfQuestArray.m0, sfQuestArray.m10, 0, -1);
        Object4* value5 = (Object4*)BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
        Object5* obj = value5->m5a0;
        tmp3.m0 = &tmp2;
        tmp3.m8 = &sfQuestArray;
        uint32_t value10 = 0;
        if ((PipboyArray_GetSize(obj)) != 0)
        {
            int cur = 0;
            int result5;
            do
            {
                auto t1 = (void**)value5->m5a0->m18;
                PipboyQuestMenu_lambda_28924bb7_operator_call(&tmp3, (t1)[(unsigned int)cur]);
                result5 = PipboyArray_GetSize(value5->m5a0);
                cur = 1 + cur;
            } while (((unsigned int)(cur)) < (unsigned int)result5);
            value10 = (uint32_t)cur;
            value11 = value10;
        }
    }
    uint32_t flags = sfQuestArray.m8;
    if (0 != (((uint8_t)(flags >> 6) & 1)))
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sfQuestArray.m0, &sfQuestArray, sfQuestArray.m10);
    }
}
}   // namespace ns_PipboyQuestMenu_UpdateData

// @f4 0x140b99680  game/interface/menus/PipboyQuestMenu.cpp:102
namespace ns_PipboyQuestMenu_PopulateObjectivesData {
class PipboyQuestMenu;
struct Value;
struct Object2;
struct ObjectInterface;
struct Object4;
struct Object5;

struct Value
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    ObjectInterface* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct ObjectInterface
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x4f0];
    unsigned char m4f0; // +0x4f0
};

struct Object5
{
    void* m0; // +0x0
    uint32_t m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Locals
{
    uint32_t formID; // +0x0
    uint8_t pad0[0x4];
    uint32_t instance; // +0x8
    uint8_t pad1[0x4];
    void* oredText; // +0x10
    uint32_t textCount; // +0x18
    uint8_t pad2[0x4];
    void* tempValue; // +0x20
    uint32_t tempFlags; // +0x28
    uint8_t pad3[0x4];
    uint64_t tempData; // +0x30
    uint8_t pad4[0x8];
    void* objectiveData; // +0x40
    void* args[7]; // +0x48
};

extern Object4* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PipboyQuestData_ForEachQuest_lambda_5156f750(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void* Scaleform_GFx_Value_ObjectInterface_GetMember(void*, void*, const char*, void*, unsigned char);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, void*, const char*, void*, int64_t, uint8_t);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);
void* Scaleform_GFx_Value_ObjectInterface_RemoveElements(void*, void*, int, int);

void PipboyQuestMenu_PopulateObjectivesData(PipboyQuestMenu* apThis, Object2* arObjectiveArray, Value* arSelectedQuest, Object5* arQuestMenu)
{
    uint32_t questFlags = arSelectedQuest->m8 & 0x8f;
    if ((uint32_t)(questFlags - 8) <= 3)
    {
        uint32_t equestType;
        uint32_t tempData2;
        uint32_t tempData3;
        Locals loc;

        loc.tempValue = 0;
        loc.tempFlags = 0;
        equestType = QTYPE_NONE;
        Scaleform_GFx_Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "formID", &loc.tempValue, (unsigned char)(questFlags == 0xau));
        tempData2 = (uint32_t)loc.tempData;
        Scaleform_GFx_Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "instance", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        tempData3 = (uint32_t)loc.tempData;
        Scaleform_GFx_Value_ObjectInterface_GetMember(arSelectedQuest->m0, arSelectedQuest->m10, "type", &loc.tempValue, (unsigned char)((arSelectedQuest->m8 & 0x8f) == 0xau));
        equestType = (uint32_t)loc.tempData;
        loc.objectiveData = arObjectiveArray->m0->m8;
        Scaleform_GFx_Value_ObjectInterface_RemoveElements(arObjectiveArray->m0, arObjectiveArray->m10, 0, -1);
        loc.args[3] = &loc.oredText;
        loc.args[4] = &loc.objectiveData;
        loc.oredText = 0;
        loc.args[5] = &equestType;
        loc.textCount = 0;
        loc.args[6] = arObjectiveArray;
        loc.args[0] = &loc.formID;
        loc.instance = tempData3;
        loc.args[1] = &loc.instance;
        loc.args[2] = &loc.args[3];
        loc.formID = tempData2;
        PipboyQuestData_ForEachQuest_lambda_5156f750(&BSTSingletonSDMBase_pinstanceS_PipboyDataManager->m4f0, loc.args);
        Scaleform_GFx_Value_ObjectInterface_Invoke(arQuestMenu->m0, arQuestMenu->m10, 0, "onObjectivesReady", 0, 0, (unsigned char)((arQuestMenu->m8 & 0x8f) == 0xau));
        void* textValue = loc.oredText;
        if (loc.oredText != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, textValue, 0);
            loc.oredText = 0;
        }
        if (((uint8_t)(loc.tempFlags >> 6) & 1) != 0)
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(loc.tempValue, &loc.tempValue, (void*)loc.tempData);
        }
    }
}
}   // namespace ns_PipboyQuestMenu_PopulateObjectivesData

// @f4 0x140b99880  game/interface/menus/PipboyQuestMenu.cpp:81
namespace ns_PipboyQuestMenu_ToggleQuestActiveStatus {
// src: PC_PDB_2019 0x140b99880
namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pData, const char* name, Value* pval, bool isdobj) const throw();
        void ObjectRelease(Value* val, void* pData) throw();
    };
    union ValueUnion {
        unsigned int UInt;
        void* pData;
    };
    Value() throw() : pObjectInterface(0), Type(0) {}
    static bool TestFlag(unsigned f, int n) { return ((f >> n) & 1) != 0; }
    ~Value() throw() { if (TestFlag(Type, 6)) pObjectInterface->ObjectRelease(this, mValue.pData); }
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool GetMember(const char* name, Value* pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    unsigned int GetUInt() const { return mValue.UInt; }
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
} }

enum QUEST_TYPE { QT0 };
class QuestMenuUtils {
public:
    static void ToggleQuestActiveStatus(unsigned int uiFormID, unsigned int uiInstance, QUEST_TYPE eType) throw();
};

class PipboyQuestMenu {
public:
    void ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest);
};

void PipboyQuestMenu::ToggleQuestActiveStatus(Scaleform::GFx::Value& arSelectedQuest)
{
    Scaleform::GFx::Value tempVal;
    if ((arSelectedQuest.Type & 0x8f) != 0) {
        unsigned int uiFormID = 0;
        if (arSelectedQuest.GetMember("formID", &tempVal)) uiFormID = tempVal.GetUInt();
        unsigned int uiInstance = 0;
        if (arSelectedQuest.GetMember("instance", &tempVal)) uiInstance = tempVal.GetUInt();
        unsigned int uiType = 0;
        if (arSelectedQuest.GetMember("type", &tempVal)) uiType = tempVal.GetUInt();
        QuestMenuUtils::ToggleQuestActiveStatus(uiFormID, uiInstance, (QUEST_TYPE)uiType);
    }
}
}   // namespace ns_PipboyQuestMenu_ToggleQuestActiveStatus

// @f4 0x140b99990  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// PipboyQuestMenu_lambda_cbe13d4c_operator_call: notify the optional object, then report success.
int PipboyQuestMenu_lambda_cbe13d4c_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140b999c0  shared/tesforms/character/BGSBaseAlias.h:166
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
int PipboyQuestMenu_lambda_cbe13d4c_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x140b9a8a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyQuestMenu_lambda_1e738269_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyQuestMenu_lambda_1e738269_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyQuestMenu_lambda_1e738269_operator_call

// @f4 0x140b9a920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyQuestMenu_lambda_ba192902_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyQuestMenu_lambda_ba192902_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyQuestMenu_lambda_ba192902_operator_call

// @f4 0x140b9a9b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyQuestMenu_lambda_af191df9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyQuestMenu_lambda_af191df9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyQuestMenu_lambda_af191df9_operator_call

// @f4 0x140b9a9d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyQuestMenu_lambda_af191df9_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyQuestMenu_lambda_af191df9_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyQuestMenu_lambda_af191df9_helper_func_cdecl

// @f4 0x140b9aa20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyQuestMenu_lambda_4d2251e1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyQuestMenu_lambda_4d2251e1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyQuestMenu_lambda_4d2251e1_operator_call

// @f4 0x140b9aa70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyQuestMenu_lambda_4d2251e1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyQuestMenu_lambda_4d2251e1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyQuestMenu_lambda_4d2251e1_helper_func_cdecl

// @f4 0x140b9aaf0  game/interface/PipboyQuestData.h:141
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PipboyQuestMenu_lambda_5156f750_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b9aaf0 (function name and parameter)
// src: PDB 1.10.155 (class, struct, enum, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (BSFixedString equality comparison; the PDB does not list this operator)
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* const& apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, table, GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const typename TTraits::EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArray over kit base and allocator)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};


// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, Value; size 0x20)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    operator T() const { return Value; }

    T Value;
};

// src: PC_PDB_2019 0x140c04260 (GetSize); src: PDB 1.10.155 (base, Elements; size 0x80)
class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;  // 18
};

// src: PC_PDB_2019 0x140b8acf0, 0x140b99210; src: PDB 1.10.155 (base, MemberMap, GetPrimitiveMember, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    template <class T>
    T* GetMember(const BSFixedString& arName);

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
};

// Static keys in PipboyQuestData with no shared-map names (src: PDB 1.10.155)
extern BSFixedString PipboyQuestData_FormIDKeySC;  // PipboyQuestData::FormIDKeySC
extern BSFixedString PipboyQuestData_InstanceKeySC;  // PipboyQuestData::InstanceKeySC
extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;  // PipboyQuestData::ObjectiveArrayKeySC

// The inner lambda of PipboyQuestMenu::PopulateObjectivesData, written out as its closure because the checker binds only placeholders.
// src: PDB 1.10.155 (<lambda_bc6a57aae46b84ddc292930f65cd7e3e>::operator())
struct PopulateObjectivesVisit
{
    BSContainer::ForEachResult PipboyQuestMenu_lambda_bc6a57aa_operator_call(PipboyObject& arObjective) const;
};

// The lambda of PipboyQuestData::ForEachObjective, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_5156f7501fa7306a7ebfc1f26e59d5f3>)
struct ForEachObjectiveVisit
{
    unsigned int& auiQuestId;
    unsigned int& auiInstanceId;
    const PopulateObjectivesVisit& arFunc;

    // src: PC_PDB_2019 0x140b9aaf0 (<lambda_5156f7501fa7306a7ebfc1f26e59d5f3>::operator())
    BSContainer::ForEachResult PipboyQuestMenu_lambda_5156f750_operator_call(PipboyObject& arQuest) const;
};

BSContainer::ForEachResult ForEachObjectiveVisit::PipboyQuestMenu_lambda_5156f750_operator_call(PipboyObject& arQuest) const
{
    if (auiQuestId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_FormIDKeySC) &&
        auiInstanceId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_InstanceKeySC))
    {
        PipboyArray* pObjectives = arQuest.GetMember<PipboyArray>(PipboyQuestData_ObjectiveArrayKeySC);
        for (int i = static_cast<int>(pObjectives->GetSize()) - 1; i >= 0; --i)
        {
            arFunc.PipboyQuestMenu_lambda_bc6a57aa_operator_call(*static_cast<PipboyObject*>(pObjectives->Elements[i]));
        }
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyQuestMenu_lambda_5156f750_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b9ac10  game/interface/PipboyQuestData.h:139
namespace ns_PipboyQuestData_ForEachObjective_lambda_bc6a57aa {
struct Args {
    int* first;
    int* second;
    void* third;
};

void PipboyQuestData_ForEachQuest_lambda_5156f750(void* self, Args* args);

void PipboyQuestData_ForEachObjective_lambda_bc6a57aa(void* self, int auiQuestId, int auiInstanceId, void* arFunc)
{
    Args args;
    args.first = &auiQuestId;
    args.second = &auiInstanceId;
    args.third = arFunc;
    PipboyQuestData_ForEachQuest_lambda_5156f750(self, &args);
}
}   // namespace ns_PipboyQuestData_ForEachObjective_lambda_bc6a57aa

// @f4 0x140b9ac50  game/interface/PipboyQuestData.h:126
namespace ns_PipboyQuestData_ForEachQuest_lambda_28924bb7 {
struct PipboyArray
{
    char pad00[0x18];
    void** items;           // 0x18
};

uint32_t ReadValue28(const PipboyArray* object) throw();

void PipboyQuestMenu_lambda_28924bb7_operator_call(void* target, void* item) throw();

class PipboyQuestData
{
public:
    void PipboyQuestData_ForEachQuest_lambda_28924bb7(void* target);

    char pad00[0xb0];
    PipboyArray* rQuestArray;    // 0xb0
};

void PipboyQuestData::PipboyQuestData_ForEachQuest_lambda_28924bb7(void* arFunc)
{
    for (uint32_t i = 0; i < ReadValue28(rQuestArray); ++i)
        PipboyQuestMenu_lambda_28924bb7_operator_call(arFunc, rQuestArray->items[i]);
}
}   // namespace ns_PipboyQuestData_ForEachQuest_lambda_28924bb7

// @f4 0x140b9acc0  game/interface/PipboyQuestData.h:126
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PipboyQuestData_ForEachQuest_lambda_5156f750 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy; the parameter names are ours
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, table, GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const typename TTraits::EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArray over kit base and allocator)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};


// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, Value; size 0x20)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    operator T() const { return Value; }

    T Value;
};

// src: PC_PDB_2019 0x140c04260 (GetSize); src: PDB 1.10.155 (base, Elements; size 0x80)
class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;  // 18
};

// src: PDB 1.10.155 (base, MemberMap, GetPrimitiveMember, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
};

// Static keys in PipboyQuestData with no shared-map names, const as the PDB declares them (src: PDB 1.10.155)
extern const BSFixedString PipboyQuestData_FormIDKeySC;  // PipboyQuestData::FormIDKeySC
extern const BSFixedString PipboyQuestData_InstanceKeySC;  // PipboyQuestData::InstanceKeySC
extern const BSFixedString PipboyQuestData_ObjectiveArrayKeySC;  // PipboyQuestData::ObjectiveArrayKeySC

// The inner lambda of PipboyQuestMenu::PopulateObjectivesData, written out as its closure because the checker binds only placeholders.
// src: PDB 1.10.155 (<lambda_bc6a57aae46b84ddc292930f65cd7e3e>::operator())
struct PopulateObjectivesVisit
{
    BSContainer::ForEachResult PipboyQuestMenu_lambda_bc6a57aa_operator_call(PipboyObject& arObjective) const;
};

// The lambda of PipboyQuestData::ForEachObjective, written out as the closure the compiler generates (its captures and its call operator).
// src: PDB 1.10.155 (captures and call operator of <lambda_5156f7501fa7306a7ebfc1f26e59d5f3>)
struct ForEachObjectiveVisit
{
    unsigned int& auiQuestId;
    unsigned int& auiInstanceId;
    const PopulateObjectivesVisit& arFunc;

    BSContainer::ForEachResult operator()(PipboyObject& arQuest) const
    {
        if (auiQuestId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_FormIDKeySC) &&
            auiInstanceId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_InstanceKeySC))
        {
            PipboyArray* pObjectives = arQuest.GetMember<PipboyArray>(PipboyQuestData_ObjectiveArrayKeySC);
            for (int i = static_cast<int>(pObjectives->GetSize()) - 1; i >= 0; --i)
            {
                arFunc.PipboyQuestMenu_lambda_bc6a57aa_operator_call(*static_cast<PipboyObject*>(pObjectives->Elements[i]));
            }
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (class PipboyQuestData: rQuestArray, ForEachQuest)
class PipboyQuestData
{
public:
    // src: PDB 1.10.155 (PipboyQuestData::ForEachQuest<<lambda_5156f7501fa7306a7ebfc1f26e59d5f3> >)
    void ForEachQuest(const ForEachObjectiveVisit& arFunc) const;

private:
    unsigned char gap0000[0xb0];
    PipboyArray& rQuestArray;
};

void PipboyQuestData::ForEachQuest(const ForEachObjectiveVisit& arFunc) const
{
    for (unsigned int i = 0; i < rQuestArray.GetSize(); ++i)
    {
        arFunc(*static_cast<PipboyObject*>(rQuestArray.Elements[i]));
    }
}
}   // namespace ns_PipboyQuestData_ForEachQuest_lambda_5156f750
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b9aea0  game/interface/PipboyObject.h:126
namespace ns_PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_int_PipboyQuestMenu

// @f4 0x140b9af30  game/interface/PipboyObject.h:126
namespace ns_PipboyObject_GetPrimitiveMember_BSFixedString {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_PipboyObject_GetPrimitiveMember_BSFixedString

// @f4 0x140b9afc0  game/interface/PipboyPrimitiveValue.h:111
void BSFixedString_ctor_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_BSFixedString_operator_cast_BSFixedString(char* arg0, char* arg1)
{
    BSFixedString_ctor_2(arg1, (arg0 + 0x18));
    return arg1;
}

// @f4 0x140b9afe0
namespace ns_PipboyQuestMenu_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PipboyValueChangedEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPipboyValueChangedEvent@@@@)
template <>
class BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVPipboySubMenu@@)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent> {
public:
    virtual ~PipboySubMenu() {}
};

// src: RTTI (.?AVPipboyQuestMenu@@)
class PipboyQuestMenu : public PipboySubMenu {
public:
    virtual ~PipboyQuestMenu() {}
};

// src: RTTI (slot 0 of PipboyQuestMenu's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyQuestMenu* object, unsigned int flags)
{
    object->PipboyQuestMenu::~PipboyQuestMenu();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyQuestMenu_scalar_deleting_dtor

// @f4 0x142a88990  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu

// @f4 0x142a889c0  bsmain/bspointerhandlemanager.h:614
// src: reasoned - static-init thunk: hands the object at BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock to BSReadWriteLock_ctor.
extern "C" char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PipboyQuestMenu()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a889d0  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142a88a20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu

// @f4 0x142a88a30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu

// @f4 0x142a88a40  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyQuestMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyQuestMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyQuestMenu);
}

// @f4 0x142a88a50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyQuestMenu {
extern float DEG_1_PipboyQuestMenu;
extern float DEG_15_PipboyQuestMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PipboyQuestMenu()
{
    DEG_15_PipboyQuestMenu = DEG_1_PipboyQuestMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PipboyQuestMenu

// @f4 0x142a88a70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyQuestMenu {
extern float DEG_TO_RAD_PipboyQuestMenu;
extern float DEG_1_PipboyQuestMenu;

void init_DEG_1_PipboyQuestMenu()
{
    DEG_1_PipboyQuestMenu = DEG_TO_RAD_PipboyQuestMenu;
}
}   // namespace ns_init_DEG_1_PipboyQuestMenu

// @f4 0x142a88a90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyQuestMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyQuestMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyQuestMenu, 0);
}

// @f4 0x142a88aa0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyQuestMenu {
extern float fHk2BSScaleSC_PipboyQuestMenu;
extern float fBS2HkScaleSC_PipboyQuestMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PipboyQuestMenu()
{
    fBS2HkScaleSC_PipboyQuestMenu = 1.0f / fHk2BSScaleSC_PipboyQuestMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyQuestMenu

// @f4 0x142a88ac0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestMenu {
extern float DEG_15_PipboyQuestMenu;
extern float fMaxAngleToConsiderForwardC_PipboyQuestMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestMenu()
{
    fMaxAngleToConsiderForwardC_PipboyQuestMenu = DEG_15_PipboyQuestMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyQuestMenu

// @f4 0x142a88ae0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyQuestMenu {
extern float DEG_1_PipboyQuestMenu;
extern float fSmallAngleS_PipboyQuestMenu;

void init_Movement_Constants_fSmallAngleS_PipboyQuestMenu()
{
    fSmallAngleS_PipboyQuestMenu = DEG_1_PipboyQuestMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyQuestMenu

// @f4 0x142a88b00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestMenu {
extern float DEG_1_PipboyQuestMenu;
extern float fSmallAngleSpeedS_PipboyQuestMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestMenu()
{
    fSmallAngleSpeedS_PipboyQuestMenu = DEG_1_PipboyQuestMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyQuestMenu

// @f4 0x142a88b20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyQuestMenu {
struct Scale3
{
    float x;
    float y;
    float z;
};

extern float fBS2HkScaleSC_PipboyQuestMenu;
extern Scale3 vBS2HkScaleSC_PipboyQuestMenu;

void init_bhkConvert_vBS2HkScaleSC_PipboyQuestMenu()
{
    const float scale = fBS2HkScaleSC_PipboyQuestMenu;
    vBS2HkScaleSC_PipboyQuestMenu.x = scale;
    vBS2HkScaleSC_PipboyQuestMenu.y = scale;
    vBS2HkScaleSC_PipboyQuestMenu.z = scale;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyQuestMenu

// @f4 0x142a88b50  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_PipboyQuestMenu;
extern float vHk2BSScaleSC_PipboyQuestMenu;
extern float vHk2BSScaleSC_m128_f32_1_PipboyQuestMenu;
extern float vHk2BSScaleSC_m128_f32_2_PipboyQuestMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PipboyQuestMenu()
{
    vHk2BSScaleSC_PipboyQuestMenu = fHk2BSScaleSC_PipboyQuestMenu;
    vHk2BSScaleSC_m128_f32_1_PipboyQuestMenu = fHk2BSScaleSC_PipboyQuestMenu;
    vHk2BSScaleSC_m128_f32_2_PipboyQuestMenu = fHk2BSScaleSC_PipboyQuestMenu;
}

// @f4 0x142bcf450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyQuestMenu

// @f4 0x142bcf4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PipboyQuestMenu

// @f4 0x142bcf4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PipboyQuestMenu

// @f4 0x142bcf4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyQuestMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyQuestMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PipboyQuestMenu
