// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTEventSink.h"

// @f4 0x140d41170  game/misc/Main.cpp:5061
namespace ns_PreloadCellsOnPath {
namespace {

struct CellList;
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(CellList* list);

struct RefObject {
    virtual void Release(uint32_t flags);

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            Release(1);
        }
    }

    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    long refCount;
};

struct RefHolder {
    RefHolder() : object(0) {}
    ~RefHolder()
    {
        if (object) {
            object->DecRef();
        }
    }

    RefObject* object;
};

struct CellList {
    CellList() : field_00(0)
    {
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~CellList()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    void* field_00;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Combo {
    RefObject* file;
    CellList cells;
};

struct CellKey {
    uint32_t cellX;
    uint32_t cellY;
};

struct RegionEntry {
    float x;
    float y;
    char field_08[0x40];
};

struct RegionSet {
    char field_00[0x90];
    RegionEntry* entries;
    uint32_t field_98;
    uint32_t field_9c;
    uint32_t entryCount;
};

class Shape {
public:
    virtual void vfunc00();
    virtual uint32_t GetKind();

    char field_08[0x98];
    float firstPoint;
    char field_a4[0xbc];
    float secondPoint;
    float thirdPoint;
};

class Walker {
public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual uint32_t GetStartIndex();
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint32_t field_10;
    uint32_t id;
};

} // namespace

extern uint32_t iPreloadPlayerFlyMountPathCellsMax_uValue_str;

uint32_t PathingRequestFlyOrbit_GetClassType();
uint32_t PathingRequestFlyHover_GetClassType();
uint32_t PathingRequestFlyLand_GetClassType();
void PreloadCellAtLocation(const float* point, CellList* list);
void BGSCombinedCellGeometryDB_RequestPreload(uint32_t id, uint32_t cellX, uint32_t cellY, Context* context, RefObject** result, uint32_t flags);

// src: PC_PDB_2019 0x140d41170
void PreloadCellsOnPath(Walker* apQueryPathFollowing, RegionSet** aspSolution, Shape** aspRequest, Context* apWorldSpace)
{
    if (!apQueryPathFollowing) {
        return;
    }
    if (!*aspSolution || !*aspRequest) {
        return;
    }
    uint32_t limit = iPreloadPlayerFlyMountPathCellsMax_uValue_str;
    Combo spdummy;
    for (uint32_t index = apQueryPathFollowing->GetStartIndex(); index < (*aspSolution)->entryCount && spdummy.cells.base.size < limit; ++index) {
        PreloadCellAtLocation(&(*aspSolution)->entries[index].x, &spdummy.cells);
    }
    if ((*aspRequest)->GetKind() == PathingRequestFlyOrbit_GetClassType()) {
        PreloadCellAtLocation(&(*aspRequest)->firstPoint, &spdummy.cells);
    } else if ((*aspRequest)->GetKind() == PathingRequestFlyHover_GetClassType()) {
        PreloadCellAtLocation(&(*aspRequest)->secondPoint, &spdummy.cells);
    } else if ((*aspRequest)->GetKind() == PathingRequestFlyLand_GetClassType()) {
        PreloadCellAtLocation(&(*aspRequest)->thirdPoint, &spdummy.cells);
    }
    for (uint32_t index = 0; index < spdummy.cells.base.size; ++index) {
        spdummy.file = 0;
        const CellKey* keys = static_cast<const CellKey*>(spdummy.cells.allocator.data);
        BGSCombinedCellGeometryDB_RequestPreload(apWorldSpace->id, keys[index].cellX, keys[index].cellY, apWorldSpace, &spdummy.file, 5);
        if (spdummy.file) {
            spdummy.file->DecRef();
        }
    }
}
}   // namespace ns_PreloadCellsOnPath

// @f4 0x140d41f30  game/misc/Main.cpp:7054
namespace ns_RegisterBSAsFromPluginFile {
// src: PC_PDB_2019 0x141b41fe0 (QString)
class BSFixedString {
public:
    ~BSFixedString();
    const char* QString() const;

    const char* data;
};

// The out-of-line constructors and destructors of the array bases (see BSTArray.h).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::InitialReserve
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, reserve, sizeof(T));
    }

    ~BSTArray()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    class iterator {
    public:
        explicit iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        iterator& operator++() { ++item; return *this; }
        bool operator!=(const iterator& other) const { return item != other.item; }

    private:
        T* item;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }};

