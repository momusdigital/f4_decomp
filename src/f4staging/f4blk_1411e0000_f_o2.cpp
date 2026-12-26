// src/f4staging/f4blk_1411e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x1411ef000
namespace f4m_1411ef000 {
extern uint8_t DAT_1458cd0a8;
extern uint32_t DAT_1458cd0c8;
extern uint8_t DAT_142b51850;

struct Param_1411ef000
{
    void* target;                                  
};

struct RefObject_1411ef000
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual RefObject_1411ef000* unk78(Param_1411ef000* arg) = 0;

    long refCount;                                 
    void* linked;                                  
};

void FUN_1424a4830(void* table);
void FUN_142936bcc(void* table);
RefObject_1411ef000* FUN_1424a5270(void* table, RefObject_1411ef000** slot);
void FUN_1424a5260(void* table, RefObject_1411ef000** slot, RefObject_1411ef000* object);
void FUN_14249f280(void* first, void* second);

static inline void EnsureInitialized_1411ef000()
{
    if ((DAT_1458cd0c8 & 1) == 0)
    {
        DAT_1458cd0c8 |= 1;
        FUN_1424a4830(&DAT_1458cd0a8);
        FUN_142936bcc(&DAT_142b51850);
    }
}

static inline void ReleaseReference_1411ef000(RefObject_1411ef000* object)
{
    if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
        object->unk00(1);
}

bool FUN_1411ef000(void* unused, RefObject_1411ef000** slot, Param_1411ef000* param)
{
    RefObject_1411ef000* object = *slot;
    if (object != 0)
        _InterlockedIncrement(&object->refCount);

    EnsureInitialized_1411ef000();

    RefObject_1411ef000* result = FUN_1424a5270(&DAT_1458cd0a8, &object);
    ReleaseReference_1411ef000(object);

    if (result == 0)
    {
        result = (*slot)->unk78(param);

        RefObject_1411ef000* stored = *slot;
        if (stored != 0)
            _InterlockedIncrement(&stored->refCount);

        EnsureInitialized_1411ef000();
        FUN_1424a5260(&DAT_1458cd0a8, &stored, result);
        ReleaseReference_1411ef000(stored);
    }

    const bool changed = result->unk08();
    if (changed && param->target != result->linked)
        FUN_14249f280(result->linked, param->target);

    return changed;
}
}   // namespace f4m_1411ef000

// @f4 0x1411ef1c0
namespace f4m_1411ef1c0 {
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_141b11250(BSTArrayHeapAllocator*) throw();

struct StoredArray_1411ef1c0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
    ~StoredArray_1411ef1c0() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            entries.size = 0;
        }
        FUN_141b10fc0(&entries);
        FUN_141b11250(&allocator);
    }
};

class VirtualRefCounted_1411ef1c0 {
public:
    virtual void* DeleteThis(unsigned flags) throw();
    volatile long refCount;
};

struct StoredRef_1411ef1c0 {
    VirtualRefCounted_1411ef1c0* value;
    ~StoredRef_1411ef1c0() throw()
    {
        VirtualRefCounted_1411ef1c0* p = value;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->DeleteThis(1);
    }
};

class CombatBase_FUN_14108a530
{
public:
    virtual ~CombatBase_FUN_14108a530() throw();
};

void FUN_1411f0480(StoredArray_1411ef1c0* array, bool flag) throw();

// src: RTTI (class name)
class CombatPathingDebugData : public CombatBase_FUN_14108a530
{
public:
    virtual ~CombatPathingDebugData() throw();

    char pad08[8];
    StoredArray_1411ef1c0 array;        // 0x10
    StoredRef_1411ef1c0 ref;            // 0x28
    char pad30[8];
    BSFixedString name;                 // 0x38
};

CombatPathingDebugData::~CombatPathingDebugData() throw()
{
    FUN_1411f0480(&array, true);
}
}   // namespace f4m_1411ef1c0

// @f4 0x1411ef250
namespace f4m_1411ef250 {
// Engine layouts and member names. src: PDB 1.10.155
struct BGSSaveGameBuffer;
struct CombatPathingDebugData;
struct CombatFlags {
    int flags;
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    long refCount;
};
struct BSPathingSolution;

struct PathingRequestPtr {
    BSPathingRequest* pPtr;

