// Functions of game/misc/MiscStatsSL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "BSFixedString.h"

// @f4 0x140d557a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MiscStatsSL_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MiscStatsSL_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MiscStatsSL_lambda_3917b636_operator_call

// @f4 0x140d557f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStatsSL_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MiscStatsSL_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MiscStatsSL_lambda_4b841932_operator_call

// @f4 0x140d55840  game/misc/MiscStatsSL.cpp:51
namespace ns_MiscStatManager_Revert {
// vftable of MiscStatManager::`anonymous namespace'::RevertStatVisitor.  src: RTTI
extern const void* const MiscStatManager_RevertStatVisitor_vftable[];

// src: RTTI - MiscStatManager::`anonymous namespace'::RevertStatVisitor (only a vftable).
struct LocalRevertStatVisitor {
    const void* const* vftable;
};
// Visit every misc stat.
void MiscStatManager_VisitStats(LocalRevertStatVisitor* visitor);

// src: RTTI - revert every misc stat.
void MiscStatManager_Revert()
{
    LocalRevertStatVisitor visitor;
    visitor.vftable = MiscStatManager_RevertStatVisitor_vftable;
    MiscStatManager_VisitStats(&visitor);
}
}   // namespace ns_MiscStatManager_Revert

// @f4 0x140d55870  game/misc/MiscStatsSL.cpp:59
namespace ns_MiscStatManager_SaveGame {
struct BGSSaveGameBuffer;
struct Visitor;
struct Num;

struct BGSSaveGameBuffer
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    unsigned int m10; // +0x10
    int m14; // +0x14
};

struct Visitor
{
    void* m0; // +0x0
    void* visited; // +0x8
};

struct Num
{
    volatile unsigned int value; // +0x0
};

extern unsigned char MiscStatManager_SaveStatVisitor_vftable[];
void* MiscStatManager_VisitStats(void*);
unsigned int MiscStatManager_GetNumberOfStats(void*);
void* BGSSaveGameBuffer_ExpandBuffer(void*, int);

void MiscStatManager_SaveGame(BGSSaveGameBuffer& arSaveGameBuffer)
{
    Visitor visit;
    Num uiNum;
    unsigned int result = MiscStatManager_GetNumberOfStats(&arSaveGameBuffer);
    uiNum.value = result;
    int value2 = arSaveGameBuffer.m14 + 4;
    if ((unsigned int)value2 > arSaveGameBuffer.m10)
    {
        BGSSaveGameBuffer_ExpandBuffer(&arSaveGameBuffer, value2);
    }
    auto t1 = arSaveGameBuffer.m14;
    (*(int*)((uint8_t*)arSaveGameBuffer.m8 + ((unsigned int)t1))) = result;
    arSaveGameBuffer.m14 = value2;
    visit.visited = &arSaveGameBuffer;
    visit.m0 = MiscStatManager_SaveStatVisitor_vftable;
    MiscStatManager_VisitStats(&visit);
}
}   // namespace ns_MiscStatManager_SaveGame

// @f4 0x140d559c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MiscStatsSL_lambda_e694686e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MiscStatsSL_lambda_e694686e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MiscStatsSL_lambda_e694686e_operator_call

// @f4 0x140d55a40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MiscStatsSL_lambda_00234749_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MiscStatsSL_lambda_00234749_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MiscStatsSL_lambda_00234749_operator_call

// @f4 0x140d55ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStatsSL_lambda_8e81a50d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MiscStatsSL_lambda_8e81a50d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MiscStatsSL_lambda_8e81a50d_operator_call

// @f4 0x140d55af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStatsSL_lambda_8e81a50d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool MiscStatsSL_lambda_8e81a50d_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_MiscStatsSL_lambda_8e81a50d_helper_func_cdecl

// @f4 0x140d55b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MiscStatsSL_lambda_129e58cb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MiscStatsSL_lambda_129e58cb_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MiscStatsSL_lambda_129e58cb_operator_call

// @f4 0x140d55b90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MiscStatsSL_lambda_129e58cb_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140d55c20  game/misc/MiscStatsSL.cpp:42
char* BSFixedString_QString(char*);
void MiscStatManager_SetStat(uint32_t, char*, char*, uint32_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t MiscStatManager_RevertStatVisitor_Visit(char* self, char* arStatID, char* arDisplayName, uint32_t aeType)
{
    char* result1 = BSFixedString_QString(arDisplayName);
    MiscStatManager_SetStat(aeType, arStatID, result1, 0, 0x1);
    return 1;
}

// @f4 0x140d55c60  game/misc/MiscStatsSL.cpp:24
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BGSSaveGameBuffer: the data at 0x8, its capacity at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveString(const char* apString, unsigned int auiMaxLength) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiCapacity)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&pData[uiPosition]) = kValue;
        uiPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* pData;                // 0x08
    unsigned int uiCapacity;    // 0x10
    unsigned int uiPosition;    // 0x14
};

namespace MiscStatManager
{
    enum MISC_STAT_TYPE
    {
    };