// src: PC_PDB_2019 0x140046610
namespace PluginsFile {
    void CollectFiles(BSTArray<BSFixedString, BSTArrayHeapAllocator>& files, bool activeOnly);
}

// src: PC_PDB_2019 0x14011d180
class TESDataHandler {
public:
    static void RegisterBaseArchivesForFile(const char* fileName);
};

// Registers the base archives of every plugin file.
void RegisterBSAsFromPluginFile()
{
    BSTArray<BSFixedString, BSTArrayHeapAllocator> filenameA(32);
    PluginsFile::CollectFiles(filenameA, true);
    for (BSFixedString& file : filenameA) {
        TESDataHandler::RegisterBaseArchivesForFile(file.QString());
    }
}
}   // namespace ns_RegisterBSAsFromPluginFile

// @f4 0x140d451c0
namespace ns_BGSImpactManager_ctor {
struct BGSFootstepEvent;
struct BGSCombatImpactEvent;
struct BGSCollisionSoundEvent;
class BGSImpactManager;
extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_BGSImpactManager;
struct ImpactSingletonStorage { unsigned char storage; };
class ImpactSingletonBase : public ImpactSingletonStorage {};
class ImpactManagerSingleton : public ImpactSingletonBase
{
public:
    ImpactManagerSingleton();
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct ImpactDebugArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() {owningThread=0;lockCount=0;} };
class BGSImpactManager : public BSTEventSink<BGSFootstepEvent>, public BSTEventSink<BGSCombatImpactEvent>, public BSTEventSink<BGSCollisionSoundEvent>, public ImpactManagerSingleton
{
    struct CollisionSoundHistoryItem;
    struct CollisionHistory { CollisionSoundHistoryItem* head; CollisionHistory() : head(0) {} };
    struct ImpactDebugDataManager
    {
        ImpactDebugArray DebugData;
        ConstructedSpinLock DebugDataLock;
        unsigned int uiTrackerIndex;
        int eCurrentLogLevel;
        bool bDebugEnabled, bDataChanged;
        ImpactDebugDataManager() : DebugDataLock(ConstructedSpinLock()), uiTrackerIndex(0), eCurrentLogLevel(1), bDebugEnabled(false), bDataChanged(false) {}
    };
    CollisionHistory CollisionSoundHistory;
    ImpactDebugDataManager DebugManager;
public:
    BGSImpactManager();
    virtual ~BGSImpactManager();
};
inline ImpactManagerSingleton::ImpactManagerSingleton() { BSTSingletonSDMBase_pinstanceS_BGSImpactManager = static_cast<BGSImpactManager*>(this); }
// src: PC_PDB_2019 0x140d451c0
BGSImpactManager::BGSImpactManager() {}


}   // namespace ns_BGSImpactManager_ctor

// @f4 0x140d462b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MovementControllerActiveSetDescription_Description {
// src: PC_PDB_2019 0x140d462b0
// BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >::~BSTArray()
// (Game/Misc/Main.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class MovementControllerActiveSetDescription
{
public:
    // src: PC_PDB_2019 (MovementControllerActiveSetDescription::Description, 32 bytes, reduced)
    struct Description
    {
        BSFixedString kFirst;    // 00
        BSFixedString kSecond;   // 08
        char unk10[0x10];
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<256> >;
}   // namespace ns_BSTArray_dtor_MovementControllerActiveSetDescription_Description

// @f4 0x140d46340  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MovementControllerActiveSetDescription_1024 {
// src: PC_PDB_2019 0x140d46340
// BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >::~BSTArray()
// (Game/Misc/Main.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class MovementControllerActiveSetDescription
{
public:
    // src: PC_PDB_2019 (MovementControllerActiveSetDescription::Description, 32 bytes, reduced)
    struct Description
    {
        BSFixedString kFirst;    // 00
        BSFixedString kSecond;   // 08
        char unk10[0x10];
    };
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<MovementControllerActiveSetDescription::Description, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace ns_BSTArray_dtor_MovementControllerActiveSetDescription_1024
