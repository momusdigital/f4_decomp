// Functions of shared/pathfinding/pathing/PathingCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstdint>
#include "shared/BSTFactoryManager.h"
#include "shared/BSTScatterTable.h"
#include "shared/FactoryMapEntry.h"
#include "shared/IBSTCreator.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnerStandIn.h"
#include "shared/PathingCellInfo.h"
#include "shared/PolymorphicObject.h"
#include "shared/Form.h"
#include "TESForm.h"
#include "types/BSPathingCell.h"
#include "types/PathingCell.h"
#include "shared/ScatterEntry.h"
#include "types/TESObjectCELL.h"
#include "types/MemoryManager.h"
#include "enums/BSCRC32.h"

// @f4 0x140776160  shared/pathfinding/pathing/PathingCell.cpp:38
namespace ns_PathingCell_ctor {
struct Position {
    uint32_t x;
    uint32_t y;
};

class CellBase {
public:
    CellBase()
    {
        zero = 0;
    }
    uint32_t zero;
    uint32_t spare;
};

class PathingCell : public CellBase {
public:
    PathingCell(const Position* pos);
    virtual ~PathingCell();
    uint32_t left;
    uint32_t top;
};

PathingCell::PathingCell(const Position* arInfo)
    : CellBase()
{
    left = arInfo->x;
    top = arInfo->y;
}
}   // namespace ns_PathingCell_ctor

// @f4 0x140776190  shared/pathfinding/pathing/PathingCell.cpp:44
// The destructor of BSPathingCell: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)


BSPathingCell::~BSPathingCell()
{
}

// @f4 0x1407761b0  shared/pathfinding/pathing/PathingCell.cpp:50
namespace ns_PathingCell_GetClassType {
extern int icrc_PathingCell;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingCell_GetClassType()
{
    if (icrc_PathingCell == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingCell;
}
}   // namespace ns_PathingCell_GetClassType

// @f4 0x1407761f0  shared/pathfinding/pathing/PathingCell.cpp:60
namespace ns_PathingCell_GetType {
extern int icrc_PathingCell;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingCell_GetType()
{
    if (icrc_PathingCell == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return icrc_PathingCell;
}
}   // namespace ns_PathingCell_GetType

// @f4 0x140776230  shared/pathfinding/pathing/PathingCell.cpp:151
namespace ns_PathingCell_Write {
// PathingCell stand-in: only the two fields this function reads.
struct PathingCell {
    void* vtable_0;
    uint64_t field_8;
    int Info_WorldSpaceID;
    int Info_CellID;
};

// Stand-in for the visitor passed in: only the two virtual slots this function calls, in order.
struct BSPathingStreamWrite {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(int value);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11(int value);
};

void PathingCell_Write(const PathingCell* cell, BSPathingStreamWrite& arStream) {
    arStream.VirtualSlot11(cell->Info_WorldSpaceID);
    if (cell->Info_WorldSpaceID != 0) {
        return arStream.VirtualSlot5(cell->Info_CellID);
    }
    return arStream.VirtualSlot11(cell->Info_CellID);
}
}   // namespace ns_PathingCell_Write

// @f4 0x140776280  shared/pathfinding/pathing/PathingCell.cpp:164
namespace ns_PathingCell_Read {
class PathingCell;
class PathingCellManager;

// A pathing stream as read here: slot 5 reads a form id, slot 11 a form id with a "none" flag, slot 12 a raw id,
// slot 17 gives the stream's type id.
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void ReadFormID(uint32_t* id);                     // 5
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void ReadFormIDOrNone(uint32_t* id, bool* none);  // 11
    virtual void ReadRawID(uint32_t* id);                      // 12
    virtual void DoReadPathingRequest();
    virtual void DoReadPathingSolution();
    virtual void DoReadPlayIdleResult();
    virtual void Unk16();
    virtual uint32_t GetTypeID();                              // 17
};

// The ids a pathing cell is keyed by.
struct PathingCell {
    char unk00[0x10];      // 00
    uint32_t Info_WorldSpaceID;      // 10
    uint32_t Info_iCellKey;       // 14
};

extern uint32_t PathingStreamMasterFileRead_GetClassType_icrc;                  // the "PathingStreamMasterFileRead" type id, made on first use
extern PathingCellManager* BSTSingletonSDMBase_pinstanceS_Pathing;       // the pathing cell manager

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // registers a stream type name
void* Pathing_GetFormByNumericID(PathingCellManager* manager, uint32_t id);                // a known pathing cell, or NULL

// The id of master-file pathing streams (registered on first use).
inline uint32_t PathingMasterFileReadType()
{
    if (!PathingStreamMasterFileRead_GetClassType_icrc) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&PathingStreamMasterFileRead_GetClassType_icrc, "PathingStreamMasterFileRead", NULL, NULL);
    }
    return PathingStreamMasterFileRead_GetClassType_icrc;
}

