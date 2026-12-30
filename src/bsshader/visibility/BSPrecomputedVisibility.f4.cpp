// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "shared/NiBinaryStream.h"
#include "BSIntrusiveRefCounted.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"

// @f4 0x1427ad130  bsshader/visibility/BSPrecomputedVisibility.cpp:747
namespace ns_BSPrecomputedVisibility_CellVisibilityData_Save {
// src: PC_PDB_2019 0x1427ad130

namespace Umbra
{
    class Tome
    {
    public:
        unsigned int getSize() const;
    };
}

namespace NiFile
{
    enum OpenMode
    {
        READ_ONLY = 0,
        WRITE_ONLY = 1,
        APPEND_ONLY = 2
    };
}


class BSFile : public NiBinaryStream
{
public:
    BSFile(const char* apName, NiFile::OpenMode aeMode, unsigned long long auiBufferSize, bool abTextMode);
    virtual ~BSFile();
    virtual bool Open(bool abTestOnly, bool abNoThrow);
    void Close();

    // remaining file state (buffers, name, handles), only touched by BSFile itself
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
};


namespace BSPrecomputedVisibility
{
    class CellVisibilityData : public BSIntrusiveRefCounted
    {
    public:
        void Save(const char* apFilename);

        const Umbra::Tome* pUmbraTome;
    };
}

void BSPrecomputedVisibility::CellVisibilityData::Save(const char* apFilename)
{
    if (pUmbraTome && apFilename && *apFilename)
    {
        unsigned int uiSize = pUmbraTome->getSize();
        if (uiSize)
        {
            BSFile outfile(apFilename, NiFile::WRITE_ONLY, uiSize, false);
            if (outfile.Open(false, false))
            {
                outfile.Write(pUmbraTome, uiSize);
                outfile.Close();
            }
        }
    }
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_Save

// @f4 0x1427ad400  bsshader/visibility/BSPrecomputedVisibility.cpp:2123
namespace ns_BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class ItemArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;          // 0x10
};

void BSTArray_DestructItems_CellVisibilityDataRecord(ItemArray* array, uint32_t first, uint32_t count) throw();
void BSTArray_CopyTo_BSPrecomputedVisibility(void* target, ItemArray* array) throw();

struct TomeCollection
{
    char pad00[0x10];
    ItemArray items;  // 0x10

    void BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(void* target);
};

void TomeCollection::BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(void* arCellVisibilityDataA)
{
    ScopedMemoryContext memoryContext(0x27);
    ItemArray* array = &items;
    if (array->data)
    {
        BSTArray_DestructItems_CellVisibilityDataRecord(array, 0, array->base.size);
        array->Deallocate();
        array->base.size = 0;
    }
    BSTArray_CopyTo_BSPrecomputedVisibility(arCellVisibilityDataA, array);
}
}   // namespace ns_BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData

// @f4 0x1427ae2f0  bsshader/visibility/BSPrecomputedVisibility.cpp:1120
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery {
typedef uint64_t vfunc_t(...);

class NiCamera;
namespace BSJobs {
class JobList;
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
namespace BSPreCulledObjects { bool QEnabled(); }
namespace BSJobs {
class JobList {
public:
    void Submit(BSJobs::JobList *, bool);
};
}
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void LaunchQuery(NiCamera * apCamera);
};
}

extern uint8_t BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn;
extern char BSPrecomputedVisibility_DoMultithreadedVisQuery_uValue_str;
extern __declspec(thread) uint32_t etMemContextS;
void BSJobs_JobList_AddJob(uint8_t *, vfunc_t *, uint8_t *, char *);

void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_Umbra_Tome(uint8_t *, uint8_t *, uint8_t *);
void BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery(uint8_t *, uint8_t *, uint8_t *);
void BSPrecomputedVisibility_DoorStateData_Update_Umbra_Tome(uint8_t *);
void BSPrecomputedVisibility_DoorStateData_Update_Umbra_TomeCollection(uint8_t *);