    // src: PC_PDB_2019 (MiscStatManager::MiscStatVisitor)
    class MiscStatVisitor
    {
    public:
        virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType) = 0;
    };

    namespace
    {
        // Saves each stat: its name, its type and its value (the buffer at 0x8).
        class SaveStatVisitor : public MiscStatVisitor
        {
        public:
            virtual BSContainer::ForEachResult Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType);

            BGSSaveGameBuffer* pBuffer;   // 0x08
        };

        // src: PC_PDB_2019 0x140d55c60
        BSContainer::ForEachResult SaveStatVisitor::Visit(const BSFixedString& arStatID, const BSFixedString& arCategory, MISC_STAT_TYPE aeType, int iValue, bool statType)
        {
            pBuffer->SaveString(arStatID.QString(), 0);
            pBuffer->SaveData(static_cast<unsigned char>(aeType));
            pBuffer->SaveData(iValue);
            return BSContainer::Continue;
        }
    }
}

// @f4 0x142aa3730  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MiscStatsSL {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MiscStatsSL();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MiscStatsSL() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MiscStatsSL);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MiscStatsSL

// @f4 0x142aa3760  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MiscStatsSL()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa3770  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL

// @f4 0x142aa3780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL

// @f4 0x142aa3790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL

// @f4 0x142aa37a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MiscStatsSL {
extern float DEG_1_MiscStatsSL;
extern float real_41700000;
extern float DEG_15_MiscStatsSL;

void init_DEG_15_MiscStatsSL()
{
	DEG_15_MiscStatsSL = real_41700000 * DEG_1_MiscStatsSL;
}
}   // namespace ns_init_DEG_15_MiscStatsSL

// @f4 0x142aa37c0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_MiscStatsSL;
extern float DEG_1_MiscStatsSL;

void init_DEG_1_MiscStatsSL()
{
    DEG_1_MiscStatsSL = DEG_TO_RAD_MiscStatsSL;
}

// @f4 0x142aa37e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MiscStatsSL[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MiscStatsSL()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MiscStatsSL, 0);
}

// @f4 0x142aa37f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MiscStatsSL {
extern float fHk2BSScaleSC_MiscStatsSL;
extern float fBS2HkScaleSC_MiscStatsSL;

float init_bhkConvert_fBS2HkScaleSC_MiscStatsSL()
{
    fBS2HkScaleSC_MiscStatsSL = 1.0f / fHk2BSScaleSC_MiscStatsSL;
    return 1.0f / fHk2BSScaleSC_MiscStatsSL;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MiscStatsSL

// @f4 0x142aa3810  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MiscStatsSL {
extern float DEG_15_MiscStatsSL;
extern float fMaxAngleToConsiderForwardC_MiscStatsSL;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MiscStatsSL()
{
    fMaxAngleToConsiderForwardC_MiscStatsSL = DEG_15_MiscStatsSL;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MiscStatsSL

// @f4 0x142aa3830  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MiscStatsSL {
extern float DEG_1_MiscStatsSL;
extern float fSmallAngleS_MiscStatsSL;

void init_Movement_Constants_fSmallAngleS_MiscStatsSL()
{
    fSmallAngleS_MiscStatsSL = DEG_1_MiscStatsSL;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MiscStatsSL

// @f4 0x142aa3850  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MiscStatsSL {
extern float DEG_1_MiscStatsSL;
extern float fSmallAngleSpeedS_MiscStatsSL;

void init_Movement_Constants_fSmallAngleSpeedS_MiscStatsSL()
{
    fSmallAngleSpeedS_MiscStatsSL = DEG_1_MiscStatsSL;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MiscStatsSL

// @f4 0x142aa3870  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MiscStatsSL {
extern float fBS2HkScaleSC_MiscStatsSL;
extern float vBS2HkScaleSC_MiscStatsSL;
extern float vBS2HkScaleSC_m128_f32_1_MiscStatsSL;
extern float vBS2HkScaleSC_m128_f32_2_MiscStatsSL;

void init_bhkConvert_vBS2HkScaleSC_MiscStatsSL()
{
	vBS2HkScaleSC_MiscStatsSL = fBS2HkScaleSC_MiscStatsSL;
	vBS2HkScaleSC_m128_f32_1_MiscStatsSL = fBS2HkScaleSC_MiscStatsSL;
	vBS2HkScaleSC_m128_f32_2_MiscStatsSL = fBS2HkScaleSC_MiscStatsSL;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MiscStatsSL

// @f4 0x142aa38a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MiscStatsSL {
extern float fHk2BSScaleSC_MiscStatsSL;
extern float vHk2BSScaleSC_MiscStatsSL;
extern float vHk2BSScaleSC_m128_f32_1_MiscStatsSL;
extern float vHk2BSScaleSC_m128_f32_2_MiscStatsSL;

void init_bhkConvert_vHk2BSScaleSC_MiscStatsSL()
{
	vHk2BSScaleSC_MiscStatsSL = fHk2BSScaleSC_MiscStatsSL;
	vHk2BSScaleSC_m128_f32_1_MiscStatsSL = fHk2BSScaleSC_MiscStatsSL;
	vHk2BSScaleSC_m128_f32_2_MiscStatsSL = fHk2BSScaleSC_MiscStatsSL;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MiscStatsSL

// @f4 0x142bdc3d0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MiscStatsSL()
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

// @f4 0x142bdc430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MiscStatsSL

// @f4 0x142bdc440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MiscStatsSL

// @f4 0x142bdc450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MiscStatsSL
