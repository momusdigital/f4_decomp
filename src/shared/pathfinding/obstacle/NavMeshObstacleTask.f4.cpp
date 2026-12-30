// Functions of shared/pathfinding/obstacle/NavMeshObstacleTask in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "shared/TESChildCell.h"
#include "NiPointer.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/BSNavmesh.h"
#include "types/BSPathingCell.h"
#include "types/ObstacleTaskNavMeshOperation.h"

// @f4 0x140766650  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:85
namespace ns_ObstacleTaskData_ctor {
class BSNavmesh;
class BSNavmeshInfo;
class ObstacleTaskNavMeshOperation;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer();

private:
    T* pPtr;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&this->size));
    }
    ~BSTArray();
};

class BSTaskJobber {
public:
    class Task {
    public:
        Task();
        virtual ~Task();
        virtual void Process() = 0;

    private:
        uint8_t taskState[0x10];
    };
};

class ObstacleTaskData : public BSTaskJobber::Task {
public:
    ObstacleTaskData(BSNavmeshInfo* navmeshInfo);
    virtual ~ObstacleTaskData();
    virtual void Process();

private:
    BSNavmeshInfo* pNavmeshInfo;
    BSTSmartPointer<BSNavmesh> spOldNavmesh;
    BSTSmartPointer<BSNavmesh> spNewNavmesh;
    BSTArray<ObstacleTaskNavMeshOperation> operations;
};

// src: PC_PDB_2019 0x140766650
ObstacleTaskData::ObstacleTaskData(BSNavmeshInfo* apNavMesh)
{
    pNavmeshInfo = apNavMesh;
}
}   // namespace ns_ObstacleTaskData_ctor

// @f4 0x140766720  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:130
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ObstacleTaskData_AddOperation {
#define BSTARRAYHEAP_SPECIAL_MEMBERS



template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = rhs.m_pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* object = rhs.m_pObject;
            if (object)
                object->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    }
};

template <class T, class RefCount>
class BSTSmartPointer
{
    T* object;

public:
    BSTSmartPointer() : object(0) {}

    BSTSmartPointer(const BSTSmartPointer& rhs) : object(rhs.object)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
    }

    ~BSTSmartPointer()
    {
        RefCount::Release(object);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        if (object != rhs.object)
        {
            T* incoming = rhs.object;
            if (incoming)
                _InterlockedIncrement(reinterpret_cast<long*>(&incoming->uiRefCount));
            RefCount::Release(object);
            object = incoming;
        }
        return *this;
    }
};

typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> NavmeshPointer;

class BSNavmeshInfo
{
public:
    bool GetNavMesh(NavmeshPointer& spNavMesh) const;
};

enum OBSTACLE_TASK_TYPE
{
    OBSTACLE_TASK_ADD = 0x10,
    OBSTACLE_TASK_ADD_VARIANT = 0x11,
    OBSTACLE_TASK_REMOVE = 0x20,
    OBSTACLE_TASK_REMOVE_VARIANT = 0x21,
    OBSTACLE_TASK_ADD_DOOR = 0x30,
    OBSTACLE_TASK_REMOVE_DOOR = 0x40,
    OBSTACLE_TASK_GROUP_MASK = 0x30
};

enum OBSTACLE_TASK_RESULT { OBSTACLE_TASK_RESULT_SUCCESS, OBSTACLE_TASK_RESULT_FAILLURE };

class ObstacleTaskNavMeshOperation
{
public:
    NiPointer<BSNavmeshObstacleData> spObstacle;
    OBSTACLE_TASK_TYPE eType;
    OBSTACLE_TASK_RESULT eResult;
    NavmeshPointer spNavMesh;

    ObstacleTaskNavMeshOperation(
        const NiPointer<BSNavmeshObstacleData>& apObstacle,
        OBSTACLE_TASK_TYPE aeType, const NavmeshPointer& source)
    {
        spObstacle = apObstacle;
        eType = aeType;
        spNavMesh = source;
    }

};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }

    T& operator[](unsigned int index)
    {
        return static_cast<T*>(Allocator::QBuffer())[index];
    }

    void Remove(unsigned int index, unsigned int count);

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned int index = AddUninitialized(functor, Allocator::QAllocSize(), sizeof(T));
        new (&static_cast<T*>(Allocator::QBuffer())[index]) T(value);
    }
};

namespace BSTaskJobber
{
    class Task
    {
        uint8_t pad00[0x18];
    };
}

class ObstacleTaskData : public BSTaskJobber::Task
{
    BSNavmeshInfo* pInfo;
    NavmeshPointer spSrcMesh;
    NavmeshPointer spNewNavMesh;
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;

public:
    bool AddOperation(const NiPointer<BSNavmeshObstacleData>& apObstacle,
                      OBSTACLE_TASK_TYPE aeType);
};