    explicit PathingRequestPtr(BSPathingRequest* request) : pPtr(request) {
        if (request)
            _InterlockedIncrement(&request->refCount);
    }

    ~PathingRequestPtr() {
        BSPathingRequest* request = pPtr;
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }
};

struct BSPathingStreamWrite {
    virtual bool DoWriteString(const BSFixedString&) = 0;
    virtual bool DoWriteFloat(float) = 0;
    virtual bool DoWriteUInt64(uint64_t) = 0;
    virtual bool DoWriteInt64(int64_t) = 0;
    virtual bool DoWriteUInt32(uint32_t) = 0;
    virtual bool DoWriteInt32(int) = 0;
    virtual bool DoWriteUInt16(uint16_t) = 0;
    virtual bool DoWriteInt16(int16_t) = 0;
    virtual bool DoWriteUInt8(uint8_t) = 0;
    virtual bool DoWriteChar(char) = 0;
    virtual bool DoWriteBool(bool) = 0;
    virtual bool DoWriteNumericID(uint32_t) = 0;
    virtual bool DoWritePathingRequest(const PathingRequestPtr&) = 0;
    virtual bool DoWritePathingSolution(BSPathingSolution* const&) = 0;
};

struct PathingStreamSaveGame;
extern "C" {
    void FUN_1408ab100(CombatFlags*, BGSSaveGameBuffer*);
    void FUN_140d09b30(BGSSaveGameBuffer*, const char*, bool);
    void FUN_140d09c70(BGSSaveGameBuffer*, uint32_t);
    void FUN_140f3fe10(PathingStreamSaveGame*, BGSSaveGameBuffer*);
    void FUN_140f3fe30(PathingStreamSaveGame*);
    void FUN_14108be50(CombatPathingDebugData*, BGSSaveGameBuffer*);
    const char* FUN_141b41fe0(const BSFixedString*);
}

struct PathingStreamSaveGame {
    const void* vtable;
    BGSSaveGameBuffer* apSaveGameBuffer;

    explicit PathingStreamSaveGame(BGSSaveGameBuffer* buffer) { FUN_140f3fe10(this, buffer); }
    ~PathingStreamSaveGame() { FUN_140f3fe30(this); }

    BSPathingStreamWrite& Writer() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T* Data() const { return static_cast<const T*>(data); }
};

template <class T>
uint32_t SaveArraySize(BGSSaveGameBuffer* buffer, const BSTArray<T>* array) {
    uint32_t count = array ? array->size : 0;
    FUN_140d09c70(buffer, count);
    return count;
}

struct BSNavmeshInfo {
    uint32_t numericID;
};

struct BSNavmeshTriHandle {
    BSNavmeshInfo* pNavMeshInfo;
    uint16_t usTriangle;

    void Write(BSPathingStreamWrite& stream) const {
        uint32_t id = 0;
        if (pNavMeshInfo)
            id = pNavMeshInfo->numericID;
        stream.DoWriteNumericID(id);
        stream.DoWriteUInt16(usTriangle);
    }
};

struct BSNavmeshTriLocation : BSNavmeshTriHandle {
    NiPoint3 Location;

    void Write(BSPathingStreamWrite& stream) const {
        BSNavmeshTriHandle::Write(stream);
        stream.DoWriteFloat(Location.x);
        stream.DoWriteFloat(Location.y);
        stream.DoWriteFloat(Location.z);
    }
};

struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
    int iEdgeIndex;

    void Write(BSPathingStreamWrite& stream) const {
        BSNavmeshTriHandle::Write(stream);
        stream.DoWriteInt32(iEdgeIndex);
    }
};

struct TrianglePair {
    BSNavmeshTriLocation first;
    BSNavmeshTriLocation second;

    void Write(BSPathingStreamWrite& stream) const {
        first.Write(stream);
        second.Write(stream);
    }
};

struct DebugGoal {
    TrianglePair triangles;
    uint8_t firstFlag;
    uint8_t secondFlag;