int Umbra_TomeCollection_getNumTomes(uint64_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1427ae2f0
void BSPrecomputedVisibility::MultiCellVisibilityData::LaunchQuery(NiCamera * apCamera)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apCamera;
    uint8_t *v2;
    bool v3;
    int v4;
    int64_t v5;
    int64_t index;

    MemoryContextScope ctx0(0x27);
    v3 = BSPreCulledObjects::QEnabled();
    if (((v3) && (a1 != (uint8_t *)0x0)) && (BSPrecomputedVisibility_DoMultithreadedVisQuery_uValue_str != '\0')) {
        if (*(int *)(self + 0x80) == 1) {
            v2 = *(uint8_t **)(**(int64_t **)(self + 0x70) + 8);
            *(uint8_t **)(self + 0xd8) = v2;
            if (v2 != (uint8_t *)0x0) {
                BSPrecomputedVisibility_DoorStateData_Update_Umbra_Tome(v2);
                index = 0;
                v5 = 4;
                do {
                    BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery_Umbra_Tome ((uint8_t *)(*(int64_t *)(self + 0x108) + index),a1, *(uint8_t **)(self + 0xd8));
                    BSJobs_JobList_AddJob(*(uint8_t **)(self + 0x48),(vfunc_t *)&BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn, (uint8_t *)(*(int64_t *)(self + 0x108) + index),(char *)0x0);
                    index = index + 0x19220;
                    v5 = v5 + -1;
                } while (v5 != 0);
                ((BSJobs::JobList *)(*(uint8_t **)(self + 0x48)))->Submit((BSJobs::JobList *)((uint8_t *)0x0), false);
                *(uint32_t *)(self + 0x100) = 1;
            }
        }
        else if ((*(int64_t *)(self + 0xe0) != 0) && (v4 = Umbra_TomeCollection_getNumTomes(*(uint64_t *)(*(int64_t *)(self + 0xe0) + 8)), 0 < v4)) {
            BSPrecomputedVisibility_DoorStateData_Update_Umbra_TomeCollection(*(uint8_t **)(*(int64_t *)(self + 0xe0) + 8));
            index = 0;
            v5 = 4;
            do {
                BSPrecomputedVisibility_BackgroundQuery_PrepareForQuery ((uint8_t *)(*(int64_t *)(self + 0x108) + index),a1, *(uint8_t **)(*(int64_t *)(self + 0xe0) + 8));
                BSJobs_JobList_AddJob(*(uint8_t **)(self + 0x48),(vfunc_t *)&BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQueryFn, (uint8_t *)(*(int64_t *)(self + 0x108) + index),(char *)0x0);
                index = index + 0x19220;
                v5 = v5 + -1;
            } while (v5 != 0);
            ((BSJobs::JobList *)(*(uint8_t **)(self + 0x48)))->Submit((BSJobs::JobList *)((uint8_t *)0x0), false);
            *(uint32_t *)(self + 0x100) = 2;
        }
    }
    return;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery

// @f4 0x1427ae4b0  bsshader/visibility/BSPrecomputedVisibility.cpp:1480
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoQuery {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiCamera;
struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Allocator, unsigned int N> class BSTObjectArena;
namespace BSPreCulledObjects { struct ObjectRecord; }

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

// The Umbra 3 runtime is a static library without names in the map: its members are called through FUN_ placeholders,
// wrapped in inline members that carry the library's public names.
namespace Umbra {
class Tome;
class TomeCollection;
class Query;
class IndexList;
class Visibility;
class OcclusionBuffer;
class ShadowCullerExt;
class DebugRenderer;
class Vector3 {
public:
    float v[3];
};
}
extern Umbra::Query* Umbra_QueryExt_ctor_Tome(void* self, const Umbra::Tome* tome);                 // Umbra::Query::Query(const Tome*)
extern Umbra::Query* Umbra_QueryExt_ctor_TomeCollection(void* self, const Umbra::TomeCollection* collection); // Umbra::Query::Query(const TomeCollection*)
extern void Umbra_Query_dtor(Umbra::Query* self);                                           // Umbra::Query::~Query
extern void Umbra_Query_setGateStates(Umbra::Query* self, Umbra::DebugRenderer* debug);              // Umbra::Query::setDebugRenderer
extern int Umbra_Query_queryPortalVisibility(Umbra::Query* self, unsigned int flags, const Umbra::Visibility& visibility, const void* camera,
                         float distance, float accurateDistance, const int* clusters, int numClusters, int numThreads,
                         int threadId);                                                  // Umbra::Query::queryPortalVisibility
extern int Umbra_QueryExt_buildMaskShadowCuller(Umbra::Query* self, Umbra::ShadowCullerExt* culler, const Umbra::Visibility& visibility,
                         const Umbra::Vector3* lightDir, const Umbra::Vector3* dynBounds, int numDynBounds,
                         const float* maxDistance, int flags, const void* extra, int extraCount);
extern int Umbra_QueryExt_queryStaticShadowCasters(Umbra::Query* self, Umbra::ShadowCullerExt* culler, Umbra::IndexList* outObjects, int flags,
                         int jobIdx, int numJobs, const void* extra);
extern int Umbra_TomeCollection_getObjectCount(const Umbra::TomeCollection* self);                             // Umbra::TomeCollection::getObjectCount
extern unsigned int Umbra_TomeCollection_getObjectUserID(const Umbra::TomeCollection* self, int idx);           // Umbra::TomeCollection::getObjectUserID
extern void Umbra_IndexList_ctor_int(Umbra::IndexList* self, int* arr, int capacity, int size);     // Umbra::IndexList::IndexList
extern int Umbra_IndexList_getSize(const Umbra::IndexList* self);                                  // Umbra::IndexList::getSize
extern void Umbra_IndexList_setSize(Umbra::IndexList* self, int size);                             // Umbra::IndexList::setSize
extern int* Umbra_IndexList_getPtr(const Umbra::IndexList* self);                                 // Umbra::IndexList::getPtr
extern void Umbra_Visibility_ctor(Umbra::Visibility* self);                                      // Umbra::Visibility::Visibility
extern void Umbra_Visibility_setOutputObjects(Umbra::Visibility* self, Umbra::IndexList* objects);           // Umbra::Visibility::setOutputObjects
extern void Umbra_Visibility_setOutputBuffer(Umbra::Visibility* self, Umbra::OcclusionBuffer* buffer);      // Umbra::Visibility::setOutputBuffer

namespace Umbra {
class Tome {
public:
    int getObjectCount() const;
    unsigned int getObjectUserID(int idx) const;
};
class TomeCollection {
public:
    int getObjectCount() const { return Umbra_TomeCollection_getObjectCount(this); }
    unsigned int getObjectUserID(int idx) const { return Umbra_TomeCollection_getObjectUserID(this, idx); }
};
class IndexList {
public:
    IndexList(int* arr, int capacity, int size = 0) { Umbra_IndexList_ctor_int(this, arr, capacity, size); }
    int getSize() const { return Umbra_IndexList_getSize(this); }
    void setSize(int size) { Umbra_IndexList_setSize(this, size); }
    int* getPtr() const { return Umbra_IndexList_getPtr(this); }
    char m_mem[0x20];
};
class Visibility {
public:
    Visibility() { Umbra_Visibility_ctor(this); }
    void setOutputObjects(IndexList* objects) { Umbra_Visibility_setOutputObjects(this, objects); }
    void setOutputBuffer(OcclusionBuffer* buffer) { Umbra_Visibility_setOutputBuffer(this, buffer); }
    char m_mem[0x80];
};
class CameraTransform {
public:
    CameraTransform();
    char m_mem[0x200];
};
}

extern bool BSPrecomputedVisibility_DoMultithreadedVisQuery_uValue_str;                  // background queries enabled
extern float BSPrecomputedVisibility_fAccurateOcclusionThreshold;
extern bool BSPrecomputedVisibility_bUseCameraBufferZone;
extern float BSPrecomputedVisibility_fUncertaintyDistance;
extern Umbra::DebugRenderer* BSPrecomputedVisibility_DoorStateData_pDoors;
extern char BSGraphics_gRenderer[];                // renderer object locked around the wait
extern bool BSGraphics_Renderer_TryUnlockForDebugGeometry(void* self);
extern void BSGraphics_Renderer_LockForDebugGeometry(void* self);
extern bool BSDynamicObjectQueryManager_QEnabled();                // BSDynamicObjectQueryManager::QActive

template <class T, class Policy>
class BSTSet {
public:
    unsigned int Size() const { return uiSize - uiFree; }
    unsigned int pad00;
    unsigned int pad04;
    unsigned int pad08;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pEntries[3];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
    explicit BSScrapArray(uint32_t auiReserveSize) { InitialReserve(Functor(this), auiReserveSize, sizeof(T)); }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T* begin() {
        T* first = static_cast<T*>(data);
        if (!size)
            first = 0;
        return first;
    }
    uint32_t GetSize() const { return size; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;
public:
    bool SetSize(uint32_t aiNewSize);
    // inline here because the game's code has the body in line at the rain site
    void SetAllocSize(uint32_t aiAllocSize) { BSTArrayBase::SetAllocSize(Functor(this), this->capacity, aiAllocSize, sizeof(T)); }
    T* GetData() { return static_cast<T*>(this->data); }
    uint32_t Add(const T& arItem) {
        uint32_t uiIndex = AddUninitialized(Functor(this), this->capacity, sizeof(T));
        new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        return uiIndex;
    }
};
// The game calls the kept copy of BSTArray<unsigned int>::SetAllocSize at the shadow site and has the same body in line
// at the rain site; a member cannot be both, so the call goes through the placeholder.
extern void BSTArray_unsigned_int_BSTArrayHeapAllocator_SetAllocSize(BSTArray<unsigned int, BSTArrayHeapAllocator>* self, unsigned int aiAllocSize);

class BitBuffer {
public:
    void SetSize(int aSize);
    bool GetBit(int aiBit) const {
        if (!pData)
            return false;
        return (pData[aiBit >> 5] & (1 << (aiBit & 31))) != 0;
    }
    void SetBit(int aiBit) {
        if (pData)
            pData[aiBit >> 5] |= 1 << (aiBit & 31);
    }
    // true when the bit was already set
    bool TestAndSet(int aiBit) {
        if (GetBit(aiBit))
            return true;
        SetBit(aiBit);
        return false;
    }
    unsigned int* pData;
    int iSize;
};

struct BSEventFlag {
    void Wait() { WaitForSingleObjectEx(hEvent, 0xffffffff, 0); }
    void* hEvent;
};

extern void BSJobs_JobList_Wait(void* self);      // BSJobs::JobList::Reset
namespace BSJobs {
class JobList {
public:
    void AddJob(void (*aFunction)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitForJobList, bool abSingleThreaded);
    void Reset() { BSJobs_JobList_Wait(this); }
};
}

namespace BSDynamicObjectQueryManager {
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;
void ExecuteQuery_OcclusionBuffer(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                  const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                  bool aUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
void ExecuteQuery_ShadowCullerExt(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                  const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                  bool aUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace BSPrecomputedVisibility {
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> ObjectArena;

namespace DoorStateData {
template <class T> void Update(T* apUmbraObject);
}
void SetupUmbraCameraTransform(NiCamera* apCamera, Umbra::CameraTransform& arOUTUmbraCameraTransform);

struct TomeCollection {
    void* pad00;
    Umbra::TomeCollection* pUmbraTomeCollection;
    // the PDB gives no members for this class; names are descriptive
    Umbra::TomeCollection* Get() const { return pUmbraTomeCollection; }
};

enum { NUM_BACKGROUND_QUERIES = 4 };
// unsigned: the listing compares the signed loop counter against it with an unsigned branch (cmp ebx, 5; jb)
static const unsigned int NUM_BACKGROUND_SHADOW_QUERIES = 5;

struct BackgroundQuery {
    void CombineResult(const BackgroundQuery& arOtherQuery);
    char QueryBuffer[0x19200];
    unsigned int* pVisibleBits;
    Umbra::OcclusionBuffer* pOcclusionBuffer;
    int eError;
    int pad19214;
    int iObjectCount;
    int pad1921c;
};

struct BackgroundShadowQuery {
    template <class T> void PrepareForQuery(T* apTome, Umbra::ShadowCullerExt* apShadowCuller);
    Umbra::Query* QQuery() { return reinterpret_cast<Umbra::Query*>(QueryBuffer); }
    void DoQuery() {
        Umbra_QueryExt_queryStaticShadowCasters(QQuery(), pShadowCuller, &Objects, 0, iJobIndex, NUM_BACKGROUND_SHADOW_QUERIES, 0);
    }
    char QueryBuffer[0x19000];
    Umbra::ShadowCullerExt* pShadowCuller;
    Umbra::IndexList Objects;
    int pad19028[3];
    int iJobIndex;
};

class MultiCellVisibilityData {
public:
    enum QueryMode { QUERY_NONE = 0, QUERY_SINGLE_CELL = 1, QUERY_MULTI_CELL = 2 };

    bool DoQuery(NiCamera* apCamera, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTVisibleIDs,
                 ObjectArena* apOUTVisibleObjects, bool abDirectionalShadow, const NiPoint3& aLightDirection,
                 float afShadowFarPlane, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTShadowVisibleIDs,
                 ObjectArena* apOUTShadowVisibleObjects, bool abDirectionalRain, const NiPoint3& aRainDirection,
                 float afRainFarPlane, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTRainVisibleIDs,
                 ObjectArena* apOUTRainVisibleObjects);
    void TrySwapTomes();

private:
    void DoDynamicObjectQuery_OcclusionBuffer(const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                              bool abUpdateFadeNodes, ObjectArena* apOUTVisibleObjects,
                                              BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
    template <class T>
    void DoDynamicObjectQuery(const NiCamera* apCamera, const T* apUmbraObject, bool abUpdateFadeNodes,
                              ObjectArena* apOUTVisibleObjects, BSScrapArray<Umbra::Vector3>* apOUTDynamicObjectBoundsA);
    static void LaunchShadowQueryFn(void* apData);

    // members at their PDB offsets and names; the ones this function does not touch are byte blocks or plain pointers
    char pad00[0x40];
    BSEventFlag QueryDoneEvent;
    BSJobs::JobList* pQueryJobList;
    BSEventFlag ShadowQueryDoneEvent;
    BSJobs::JobList* pShadowQueryJobList;
    BitBuffer DuplicateMask;
    char ActiveCellVisibilityDataA[0x18];
    BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy> DynamicObjectsA;
    char PendingDynamicObjectUpdatesA[0x18];
    void* spTomeCollectionBuildTask;
    const Umbra::Tome* pSingleCellUmbraTome;
    BSTSmartPointer<TomeCollection> spUmbraTomeCollection;
    BSTSmartPointer<TomeCollection> spPendingUmbraTomeCollection;
    Umbra::ShadowCullerExt* pShadowCuller;
    Umbra::ShadowCullerExt* pRainCuller;
    QueryMode CurrentQueryMode;
    bool bIsPaused;
    bool bNeedsBuild;
    BackgroundQuery* pBackgroundQueriesA;
    BackgroundShadowQuery* pBackgroundShadowQueriesA;
    Umbra::OcclusionBuffer* pUmbraOcclusionBuffer;
};

// src: PC_PDB_2019 0x1427ae4b0
bool MultiCellVisibilityData::DoQuery(NiCamera* apCamera, BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTVisibleIDs,
                                      ObjectArena* apOUTVisibleObjects, bool abDirectionalShadow,
                                      const NiPoint3& aLightDirection, float afShadowFarPlane,
                                      BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTShadowVisibleIDs,
                                      ObjectArena* apOUTShadowVisibleObjects, bool abDirectionalRain,
                                      const NiPoint3& aRainDirection, float afRainFarPlane,
                                      BSTArray<unsigned int, BSTArrayHeapAllocator>& arOUTRainVisibleIDs,
                                      ObjectArena* apOUTRainVisibleObjects)
{
    bool bResult = false;
    if (CurrentQueryMode != QUERY_NONE) {
        MemoryManager::AutoScrapBuffer qb(0x19000, 0x10);
        // pQuery, uiObjectCount and eError are not PDB locals (it lists frame locals only); the listing keeps them in
        // rsp+0x50, ebx / the this home, and ebx
        Umbra::Query* pQuery;
        unsigned int uiObjectCount;
        if (CurrentQueryMode == QUERY_SINGLE_CELL) {
            pQuery = qb.pPtr ? Umbra_QueryExt_ctor_Tome(qb.pPtr, pSingleCellUmbraTome) : 0;
            uiObjectCount = pSingleCellUmbraTome->getObjectCount();
            DoorStateData::Update<const Umbra::Tome>(pSingleCellUmbraTome);
        } else if (CurrentQueryMode == QUERY_MULTI_CELL) {
            pQuery = qb.pPtr ? Umbra_QueryExt_ctor_TomeCollection(qb.pPtr, spUmbraTomeCollection->Get()) : 0;
            uiObjectCount = spUmbraTomeCollection->Get()->getObjectCount();
            DoorStateData::Update<Umbra::TomeCollection>(spUmbraTomeCollection->Get());
        } else {
            return false;
        }
        if (BSPrecomputedVisibility_DoorStateData_pDoors)
            Umbra_Query_setGateStates(pQuery, BSPrecomputedVisibility_DoorStateData_pDoors);

        MemoryManager::AutoScrapBuffer ob(uiObjectCount * sizeof(int), 0x10);
        Umbra::IndexList objects(static_cast<int*>(ob.pPtr), uiObjectCount);
        Umbra::Visibility visibility;
        int eError;
        if (!BSPrecomputedVisibility_DoMultithreadedVisQuery_uValue_str) {
            Umbra::CameraTransform umbraCameraTransform;
            SetupUmbraCameraTransform(apCamera, umbraCameraTransform);
            visibility.setOutputObjects(&objects);
            visibility.setOutputBuffer(pUmbraOcclusionBuffer);
            unsigned int uiFlags = 0;
            if (BSPrecomputedVisibility_bUseCameraBufferZone)
                uiFlags = 2;
            eError = Umbra_Query_queryPortalVisibility(pQuery, uiFlags, visibility, &umbraCameraTransform, BSPrecomputedVisibility_fUncertaintyDistance,
                                   BSPrecomputedVisibility_fAccurateOcclusionThreshold, 0, 0, 1, 0);
        } else {
            bool bLocked = BSGraphics_Renderer_TryUnlockForDebugGeometry(BSGraphics_gRenderer);
            QueryDoneEvent.Wait();
            pQueryJobList->Reset();
            if (bLocked)
                BSGraphics_Renderer_LockForDebugGeometry(BSGraphics_gRenderer);
            for (int i = 1; i < NUM_BACKGROUND_QUERIES; ++i)
                pBackgroundQueriesA[0].CombineResult(pBackgroundQueriesA[i]);
            BackgroundQuery* pResult = pBackgroundQueriesA;
            const unsigned int* pVisibleBits = pResult->pVisibleBits;
            for (int i = 0; i < pResult->iObjectCount; ++i) {
                if (pVisibleBits[i >> 5] & (1 << (i & 31))) {
                    objects.setSize(objects.getSize() + 1);
                    int iLast = objects.getSize();
                    objects.getPtr()[iLast - 1] = i;
                }
            }
            Umbra::OcclusionBuffer* pBuffer = pBackgroundQueriesA->pOcclusionBuffer;
            pBackgroundQueriesA->pOcclusionBuffer = pUmbraOcclusionBuffer;
            pUmbraOcclusionBuffer = pBuffer;
            eError = pBackgroundQueriesA->eError;
            visibility.setOutputObjects(&objects);
            visibility.setOutputBuffer(pUmbraOcclusionBuffer);
        }

        if (pUmbraOcclusionBuffer && eError == 0) {
            int iVisibleCount = objects.getSize();
            if (iVisibleCount > 0) {
                int* pObject = objects.getPtr();
                int* pEnd = pObject + iVisibleCount;
                arOUTVisibleIDs.SetSize(iVisibleCount);
                unsigned int* pID = arOUTVisibleIDs.GetData();
                if (CurrentQueryMode == QUERY_SINGLE_CELL) {
                    for (; pObject != pEnd; ++pObject, ++pID)
                        *pID = pSingleCellUmbraTome->getObjectUserID(*pObject);
                } else {
                    for (; pObject != pEnd; ++pObject, ++pID)
                        *pID = spUmbraTomeCollection->Get()->getObjectUserID(*pObject);
                }
            }

            if (!abDirectionalShadow && !abDirectionalRain) {
                DoDynamicObjectQuery_OcclusionBuffer(apCamera, pUmbraOcclusionBuffer, true, apOUTVisibleObjects, 0);
            } else {
                BSScrapArray<Umbra::Vector3> dynamicBoundsA(DynamicObjectsA.Size() * 8);
                {
                    // not a PDB local (it lists frame locals only): the listing reads the member before the QActive call
                    const Umbra::OcclusionBuffer* pBuffer = pUmbraOcclusionBuffer;
                    if (BSDynamicObjectQueryManager_QEnabled())
                        BSDynamicObjectQueryManager::ExecuteQuery_OcclusionBuffer(DynamicObjectsA, apCamera, pBuffer, true,
                                                                                  apOUTVisibleObjects, &dynamicBoundsA);
                    else
                        DoDynamicObjectQuery<Umbra::OcclusionBuffer>(apCamera, pBuffer, true, apOUTVisibleObjects,
                                                                     &dynamicBoundsA);
                }

                if (abDirectionalShadow) {
                    eError = Umbra_QueryExt_buildMaskShadowCuller(pQuery, pShadowCuller, visibility,
                                           reinterpret_cast<const Umbra::Vector3*>(&aLightDirection),
                                           dynamicBoundsA.begin(), dynamicBoundsA.GetSize() / 2,
                                           afShadowFarPlane > 0.0f ? &afShadowFarPlane : 0, 0, 0, 0);
                    if (eError == 0) {
                        BSTArray_unsigned_int_BSTArrayHeapAllocator_SetAllocSize(&arOUTShadowVisibleIDs, uiObjectCount);
                        DuplicateMask.SetSize(uiObjectCount);
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<const Umbra::Tome>(pSingleCellUmbraTome,
                                                                                               pShadowCuller);
                            else if (CurrentQueryMode == QUERY_MULTI_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<Umbra::TomeCollection>(
                                    spUmbraTomeCollection->Get(), pShadowCuller);
                            if (i > 0)
                                pShadowQueryJobList->AddJob(LaunchShadowQueryFn, &pBackgroundShadowQueriesA[i], 0);
                        }
                        pShadowQueryJobList->Submit(0, false);
                        pBackgroundShadowQueriesA[0].DoQuery();
                        ShadowQueryDoneEvent.Wait();
                        pShadowQueryJobList->Reset();
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            int iCount = pBackgroundShadowQueriesA[i].Objects.getSize();
                            int* pObject = pBackgroundShadowQueriesA[i].Objects.getPtr();
                            int* pEnd = pObject + iCount;
                            while (pObject != pEnd) {
                                int iObject = *pObject++;
                                if (DuplicateMask.TestAndSet(iObject))
                                    continue;
                                if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                    arOUTShadowVisibleIDs.Add(pSingleCellUmbraTome->getObjectUserID(iObject));
                                else
                                    arOUTShadowVisibleIDs.Add(
                                        spUmbraTomeCollection->Get()->getObjectUserID(iObject));
                            }
                        }
                        // as above: the member is read before the QActive call
                        const Umbra::ShadowCullerExt* pCuller = pShadowCuller;
                        if (BSDynamicObjectQueryManager_QEnabled())
                            BSDynamicObjectQueryManager::ExecuteQuery_ShadowCullerExt(DynamicObjectsA, apCamera, pCuller,
                                                                                      false, apOUTShadowVisibleObjects, 0);
                        else
                            DoDynamicObjectQuery<Umbra::ShadowCullerExt>(apCamera, pCuller, false,
                                                                         apOUTShadowVisibleObjects, 0);
                    }
                }

                if (abDirectionalRain && afRainFarPlane > 0.0f) {
                    float maxraindist = afRainFarPlane;
                    eError = Umbra_QueryExt_buildMaskShadowCuller(pQuery, pRainCuller, visibility,
                                           reinterpret_cast<const Umbra::Vector3*>(&aRainDirection),
                                           dynamicBoundsA.begin(), dynamicBoundsA.GetSize() / 2, &maxraindist, 0, 0, 0);
                    if (eError == 0) {
                        arOUTRainVisibleIDs.SetAllocSize(uiObjectCount);
                        DuplicateMask.SetSize(uiObjectCount);
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<const Umbra::Tome>(pSingleCellUmbraTome,
                                                                                               pRainCuller);
                            else if (CurrentQueryMode == QUERY_MULTI_CELL)
                                pBackgroundShadowQueriesA[i].PrepareForQuery<Umbra::TomeCollection>(
                                    spUmbraTomeCollection->Get(), pRainCuller);
                            if (i > 0)
                                pShadowQueryJobList->AddJob(LaunchShadowQueryFn, &pBackgroundShadowQueriesA[i], 0);
                        }
                        pShadowQueryJobList->Submit(0, false);
                        pBackgroundShadowQueriesA[0].DoQuery();
                        ShadowQueryDoneEvent.Wait();
                        pShadowQueryJobList->Reset();
                        for (int i = 0; i < NUM_BACKGROUND_SHADOW_QUERIES; ++i) {
                            int iCount = pBackgroundShadowQueriesA[i].Objects.getSize();
                            int* pObject = pBackgroundShadowQueriesA[i].Objects.getPtr();
                            int* pEnd = pObject + iCount;
                            while (pObject != pEnd) {
                                int iObject = *pObject++;
                                if (DuplicateMask.TestAndSet(iObject))
                                    continue;
                                if (CurrentQueryMode == QUERY_SINGLE_CELL)
                                    arOUTRainVisibleIDs.Add(pSingleCellUmbraTome->getObjectUserID(iObject));
                                else
                                    arOUTRainVisibleIDs.Add(
                                        spUmbraTomeCollection->Get()->getObjectUserID(iObject));
                            }
                        }
                        DoDynamicObjectQuery<Umbra::ShadowCullerExt>(apCamera, pRainCuller, false,
                                                                     apOUTRainVisibleObjects, 0);
                    }
                }
            }
            bResult = true;
        }
        Umbra_Query_dtor(pQuery);
        pSingleCellUmbraTome = 0;
        CurrentQueryMode = QUERY_NONE;
    }
    TrySwapTomes();
    return bResult;
}
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_DoQuery
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1427af040  bsshader/visibility/BSPrecomputedVisibility.cpp:1886
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes {
namespace BSPrecomputedVisibility { class TomeCollection; }

class MemoryManager {
    friend class BSPrecomputedVisibility::TomeCollection;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern bool BSPrecomputedVisibility_DoorStateData_bDoorStateChanged;

namespace BSPrecomputedVisibility {
class TomeCollection {
public:
    ~TomeCollection();
    void operator delete(void* a_memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(a_memory, false);
    }

    volatile long refCount;   // +0x00
    uint32_t pad04;
    void* tomes;              // +0x08
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_other);
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> TomePointer;

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void TrySwapTomes();


    uint8_t unk000[0x30];
    BSSpinLock lock;                  // +0x30
    uint8_t unk038[0xe0 - 0x38];
    TomePointer tomes;      // +0xe0
    TomePointer pending;    // +0xe8
    uint8_t unk0f0[0x10];
    uint32_t busy;                    // +0x100
};
}

// src: PC_PDB_2019 0x1427af040
// When idle: takes the pending tome collection if it has tomes (under the lock) and flags the change.
void BSPrecomputedVisibility::MultiCellVisibilityData::TrySwapTomes()
{
    if (busy == 0) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (pending.ptr && pending.ptr->tomes) {
            tomes = pending;
            TomeCollection* old = pending.ptr;
            if (old) {
                pending.ptr = 0;
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    delete old;
                }
            }
            BSPrecomputedVisibility_DoorStateData_bDoorStateChanged = true;
        }
    }
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes

// @f4 0x1427af130  bsshader/visibility/BSPrecomputedVisibility.cpp:1280
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* apCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* apCriticalSection);

// src: PC_PDB_2019 (BSCriticalSection)
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(&kCriticalSection); }
    void Unlock() { LeaveCriticalSection(&kCriticalSection); }

    _RTL_CRITICAL_SECTION kCriticalSection;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }
        T* operator->() const { return pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Grows the array by one item and returns its index (-1 if it could not grow).
    uint32_t AddUninitializedItem()
    {
        const BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        return AddUninitialized(kAllocator, Allocator::QAllocSize(), sizeof(T));
    }
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount: the count kept in the object)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        apObject->IncRef();
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (CellVisibilityData: reference counted, the count first)
    class CellVisibilityData
    {
    public:
        ~CellVisibilityData();

        void IncRef() { _InterlockedIncrement(&iRefCount); }
        long DecRef() { return _InterlockedDecrement(&iRefCount); }

        long iRefCount;   // 0x00
    };

    // the data's scalar deleting destructor (delete with flag 1)
    void* BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(CellVisibilityData* apData, unsigned int auiFlags);
}

// Visibility data is deleted through its scalar deleting destructor.
template <>
inline void BSTSmartPointerIntrusiveRefCount::Release<BSPrecomputedVisibility::CellVisibilityData>(BSPrecomputedVisibility::CellVisibilityData* apObject)
{
    if (apObject->DecRef() == 0)
        BSPrecomputedVisibility::BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(apObject, 1);
}

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pObject;
        T* pOld = pObject;
        if (pNew != pOld)
        {
            if (pNew)
                RefManager::Acquire(pNew);
            pObject = pNew;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

namespace BSPrecomputedVisibility
{
    // src: PC_PDB_2019 (MultiCellVisibilityData; the cell entries are reasoned)
    class MultiCellVisibilityData
    {
    public:
        // The visibility data of one cell.
        struct CellEntry
        {
            BSTSmartPointer<CellVisibilityData> spData;   // 0x00
            unsigned int uiCellID;                        // 0x08
        };

        void AddCellVisibilityData(unsigned int auiCellID, const BSTSmartPointer<CellVisibilityData>& arspData);

        void* pVTable;                          // 0x00
        BSCriticalSection kLock;                // 0x08
        char cData30[0x70 - 0x30];
        BSTArray<CellEntry> kCells;             // 0x70
        char cData88[0x105 - 0x88];
        bool bCellsChanged;                     // 0x105
    };

    // Adds a cell's visibility data unless the cell already has some, and notes that the cells changed.
    // src: PC_PDB_2019 0x1427af130
    void MultiCellVisibilityData::AddCellVisibilityData(unsigned int aCellID, const BSTSmartPointer<CellVisibilityData>& arspCellVisData)
    {
        BSAutoLock<BSCriticalSection> kAutoLock(kLock);
        BSTArray<CellEntry>::iterator it = kCells.begin();
        BSTArray<CellEntry>::iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (BSTArray<CellEntry>::iterator itEnd = kCells.end(); rit != itEnd; ++rit)
        {
            if (rit->uiCellID == aCellID)
                return;
        }
        BSTArray<CellEntry>& rCells = kCells;   // Q14: the append goes through a reference to the array, which orders the functor set-up as in the game
        const uint32_t uiIndex = rCells.AddUninitializedItem();
        if (uiIndex != uint32_t(-1))
            new (&static_cast<CellEntry*>(rCells.data)[uiIndex]) CellEntry;
        CellEntry& rEntry = static_cast<CellEntry*>(rCells.data)[uiIndex];
        rEntry.uiCellID = aCellID;
        rEntry.spData = arspCellVisData;
        bCellsChanged = true;
    }
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_AddCellVisibilityData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1427af460  bsshader/visibility/BSPrecomputedVisibility.cpp:2051
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard {
    int32_t previousContext;

    explicit MemoryContextGuard(int32_t context) {
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    ~MemoryContextGuard() {
        etMemContextS = previousContext;
    }
};



struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    long uiLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* slot = reinterpret_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

struct BSCriticalSectionPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
};

struct BitBufferPlaceholder {
    uint64_t q0;
    uint64_t q1;
};

struct BSTSetPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData {
public:
    struct PendingDynamicObjectUpdate {
        NiPointer<NiAVObject> sp3D;
        bool bUnregister;

        PendingDynamicObjectUpdate(NiAVObject* object, bool unregister)
            : sp3D(object)
            , bUnregister(unregister) {
        }
    };

    void RegisterDynamicObject(NiAVObject* ap3D);

    uint64_t singletonPad;
    BSCriticalSectionPlaceholder kUpdateAllLock;
    BSSpinLock kUpdateTomeLock;
    BSNonReentrantSpinLock kUpdateDynamicLock;
    uint32_t lockPad;
    uint64_t QueryDoneEvent;
    void* pQueryJobList;
    uint64_t ShadowQueryDoneEvent;
    void* pShadowQueryJobList;
    BitBufferPlaceholder DuplicateMask;
    BSTArray<uint64_t> ActiveCellVisibilityDataA;
    BSTSetPlaceholder DynamicObjectsA;
    BSTArray<PendingDynamicObjectUpdate> PendingDynamicObjectUpdatesA;
};

// src: PC_PDB_2019 0x1427af460
void MultiCellVisibilityData::RegisterDynamicObject(NiAVObject* ap3D) {
    MemoryContextGuard memoryContext(0x27);
    if (ap3D) {
        PendingDynamicObjectUpdate update(ap3D, false);
        BSAutoLock<BSNonReentrantSpinLock> lock(kUpdateDynamicLock);
        PendingDynamicObjectUpdatesA.Add(update);
    }
}

}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_RegisterDynamicObject

// @f4 0x1427af590  bsshader/visibility/BSPrecomputedVisibility.cpp:2067
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

struct MemoryContextGuard {
    int32_t previousContext;

    explicit MemoryContextGuard(int32_t context) {
        previousContext = etMemContextS;
        etMemContextS = context;
    }

    ~MemoryContextGuard() {
        etMemContextS = previousContext;
    }
};



struct SpinWait {
    uint32_t uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait() {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    void Lock() {
        SpinWait spinWait;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            spinWait.Wait();
        }
        _mm_mfence();
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            T* slot = reinterpret_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

struct BSCriticalSectionPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
};

struct BitBufferPlaceholder {
    uint64_t q0;
    uint64_t q1;
};

struct BSTSetPlaceholder {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
};

namespace BSPrecomputedVisibility {

class MultiCellVisibilityData {
public:
    struct PendingDynamicObjectUpdate {
        NiPointer<NiAVObject> sp3D;
        bool bUnregister;

        PendingDynamicObjectUpdate(NiAVObject* object, bool unregister)
            : sp3D(object)
            , bUnregister(unregister) {
        }
    };

    void UnregisterDynamicObject(NiAVObject* ap3D);

    uint64_t singletonPad;
    BSCriticalSectionPlaceholder kUpdateAllLock;
    BSSpinLock kUpdateTomeLock;
    BSNonReentrantSpinLock kUpdateDynamicLock;
    uint32_t lockPad;
    uint64_t QueryDoneEvent;
    void* pQueryJobList;
    uint64_t ShadowQueryDoneEvent;
    void* pShadowQueryJobList;
    BitBufferPlaceholder DuplicateMask;
    BSTArray<uint64_t> ActiveCellVisibilityDataA;
    BSTSetPlaceholder DynamicObjectsA;
    BSTArray<PendingDynamicObjectUpdate> PendingDynamicObjectUpdatesA;
};

// src: PC_PDB_2019 0x1427af590
void MultiCellVisibilityData::UnregisterDynamicObject(NiAVObject* ap3D) {
    MemoryContextGuard memoryContext(0x27);
    if (ap3D) {
        PendingDynamicObjectUpdate update(ap3D, true);
        BSAutoLock<BSNonReentrantSpinLock> lock(kUpdateDynamicLock);
        PendingDynamicObjectUpdatesA.Add(update);
    }
}

}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_UnregisterDynamicObject

// @f4 0x1427af6c0  bsshader/visibility/BSPrecomputedVisibility.cpp:1935
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_Update {
extern "C" __declspec(dllimport) void EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void LeaveCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void Sleep(unsigned long);

extern __declspec(thread) unsigned etMemContextS;
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
}
// Rehash takes the table base following the set policy.
struct DynamicSetTable;
extern void BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(DynamicSetTable *self);
template <class T> class NiPointer {
public:
  T *m_pObject;
  template <class U> NiPointer(const NiPointer<U> &src) : m_pObject(src.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
};

class NiObjectGarbage {
public:
  static bool Add(const NiPointer<NiRefObject> &apObject);
};

struct BSCriticalSection {
  _RTL_CRITICAL_SECTION section;
  void Lock() { EnterCriticalSection(&section); }
  void Unlock() { LeaveCriticalSection(&section); }
};
template <class T> struct DynamicLockPolicy {
  static void Lock(T &lock) {
    unsigned attempts = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock), 1, 0)) {
      if (attempts < 10000) {
        ++attempts;
        Sleep(0);
      } else
        Sleep(1);
    }
    _mm_mfence();
  }
  static void Unlock(T &lock) {
    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long *>(&lock.uiLock), 0);
  }
};


struct DynamicSetTable {
  struct Entry {
    NiAVObject *value;
    Entry *next;
    bool Equals(NiAVObject *key) const { return value == key; }
    bool IsFree() const { return next == 0; }
    __forceinline void Init(NiAVObject *obj, Entry *link) {
      value = obj;
      next = link;
    }
  };
  unsigned policy, capacity, freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(NiAVObject *const &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    return crc;
  }
  __forceinline void Erase(NiAVObject *key) {
    unsigned hash = Hash(key);
    if (!entries)
      return;
    Entry *current = entries + (hash & (capacity - 1));
    if (current->IsFree())
      return;
    Entry *previous = 0;
    do {
      if (current->Equals(key)) {
        Entry *next = current->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          current->next = 0;
        } else {
          current->next = 0;
          memcpy_s(current, sizeof(Entry), next, sizeof(Entry));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = current;
      current = current->next;
    } while (current != sentinel);
  }
  __forceinline Entry *GetNewEntry(Entry *table, unsigned mask) {
    Entry *vacant = 0;
    unsigned available = freeCount;
    if (!available)
      return 0;
    // The probe advances the shared offset before testing the slot.
    unsigned cursor = freeOffset;
    do {
      freeOffset = (cursor - 1) & mask;
      cursor = freeOffset;
      Entry *probe = table + freeOffset;
      if (probe->IsFree())
        vacant = probe;
    } while (!vacant);
    freeCount = available - 1;
    return vacant;
  }
  __forceinline bool SetAt(Entry *table, unsigned hash, NiAVObject *key) {
    if (!table)
      return false;
    Entry *home = table + (hash & (capacity - 1));
    if (home->IsFree()) {
      home->Init(key, sentinel);
      --freeCount;
      return true;
    }
    Entry *current = home;
    do {
      if (current->Equals(key))
        return true;
      current = current->next;
    } while (current != sentinel);
    Entry *vacant = GetNewEntry(table, capacity - 1);
    if (!vacant)
      return false;
    Entry *owner = table + (Hash(home->value) & (capacity - 1));
    if (home == owner) {
      vacant->Init(key, home->next);
      home->next = vacant;
    } else {
      while (owner->next != home)
        owner = owner->next;
      memcpy_s(vacant, sizeof(Entry), home, sizeof(Entry));
      owner->next = vacant;
      home->Init(key, sentinel);
    }
    return true;
  }
  __forceinline void Insert(NiAVObject *const &input) {
    // Keep the same key reference through hashing and any rehash retries.
    NiAVObject *const &key = input;
    unsigned hash = Hash(key);
    while (!SetAt(entries, hash, key))
      BSTScatterTableBase_Rehash_NiAVObject_BSTSetKeyValuePolicy(this);
  }
};
namespace BSPrecomputedVisibility {
struct AutoMemContext {
  unsigned previous;
  AutoMemContext() : previous(etMemContextS) { etMemContextS = 39; }
  ~AutoMemContext() { etMemContextS = previous; }
};

struct MultiCellVisibilityData
    : BSTSingletonSDM<MultiCellVisibilityData, BSTSingletonSDMOpStaticBuffer> {
  struct BuildResult {
    char collection[40];
    unsigned error;
  };

  struct TomeCollectionBuildTask {
    virtual ~TomeCollectionBuildTask();
    char taskData[40];
    long refCount;
    enum State { Completed = 5, Cancelled = 6 };
    unsigned state;
    void *collection;
    BuildResult *result;
  };

  struct PendingDynamicObjectUpdate {
    NiPointer<NiAVObject> object;
    bool remove;
  };

  struct IteratorBase {
    ~IteratorBase() {}
  };

  struct UpdateIterator : IteratorBase {
    PendingDynamicObjectUpdate *value;
    explicit UpdateIterator(PendingDynamicObjectUpdate *p) : value(p) {}
    bool operator!=(const UpdateIterator &rhs) const { return value != rhs.value; }
    UpdateIterator &operator++() {
      ++value;
      return *this;
    }
    PendingDynamicObjectUpdate &operator*() const { return *value; }
  };

  struct UpdateArray : BSTArray<PendingDynamicObjectUpdate, BSTArrayHeapAllocator> {
    UpdateIterator begin() const {
      return UpdateIterator(size == 0 ? 0 : static_cast<PendingDynamicObjectUpdate *>(data));
    }
    UpdateIterator end() const {
      return UpdateIterator(size == 0 ? 0 : static_cast<PendingDynamicObjectUpdate *>(data) + size);
    }
    void Clear() {
      PendingDynamicObjectUpdate *item = static_cast<PendingDynamicObjectUpdate *>(data);
      if (item) {
        unsigned count = size;
        if (count) {
          size_t remaining = count;
          do {
            item->~PendingDynamicObjectUpdate();
            ++item;
          } while (--remaining);
        }
        Deallocate();
        size = 0;
      }
    }
  };

  BSCriticalSection kUpdateAllLock;
  BSSpinLock kUpdateTomeLock;
  BSNonReentrantSpinLock kUpdateDynamicLock;
  void *QueryDoneEvent;
  void *pQueryJobList;
  void *ShadowQueryDoneEvent;
  void *pShadowQueryJobList;
  struct {
    void *data;
    unsigned capacity;
  } DuplicateMask;
  struct CellVisibilityDataRecord;
  BSTArray<CellVisibilityDataRecord, BSTArrayHeapAllocator> ActiveCellVisibilityDataA;
  // DynamicObjectsA stores its set policy immediately before the table base.
  void *setPolicy;
  DynamicSetTable DynamicObjectsA;
  UpdateArray PendingDynamicObjectUpdatesA;
  TomeCollectionBuildTask *spTomeCollectionBuildTask;
  void *pSingleCellUmbraTome;
  void *spUmbraTomeCollection;
  void *spPendingUmbraTomeCollection;
  void *pShadowCuller;
  void *pRainCuller;
  unsigned CurrentQueryMode;
  bool bIsPaused, bNeedsBuild;

  __forceinline void DiscardTask() {
    TomeCollectionBuildTask *old = spTomeCollectionBuildTask;
    spTomeCollectionBuildTask = 0;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
    bNeedsBuild = true;
  }
private:
  void StageTomeBuildJobResult();
  void SubmitTomeCollectionBuildJob(bool aBuildImmediately);
public:
  void TrySwapTomes();
  void Update(bool abImmediate);
};

// src: PC_PDB_2019 0x1427af6c0
void MultiCellVisibilityData::Update(bool abImmediate) {
  AutoMemContext context;
  if (!bIsPaused) {
    BSAutoLock<BSCriticalSection> all(kUpdateAllLock);
    {
      BSAutoLock<BSNonReentrantSpinLock, DynamicLockPolicy> dynamic(kUpdateDynamicLock);
      for (auto &update : PendingDynamicObjectUpdatesA) {
        if (update.remove)
          DynamicObjectsA.Erase(update.object);
        else
          DynamicObjectsA.Insert(update.object);
        NiObjectGarbage::Add(update.object);
      }
      PendingDynamicObjectUpdatesA.Clear();
    }
    if (!spPendingUmbraTomeCollection) {
      TomeCollectionBuildTask *task = spTomeCollectionBuildTask;
      if (task) {
        if (task->state == TomeCollectionBuildTask::Completed) {
          if (!task->result->error)
            StageTomeBuildJobResult();
          else
            DiscardTask();
        } else if (task->state == TomeCollectionBuildTask::Cancelled)
          DiscardTask();
      } else if (bNeedsBuild) {
        SubmitTomeCollectionBuildJob(abImmediate);
        bNeedsBuild = false;
      }
    }
    if (spPendingUmbraTomeCollection)
      TrySwapTomes();
  }
}
} // namespace BSPrecomputedVisibility
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_Update

// @f4 0x1427b0050  bsshader/visibility/BSPrecomputedVisibility.cpp:2029
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_StageTomeBuildJobResult {
namespace BSPrecomputedVisibility { class TomeCollection; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& a_other);
    T* ptr;
};

typedef BSTSmartPointer<BSPrecomputedVisibility::TomeCollection, BSTSmartPointerIntrusiveRefCount> TomePointer;

class IOTask {
public:
    virtual ~IOTask();

    uint8_t unk08[0x28];
    volatile long refCount;           // +0x30
    uint32_t unk34;
    uint64_t unk38;
    TomePointer tomes;      // +0x40
};

namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
    void StageTomeBuildJobResult();

public:
    uint8_t unk00[0x30];
    BSSpinLock lock;                  // +0x30
    uint8_t unk38[0xd0 - 0x38];
    IOTask* loader;         // +0xd0
    uint8_t unkd8[0x10];
    TomePointer tomes;      // +0xe8
};
}