// src: PC_PDB_2019 0x140766720
bool ObstacleTaskData::AddOperation(const NiPointer<BSNavmeshObstacleData>& apObstacle,
                                    OBSTACLE_TASK_TYPE aeType)
{
    switch (aeType)
    {
    case OBSTACLE_TASK_REMOVE:
    case OBSTACLE_TASK_REMOVE_VARIANT:
    {
        bool canAdd = true;
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject)
            {
                if ((operation.eType & OBSTACLE_TASK_GROUP_MASK) == OBSTACLE_TASK_ADD)
                {
                    Operations.Remove(index, 1);
                    --index;
                }
                else
                {
                    canAdd = false;
                }
            }
        }
        if (!canAdd)
            return false;
        break;
    }
    case OBSTACLE_TASK_ADD:
    case OBSTACLE_TASK_ADD_VARIANT:
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject &&
                (operation.eType & OBSTACLE_TASK_GROUP_MASK) == OBSTACLE_TASK_ADD)
                return false;
        }
        break;

    case OBSTACLE_TASK_ADD_DOOR:
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject &&
                operation.eType == OBSTACLE_TASK_ADD_DOOR)
                return false;
        }
        break;

    case OBSTACLE_TASK_REMOVE_DOOR:
        for (unsigned int index = 0; index < Operations.GetSize(); ++index)
        {
            const ObstacleTaskNavMeshOperation& operation = Operations[index];
            if (operation.spObstacle.m_pObject == apObstacle.m_pObject &&
                operation.eType == OBSTACLE_TASK_REMOVE_DOOR)
                return false;
        }
        break;

    default:
        return false;
    }

    NavmeshPointer spmesh;
    if (pInfo->GetNavMesh(spmesh))
    {
        Operations.PushBack(ObstacleTaskNavMeshOperation(apObstacle, aeType, spmesh));
        return true;
    }
    return false;
}
}   // namespace ns_ObstacleTaskData_AddOperation
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140766d30  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:372
namespace ns_ObstacleTaskData_Process {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            p->DeleteThis(1);
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOld = pPtr;
        if (apPtr != pOld) {
            if (apPtr)
                _InterlockedIncrement(&apPtr->uiRefCount);
            pPtr = apPtr;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                pOld->DeleteThis(1);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};


class BSNavmeshObstacleData {
public:
    char pad00[0x118];
    unsigned int uiDoorID;
};

class BSPathingDoor {
public:
    virtual void DeleteThis(unsigned int auiFlags);
    volatile long uiRefCount;
};

class BSNavmesh {
public:
    virtual void DeleteThis(unsigned int auiFlags);

    bool AddObstacle(const NiPointer<BSNavmeshObstacleData>& arObstacle);
    bool RemoveObstacle(const NiPointer<BSNavmeshObstacleData>& arObstacle, bool abForce);
    bool AddClosedDoor(const BSTSmartPointer<BSPathingDoor>& arDoor, const NiPointer<BSNavmeshObstacleData>& arObstacle);
    bool RemoveClosedDoor(unsigned int aiDoorID);

    volatile long uiRefCount;
};

class NavMeshBase {
public:
    virtual void DeleteThis(unsigned int auiFlags);
    char pad08[0x20];
};

class NavMesh : public NavMeshBase, public BSNavmesh {
public:
    NavMesh();
    virtual void DeleteThis(unsigned int auiFlags);
    void MakeCopyForObstacle(BSTSmartPointer<NavMesh>& arCopy) const;

    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

    char pad38[0x230 - 0x38];
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& arMesh) const;
};

class PathingDoor : public BSPathingDoor {
};

class Pathing {
public:
    PathingDoor* MakePathingDoor(unsigned int auiDoorID);
};

struct ObstacleTaskNavMeshOperation {
    NiPointer<BSNavmeshObstacleData> spObstacle;
    int eType;
    int eResult;
    uint64_t uiUnknown10;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) { T* p = static_cast<T*>(data); return p[auiIndex]; }
};

class ObstacleTaskData;

class NavMeshObstacleManager {
public:
    void AddProcessedTask(ObstacleTaskData* apTask);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern NavMeshObstacleManager* BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;

namespace BSTaskJobber {
    class Task {
    public:
        virtual ~Task();
        virtual void Process() = 0;
        char pad08[0x10];
    };
}

class ObstacleTaskData : public BSTaskJobber::Task {
public:
    virtual void Process();
    void SortOperations();

