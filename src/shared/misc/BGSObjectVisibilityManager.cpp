// Functions of shared/misc/BGSObjectVisibilityManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Point3.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/OwnedObject.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "types/FORM.h"
#include "types/TESObjectCELL.h"
#include "enums/BSContainer.h"

// @f4 0x1401b8850  shared/misc/BGSObjectVisibilityManager.cpp:24
namespace ns_BGSObjectVisibilityManager_ctor {
struct VisibilityEntry;

struct VisibilityTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const VisibilityEntry* endMarker;
    void* allocator;
    VisibilityEntry* entries;
    void* storageContext;

    void Initialize(const VisibilityEntry* marker)
    {
        capacity = 0;
        freeCount = 0;
        freeHint = 0;
        entries = 0;
        endMarker = marker;
    }
};

class TESFileArray;
struct BGSObjectVisibilityManager
{
    const void* vtable;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
    uint64_t singletonState;
    VisibilityTable hiddenObjects;
    VisibilityTable visibleObjects;
};

extern const void* const BGSObjectVisibilityManager_vftable[];
extern const VisibilityEntry BSTScatterTableKernel_deadbeef_BGSObjectVisibilityManager;
extern const VisibilityEntry BSTScatterTableKernel_deadbeef_CombatMathUtilities;

void TESForm_ctor(BGSObjectVisibilityManager* form);
void TESForm_SetFormID(BGSObjectVisibilityManager* form, uint32_t formId, bool releaseOldId);

BGSObjectVisibilityManager* BGSObjectVisibilityManager_ctor(BGSObjectVisibilityManager* manager)
{
    TESForm_ctor(manager);
    manager->vtable = BGSObjectVisibilityManager_vftable;
    manager->hiddenObjects.Initialize(&BSTScatterTableKernel_deadbeef_BGSObjectVisibilityManager);
    manager->visibleObjects.Initialize(&BSTScatterTableKernel_deadbeef_CombatMathUtilities);
    manager->formType = 0x9e;
    TESForm_SetFormID(manager, 0x27, true);
    return manager;
}
}   // namespace ns_BGSObjectVisibilityManager_ctor

// @f4 0x1401b88c0  shared/misc/BGSObjectVisibilityManager.cpp:32
namespace ns_BGSObjectVisibilityManager_dtor {
struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct BGSObjectVisibilityManager
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* BGSObjectVisibilityManager_vftable[];
void BGSObjectVisibilityManager_ClearData(BGSObjectVisibilityManager* apThis);
void BSTScatterTableBase_dtor_CombatMathUtilities(void* apThis);
void BSTScatterTableBase_dtor_BGSObjectVisibilityManager(void* apThis);
void TESForm_dtor(BGSObjectVisibilityManager* apThis);

void BGSObjectVisibilityManager_dtor(BGSObjectVisibilityManager* apThis)
{
	apThis->pVtable = BGSObjectVisibilityManager_vftable;
	BGSObjectVisibilityManager_ClearData(apThis);
	BSTScatterTableBase_dtor_CombatMathUtilities(&apThis->k58);
	BSTScatterTableBase_dtor_BGSObjectVisibilityManager(&apThis->k28);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSObjectVisibilityManager_dtor

// @f4 0x1401b8900  shared/misc/BGSObjectVisibilityManager.cpp:40
namespace ns_BGSObjectVisibilityManager_Load {
template<class K, class V> struct BSTScatterTableDefaultKVStorage;
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class K, class V, template<class, class> class S> struct BSTScatterTableEntry;
template<class K, class V, template<class, class> class S, class Hash, class Alloc, int InitialSize>
struct BSTScatterTableTraits {
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicy {
public:
    struct NoOpPreviousValueFunctor {};
    template<class F> bool SetAt(typename Traits::Entry*, unsigned, const typename Traits::Key&,
                                 const typename Traits::Value&, F&);
    unsigned uiSize, uiFree, uiLastFree;
    typename Traits::Entry* pTerminator;
};

template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator {
    friend class BGSObjectVisibilityManager;
    void Rehash();
public:
    typename Traits::Entry* pTable;
};

template<class K, class V> struct BSTDefaultScatterTable : BSTScatterTableBase<
    BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template<class K, class V, class Table> struct BSTHashMapTraits {};
template<class K, class V, template<class, class> class Table> class BSTHashMap {
public:
    BSTHashMapTraits<K, V, Table<K, V> > traits;
    Table<K, V> table;
};


class TESFile {
public:
    unsigned m_lastError;
    TESFile* pThreadSafeParent;
    BSTHashMap<unsigned, TESFile*, BSTDefaultScatterTable> ThreadSafeFileMap;
    void *spPageCache, *m_pLockedFile, *m_pFile, *pFormUserDataBitArray, *pFormVersionBitArray, *pFormIDBitArray;
    char m_Filename[260], m_Path[260];
    char* m_pBuffer;
    unsigned m_uiBufferAllocSize, m_firstCellOffset, m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    unsigned m_currRefOffset;
    FORM m_currentform;
    CHUNK_ID m_currentchunkID;
    unsigned m_actualChunkSize;

    ENUM_FORM_ID GetTESForm();
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void*, unsigned);
    bool NextChunk();
};

namespace BSStreamer {
    class ScrapAllocator {
    public:
        unsigned char* BufferA;
        unsigned uiSize;
    protected:
        void Allocate();
        void Free();
    };
    template<class Allocator> class BaseT : public Allocator {
    public:
        unsigned char* pLoc;
        unsigned short usVersion;
    };
    class ScrapStreamer : public BaseT<ScrapAllocator> {
    public:
        using ScrapAllocator::Allocate;
        using ScrapAllocator::Free;
    };
}

namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned, unsigned); }
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern void TESForm_LoadForm(TESForm*, TESFile*);
extern void TESForm_SetInitialized(TESForm*, bool);
extern void TESForm_AddCompileIndex(unsigned&, TESFile*);

class BGSObjectVisibilityManager : public TESForm {
public:
    struct ObjectVisibilityData {
        NiPoint3 Min, Max;
    };
    BSTHashMap<unsigned, ObjectVisibilityData, BSTDefaultScatterTable> ObjectVisibilityMap;
    virtual bool Load(TESFile*);
};

// src: PC_PDB_2019 0x1401b8900
bool BGSObjectVisibilityManager::Load(TESFile* apFile)
{
    bool loaded = true;
    if (static_cast<unsigned char>(apFile->GetTESForm()) != 0x9e) {
        loaded = false;
    } else {
        TESForm_LoadForm(this, apFile);
        TESForm_SetInitialized(this, false);
        unsigned uicurrentObjectID = 0;
        CHUNK_ID chunk;
        while ((chunk = apFile->GetTESChunk()) != 0) {
            switch (chunk) {
            case 'XDNI':
                apFile->GetChunkData(&uicurrentObjectID, sizeof(uicurrentObjectID));
                TESForm_AddCompileIndex(uicurrentObjectID, apFile);
                break;
            case 'ATAD': {
                ObjectVisibilityData data = {
                    {NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z},
                    {NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z}
                };
                BSStreamer::ScrapStreamer reader;
                reader.uiSize = apFile->m_actualChunkSize;
                reader.Allocate();
                reader.pLoc = reader.BufferA;
                reader.usVersion = apFile->m_currentform.sFormVersion;
                if (apFile->GetChunkData(reader.BufferA, reader.uiSize)) {
                    unsigned char* dest = reinterpret_cast<unsigned char*>(&data.Min);
                    for (size_t n = sizeof(data.Min); n; --n)
                        *dest++ = *reader.pLoc++;
                    dest = reinterpret_cast<unsigned char*>(&data.Max);
                    for (size_t n = sizeof(data.Max); n; --n)
                        *dest++ = *reader.pLoc++;
                }
                reader.Free();
                unsigned crc;
                BSCRC32::GenerateCRC(crc, uicurrentObjectID, 0);
                const unsigned hash = crc;
                auto& table = ObjectVisibilityMap.table;
                BSTDefaultScatterTable<unsigned, ObjectVisibilityData>::NoOpPreviousValueFunctor functor;
                while (!table.SetAt(table.pTable, hash, uicurrentObjectID, data, functor))
                    table.Rehash();
                break;
            }
            }
            if (!apFile->NextChunk())
                break;
        }
    }
    return loaded;
}
}   // namespace ns_BGSObjectVisibilityManager_Load