// src: RTTI .?AVPathingCell@@, virtual function slot 3; the real name is not known yet.
// Loads the cell's ids: an exterior cell (no worldspace) reads a raw cell id, an interior one a form id; when the
// stream is not a master-file stream, an id the cell manager does not know is cleared.
void PathingCell_Read(PathingCell* ids, BSPathingStreamRead& stream)
{
    bool none = false;
    uint32_t id;
    stream.ReadFormIDOrNone(&id, &none);
    ids->Info_WorldSpaceID = id;
    uint32_t cellID;
    if (!id && !none) {
        stream.ReadRawID(&cellID);
        const uint32_t masterType = PathingMasterFileReadType();
        if (stream.GetTypeID() != masterType && !Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, cellID)) {
            ids->Info_iCellKey = 0;
            return;
        }
        ids->Info_iCellKey = cellID;
        return;
    }
    stream.ReadFormID(&cellID);
    ids->Info_iCellKey = cellID;
    const uint32_t masterType = PathingMasterFileReadType();
    if (stream.GetTypeID() != masterType && !Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, id)) {
        ids->Info_WorldSpaceID = 0;
    }
}
}   // namespace ns_PathingCell_Read

// @f4 0x1407763b0  shared/pathfinding/pathing/PathingCell.cpp:198
struct Cls {
    uint8_t unk00[0x10];
    uint32_t field10;
    uint32_t field14;
};

extern "C" void PathingCell_FixupNumericID(Cls* self, void* obj)
{
    uint32_t value = self->field10;
    if (value != 0) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<Fn>(vtable[1])(obj, &value);
        self->field10 = value;
    } else {
        value = self->field14;
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*Fn)(void*, uint32_t*);
        reinterpret_cast<Fn>(vtable[1])(obj, &value);
        self->field14 = value;
    }
}

// @f4 0x140776410  shared/pathfinding/pathing/PathingCell.cpp:219
namespace ns_PathingCell_GetParentSpace {
extern "C" void* Pathing_GetFormByNumericID(void* self, uint32_t id);
extern "C" void* BSTSingletonSDMBase_pinstanceS_Pathing;

struct PathingCell {
    uint64_t unk00;
    uint32_t uiRefCount;
    uint32_t unk0c;
    uint32_t Info_WorldSpaceID;
    uint32_t Info_iCellKey;
};

extern "C" void* PathingCell_GetParentSpace(const PathingCell* self)
{
    uint32_t id = self->Info_WorldSpaceID;
    if (id == 0) {
        id = self->Info_iCellKey;
    }
    void* result = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, id);
    if (result != nullptr) {
        uint8_t type = *(reinterpret_cast<uint8_t*>(result) + 0x1A);
        if (type != 0x3F && type != 0x4A) {
            result = nullptr;
        }
    }
    return result;
}
}   // namespace ns_PathingCell_GetParentSpace

// @f4 0x140776450  shared/pathfinding/pathing/PathingCell.cpp:238
namespace ns_PathingCell_GetWorldSpace {
uint64_t Pathing_GetFormByNumericID(uint64_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_Pathing;

uint64_t PathingCell_GetWorldSpace(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_Pathing;
    const uint64_t callResult1 = Pathing_GetFormByNumericID(value2, value1);
    if (!(callResult1 == 0)) {
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x1a);
        return (value4 == 0x4a) ? callResult1 : static_cast<uint64_t>(0);
    }
    return callResult1;
}
}   // namespace ns_PathingCell_GetWorldSpace