    BSNavmeshInfo* pInfo;
    BSTSmartPointer<BSNavmesh> spSrcMesh;
    BSTSmartPointer<BSNavmesh> spNewNavMesh;
    BSTArray<ObstacleTaskNavMeshOperation> Operations;
};

// src: PC_PDB_2019 0x140766d30
void ObstacleTaskData::Process()
{
    MemoryContextScope kContext(0x4b);
    if (pInfo->GetNavMesh(spSrcMesh)) {
        spNewNavMesh = new NavMesh();
        BSNavmesh* pSrcMesh = spSrcMesh.get();
        BSTSmartPointer<NavMesh> spmesh(static_cast<NavMesh*>(spNewNavMesh.get()));
        static_cast<NavMesh*>(pSrcMesh)->MakeCopyForObstacle(spmesh);
        SortOperations();
        for (unsigned int i = 0; i < Operations.size; ++i) {
            switch (Operations[i].eType) {
            case 0x10:
            case 0x11:
                if (spNewNavMesh->AddObstacle(Operations[i].spObstacle))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            case 0x20:
            case 0x21:
                if (spNewNavMesh->RemoveObstacle(Operations[i].spObstacle, true))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            case 0x40:
                if (spNewNavMesh->RemoveClosedDoor(Operations[i].spObstacle->uiDoorID))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            case 0x30: {
                BSTSmartPointer<BSPathingDoor> spdoor(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingDoor(Operations[i].spObstacle->uiDoorID));
                if (spNewNavMesh->AddClosedDoor(spdoor, Operations[i].spObstacle))
                    Operations[i].eResult = 0;
                else
                    Operations[i].eResult = 1;
                break;
            }
            }
        }
    } else {
        for (unsigned int i = 0; i < Operations.size; ++i)
            Operations[i].eResult = 1;
    }
    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->AddProcessedTask(this);
}
}   // namespace ns_ObstacleTaskData_Process

// @f4 0x140767020  shared/pathfinding/obstacle/NavMeshObstacleTask.cpp:485
namespace ns_ObstacleTaskData_ReplaceNavMesh {
template <class T, template<class> class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class TESFile;
class TESObjectCELL;
class PathingCell : public BSPathingCell {
public:
    TESObjectCELL* GetCell() const;
};

class BSNavmeshInfo;
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    const BSTSmartPointer<BSPathingCell>& QParentCell() const;

    volatile long uiRefCount;
    // Offsets recovered from the pathing-cell getter and ForceSetFormID.
    unsigned char unknown00c[0x1e0 - 0xc];
    BSTSmartPointer<BSPathingCell> pathingCell;
    BSNavmeshInfo* meshInfo;
};

TESFile* TESForm_GetFile(const TESForm*, int); // TESForm::GetFile
void TESForm_SetFile(TESForm*, TESFile*); // TESForm::SetFile

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    void ForceSetFormID(unsigned int auiFormID);
};

class TESObjectCELL {
public:
    bool ReplaceNavmesh(const BSTSmartPointer<NavMesh>& arOld, const BSTSmartPointer<NavMesh>& arNew);
};

class BSNavmeshInfo {
public:
    void SetNavMesh(BSNavmesh* apMesh);
    unsigned int uiID;
};


namespace BSTaskJobber {
    class Task {
    public:
        virtual ~Task();
        virtual void Process() = 0;
        char pad08[0x10];
    };
}

class ObstacleTaskData : public BSTaskJobber::Task {
public:
    virtual void Process();
    bool ReplaceNavMesh();

    BSNavmeshInfo* pInfo;
    BSTSmartPointer<BSNavmesh> spSrcMesh;
    BSTSmartPointer<BSNavmesh> spNewNavMesh;
    BSTArray<ObstacleTaskNavMeshOperation, BSTArrayHeapAllocator> Operations;
};

static_assert(offsetof(ObstacleTaskData, spSrcMesh) == 0x20, "source mesh");
static_assert(offsetof(ObstacleTaskData, spNewNavMesh) == 0x28, "replacement mesh");
static_assert(offsetof(ObstacleTaskData, Operations) == 0x30, "operations");
static_assert(offsetof(ObstacleTaskData, Operations) + offsetof(decltype(ObstacleTaskData::Operations), size) == 0x40, "operation count");
static_assert(offsetof(ObstacleTaskNavMeshOperation, eResult) == 12, "operation result");
static_assert(sizeof(ObstacleTaskNavMeshOperation) == 24, "operation size");

// src: PC_PDB_2019 0x140767020
bool ObstacleTaskData::ReplaceNavMesh()
{
    if (spSrcMesh && spNewNavMesh) {
        BSNavmesh* pNewMesh = spNewNavMesh.get();
        bool bResult = false;
        for (unsigned int i = 0; i < Operations.size && !bResult; ++i)
            bResult = static_cast<ObstacleTaskNavMeshOperation*>(Operations.data)[i].eResult == 0;

        BSNavmesh* pSrcMesh = spSrcMesh.get();
        if (bResult) {
            unsigned int uiFormID = pInfo->uiID;
            TESObjectCELL* pCell = static_cast<PathingCell*>(pSrcMesh->QParentCell().pPtr)->GetCell();
            if (pCell) {
                NavMesh* replacement = static_cast<NavMesh*>(pNewMesh);
                NavMesh* original = static_cast<NavMesh*>(pSrcMesh);
                pCell->ReplaceNavmesh(original, replacement);
            }
            static_cast<NavMesh*>(pSrcMesh)->ForceSetFormID(0);
            static_cast<NavMesh*>(pNewMesh)->ForceSetFormID(uiFormID);
            TESForm_SetFile(static_cast<NavMesh*>(pNewMesh),
                          TESForm_GetFile(static_cast<NavMesh*>(pSrcMesh), -1));
            pInfo->SetNavMesh(pNewMesh);
        }
        return bResult;
    }
    return false;
}

}   // namespace ns_ObstacleTaskData_ReplaceNavMesh