// @f4 0x1401b8b10  shared/misc/BGSObjectVisibilityManager.cpp:81
namespace ns_BGSObjectVisibilityManager_InitItemImpl {
// src: PC_PDB_2019 0x1401b8b10

void SetDwordBitAt10Mask8(uint32_t* apFlagsOwner, bool abSet);

// Result of walking the visibility table (returned through a hidden pointer, unused here).
struct VisibilityWalkResult
{
    VisibilityWalkResult();
    uint32_t uiVisited;
};

struct ObjectVisibilityTable
{
    VisibilityWalkResult BSTScatterTableBase_ForEachImpl_BGSObjectVisibilityManager();
};

class TESFileArray;
class BGSObjectVisibilityManager
{
public:
    virtual void InitItemImpl();

    bool IsInitialized() const { return ((uiFormFlags >> 3) & 1) != 0; }

    TESFileArray* pTESFormPadding08;
    uint32_t uiFormFlags;                         // 0x10
    uint32_t uiFormID;                            // 0x14
    uint64_t uiFormData18;                        // 0x18
    uint64_t uiSingleton20;                       // 0x20
    ObjectVisibilityTable ObjectVisibilityMap;    // 0x28
};

void BGSObjectVisibilityManager::InitItemImpl()
{
    if (!IsInitialized())
    {
        ObjectVisibilityMap.BSTScatterTableBase_ForEachImpl_BGSObjectVisibilityManager();
        SetDwordBitAt10Mask8(reinterpret_cast<uint32_t*>(this), true);
    }
}
}   // namespace ns_BGSObjectVisibilityManager_InitItemImpl

// @f4 0x1401b8b50  shared/misc/BGSObjectVisibilityManager.cpp:110
namespace ns_BGSObjectVisibilityManager_ClearData {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct EntryValue;

// One slot of the table; an unused slot has no next pointer.
struct TableEntry
{
    uint32_t key;
    uint32_t value[7];
    TableEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager(TableEntry* entry, uint32_t* value);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct BGSObjectVisibilityManager
{
    uint8_t reserved00[0x28];
    uint32_t reserved28;
    uint32_t ObjectVisibilityMap_uiSize;
    uint32_t ObjectVisibilityMap_uiFree;
    uint32_t ObjectVisibilityMap_uiLastFree;
    TableEntry* ObjectVisibilityMap_pTerminator;
    uint64_t allocator;
    TableEntry* ObjectVisibilityMap_pTable;

    void BGSObjectVisibilityManager_ClearData();
};

// Destroys every used entry, releases the entry storage and leaves the table empty.
void BGSObjectVisibilityManager::BGSObjectVisibilityManager_ClearData()
{
    if (ObjectVisibilityMap_pTable)
    {
        TableEntry* entry = ObjectVisibilityMap_pTable;
        for (uint32_t remaining = ObjectVisibilityMap_uiSize; remaining;)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager(entry, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(ObjectVisibilityMap_pTable);
        ObjectVisibilityMap_uiSize = 0;
        ObjectVisibilityMap_uiFree = 0;
        ObjectVisibilityMap_pTable = 0;
    }
    else
    {
        ObjectVisibilityMap_uiSize = 0;
        ObjectVisibilityMap_uiFree = 0;
    }
    ObjectVisibilityMap_uiLastFree = 0;
}
}   // namespace ns_BGSObjectVisibilityManager_ClearData

// @f4 0x1401b9080  shared/misc/BGSObjectVisibilityManager.cpp:136
namespace ns_BGSObjectVisibilityManager_RemoveReference {
struct TESBoundObject {
	char pad[0x18];
	uint16_t flag0 : 1;
	uint16_t enabled : 1;
	bool IsEnabled() const { return enabled; }
};
struct TESObjectREFR {
	char pad[0xe0];
	TESBoundObject* data_pObjectReference;
};

struct Table {
	int x;
};

uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* src, uint32_t* out);
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t id, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(Table* table, void* a, uint32_t b, uint32_t* c, uint8_t* out);

struct BGSObjectVisibilityManager {
	char pad0[0x58];
	Table table;
	char pad1[0x78 - 0x58 - sizeof(Table)];
	void* ReferenceVisibilityMap_pTable;

	void BGSObjectVisibilityManager_RemoveReference(TESObjectREFR& src);
};

void BGSObjectVisibilityManager::BGSObjectVisibilityManager_RemoveReference(TESObjectREFR& src)
{
	if (src.data_pObjectReference->IsEnabled()) {
		uint32_t tmp1;
		uint32_t* id = TESObjectREFR_GetHandle(&src, &tmp1);
		uint32_t converted;
		BSCRC32_GenerateCRC_2(&converted, *id, 0);
		uint8_t tmp2;
		BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(&table, ReferenceVisibilityMap_pTable, converted, id, &tmp2);
	}
}
}   // namespace ns_BGSObjectVisibilityManager_RemoveReference

// @f4 0x1401b9100  shared/misc/BGSObjectVisibilityManager.cpp:152
namespace ns_BGSObjectVisibilityManager_CalculateVisibilityCount {

struct SegmentQuery
{
    Point3 origin;
    Point3 direction;
    float lengthSquared;