// src: PC_PDB_2019 0x1427b0050
// Takes the build job's tome collection (under the lock) when it has one, then drops the job.
void BSPrecomputedVisibility::MultiCellVisibilityData::StageTomeBuildJobResult()
{
    if (loader->tomes.ptr) {
        {
            BSAutoLock<BSSpinLock> guard(lock);
            tomes = loader->tomes;
        }
    }
    IOTask* old = this->loader;
    if (old) {
        this->loader = 0;
        const long count = _InterlockedDecrement(&old->refCount);
        if (count == 0) {
            delete old;
        }
    }
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_StageTomeBuildJobResult

// @f4 0x1427b00f0  bsshader/visibility/BSPrecomputedVisibility.cpp:2165
namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_Run {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* a_ptr) : ptr(a_ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }

    ~BSTSmartPointer()
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            delete ptr;
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& a_other)
    {
        T* old = ptr;
        if (a_other.ptr != old) {
            if (a_other.ptr) {
                _InterlockedIncrement(&a_other.ptr->refCount);
            }
            ptr = a_other.ptr;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* operator->() const { return ptr; }

    T* ptr;
};

extern "C" long _InterlockedIncrement(long*);
extern "C" long _InterlockedDecrement(long*);

struct ArrayStandIn
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_CellVisibilityDataRecord(ArrayStandIn* a_array, uint32_t a_index, uint32_t a_count);

struct Source
{
    long refCount;
};

class Node_BSPrecomputedVisibility_TomeCollection_ctor
{
public:
    void* operator new(size_t a_size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
    }

    void operator delete(void* a_memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(a_memory, false);
    }

    Node_BSPrecomputedVisibility_TomeCollection_ctor();
    ~Node_BSPrecomputedVisibility_TomeCollection_ctor() { BSPrecomputedVisibility_TomeCollection_dtor(); }

    void BSPrecomputedVisibility_TomeCollection_dtor();
    void BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(ArrayStandIn* a_items);
    void BSPrecomputedVisibility_TomeCollection_Build(BSTSmartPointer<Source> a_source);

    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct MemoryContextScope
{
    MemoryContextScope(uint32_t a_context) : previous(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = previous; }

    uint32_t previous;
};

struct TomeCollectionBuildTask
{
    uint64_t unk00;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    BSTSmartPointer<Node_BSPrecomputedVisibility_TomeCollection_ctor> node;
    BSTSmartPointer<Source> source;
    ArrayStandIn items;

    void BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_Run();
};

void TomeCollectionBuildTask::BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_Run()
{
    MemoryContextScope context(39);
    BSTSmartPointer<Node_BSPrecomputedVisibility_TomeCollection_ctor> created(new Node_BSPrecomputedVisibility_TomeCollection_ctor());
    created->BSPrecomputedVisibility_TomeCollection_SetCellVisibilityData(&items);
    created->BSPrecomputedVisibility_TomeCollection_Build(source);
    if (items.allocator.data) {
        BSTArray_DestructItems_CellVisibilityDataRecord(&items, 0, items.base.size);
        items.allocator.Deallocate();
        items.base.size = 0;
    }
    node = created;
}
}   // namespace ns_BSPrecomputedVisibility_MultiCellVisibilityData_TomeCollectionBuildTask_Run

// @f4 0x1427b4660
namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_vector_deleting_dtor {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void Umbra_Query_dtor(void* apObject);
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
};

namespace Umbra {

class ShadowCullerExt;

class QueryExt {
public:
    ~QueryExt() throw() {
        Umbra_Query_dtor(this);
    }

    uint8_t pad00[102400];
};

class IndexList {
public:
    uint8_t pad00[32];
};

} // namespace Umbra

namespace BSPrecomputedVisibility {

// src: PC_PDB_2019 0x1427b4660
struct BackgroundShadowQuery {
    ~BackgroundShadowQuery() throw() {
        if (pStaticCasterBuffer) {
            MemoryManager::GetSingleton()->Deallocate(pStaticCasterBuffer, true);
        }
    }

    static void operator delete(void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    static void operator delete[](void* apPtr) throw() {
        MemoryManager::GetSingleton()->Deallocate(apPtr, false);
    }

    Umbra::QueryExt QueryObject;               // 0x00000
    Umbra::ShadowCullerExt* pShadowCuller;     // 0x19000
    Umbra::IndexList StaticCasters;            // 0x19008
    int* pStaticCasterBuffer;                  // 0x19028
    int ObjectCount;                           // 0x19030
    int JobIndex;                              // 0x19034
};

} // namespace BSPrecomputedVisibility

template <int Dummy>
void DestroyBackgroundShadowQuery(BSPrecomputedVisibility::BackgroundShadowQuery* apArray) {
    delete[] apArray;
}

template void DestroyBackgroundShadowQuery<0>(BSPrecomputedVisibility::BackgroundShadowQuery*);
#ifdef __clang__   // Visual C++ makes this function by itself, for delete[] and delete
void* BackgroundShadowQuery_vector_deleting_dtor(BSPrecomputedVisibility::BackgroundShadowQuery* query, unsigned int flags) __asm__("??_EBackgroundShadowQuery@BSPrecomputedVisibility@ns_BSPrecomputedVisibility_BackgroundShadowQuery_vector_deleting_dtor@@QEAAPEAXI@Z");
void* BackgroundShadowQuery_vector_deleting_dtor(BSPrecomputedVisibility::BackgroundShadowQuery* query, unsigned int flags) {
    void* memory = query;
    if (flags & 2) {
        memory = query - 8;
        for (int i = *static_cast<int*>(memory) - 1; i >= 0; --i) query[i].~BackgroundShadowQuery();
    } else {
        query->~BackgroundShadowQuery();
    }
    if (flags & 1) MemoryManager::GetSingleton()->Deallocate(memory, false);
    return memory;
}
#endif
}   // namespace ns_BSPrecomputedVisibility_BackgroundShadowQuery_vector_deleting_dtor