// @f4 0x140776490  shared/pathfinding/pathing/PathingCell.cpp:248
namespace ns_PathingCell_GetInteriorCell {
extern "C" void* Pathing_GetFormByNumericID(void* self, uint32_t id);
extern "C" void* BSTSingletonSDMBase_pinstanceS_Pathing;

struct PathingCell {
    uint64_t unk00;
    uint32_t uiRefCount;
    uint32_t unk0c;
    uint32_t Info_WorldSpaceID;
    uint32_t Info_iCellKey;
};

extern "C" void* PathingCell_GetInteriorCell(const PathingCell* self)
{
    void* result = nullptr;
    if (self->Info_WorldSpaceID == 0) {
        void* obj = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, self->Info_iCellKey);
        if (obj != nullptr && *(reinterpret_cast<uint8_t*>(obj) + 0x1A) == 0x3F) {
            result = obj;
        }
    }
    return result;
}
}   // namespace ns_PathingCell_GetInteriorCell

// @f4 0x1407764d0  shared/pathfinding/pathing/PathingCell.cpp:263
namespace ns_PathingCell_GetExteriorCell {

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

Form* Pathing_GetFormByNumericID(void* manager, uint32_t id);
void*           TESWorldSpace_GetCellFromKey(Form* form, uint32_t index);

struct PathingCell
{
    void* PathingCell_GetExteriorCell() const;

    uint8_t  unk00[0x10];
    uint32_t Info_WorldSpaceID; // 0x10
    uint32_t Info_iCellKey;  // 0x14
};

void* PathingCell::PathingCell_GetExteriorCell() const
{
    if (Info_WorldSpaceID)
    {
        Form* form = Pathing_GetFormByNumericID(BSTSingletonSDMBase_pinstanceS_Pathing, Info_WorldSpaceID);
        if (form)
        {
            Form* typed = form->formType == 0x4a ? form : NULL;
            if (typed)
            {
                return TESWorldSpace_GetCellFromKey(typed, Info_iCellKey);
            }
        }
    }
    return NULL;
}
}   // namespace ns_PathingCell_GetExteriorCell

// @f4 0x140776520  shared/pathfinding/pathing/PathingCell.cpp:278


class TESWorldSpace : public TESForm
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

template <typename T>
inline T* FormCast(TESForm* apForm, uint8_t acFormType)
{
    if (apForm)
    {
        return (apForm->cFormType == acFormType) ? static_cast<T*>(apForm) : 0;
    }
    return 0;
}



// src: PC_PDB_2019 0x140776520
TESObjectCELL* PathingCell::GetCell() const
{
    if (Info.uiWorldSpaceID != 0)
    {
        TESWorldSpace* pWorldSpace = FormCast<TESWorldSpace>(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(Info.uiWorldSpaceID), 0x4a);
        return pWorldSpace ? pWorldSpace->GetCellFromKey(Info.uiCellID) : 0;
    }
    return FormCast<TESObjectCELL>(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(Info.uiCellID), 0x3f);
}

// @f4 0x1407765a0  shared/pathfinding/pathing/PathingCell.cpp:68
namespace ns_PathingCell_IsEqual {
extern uint32_t icrc_PathingCell;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeId, const char* name, uint32_t a, uint32_t b);

struct PathingCellHandle;

class PathingCell {
public:
    virtual void cellSlot0() = 0;
    virtual uint32_t GetType() const = 0;

    int uiRefCount;
    int unk0C;
    int gridX;
    int gridY;

    bool operator==(const PathingCellHandle& other) const;
};

struct PathingCellHandle {
    PathingCell* cell;
};

// src: RTTI (slot 5 of ??_7PathingCell@@6B@); equality of two pathing cells.
bool PathingCell::operator==(const PathingCellHandle& other) const {
    PathingCell* p = other.cell;
    if (p != this) {
        if (p) {
            uint32_t type = icrc_PathingCell;
            if (!type) {
                BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
                type = icrc_PathingCell;
            }
            if (p->GetType() != type || other.cell->gridX != gridX || other.cell->gridY != gridY)
                return false;
        } else {
            return false;
        }
    }
    return true;
}
}   // namespace ns_PathingCell_IsEqual

// @f4 0x1407766e0  shared/pathfinding/pathing/PathingCell.cpp:88
namespace ns_PathingCell_GetBhkWorld {
void* PathingCell_GetCell(void);
void TESObjectCELL_GetbhkWorld(void*);

void PathingCell_GetBhkWorld(void)
{
    void* result = PathingCell_GetCell();
    if (result != 0)
    {
        TESObjectCELL_GetbhkWorld(result);
    }
}
}   // namespace ns_PathingCell_GetBhkWorld