    SegmentQuery(const Point3& start, const Point3& end)
        : origin(start)
    {
        direction.x = end.x - origin.x;
        direction.y = end.y - origin.y;
        direction.z = end.z - origin.z;
        lengthSquared = (direction.y * direction.y + direction.x * direction.x)
                      + direction.z * direction.z;
    }
};

struct SegmentVisitor
{
    const SegmentQuery* query;
    uint32_t* result;
    const uint32_t* filter;
};

struct SegmentTable;
struct BGSObjectVisibilityManager
{
    uint32_t BGSObjectVisibilityManager_CalculateVisibilityCount(const Point3& start, const Point3& end, uint32_t filter);
};

void BSTScatterTableBase_ForEachImpl_CombatMathUtilities(SegmentTable* table, const SegmentVisitor& visitor);

uint32_t BGSObjectVisibilityManager::BGSObjectVisibilityManager_CalculateVisibilityCount(const Point3& arStart, const Point3& arEnd, uint32_t auiMaxCount)
{
    const SegmentQuery segment(arStart, arEnd);
    uint32_t uiresult = 0;
    const SegmentVisitor visitor = { &segment, &uiresult, &auiMaxCount };
    const size_t segmentTableOffset = 0x58;
    SegmentTable* table = reinterpret_cast<SegmentTable*>(this
                                                         + segmentTableOffset);
    BSTScatterTableBase_ForEachImpl_CombatMathUtilities(table, visitor);
    return uiresult;
}
}   // namespace ns_BGSObjectVisibilityManager_CalculateVisibilityCount

// @f4 0x1401b91b0  shared/misc/BGSObjectVisibilityManager.cpp:104
namespace ns_BGSObjectVisibilityManager_ObjectVisibilityData_LoadFrom {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and neither has the routine it does its work through, so it keeps
// its address.
//
// It fills two consecutive blocks of the object it is given, twelve bytes apart,
// by handing each position to the routine that does the reading.  That routine
// keeps its own place - it steps over the bytes it has taken one at a time - and
// hands the reader back for the next block, so the second read picks up where the
// first one stopped and the pair reads as one chain.  Nothing the routine reports
// about the object is looked at here: only the reader is passed along, and what
// the second read ends with is what this function hands back.
//
// The reader is only ever handed along and never inspected, so it is an
// incomplete type rather than a modelled layout.  The object is only ever pointed
// into: nothing is read from it or written to it here, twelve bytes is all the
// spacing of the two positions says about each block, and which fields of the
// object those positions belong to is not visible from here.
struct Stream;

extern Stream* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(Stream* stream, void* position);

Stream* BGSObjectVisibilityManager_ObjectVisibilityData_LoadFrom(char* object, Stream* arStreamer)
{
    return BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(arStreamer, object), object + 0xc);
}
}   // namespace ns_BGSObjectVisibilityManager_ObjectVisibilityData_LoadFrom

// @f4 0x1401b9210  shared/misc/BGSObjectVisibilityManager.cpp:87
namespace ns_BGSObjectVisibilityManager_lambda_731d8674_operator_call {
// Stand-in for the form class used here: the check is the virtual at table offset 0x170,
// the forty-seventh slot.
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
    virtual bool IsBoundObject();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(TESForm* form, int16_t kind, bool flag);

// Resolves the form, asks it whether it may be handled, and passes it on with mode 2.
int32_t BGSObjectVisibilityManager_lambda_731d8674_operator_call(void* context, uint32_t auiObjectID)
{
    TESForm* form = TESForm_GetFormByNumericID(auiObjectID);
    if (form && form->IsBoundObject())
        TESForm_SetInGameFormFlags(form, 2, true);
    return BSContainer::Continue;
}
}   // namespace ns_BGSObjectVisibilityManager_lambda_731d8674_operator_call

// @f4 0x1401b9260  shared/misc/BGSObjectVisibilityManager.cpp:93
namespace ns_BGSObjectVisibilityManager_lambda_731d8674_helper_func_cdecl {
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
    virtual bool IsBoundObject();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(TESForm* form, int16_t kind, bool flag);

int32_t BGSObjectVisibilityManager_lambda_731d8674_helper_func_cdecl(uint32_t auiObjectID)
{
    TESForm* form = TESForm_GetFormByNumericID(auiObjectID);
    if (form && form->IsBoundObject())
        TESForm_SetInGameFormFlags(form, 2, true);
    return BSContainer::Continue;
}
}   // namespace ns_BGSObjectVisibilityManager_lambda_731d8674_helper_func_cdecl

// @f4 0x1401b92e0  shared/misc/BGSObjectVisibilityManager.cpp:158
namespace ns_BGSObjectVisibilityManager_lambda_66bfe804_operator_call {
struct Sphere {
    uint16_t usID;
    uint8_t ucType;
    uint8_t Flags;
    float Center_x;
    float Center_y;
    float Center_z;
    float fRadius;
};

struct QueryTarget {
    char pad[0x40];
    float x;
    float y;
    float z;
    char pad4c[0x14];
    float radius;
};

struct CountingVisitor {
    void* context;
    uint32_t* found;
    uint32_t* limit;

    int Visit(void* unused, QueryTarget& target);
};

extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
bool CombatMathUtilities_CheckIntersection_LineSegment_Sphere(void* context, Sphere* query);
bool CombatMathUtilities_CheckIntersection_LineSegment_Box(void* context, QueryTarget* target);

// src: reasoned name (counts targets that pass both tests; keeps going while under the limit)
int CountingVisitor::Visit(void* unused, QueryTarget& arVisibilityData)
{
    Sphere query;
    query.usID = 0;
    query.ucType = CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
    query.Flags = 0;
    query.Center_x = arVisibilityData.x;
    query.Center_y = arVisibilityData.y;
    query.Center_z = arVisibilityData.z;
    query.fRadius = arVisibilityData.radius;
    if (CombatMathUtilities_CheckIntersection_LineSegment_Sphere(context, &query) && CombatMathUtilities_CheckIntersection_LineSegment_Box(context, &arVisibilityData))
        ++*found;
    return *found < *limit;
}
}   // namespace ns_BGSObjectVisibilityManager_lambda_66bfe804_operator_call

// @f4 0x1401b93a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectVisibilityManager_lambda_7e33fe44_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectVisibilityManager_lambda_7e33fe44_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSObjectVisibilityManager_lambda_7e33fe44_operator_call

// @f4 0x1401b9420  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSObjectVisibilityManager_lambda_1b74511e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSObjectVisibilityManager_lambda_1b74511e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSObjectVisibilityManager_lambda_1b74511e_operator_call

// @f4 0x1401b94b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectVisibilityManager_lambda_e1b13c7c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectVisibilityManager_lambda_e1b13c7c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSObjectVisibilityManager_lambda_e1b13c7c_operator_call

