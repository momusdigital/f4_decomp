// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/TESChildCell.h"
#include "shared/NavMeshInfo.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "types/BSNavmeshObstacleData.h"

// @f4 0x1424d6ab0  bspathfinding/BSDynamicNavmesh.cpp:645
namespace ns_DynamicNavmesh_dtor {
class DynamicNavmesh;

extern "C" {
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(void* table);
void BSThread_Close(void* thread);
void DynamicNavmesh_BuildThread_Shutdown(void* thread);
void BSTArray_DestructItems_OperationRecord(void* arr, uint32_t start, uint32_t count);
}

template <class T>
class BSTSingletonSDMBase {
public:
    ~BSTSingletonSDMBase() {
        BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = 0;
    }
};

struct BSTSetUint32 {
    ~BSTSetUint32() {
        BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(&tableStorage);
    }

    uint64_t pad0;
    uint8_t tableStorage[40];
};

template <class T, bool NeedsDestruct>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~LocalBSTArray() {
        if (data) {
            if (NeedsDestruct) {
                BSTArray_DestructItems_OperationRecord(this, 0, size);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class DynamicNavmesh : public BSTSingletonSDMBase<DynamicNavmesh> {
public:
    struct PrecutActivationRecord {
        uint8_t pad[8];
    };

    struct OperationRecord {
        uint8_t pad[8];
    };

    class BuildThread {
    public:
        virtual ~BuildThread();

        uint8_t pad08[0x40];
        volatile bool bIsRunning;
    };

    ~DynamicNavmesh();

    uint64_t pad00;
    LocalBSTArray<PrecutActivationRecord, false> PrecutTogglesA;
    LocalBSTArray<uint32_t, false> NewNavmeshesToPrecutA;
    BSTSetUint32 ActivePrecutIDsA;
    LocalBSTArray<OperationRecord, true> OperationsA;
    BSSpinLock kUpdatePrecutLock;
    BSSpinLock kUpdateOperationsLock;
    BuildThread* pBuildThread;
    float LastModificationTime;
    bool bNeedsBuild;
    bool bWaitingForPathManager;
};

// src: PC_PDB_2019 0x1424d6ab0
DynamicNavmesh::~DynamicNavmesh() {
    if (pBuildThread) {
        if (pBuildThread->bIsRunning) {
            DynamicNavmesh_BuildThread_Shutdown(pBuildThread);
            BSThread_Close(pBuildThread);
        }
        delete pBuildThread;
        pBuildThread = 0;
    }
}
}   // namespace ns_DynamicNavmesh_dtor

// @f4 0x1424d94f0  bspathfinding/BSDynamicNavmesh.cpp:2423
namespace ns_DynamicNavmesh_BuildThread_ctor {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* apAttributes, int abManualReset, int abInitialState, const char* apName);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

template <class T>
class BSTArray
{
public:
	BSTArray()
	{
		BSTArrayHeapAllocator_ctor(&allocator);
		BSTArrayBase_ctor(&base);
	}

	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

class BSEventFlag
{
public:
	BSEventFlag() { hEvent = CreateEventA(0, 1, 0, 0); }

	void* hEvent;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}

	T* pObject;
};


class BSThread
{
public:
	BSThread();
	virtual ~BSThread();
	virtual uint32_t ThreadProc();

	uint64_t CriticalSection_CriticalSection_DebugInfo;
	uint64_t unk10;
	uint64_t CriticalSection_CriticalSection_OwningThread;
	uint64_t CriticalSection_CriticalSection_LockSemaphore;
	uint64_t CriticalSection_CriticalSection_SpinCount;
	uint64_t m_ThreadHandle;
	uint64_t m_ParentHandle;
	uint64_t unk40;
	uint64_t unk48;
};

class DynamicNavmesh
{
public:
	class BuildTask;

	class BuildThread : public BSThread
	{
	public:
		struct NavmeshReplacementRecord
		{
			uint64_t unk00;
		};

		struct InjectedNavmeshRecord
		{
			uint64_t unk00;
		};

		BuildThread();
		virtual uint32_t ThreadProc();

		BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
		BSTArray<InjectedNavmeshRecord> InjectedNavmeshesA;
		BSTArray<NavMeshInfo*> PreviousInjectedNavmeshesA;
		BSEventFlag HasWork;
		BSEventFlag WorkComplete;
		BSTSmartPointer<BuildTask> spBuildTask;
		bool Exiting;
	};
};

// src: PC_PDB_2019 0x1424d94f0
DynamicNavmesh::BuildThread::BuildThread() : Exiting(false)
{
}
}   // namespace ns_DynamicNavmesh_BuildThread_ctor

// @f4 0x1424e55a0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_NavmeshReplacementRecord {
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* entries = static_cast<T*>(this->data);
        if (entries) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                entries[i].~T();
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};



class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class P>
class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

class DynamicNavmesh {
public:
    class BuildThread {
    public:
        struct NavmeshReplacementRecord {
            NavMeshInfo* pInfo;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNewNavmesh, spOriginalNavmesh;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA;
        };
    };
};

typedef DynamicNavmesh::BuildThread::NavmeshReplacementRecord Replacement;
template <>
// src: PC_PDB_2019 0x1424e55a0
void BSTArray<Replacement, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    Replacement* next = static_cast<Replacement*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~Replacement();
}
}   // namespace ns_BSTArray_DestructItems_NavmeshReplacementRecord

// @f4 0x1424e5690  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_OperationRecord {
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};
class BSNavmeshObstacleData : public NiRefObject {};
template<class T> class NiPointer {
    T* ptr;
public:
    ~NiPointer() {
        T* old = ptr;
        if (old) {
            unsigned newRefCount = _InterlockedDecrement(&old->refCount);
            if (newRefCount == 0)
                old->DeleteThis();
        }
    }
};

struct BSIntrusiveRefCounted { long refCount; };
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class P> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        T* item = static_cast<T*>(this->data);
        if (item) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace BSNavmeshMath {
struct OrientedBoundingBox { NiTransform Transform; NiPoint3 MinLocalPos, MaxLocalPos; };
struct AxisAlignedBoundingBox { NiPoint3 min, max; };
}
class DynamicNavmesh {
public:
    struct OperationRecord {
        unsigned uiParentID;
        unsigned char Layer;
        BSNavmeshMath::OrientedBoundingBox Bounds;
        BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> spNavmeshToInject;
        BSNavmeshMath::AxisAlignedBoundingBox NavmeshBounds;
        BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> spObstaclesA, spUndercutObstaclesA;
    };
};

template<>
// src: PC_PDB_2019 0x1424e5690
void BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    DynamicNavmesh::OperationRecord* item = static_cast<DynamicNavmesh::OperationRecord*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~OperationRecord();
}
}   // namespace ns_BSTArray_DestructItems_OperationRecord