    void Write(BSPathingStreamWrite& stream) const {
        triangles.Write(stream);
        stream.DoWriteUInt8(firstFlag);
        stream.DoWriteUInt8(secondFlag);
    }
};

struct CombatPathingDebugData {
    struct PathData {
        BSTArray<TrianglePair> TriangleArray;
        BSTArray<BSNavmeshTriLocation> TrianglePathArray;
        BSTArray<DebugGoal> GoalArray;
        BSTArray<BSNavmeshEdgeHandle> InvalidEdgeArray;
        BSPathingSolution* spPath;
    };

    const void* vtable;
    uint32_t refCount;
    BSTArray<PathData*> PathDataArray;
    BSPathingRequest* spRequest;
    CombatFlags Flags;
    BSFixedString Name;
};

// CombatPathingDebugData::SaveGame. src: PDB 1.10.155
extern "C" void FUN_1411ef250(CombatPathingDebugData* debugData, BGSSaveGameBuffer* buffer) {
    FUN_14108be50(debugData, buffer);
    PathingStreamSaveGame stream(buffer);
    PathingRequestPtr request(debugData->spRequest);
    stream.Writer().DoWritePathingRequest(request);

    const auto* paths = &debugData->PathDataArray;
    const uint32_t pathCount = paths ? debugData->PathDataArray.size : 0;
    FUN_140d09c70(buffer, pathCount);
    if (pathCount) {
        size_t pathsLeft = pathCount;
        size_t pathIndex = 0;
        do {
            const auto* data = paths->Data();
            const uint32_t triangleCount = SaveArraySize(buffer, &data[pathIndex]->TriangleArray);
            for (uint32_t index = 0; index < triangleCount; ++index)
                data[pathIndex]->TriangleArray.Data()[index].Write(stream.Writer());

            const auto* trianglePath = data[pathIndex];
            const uint32_t trianglePathCount = &trianglePath->TrianglePathArray ? trianglePath->TrianglePathArray.size : 0;
            FUN_140d09c70(buffer, trianglePathCount);
            for (uint32_t index = 0; index < trianglePathCount; ++index)
                data[pathIndex]->TrianglePathArray.Data()[index].Write(stream.Writer());

            const auto* goals = data[pathIndex];
            const uint32_t goalCount = &goals->GoalArray ? goals->GoalArray.size : 0;
            FUN_140d09c70(buffer, goalCount);
            for (uint32_t index = 0; index < goalCount; ++index)
                data[pathIndex]->GoalArray.Data()[index].Write(stream.Writer());

            const auto* invalidEdges = data[pathIndex];
            const uint32_t invalidEdgeCount = &invalidEdges->InvalidEdgeArray ? invalidEdges->InvalidEdgeArray.size : 0;
            FUN_140d09c70(buffer, invalidEdgeCount);
            for (uint32_t index = 0; index < invalidEdgeCount; ++index)
                data[pathIndex]->InvalidEdgeArray.Data()[index].Write(stream.Writer());

            stream.Writer().DoWritePathingSolution(data[pathIndex++]->spPath);
        } while (--pathsLeft);
    }
    FUN_1408ab100(&debugData->Flags, buffer);
    FUN_140d09b30(buffer, FUN_141b41fe0(&debugData->Name), false);
}
}   // namespace f4m_1411ef250

// @f4 0x1411efd50
namespace f4m_1411efd50 {
extern uint32_t DAT_145ada664, DAT_145ada660;
extern const char DAT_142d7a598[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathingDebugData; caches the registered type ID.
uint32_t FUN_1411efd50() {
    if (!(DAT_145ada664 & 1)) {
        DAT_145ada664 |= 1;
        return DAT_145ada660 = FUN_14108a550(DAT_142d7a598);
    }
    return DAT_145ada660;
}
}   // namespace f4m_1411efd50

// @f4 0x1411efe90
namespace f4m_1411efe90 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411efe90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411efe90

// @f4 0x1411eff10
namespace f4m_1411eff10 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411eff10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411eff10

// @f4 0x1411effa0
namespace f4m_1411effa0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1411effa0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1411effa0

// @f4 0x1411effc0
namespace f4m_1411effc0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1411effc0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1411effc0