// @f4 0x1401b9500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectVisibilityManager_lambda_e1b13c7c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSObjectVisibilityManager_lambda_e1b13c7c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSObjectVisibilityManager_lambda_e1b13c7c_helper_func_cdecl

// @f4 0x1401b9580  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectVisibilityManager_lambda_786b970c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSObjectVisibilityManager_lambda_786b970c_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSObjectVisibilityManager_lambda_786b970c_operator_call

// @f4 0x1401b95a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSObjectVisibilityManager_lambda_786b970c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSObjectVisibilityManager_lambda_786b970c_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSObjectVisibilityManager_lambda_786b970c_helper_func_cdecl

// @f4 0x1401b95d0  bssystem/BSBasicStreamer.h:157
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3 {
struct Stream
{
    char pad00[0x10];
    const uint8_t* cursor;              // 0x10

    Stream* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(uint8_t* dst);
};

Stream* Stream::BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3(uint8_t* arValue)
{
    for (int i = 0; i < 2; ++i)
    {
        arValue[0] = *cursor;
        ++cursor;
        arValue[1] = *cursor;
        ++cursor;
        arValue[2] = *cursor;
        ++cursor;
        arValue[3] = *cursor;
        ++cursor;
        arValue[4] = *cursor;
        ++cursor;
        arValue[5] = *cursor;
        ++cursor;
        arValue += 6;
    }
    return this;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiPoint3

// @f4 0x1401b9650  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities {
struct VisibilityEntry {
    uint32_t handle;
    uint8_t visibilityData[0x7c];
    VisibilityEntry* next;
    uint64_t storage;
};

struct VisibilityTable {
    uint32_t capacityMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    VisibilityEntry* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(VisibilityEntry* entries, uint32_t hash,
                       const uint32_t& handle, const void* predicate);
};

bool VisibilityTable::BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(VisibilityEntry* apTable, uint32_t auiHashValue,
                                    const uint32_t& arKey, const void*) {
    bool removed = false;
    if (apTable) {
        VisibilityEntry* entry = apTable + ((capacity - 1) & auiHashValue);
        if (entry->next) {
            const uint32_t key = arKey;
            VisibilityEntry* previous = 0;
            do {
                if (entry->handle == key) {
                    VisibilityEntry* next = entry->next;
                    removed = true;
                    if (next == chainEnd) {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities

// @f4 0x1401b9750  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_CombatMathUtilities {
// src: PC_PDB_2019 0x1401b9750

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct QueryTarget
{
    float fData[28];
};

struct CountingVisitor
{
    int Visit(void* apUnused, QueryTarget& arTarget);
};

// src: PC_PDB_2019 (BSTScatterTableEntry of a handle/box pair)
struct VisibilityBoxEntry
{
    unsigned int uiHandle;
    __declspec(align(16)) float fBoxData[28];
    VisibilityBoxEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableBase), the fields ForEachImpl reads
class VisibilityBoxTable
{
public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    char pad08[0x20 - 0x08];
    VisibilityBoxEntry* pTable;
};

static bool IsEmpty(const VisibilityBoxEntry* cur, const VisibilityBoxEntry* end)
{
    return cur < end && cur->pNext == 0;
}

void BSTScatterTableBase_ForEachImpl_CombatMathUtilities(const VisibilityBoxTable* t, CountingVisitor& aFunctor)
{
    VisibilityBoxEntry* end = 0;
    VisibilityBoxEntry* it = 0;
    VisibilityBoxEntry* pEnd = 0;
    if (t->pTable) {
        it = t->pTable;
        pEnd = t->pTable + t->uiCapacity;
        while (IsEmpty(it, pEnd))
            ++it;
    }
    if (t->pTable)
        end = t->pTable + t->uiCapacity;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (it != end) {
        if (eResult != BSContainer::kContinue)
            break;
        char cUnused;
        eResult = static_cast<BSContainer::ForEachResult>(
            aFunctor.Visit(&cUnused, *reinterpret_cast<QueryTarget*>(&it->fBoxData)));
        do {
            ++it;
        } while (it < pEnd && !it->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CombatMathUtilities

// @f4 0x1401b9810  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BGSObjectVisibilityManager {
struct Form
{
    typedef bool (*Predicate)(Form*);
    static const size_t EligibilitySlot = 0x170 / sizeof(Predicate);
    const Predicate* vtable;

    bool IsEligible()
    {
        return vtable[EligibilitySlot](this);
    }
};

Form* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInGameFormFlags(Form* form, uint16_t flags, bool enabled);

struct Entry
{
    uint32_t formID;
    uint32_t changeFlags;
    void* data;
    void* previousData;
    void* auxiliaryData;
    Entry* next;
};

struct EntryIterator
{
    Entry* current;
    Entry* end;

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < end)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < end && !current->next);
    }
};

struct ChangeTable
{
    uint32_t hashSeed;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    EntryIterator Begin() const
    {
        EntryIterator iterator = { 0, 0 };
        if (entries)
        {
            iterator.current = entries;
            iterator.end = entries + capacity;
            iterator.SkipEmpty();
        }
        return iterator;
    }

    Entry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl_BGSObjectVisibilityManager();
};

void ChangeTable::BSTScatterTableBase_ForEachImpl_BGSObjectVisibilityManager()
{
    EntryIterator iterator = Begin();
    Entry* end = End();
    for (; iterator.current != end; iterator.Advance())
    {
        Form* form = TESForm_GetFormByNumericID(iterator.current->formID);
        if (form && form->IsEligible())
            TESForm_SetInGameFormFlags(form, 2, true);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSObjectVisibilityManager

// @f4 0x1401b98e0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager {
class BGSObjectVisibilityManager
{
public:
    struct ObjectVisibilityData
    {
        NiPoint3 Min;
        NiPoint3 Max;
        ObjectVisibilityData& operator=(const ObjectVisibilityData& r) { Min.x = r.Min.x; Min.y = r.Min.y; Min.z = r.Min.z; Max.x = r.Max.x; Max.y = r.Max.y; Max.z = r.Max.z; return *this; }
    };
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
};

template <class Traits>
class BSTScatterTableKernel : Traits, BSTScatterTableDefaultHashPolicy<typename Traits::KeyType>
{
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;
};

typedef BGSObjectVisibilityManager::ObjectVisibilityData ObjectVisibilityData;
typedef BSTScatterTableEntry<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage> ObjectVisibilityEntry;
typedef BSTScatterTableTraits<unsigned int, ObjectVisibilityData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<ObjectVisibilityEntry>, 8>
    ObjectVisibilityTableTraits;

// src: PC_PDB_2019 0x1401b98e0
template <>
template <>
bool BSTScatterTableKernel<ObjectVisibilityTableTraits>::GetAt<ObjectVisibilityData>(
    const ObjectVisibilityEntry* apTable, unsigned int auiHashValue, const unsigned int& aKey,
    ObjectVisibilityData& aValue) const
{
    const Entry* found = 0;
    if (apTable)
    {
        const Entry* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            const Key key = aKey;
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    const bool ok = found != 0;
    if (ok)
        aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager

// @f4 0x1401b9970  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_BGSObjectVisibilityManager {
namespace BGSObjectVisibilityManager {
struct ObjectVisibilityData {
    NiPoint3 Min;
    NiPoint3 Max;
};
}

class BSStreamer {
public:
    class ScrapAllocator {
    protected:
        void Allocate();
        void Free();

        char* pBuffer;
        uint32_t uiSize;
    };

    class ScrapStream : public ScrapAllocator {
    public:
        ScrapStream(uint32_t auiSize, const uint16_t& arVersion)
        {
            uiSize = auiSize;
            Allocate();
            pCurrent = pBuffer;
            usVersion = arVersion;
        }
        void Release() { Free(); }

        char* GetBuffer() const { return pBuffer; }
        uint32_t GetSize() const { return uiSize; }

        void Read(void* apDest, size_t auiBytes)
        {
            char* pDest = static_cast<char*>(apDest);
            for (size_t i = 0; i < auiBytes; ++i) {
                *pDest++ = *pCurrent++;
            }
        }

        char* pCurrent;
        uint16_t usVersion;
    };
};

inline BSStreamer::ScrapStream& operator>>(BSStreamer::ScrapStream& arStream, NiPoint3& arPoint)
{
    arStream.Read(&arPoint, sizeof(NiPoint3));
    return arStream;
}

struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t vcVersion;
};

class TESFile {
public:
    bool GetChunkData(void* apData, uint32_t auiSize);

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    uint8_t kHeaderData[0x29c];
    FORM m_currentform;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

// src: PC_PDB_2019 0x1401b9970
template <>
bool TESFile::GetChunkDataStructStream<BGSObjectVisibilityManager::ObjectVisibilityData>(BGSObjectVisibilityManager::ObjectVisibilityData& aStruct)
{
    BSStreamer::ScrapStream buffer(m_actualChunkSize, m_currentform.formVersion);
    bool bResult = GetChunkData(buffer.GetBuffer(), buffer.GetSize());
    if (bResult) {
        buffer >> aStruct.Min >> aStruct.Max;
    }
    buffer.Release();
    return bResult;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSObjectVisibilityManager

// @f4 0x1401b9a20  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSObjectVisibilityManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSObjectVisibilityManager(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 40) {
            void*& next = *reinterpret_cast<void**>(entry + 32);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSObjectVisibilityManager
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401b9ae0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_CombatMathUtilities {

struct HashEntry
{
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    uint8_t value[0x70];
    void* unk80;
    uint64_t unk88;
};

struct HashTable
{
    int unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* end;
    int m_version;
    HashEntry* buckets;
};

typedef void (*ReleaseEntryFn)(uint32_t* key, uint8_t* value);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t*, int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

void BSTScatterTableBase_KillTable_CombatMathUtilities(HashTable* table, ReleaseEntryFn aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->unk80 != 0)
            {
                uint32_t key = entry->key;
                aFunctor(&key, entry->value);
                entry->unk80 = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            HashEntry* block = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (void*)(block), 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_CombatMathUtilities

// @f4 0x1401b9ef0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager

// @f4 0x1401b9f80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatMathUtilities(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_2(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatMathUtilities(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_2

// @f4 0x1401ba6c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSObjectVisibilityManager {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSObjectVisibilityManager(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSObjectVisibilityManager

// @f4 0x1401ba780  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatMathUtilities {
extern "C" void BSTScatterTableKernel_NoOpFunctor_CombatMathUtilities(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Elem {
    uint32_t unk00;
    uint8_t unk04[0xc];
    uint8_t unk10[0x70];
    void* unk80;
};

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    Elem* unk20;
};

extern "C" void BSTScatterTableBase_dtor_CombatMathUtilities(Cls* self)
{
    Elem* elem = self->unk20;
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk80 != nullptr) {
                    uint32_t v = elem->unk00;
                    uint32_t tmp = v;
                    BSTScatterTableKernel_NoOpFunctor_CombatMathUtilities(&tmp, elem->unk10);
                    elem->unk80 = nullptr;
                }
                elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x90);
            } while (count != 0);
        }
        Elem* block = self->unk20;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk20 = nullptr;
        self->unk0c = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
    self->unk0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatMathUtilities

// @f4 0x1401ba8f0  bscore/bsttuple.h:46
uint64_t BSTTuple_CombatMathUtilities_Box_float_operator_assign(uint64_t self, uint64_t arOtherPair)
{
    if (arOtherPair == self) {
        return self;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arOtherPair);
    *reinterpret_cast<uint32_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x10);
    const float value4 = *reinterpret_cast<const float*>(arOtherPair + 0x1c);
    const float value5 = *reinterpret_cast<const float*>(arOtherPair + 0x18);
    const float value6 = *reinterpret_cast<const float*>(arOtherPair + 0x14);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value3;
    *reinterpret_cast<float*>(self + 0x14) = value6;
    *reinterpret_cast<float*>(self + 0x18) = value5;
    *reinterpret_cast<float*>(self + 0x1c) = value4;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x20);
    const float value12 = *reinterpret_cast<const float*>(arOtherPair + 0x24);
    const float value13 = *reinterpret_cast<const float*>(arOtherPair + 0x28);
    const float value14 = *reinterpret_cast<const float*>(arOtherPair + 0x2c);
    *reinterpret_cast<uint32_t*>(self + 0x20) = value11;
    *reinterpret_cast<float*>(self + 0x24) = value12;
    *reinterpret_cast<float*>(self + 0x28) = value13;
    *reinterpret_cast<float*>(self + 0x2c) = value14;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x30);
    const float value20 = *reinterpret_cast<const float*>(arOtherPair + 0x34);
    const float value21 = *reinterpret_cast<const float*>(arOtherPair + 0x38);
    const float value22 = *reinterpret_cast<const float*>(arOtherPair + 0x3c);
    *reinterpret_cast<uint32_t*>(self + 0x30) = value19;
    *reinterpret_cast<float*>(self + 0x34) = value20;
    *reinterpret_cast<float*>(self + 0x38) = value21;
    *reinterpret_cast<float*>(self + 0x3c) = value22;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x40);
    *reinterpret_cast<uint32_t*>(self + 0x40) = value27;
    const uint32_t value29 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x44);
    *reinterpret_cast<uint32_t*>(self + 0x44) = value29;
    const uint32_t value31 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x48);
    *reinterpret_cast<uint32_t*>(self + 0x48) = value31;
    const uint32_t value33 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x4c);
    *reinterpret_cast<uint32_t*>(self + 0x4c) = value33;
    const uint32_t value35 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x50);
    *reinterpret_cast<uint32_t*>(self + 0x50) = value35;
    const uint32_t value37 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x54);
    *reinterpret_cast<uint32_t*>(self + 0x54) = value37;
    const uint32_t value39 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0x60);
    *reinterpret_cast<uint32_t*>(self + 0x60) = value39;
    return self;
}

// @f4 0x1401ba9a0
namespace ns_CombatMathUtilities_Box_operator_assign {
struct Object;
struct Entry;

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

struct Entry
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

Object* CombatMathUtilities_Box_operator_assign(Object* object, Entry* entry)
{
    float amount;
    float scale;
    float factor;

    object->unknown000 = entry->unknown000;
    amount = entry->unknown01c;
    scale = entry->unknown018;
    factor = entry->unknown014;
    object->unknown010 = entry->unknown010;
    object->unknown014 = factor;
    object->unknown018 = scale;
    object->unknown01c = amount;
    amount = entry->unknown024;
    scale = entry->unknown028;
    factor = entry->unknown02c;
    object->unknown020 = entry->unknown020;
    object->unknown024 = amount;
    object->unknown028 = scale;
    object->unknown02c = factor;
    amount = entry->unknown034;
    scale = entry->unknown038;
    factor = entry->unknown03c;
    object->unknown030 = entry->unknown030;
    object->unknown034 = amount;
    object->unknown038 = scale;
    object->unknown03c = factor;
    object->unknown040 = entry->unknown040;
    object->unknown044 = entry->unknown044;
    object->unknown048 = entry->unknown048;
    object->unknown04c = entry->unknown04c;
    object->unknown050 = entry->unknown050;
    object->unknown054 = entry->unknown054;
    return object;
}
}   // namespace ns_CombatMathUtilities_Box_operator_assign

// @f4 0x1401baa40  bscore/BSTScatterTable.h:122
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_BGSObjectVisibilityManager()
{
}

// @f4 0x1401baa50  bscore/BSTScatterTable.h:122
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_TESObjectREFR()
{
}

// @f4 0x1401baa60
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* BGSObjectVisibilityManager_ObjectVisibilityData_operator_assign(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}

// @f4 0x1401baa90  bscore/BSTScatterTable.h:825
namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_uint {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_operator_ne_uint(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_operator_ne_uint(const NiObject* aRhs)
{
    return vtable != aRhs->vtable;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_uint

// @f4 0x1401baaa0  bscore/BSTScatterTable.h:825
namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_TESObjectREFR {
class NiObject {
public:
    bool BSTScatterTableBase_ConstIterator_operator_ne_TESObjectREFR(const NiObject* other);

    void* vtable;
};

bool NiObject::BSTScatterTableBase_ConstIterator_operator_ne_TESObjectREFR(const NiObject* aRhs)
{
    return vtable != aRhs->vtable;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_TESObjectREFR

// @f4 0x1401baab0  bscore/BSTScatterTable.h:829
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_uint {
struct Entry {
    char payload[0x20];
    void* marker;
};

struct Iterator {
    Entry* current;
    Entry* end;
};

Iterator* BSTScatterTableBase_ConstIterator_operator_inc_uint(Iterator* iterator)
{
    do {
        ++iterator->current;
    } while (iterator->current < iterator->end && !iterator->current->marker);
    return iterator;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_uint

// @f4 0x1401baad0  bscore/BSTScatterTable.h:829
struct Element
{
    uint8_t unknown000[0x80];
    uint64_t unknown080;
    uint8_t unknown088[8];
};

struct Container
{
    Element* current;
    Element* end;
};

Container* BSTScatterTableBase_ConstIterator_operator_inc_TESObjectREFR(Container* object)
{
    Element* end = object->end;
    do
    {
        object->current += 1;
    } while (object->current < end && object->current->unknown080 == 0);
    return object;
}

// @f4 0x1401bab00  bscore/BSTScatterTable.h:128
// Always true (a trivial override).
bool BSTScatterTableKernel_AlwaysMatchFunctor_operator_call_BSPointerHandle()
{
    return true;
}

// @f4 0x1401bab10
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSObjectVisibilityManager(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1401bab60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatMathUtilities {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x80];
    void* ptr80;
};

extern "C" Cls* BSTScatterTableEntry_scalar_deleting_dtor_CombatMathUtilities(Cls* self, uint32_t flags)
{
    self->ptr80 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatMathUtilities

// @f4 0x1401babb0
namespace ns_BGSObjectVisibilityManager_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct BGSObjectVisibilityManager
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* BGSObjectVisibilityManager_vftable[];
void BGSObjectVisibilityManager_ClearData(BGSObjectVisibilityManager* apThis);
void BSTScatterTableBase_dtor_CombatMathUtilities(void* apThis);
void BSTScatterTableBase_dtor_BGSObjectVisibilityManager(void* apThis);
void TESForm_dtor(BGSObjectVisibilityManager* apThis);

BGSObjectVisibilityManager* BGSObjectVisibilityManager_scalar_deleting_dtor(BGSObjectVisibilityManager* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BGSObjectVisibilityManager_vftable;
	BGSObjectVisibilityManager_ClearData(apThis);
	BSTScatterTableBase_dtor_CombatMathUtilities(&apThis->k58);
	BSTScatterTableBase_dtor_BGSObjectVisibilityManager(&apThis->k28);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSObjectVisibilityManager_scalar_deleting_dtor

// @f4 0x1401bac30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSObjectVisibilityManager {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 40-byte element stride.
void* Allocate40ByteEntries(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * 40, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSObjectVisibilityManager

// @f4 0x1401bac80  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatMathUtilities {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 144-byte element stride.
void* Allocate144ByteEntries(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(auiCount) * 144, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatMathUtilities

// @f4 0x1401bad90  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_BGSObjectVisibilityManager(uint32_t *apEntry,uint64_t apNext,uint32_t *aKey,uint32_t *aValue)

{

  if (apEntry != (uint32_t *)0x0) {

    *apEntry = *aKey;

    apEntry[1] = *aValue;

    apEntry[2] = aValue[1];

    apEntry[3] = aValue[2];

    apEntry[4] = aValue[3];

    apEntry[5] = aValue[4];

    apEntry[6] = aValue[5];

    *(uint64_t *)(apEntry + 8) = apNext;

  }

  return;

}

// @f4 0x1401badd0  bscore/BSTScatterTable.h:209
void BSTScatterTableKernel_ConstructEntry_CombatMathUtilities(uint64_t apEntry, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    if (apEntry == 0) {
        return;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(aKey);
    *reinterpret_cast<uint32_t*>(apEntry) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(aValue);
    *reinterpret_cast<uint32_t*>(apEntry + 0x10) = value3;
    const __m128 value5 = _mm_load_ps(reinterpret_cast<const float*>(aValue + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(apEntry + 0x20), value5);
    const __m128 value7 = _mm_load_ps(reinterpret_cast<const float*>(aValue + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(apEntry + 0x30), value7);
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(aValue + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(apEntry + 0x40), value9);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(aValue + 0x40);
    *reinterpret_cast<uint64_t*>(apEntry + 0x80) = apNext;
    *reinterpret_cast<uint32_t*>(apEntry + 0x50) = value11;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(aValue + 0x44);
    *reinterpret_cast<uint32_t*>(apEntry + 0x54) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(aValue + 0x48);
    *reinterpret_cast<uint32_t*>(apEntry + 0x58) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(aValue + 0x4c);
    *reinterpret_cast<uint32_t*>(apEntry + 0x5c) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(aValue + 0x50);
    *reinterpret_cast<uint32_t*>(apEntry + 0x60) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(aValue + 0x54);
    *reinterpret_cast<uint32_t*>(apEntry + 0x64) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(aValue + 0x60);
    *reinterpret_cast<uint32_t*>(apEntry + 0x70) = value24;
    return;
}

// @f4 0x1401bae40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSObjectVisibilityManager

// @f4 0x1401bae80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatMathUtilities {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatMathUtilities(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatMathUtilities

// @f4 0x1401baf40  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BGSObjectVisibilityManager {
// BSTHashMapBase_GetAt_BGSObjectVisibilityManager: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_BGSObjectVisibilityManager(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_BGSObjectVisibilityManager(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSObjectVisibilityManager

// @f4 0x1401bafa0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager_2 {
// One entry of the bucket chain.  src: reasoned name
struct HashEntry {
    uint32_t key;       // +0
    char pad004[0x1c];
    HashEntry* next;    // +0x20
};

// Table that keeps the bucket chains.  src: reasoned name
struct HashTable {
    char pad000[4];
    uint32_t mask;      // +4
    char pad008[8];
    HashEntry* sentinel;    // +0x10
};

// Finds the entry with the given key, walking the bucket chain.  src: reasoned name
HashEntry* BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager_2(HashTable* self, char* apTable, uint32_t aHashValue, uint32_t* aKey)
{
    HashEntry* result = 0;
    if (apTable) {
        uint32_t mask = self->mask - 1;
        HashEntry* entry = (HashEntry*)(apTable + (uint64_t)(mask & aHashValue) * 0x28);
        if (entry && entry->next) {
            uint32_t wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != self->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager_2

// @f4 0x1401bb000  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSObjectVisibilityManager {
// BSTScatterTableBase_GetAtImpl_BGSObjectVisibilityManager: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BGSObjectVisibilityManager(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BGSObjectVisibilityManager(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BGSObjectVisibilityManager(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSObjectVisibilityManager

// @f4 0x1401bb050  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager

// @f4 0x1401bb0b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatMathUtilities {
// One hash-table slot.
struct Slot
{
    unsigned char pad80[0x80];
    void* field80;            // 0x80
    unsigned char pad88[8];   // 0x88
};

// The table state.
struct Self
{
    uint32_t field0;          // 0x00
    uint32_t mask;            // 0x04
    uint32_t count;           // 0x08
    uint32_t cursor;          // 0x0c
};

// Takes the next free slot from the table.
extern "C" void* BSTScatterTableKernel_GetNewEntry_CombatMathUtilities(Self* self, void* apTable)
{
    uint32_t count = self->count;
    void* result = 0;

    if (count != 0)
    {
        uint32_t limit = self->mask - 1;
        size_t cursor = self->cursor;
        do
        {
            uint32_t index = (uint32_t)((cursor - 1) & limit);
            cursor = index;
            self->cursor = (uint32_t)cursor;

            Slot* slot = (Slot*)((char*)apTable + (size_t)index * 0x90);
            if (slot->field80 == 0)
                result = slot;
        }
        while (result == 0);

        self->count = count - 1;
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatMathUtilities

// @f4 0x1401bb110  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager {
// BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager: the first entry in [a_begin, a_end) whose pointer at +0x20 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    void*    value;  // 20
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSObjectVisibilityManager

// @f4 0x1401bb130  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_CombatMathUtilities {
// BSTScatterTableKernel_GetOccupied_CombatMathUtilities: the first entry in [a_begin, a_end) whose pointer at +0x80 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    void*    value;  // 80
    uint64_t unk88;  // 88
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_CombatMathUtilities(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_CombatMathUtilities

// @f4 0x1401bb150  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager(void* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & auiHashValue;
    uint64_t offset = masked + (masked * 4);
    return apTable + (offset * 8);
}

// @f4 0x1401bb170  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSObjectVisibilityManager_2(void* self, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & auiHashValue;
    uint64_t offset = masked + (masked * 4);
    return apTable + (offset * 8);
}

// @f4 0x1401bb190  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_CombatMathUtilities {
// One 0x90-byte bucket.  src: reasoned name
struct Bucket {
    char unknown000[0x90];
};

// A hash table with its capacity at +0x04.  src: reasoned name
struct Table {
    uint32_t unknown000;
    uint32_t capacity;

    Bucket* BSTScatterTableKernel_HashToEntry_CombatMathUtilities(Bucket* buckets, uint32_t hash) const;
};

// The bucket a hash falls in.
Bucket* Table::BSTScatterTableKernel_HashToEntry_CombatMathUtilities(Bucket* apTable, uint32_t auiHashValue) const
{
    return &apTable[(capacity - 1) & auiHashValue];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_CombatMathUtilities

// @f4 0x1401bb1b0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSObjectVisibilityManager(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1401bb1c0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatMathUtilities(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x1401bb1d0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
};


void BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager(Object* apArg1, Object2* apTable)
{
    if (apTable != 0 && apArg1->m4 != 0)
    {
        int value = apArg1->m4;
        int cur = value;
        Object3* cur2 = (Object3*)&apTable->m20;
        do
        {
            cur2->m0 = 0;
            cur = cur - 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x28);
        } while ((cur) != 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSObjectVisibilityManager

// @f4 0x1401bb1f0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_CombatMathUtilities {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle;
namespace CombatMathUtilities {
class Box;
}
template <class A, class B>
struct BSTTuple;
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;
template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
    uint8_t pad0[0x80];
    BSTScatterTableEntry* pNext;
    uint8_t pad88[0x8];
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType EntryType;
    void InitializeTable(EntryType* apTable);
    uint8_t pad0[0x4];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;
typedef BSTTuple<CombatMathUtilities::Box, float> BoxTuple;
typedef BSTScatterTableTraits<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefrHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefrHandle, BoxTuple, BSTScatterTableDefaultKVStorage> >, 8> RefrBoxTraits;

// src: PC_PDB_2019 0x1401bb1f0
template <>
void BSTScatterTableKernel<RefrBoxTraits>::InitializeTable(EntryType* apTable)
{
    if (apTable != 0 && uiSize != 0)
    {
        unsigned int count = uiSize;
        EntryType* entry = apTable;
        do
        {
            entry->pNext = 0;
            --count;
            ++entry;
        } while (count != 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_CombatMathUtilities

// @f4 0x1401bb220  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSObjectVisibilityManager

// @f4 0x1401bb230  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatMathUtilities {
void BSTScatterTableKernel_NoOpFunctor_CombatMathUtilities()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatMathUtilities

// @f4 0x1401bb240  game/ai/combat/CombatMathUtilities.h:280
namespace ns_CombatMathUtilities_Box_QCenter {
struct Box {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    void* QCenter();
};

void* Box::QCenter() {
    return &unk40;
}
}   // namespace ns_CombatMathUtilities_Box_QCenter

// @f4 0x1401bb250  game/ai/combat/CombatMathUtilities.h:117
// Stand-in for the pointed-to type until include/ defines it.
struct Shape {
    uint16_t usID;
    uint16_t QID();
};

// Reads the value through argument 1.
uint16_t Shape::QID() { return usID; }

// @f4 0x1401bb260  shared/misc/handletypes.h:117
// src: REASONED copies one 32-bit value and returns the destination.
uint32_t* CopyDwordAndReturnDestination(const uint32_t* source, uint32_t* destination) {
    *destination = *source;
    return destination;
}

// @f4 0x1401bb270  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSObjectVisibilityManager(void* self) { return self; }

// @f4 0x1401bb280  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSObjectVisibilityManager(void* self) { return self; }

// @f4 0x1401bb290  bscore/BSTScatterTable.h:77
// Copies a 32-bit value from src to dst and returns dst.
int* BSTScatterTableEntry_QKey_CombatMathUtilities(const int* src, int* dst)
{
    *dst = *src;
    return dst;
}

// @f4 0x1401bb2a0  game/ai/combat/CombatMathUtilities.h:327
// Returns the object itself.
void* CombatMathUtilities_GenericShape_QShape(void* self) { return self; }

// @f4 0x1401bb2b0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BGSObjectVisibilityManager[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager()
{
    return BSTScatterTableKernel_deadbeef_BGSObjectVisibilityManager;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSObjectVisibilityManager

// @f4 0x1401bb2c0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatMathUtilities {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_CombatMathUtilities[];

void* BSTScatterTableKernel_QTerminatorAddr_CombatMathUtilities()
{
    return BSTScatterTableKernel_deadbeef_CombatMathUtilities;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatMathUtilities

// @f4 0x1401bb2d0  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_BSTTuple {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* HandleDetail_AsKeyStorage_QValue_BSTTuple(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_BSTTuple

// @f4 0x1401bb2e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSObjectVisibilityManager {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSObjectVisibilityManager(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSObjectVisibilityManager

// @f4 0x1401bb2f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSObjectVisibilityManager {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_BGSObjectVisibilityManager(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSObjectVisibilityManager

// @f4 0x1401bb300  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CombatMathUtilities {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSTScatterTableEntry_QValue_CombatMathUtilities(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatMathUtilities

// @f4 0x1401bb310  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSObjectVisibilityManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSObjectVisibilityManager(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 32> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSObjectVisibilityManager(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSObjectVisibilityManager
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1401bb420  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatMathUtilities {
struct MemoryManager;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct MemoryManager {
    static MemoryManager* GetSingleton();
};

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ScatterEntry {
    uint32_t key;
    uint8_t valueData[0x7C];
    ScatterEntry* next;
    uint64_t trailingData;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2(BSTScatterTable* table,
                              ScatterEntry* entries,
                              uint32_t hash,
                              ScatterEntry* sourceEntry);

// BSTScatterTable<uint32_t, ...>::Grow  // src: reasoned
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    void BSTScatterTableBase_Rehash_CombatMathUtilities();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatMathUtilities() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(MemoryManager::GetSingleton(),
                      static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
                      0,
                      false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatMathUtilities

// @f4 0x1401bb540  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CombatMathUtilities {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_CombatMathUtilities(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CombatMathUtilities

// @f4 0x1401bb590  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_CombatMathUtilities(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(self, a, b, c, scratch);
}

// @f4 0x1401bb5b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CombatMathUtilities {
// Turns the packed key into a 64-bit id, then reports it together with its entry slot in the owner's list.
void BSCRC32_GenerateCRC_2(unsigned long long* id, unsigned int raw, int mode);
void BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(void* self, void* list, unsigned int id, const unsigned int* key, unsigned int* entry);

struct Owner {
    char unk00[0x20];
    void* list;                // 0x20

    void BSTScatterTableBase_RemoveImpl_CombatMathUtilities(const unsigned int* key);
};

void Owner::BSTScatterTableBase_RemoveImpl_CombatMathUtilities(const unsigned int* aKey)
{
    unsigned int entry;
    unsigned long long id;
    BSCRC32_GenerateCRC_2(&id, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_CombatMathUtilities(this, this->list, (unsigned int)id, aKey, &entry);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CombatMathUtilities

// @f4 0x1401bb6c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSObjectVisibilityManager {
struct ScatterEntry {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSObjectVisibilityManager(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSObjectVisibilityManager

// @f4 0x1401bb810  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2 {
struct ScatterEntry {
    uint32_t key;
    uint8_t data[0x7c];
    ScatterEntry* next;
    uint64_t pad88;
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatMathUtilities(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts a pre-built entry into the scatter table, resolving bucket collisions.
    // src: PC_PDB_2019 0x1401bb810
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterEntry& entry);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry& apEntry) {
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            memcpy_s(slot, sizeof(ScatterEntry), &apEntry, sizeof(ScatterEntry));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_CombatMathUtilities(this, entries);
            uint32_t homeHash;
            BSCRC32_GenerateCRC_2(&homeHash, slot->key, 0);
            ScatterEntry* home = &entries[(capacity - 1) & homeHash];
            if (slot == home) {
                memcpy_s(spare, sizeof(ScatterEntry), &apEntry, sizeof(ScatterEntry));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                ScatterEntry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                prev->next = spare;
                memcpy_s(slot, sizeof(ScatterEntry), &apEntry, sizeof(ScatterEntry));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_2

// @f4 0x1401bb9a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_3 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_3(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager_ObjectVisibilityData_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BGSObjectVisibilityManager(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_3

// @f4 0x1401bba30  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_4 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatMathUtilities(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_4(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSObjectVisibilityManager(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CombatMathUtilities(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSObjectVisibilityManager_4

// @f4 0x1429af440  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSObjectVisibilityManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSObjectVisibilityManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSObjectVisibilityManager, 0);
}