// @f4 0x140776710  shared/pathfinding/pathing/PathingCell.cpp:100
namespace ns_PathingCell_QValid {
// src: reasoned name
struct PathingCell {
    char unknown000[0x10];
    uint32_t Info_WorldSpaceID;
    uint32_t Info_iCellKey;

    bool PathingCell_QValid() const;
};

// True when either count is non-zero.
bool PathingCell::PathingCell_QValid() const
{
    return Info_WorldSpaceID != 0 || Info_iCellKey != 0;
}
}   // namespace ns_PathingCell_QValid

// @f4 0x140776730  shared/pathfinding/pathing/PathingCell.cpp:111
namespace ns_PathingCell_QAttached {
struct Result0;

struct Result0
{
	char pad00[0x44];
	unsigned char u44;
};

Result0* PathingCell_GetCell();

unsigned char PathingCell_QAttached()
{
	Result0* cell = PathingCell_GetCell();
	Result0* v0 = cell;
	if (v0)
	{
	if (v0->u44 == 8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_PathingCell_QAttached

// @f4 0x140776760  shared/pathfinding/pathing/PathingCell.cpp:122
namespace ns_PathingCell_QLoaded {
// Returns the current object.  src: reasoned name
extern "C" void* PathingCell_GetCell();

// The object being tested.  src: reasoned name
struct Object
{
    char pad000[0x44];
    unsigned char m_uc44;  // 0x44
};

// Reports whether the object's type is one of the accepted kinds.
// src: reasoned name
bool PathingCell_QLoaded()
{
    Object* obj = (Object*)PathingCell_GetCell();
    if (obj != NULL)
    {
        unsigned char type = obj->m_uc44;
        if (type == 4 || (unsigned char)(type - 7) <= 1)
            return true;
    }
    return false;
}
}   // namespace ns_PathingCell_QLoaded

// @f4 0x140776790  shared/pathfinding/pathing/PathingCell.cpp:132
namespace ns_PathingCell_IsInSameSpace {
// src: PC_PDB_2019 0x140776790

namespace BSCRC32
{
    enum ForceCaseMode
    {
        FORCE_CASE_NONE = 0
    };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
}

extern "C" unsigned int icrc_PathingCell;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual unsigned int QType() const;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const = 0;
    volatile long uiRefCount;
};

class PathingCell : public BSPathingCell
{
public:
    static unsigned int QClassType()
    {
        if (!icrc_PathingCell) {
            BSCRC32::GenerateCRC(icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
        }
        return icrc_PathingCell;
    }

    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const;

    PathingCellInfo Info;   // +0x10
};

template <class T>
__forceinline const T* PathingCellCast(const BSTSmartPointer<BSPathingCell>& arspCell)
{
    if (arspCell.get() && arspCell.get()->QType() == T::QClassType()) {
        return static_cast<const T*>(arspCell.get());
    }
    return 0;
}

bool PathingCell::IsInSameSpace(const BSTSmartPointer<BSPathingCell>& aspOtherCell) const
{
    const PathingCell* pOther = PathingCellCast<PathingCell>(aspOtherCell);
    bool bResult = pOther != 0;
    if (bResult) {
        if (!Info.uiWorldSpaceID) {
            bResult = Info.uiCellID == pOther->Info.uiCellID;
        } else {
            bResult = Info.uiWorldSpaceID == pOther->Info.uiWorldSpaceID;
        }
    }
    return bResult;
}
}   // namespace ns_PathingCell_IsInSameSpace

// @f4 0x140776850  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathingCell_lambda_c8697ea4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingCell_lambda_c8697ea4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PathingCell_lambda_c8697ea4_operator_call

// @f4 0x1407768e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingCell_lambda_8f4dbfb6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingCell_lambda_8f4dbfb6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingCell_lambda_8f4dbfb6_operator_call

// @f4 0x140776900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingCell_lambda_8f4dbfb6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingCell_lambda_8f4dbfb6_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingCell_lambda_8f4dbfb6_helper_func_cdecl

// @f4 0x140776970  bssystem/BSTSmartPointer.h:224
struct RefCounted {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Release(int flags);
    long refCount;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_BSPathingSpace(RefCounted** self, RefCounted** src)
{
    RefCounted* incoming = *src;
    RefCounted* previous = *self;
    if (incoming != nullptr) {
        _InterlockedIncrement(&incoming->refCount);
    }
    *self = incoming;
    if (previous != nullptr) {
        if (_InterlockedDecrement(&previous->refCount) == 0) {
            previous->Release(1);
        }
    }
    return self;
}

// @f4 0x1407769c0  bscore/BSTScatterTable.h:962
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable_BSPathingCell(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}

// @f4 0x140776a60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSPathingCell(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingCell(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell

// @f4 0x140776bd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingCell(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell(char* map, unsigned int* aKey, void* aValue, bool* arPreviousValue)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(map, *(void**)(map + 0x618), hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BSPathingCell(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell

// @f4 0x140776c80  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_PathingCell {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingCell();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public BSTDerivedCreator<PathingCell, BSPathingCell > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingCell>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingCell()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingCell, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingCell

// @f4 0x140776cd0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_PathingCell {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingCell;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(uint32_t& key, IBSTCreator<BSPathingCell>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingCell();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingCell, BSPathingCell >, BSTSmartPointerPathingFactoryManager<BSPathingCell, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingCell>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingCell()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingCell

// @f4 0x140776f20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPathingCell {
void BSTScatterTableKernel_NoOpFunctor_BSPathingCell(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor_BSPathingCell(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor_BSPathingCell(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPathingCell

// @f4 0x140777050
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingCell {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingCell(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingCell_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingCell

// @f4 0x1407770a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingCell {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingCell(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingCell_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingCell

// @f4 0x1407770f0
namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_PathingCell_BSPathingCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingCell_vftable;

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
}   // namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_scalar_deleting_dtor

// @f4 0x140777140
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

// A small heap object whose teardown only clears the pointer at +0x10.
struct HeapObject {
    void* unk00;
    void* unk08;
    void* unk10;

    HeapObject* BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell(uint32_t flags);
};

// Scalar deleting destructor: clears the held pointer, then frees the block when bit 0 of flags is set.
HeapObject* HeapObject::BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell(uint32_t flags)
{
    unk10 = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingCell

// @f4 0x140777190
namespace ns_IBSTCreator_BSPathingCell_scalar_deleting_dtor {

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

// src: RTTI (IBSTCreator<BSPathingCell> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingCell>* IBSTCreator_BSPathingCell_ScalarDeletingDestructor(IBSTCreator<BSPathingCell>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingCell>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSPathingCell_scalar_deleting_dtor

// @f4 0x1407771e0
namespace ns_BSPathingCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingCell_vftable;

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
}   // namespace ns_BSPathingCell_scalar_deleting_dtor

// @f4 0x140777230
namespace ns_PathingCell_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingCell_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* PathingCell_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingCell_vftable;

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
}   // namespace ns_PathingCell_scalar_deleting_dtor

// @f4 0x1407772b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class BSPathingCell {
public:
    BSPathingCell() : refCount(0) {}
    virtual ~BSPathingCell();
    long refCount;
};

struct PathingCellInfo {
    PathingCellInfo() : cellID(0), worldspaceID(0) {}
    unsigned cellID;
    unsigned worldspaceID;
};

class PathingCell : public BSPathingCell {
public:
    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    PathingCell() {}
    virtual ~PathingCell();
    PathingCellInfo Info;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1407772b0
BSPathingCell* BSTDerivedCreator<PathingCell, BSPathingCell>::Create() const
{
    return new PathingCell;
}
}   // namespace ns_BSTDerivedCreator_PathingCell_BSPathingCell_Create

// @f4 0x140777320  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingCell_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingCell_DESTRUCTOR_DECLARED
#define BSPathingCell_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_PathingCell_BSPathingCell_Destroy(void*, BSPathingCell* product)
{
    delete product;
}
#pragma pop_macro("BSPathingCell_DESTRUCTOR_DECLARED")

// @f4 0x140777340  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BSPathingCell(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}

// @f4 0x140777350  shared/pathfinding/pathing/PathingStreamMasterFile.h:50
namespace ns_PathingStreamMasterFileRead_GetClassType {
extern int PathingStreamMasterFileRead_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingStreamMasterFileRead_GetClassType()
{
    if (PathingStreamMasterFileRead_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&PathingStreamMasterFileRead_GetClassType_icrc, "PathingStreamMasterFileRead", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return PathingStreamMasterFileRead_GetClassType_icrc;
}
}   // namespace ns_PathingStreamMasterFileRead_GetClassType

// @f4 0x140777390  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingCell {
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
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BSPathingCell(ScatterTable24* table, ScatterEntry24* apTable)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSPathingCell

// @f4 0x140777440  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingCell {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPathingCell()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingCell

// @f4 0x140777450  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_BSPathingCell {
// src: PC_PDB_2019 0x140777450
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingCell>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSPathingCell;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSPathingCell), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingCell>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSPathingCell;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSPathingCell;
extern FactoryInstance BSTSingletonImplicit_instance_BSPathingCell;
void atexit_BSTSingletonImplicit_instance_BSPathingCell();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_BSPathingCell;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSPathingCell, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_BSPathingCell;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSPathingCell & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSPathingCell |= 1;
        new (&BSTSingletonImplicit_instance_BSPathingCell) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSPathingCell);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSPathingCell = 2;
    }
    return BSTSingletonImplicit_instance_BSPathingCell;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BSPathingCell

// @f4 0x1407775b0  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSPathingCell {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSPathingCell(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSPathingCell(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSPathingCell

// @f4 0x1407775d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPathingCell {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSPathingCell(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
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
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPathingCell

// @f4 0x1407776b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPathingCell(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingCell(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell_2

// @f4 0x140777800  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash_BSPathingCell(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2(char* a_map, const uint32_t* aKey, void* aValue)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *aKey, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, aKey, aValue, &inserted)) {
		BSTScatterTableBase_Rehash_BSPathingCell(a_map);
	}
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_PathingCell_2

// @f4 0x142a65490  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell);
}

// @f4 0x142a654a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell

// @f4 0x142a654b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell

// @f4 0x142a654c0  shared/pathfinding/pathing/PathingCell.cpp:26
// src: PC_PDB_2019 0x142a654c0

extern "C" {
    extern uint32_t icrc_PathingCell;
    extern void* registerPathingCell;
    extern const void* AutoRegisterFactory_vftable_PathingCell[];
    extern const void* AutoRegisterCreator_vftable_PathingCell[];
    extern const void* atexit_registerPathingCell;
    int atexit_atonexit(const void* func);
    void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* outId, const char* name, int a, int b);
    BSTFactoryManager& BSTSingletonImplicit_QInstance_BSPathingCell();
    void BSCRC32_GenerateCRC_2(uint32_t& outHash, uint32_t key, uint32_t seed);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(BSTScatterTable* tbl, void* entries, uint32_t hash, const uint32_t& key, void* const& val, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_BSPathingCell(BSTScatterTable* tbl);
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    uint32_t hh = hash;
    NoOpPreviousValueFunctor functor;
    if (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(table, table->entries, hh, key, value, functor)) {
        do {
            BSTScatterTableBase_Rehash_BSPathingCell(table);
        } while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_BSPathingCell_PathingCell(table, table->entries, hh, key, value, functor));
    }
}

int init_registerPathingCell() {
    {
        if (icrc_PathingCell == 0) {
            BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingCell, "PathingCell", BSCRC32::FORCE_CASE_NONE, 0);
        }
        uint32_t key = icrc_PathingCell;
        registerPathingCell = const_cast<void*>(static_cast<const void*>(AutoRegisterFactory_vftable_PathingCell));
        void* creator = &registerPathingCell;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_BSPathingCell();
        InsertEntry(&mgr.table, key, creator);
        registerPathingCell = const_cast<void*>(static_cast<const void*>(AutoRegisterCreator_vftable_PathingCell));
    }
    return atexit_atonexit(&atexit_registerPathingCell);
}

// @f4 0x142bbe020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PathingCell

// @f4 0x142bbe030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PathingCell

// @f4 0x142bbe040
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PathingCell

// @f4 0x142bbe050
namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingCell {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_PathingCell;
void BSTScatterTableBase_dtor_BSPathingCell(void *object);

void atexit_BSTSingletonImplicit_instance_BSPathingCell() { BSTScatterTableBase_dtor_BSPathingCell(&instance_at_8_PathingCell); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSPathingCell

// @f4 0x142bbe060
namespace ns_atexit_registerPathingCell {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingCell_vftable;
extern void* registerPathingCell;

void atexit_registerPathingCell()
{
    registerPathingCell = &IBSTCreator_BSPathingCell_vftable;
}
}   // namespace ns_atexit_registerPathingCell
