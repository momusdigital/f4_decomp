// Functions of shared/facegen/BSFaceGenModel in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "NiExtraData.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTHashMapTraits.h"
#include "fields/BSFaceGenModel.h"
#include "types/BSShaderMaterial.h"
#include "types/BSShaderProperty.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "types/BSFaceGenModelMeshData.h"

// @f4 0x14067e8b0  shared/facegen/BSFaceGenModel.cpp:70
namespace ns_BSFaceGenModelMeshData_dtor {
// src: PC_PDB_2019 0x14067e8b0
// BSFaceGenModelMeshData::~BSFaceGenModelMeshData (Shared/FaceGen/BSFaceGenModel.cpp)
//
// The destructor has no body of its own: it is the member destructors, run in
// reverse order of declaration (spCharGenMorphs, hTri, spModel, spModelRoot).



namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// One of the queues the TRI entry database parks released entries in.
struct TriEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push_TRI(TriEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct TriEntryQueueRing
{
    enum { QUEUE_COUNT = 32 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push_TRI(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    TriEntryQueue aQueues[QUEUE_COUNT];   // 0x000
    unsigned int  uiCurrentQueue;         // 0x300
};

// BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, as far as this function uses it.
struct TriEntryDB
{
    unsigned char     pad_00000[0x11700];
    TriEntryQueueRing kReleaseQueues;     // 0x11700
};

extern TriEntryDB* BSTSingletonSDMBase_pinstanceS_TRI;   // BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits> instance pointer

// BSResource::RHandleType<Entry<TriData>, EntryDB<TRI::DBTraits>>: a counted
// reference to a TRI database entry.
class TriHandle
{
public:
    ~TriHandle()
    {
        if (pEntry)
            Release(pEntry);
    }

    static void Release(BSResource::EntryBase* apEntry)
    {
        TriEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_TRI;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    BSResource::EntryBase* pEntry;   // 0x0
};

class BSFaceGenModelMeshData : public BSIntrusiveRefCounted
{
public:
    ~BSFaceGenModelMeshData();

    NiPointer<NiRefObject> spModelRoot;       // 0x08 NiPointer<NiNode>
    NiPointer<NiRefObject> spModel;           // 0x10 NiPointer<BSTriShape>
    TriHandle              hTri;              // 0x18
    NiPointer<NiRefObject> spCharGenMorphs;   // 0x20 NiPointer<BSFaceGenMorphData>
};

BSFaceGenModelMeshData::~BSFaceGenModelMeshData()
{
}
}   // namespace ns_BSFaceGenModelMeshData_dtor

// @f4 0x14067e9b0  shared/facegen/BSFaceGenModel.cpp:91
namespace ns_BSFaceGenModel_dtor {
// src: PC_PDB_2019 0x14067e9b0 (Shared/FaceGen/BSFaceGenModel.cpp)
// BSFaceGenModel::~BSFaceGenModel: drops the mesh data, then the NiRefObject base.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)
extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();

    unsigned int m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
            delete pObj;
    }

    void Reset()
    {
        T* pObj = pObject;
        if (pObj) {
            pObject = 0;
            if (_InterlockedDecrement(&pObj->uiRefCount) == 0)
                delete pObj;
        }
    }

    T* pObject;
};

// src: PC_PDB_2019 (BSFaceGenModelMeshData; refcount first, from BSIntrusiveRefCounted)
class BSFaceGenModelMeshData
{
public:
    ~BSFaceGenModelMeshData();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    volatile long uiRefCount;   // 00
};


// src: PC_PDB_2019 (BSFaceGenModel)
class BSFaceGenModel : public NiRefObject
{
public:
    virtual ~BSFaceGenModel();

    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;   // 10
    BSNonReentrantSpinLock MeshProtect;                                                    // 18
};

BSFaceGenModel::~BSFaceGenModel()
{
    spMeshData.Reset();
}
}   // namespace ns_BSFaceGenModel_dtor

// @f4 0x14067ecc0  shared/facegen/BSFaceGenModel.cpp:258
namespace ns_BSFaceGenModel_CreateNewMesh {
class MemoryManager;
bool BSFaceGenModel_CreateNewMesh(uint8_t *self,uint8_t *a1);
class MemoryManager {
    friend bool BSFaceGenModel_CreateNewMesh(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t BSFaceGenModelExtraData_ctor(uint8_t *, uint8_t *);
uint64_t BSFaceGenBaseMorphExtraData_ctor_FffTriFileDataS(uint8_t *, uint8_t *, uint8_t *);
uint64_t BSFaceGenBaseMorphExtraData_ctor_BSFaceGenMorphData(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_17(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

bool BSFaceGenModel_CreateNewMesh(uint8_t *self,uint8_t *aspReturnMesh)
{
    int64_t *v1;
    int64_t *v3;
    uint8_t *v4;
    uint8_t *this_00;
    bool v5;
    uint8_t *v6;
    uint8_t *v7;
    uint8_t *v8;
    uint8_t *this_01;
    uint8_t *v9;

    v9 = (uint8_t *)0x0;
    MemoryContextScope ctx0(0x4f);
    v3 = *(int64_t **)aspReturnMesh;
    if (v3 != (int64_t *)0x0) {
        *(uint64_t *)aspReturnMesh = 0;
        v1 = v3 + 1;
        decref_17(v1, v3);
    }
    if ((*(int64_t *)&((fields::BSFaceGenModel *)self)->spMeshData_pPtr == 0) || (v4 = *(uint8_t **)(*(int64_t *)&((fields::BSFaceGenModel *)self)->spMeshData_pPtr + 0x10), v4 == (uint8_t *)0x0)) {
        v5 = false;
        goto LocalLAB;
    }
    v6 = ((uint8_t *)(((NiObject *)(v4))->Clone()));
    v4 = *(uint8_t **)aspReturnMesh;
    if (v4 != v6) {
        if (v6 != (uint8_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v6 + 8));
        }
        *(uint8_t **)aspReturnMesh = v6;
        if (v4 != (uint8_t *)0x0) {
            v6 = v4 + 8;
            if (_InterlockedDecrement((long *)&*v6) == 0) {
                (*(void (**)(uint8_t *))(*(int64_t *)v4 + 8))(v4);
            }
        }
    }
    this_00 = *(uint8_t **)(*(int64_t *)aspReturnMesh + 0x138);
    if (this_00 != (uint8_t *)0x0) {
        ((BSShaderProperty *)(this_00))->SetMaterial((BSShaderMaterial *)(*(uint8_t **)(this_00 + 0x58)), true);
    }
    if (*(int64_t *)(*(int64_t *)&((fields::BSFaceGenModel *)self)->spMeshData_pPtr + 0x18) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v7 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
        if (v7 != (uint8_t *)0x0) {
            v8 = (uint8_t *) BSFaceGenBaseMorphExtraData_ctor_FffTriFileDataS (v7,*(uint8_t **)aspReturnMesh, (uint8_t *)(*(int64_t *)(*(int64_t *)(*(int64_t *)&((fields::BSFaceGenModel *)self)->spMeshData_pPtr + 0x18) + 0x20) + 0x10));
LAB:
            if (v8 != (uint8_t *)0x0) {
                ((NiObjectNET *)(*(uint8_t **)aspReturnMesh))->AddExtraData((NiExtraData *)(v8));
            }
        }
    }
    else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
        }
        v7 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x28, 0, false)));
        if (v7 != (uint8_t *)0x0) {
            v8 = (uint8_t *)BSFaceGenBaseMorphExtraData_ctor_BSFaceGenMorphData(v7,*(uint8_t **)aspReturnMesh);
            goto LAB;
        }
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    this_01 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x420, 0, false)));
    if (this_01 != (uint8_t *)0x0) {
        v9 = (uint8_t *)BSFaceGenModelExtraData_ctor(this_01,self);
    }
    ((NiObjectNET *)(*(uint8_t **)aspReturnMesh))->AddExtraData((NiExtraData *)(v9));
    v5 = true;
LocalLAB:
    ;
    return v5;
}
}   // namespace ns_BSFaceGenModel_CreateNewMesh

// @f4 0x14067f110  shared/facegen/BSFaceGenModel.cpp:143
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenModel_LoadModelMesh {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// Layouts below: src: PC_PDB_2019 class layouts.

class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiProperty;
class NiCamera;
class NiRTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class NiObjectNET : public NiObject
{
public:
    void RemoveAllControllers();

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pkExtra;
};


struct NiTFlags
{
    unsigned __int64 Flags;
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(nullptr), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& arData);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};

namespace BSSkin
{
class BoneData;

class Instance : public NiObject
{
public:
    BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;
    BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;
    NiPointer<BoneData> spBoneData;
    const NiAVObject* pRootParent;
};
}

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
    NiPointer<BSSkin::Instance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
};

class BSTriShape : public BSGeometry
{
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class E> struct BSTScatterTableHeapAllocator {};

template<class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef H HashPolicy;
    typedef A Allocator;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template<class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy
{
public:
    BSTScatterTableKernel() {}


    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::Entry* pTerminator;
};

template<class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator
{
public:
    BSTScatterTableBase() {}


protected:
    ~BSTScatterTableBase();

public:
    typename Traits::Entry* pTable;
};


// A map from cloned objects: an empty traits base, then the table.
template<class V>
class NiCloningMap
    : public BSTHashMapTraits<NiObject*, V>,
      public BSTScatterTableBase<BSTScatterTableTraits<NiObject*, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiObject*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, V, BSTScatterTableDefaultKVStorage> >, 256> >
{
public:
    typedef BSTScatterTableEntry<NiObject*, V, BSTScatterTableDefaultKVStorage> Entry;

    NiCloningMap() {}

};

extern unsigned int BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;   // the clone map's empty-table terminator (0xdeadbeef)
extern unsigned int BSTScatterTableKernel_deadbeef_NiObject_bool_256;   // the process map's empty-table terminator (0xdeadbeef)
extern int NiObjectNET_ms_eCopyType;            // the default copy type
extern char NiObjectNET_ms_cAppendCharacter;           // the default append character

class NiCloningProcess
{
public:
    NiCloningProcess() {}

    NiCloningMap<NiObject*> m_kCloneMap;
    NiCloningMap<bool> m_kProcessMap;
    int m_eCopyType;
    char m_cAppendChar;
    NiPoint3 Scale;
};

class BSCloningProcess : public NiCloningProcess
{
};

// Resource handles (bsresource).
namespace BSFaceGenDB
{
namespace TRI
{
class TriData;

struct DBTraits
{
    struct ArgsType
    {
        ArgsType(const char* apWrinkleMapPath, unsigned int auiBaseVertexCount, bool abHair, bool abHasWrinkleData)
            : WrinkleMapPath(apWrinkleMapPath)
        {
            bHair = abHair;
            uiBaseVertexCount = auiBaseVertexCount;
            bOverrideBaseVertexCount = false;
            bHasWrinkleData = abHasWrinkleData;
        }

        BSFixedString WrinkleMapPath;
        unsigned int uiBaseVertexCount;
        bool bHair;
        bool bOverrideBaseVertexCount;
        bool bHasWrinkleData;
    };
};
}
}

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T0, template<class> class T1> class BSTSmartPointer;

namespace BSResource
{
enum ErrorCode
{
    RC_OK = 0
};

struct EntryBase;

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template<class Traits> class EntryDB;

template<class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};

template<class T, class CArgs> class Entry;

template<class EntryT>
class EntryQueue
{
public:
    void Push(EntryT* apEntry);

    EntryT* pHead;
    EntryT* pTail;
    unsigned int uiLock;
};

template<class EntryT, unsigned int N>
class EntryBucketQueue
{
public:
    // Queues the entry in the bucket before the current step.
    void Push(EntryT* apEntry) { size_t uiBucket = uiStep + N - 1; Buckets[uiBucket % N].Push(apEntry); }

    EntryQueue<EntryT> Buckets[N];
    volatile unsigned int uiStep;
};

typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TRIEntry;

}
extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;   // the TRI database singleton
namespace BSResource
{
template<>
class EntryDB<BSFaceGenDB::TRI::DBTraits>
{
public:
    static EntryDB* QInstance() { return BSTSingletonSDMBase_pinstanceS_TRI; }

    // EntryDBBase (at +0x100) holds the release queue at its +0x11600; the cache and streamer before it are not modelled.
    EntryBucketQueue<TRIEntry, 32>& QReleaseQueue() { return *reinterpret_cast<EntryBucketQueue<TRIEntry, 32>*>(this + 0x11700); }

    void ReleaseEntry(TRIEntry* apEntry) { QReleaseQueue().Push(apEntry); }
};

template<class EntryT, class DB>
class RHandleType
{
public:
    RHandleType() : pEntry(nullptr) {}
    ~RHandleType()
    {
        EntryT* pOldEntry = pEntry;
        if (pOldEntry)
        {
            DB* pDB = DB::QInstance();
            if (EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<EntryBase*>(pOldEntry)))
                pDB->ReleaseEntry(pOldEntry);
        }
    }
    RHandleType& operator=(const RHandleType& arHandle);

    EntryT* pEntry;
};
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;   // the TRI database singleton


namespace BSFaceGenDB
{
namespace TRI
{
typedef BSResource::RHandleType<BSResource::TRIEntry, BSResource::EntryDB<DBTraits> > HandleType;
BSResource::ErrorCode Demand(const char* apFilename, HandleType& arHandle, const DBTraits::ArgsType& arArgs);
}
}

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        ArgsType()
            : eLODFadeMult(0), uiLoadLevel(3)
        {
            bPrepareAfterLoad = false;
            bFaceGenModel = true;
            bUseErrorMarker = false;
            bPerformProcess = true;
            bCreateFadeNode = false;
            bLoadTextures = true;
        }

        int eLODFadeMult;
        unsigned int uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;
    };
};

BSResource::ErrorCode Demand(const char* apFilename, NiPointer<NiNode>& arModel, const DBTraits::ArgsType& arArgs);
}

// bscore's intrusive count (the shared header has no constructor; the game's zeroes the count).
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

class BSFaceGenMorphData : public NiRefObject
{
};

template<class T> class RawModelPtr
{
public:
    RawModelPtr() : p(0) {}
    RawModelPtr(const RawModelPtr& o) : p(o.p) {}
    operator T*() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class BSFaceGenModelMeshData : public BSIntrusiveRefCounted
{
public:
    BSFaceGenModelMeshData() {}
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

    RawModelPtr<NiNode> spModelRoot;
    NiPointer<BSTriShape> spModel;
    BSFaceGenDB::TRI::HandleType hTri;
    NiPointer<BSFaceGenMorphData> spCharGenMorphs;
};

template<>
class BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount>
{
public:
    const BSTSmartPointer& operator=(BSFaceGenModelMeshData* apData);
    BSFaceGenModelMeshData* operator->() const { return pPtr; }

    BSFaceGenModelMeshData* pPtr;
};

class BSFaceGenModel : public NiRefObject
{
private:
    bool LoadModelMesh(const char* apNIFFilename, const char* apTRIFilename, bool abHair, bool abHasWrinkleData, const char* apWrinkleMapPath);

public:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;
    BSNonReentrantSpinLock MeshProtect;
};

// Files the thread's allocations under one memory context while it lives.
struct MemoryContextScope
{
    explicit MemoryContextScope(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiOldContext; }

    unsigned int uiOldContext;
};

// src: PC_PDB_2019 0x14067f110
bool BSFaceGenModel::LoadModelMesh(const char* apNIFFilename, const char* apTRIFilename, bool abHair, bool abHasWrinkleData, const char* apWrinkleMapPath)
{
    bool bResult = true;
    if (!spMeshData.pPtr)
    {
        MemoryContextScope memContext(79);

        spMeshData = new BSFaceGenModelMeshData;

        if (apNIFFilename)
        {
            NiPointer<NiNode> pn;
            if (BSModelDB::Demand(apNIFFilename, pn, BSModelDB::DBTraits::ArgsType()) == BSResource::RC_OK)
            {
                BSCloningProcess cloneProc;
        cloneProc.m_kCloneMap.uiSize = 0;
        cloneProc.m_kCloneMap.uiFree = 0;
        cloneProc.m_kCloneMap.uiLastFree = 0;
        cloneProc.m_kCloneMap.pTerminator = reinterpret_cast<NiCloningMap<NiObject*>::Entry*>(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256);
        cloneProc.m_kCloneMap.pTable = 0;
        cloneProc.m_kProcessMap.uiSize = 0;
        cloneProc.m_kProcessMap.uiFree = 0;
        cloneProc.m_kProcessMap.uiLastFree = 0;
        cloneProc.m_kProcessMap.pTerminator = reinterpret_cast<NiCloningMap<bool>::Entry*>(&BSTScatterTableKernel_deadbeef_NiObject_bool_256);
        cloneProc.m_eCopyType = NiObjectNET_ms_eCopyType;
        cloneProc.m_cAppendChar = NiObjectNET_ms_cAppendCharacter;
                NiNode*& rpRoot = spMeshData->spModelRoot.p;
                NiNode* pNew = pn;
                NiNode* pOld = rpRoot;
        cloneProc.m_kProcessMap.pTable = 0;
        cloneProc.Scale.z = 1.0f;
        cloneProc.Scale.y = 1.0f;
        cloneProc.Scale.x = 1.0f;
                if (pOld != pNew)
                {
                    if (pNew) pNew->IncRefCount();
                    rpRoot = pNew;
                    if (pOld) pOld->DecRefCount();
                }
                if (spMeshData->spModelRoot)
                {
                    unsigned int uiCount = spMeshData->spModelRoot->m_kChildren.m_usSize;
                    for (unsigned int i = 0; i < uiCount; ++i)
                    {
                        if (spMeshData->spModel)
                            break;
                        NiAVObject* pChild = spMeshData->spModelRoot->m_kChildren.m_pBase[i];
                        if (pChild)
                            spMeshData->spModel = pChild->IsTriShape();
                    }

                    if (spMeshData->spModel)
                    {
                        spMeshData->spModel->RemoveAllControllers();
                        if (spMeshData->spModel->spSkinInstance)
                            spMeshData->spModel->spSkinInstance->pRootParent = spMeshData->spModel;
                        bResult = true;
                        spMeshData->spModel->m_uFlags.Flags |= 2;
                    }
                    else
                    {
                        bResult = false;
                    }

                    NiUpdateData updateData;
                    pn->Update(updateData);
                }
            }
            else
            {
                bResult = false;
            }
        }

        if (bResult && apTRIFilename && *apTRIFilename)
        {
            BSFaceGenDB::TRI::DBTraits::ArgsType args(apWrinkleMapPath, spMeshData->spModel->VertexCount, abHair, abHasWrinkleData);
            BSFaceGenDB::TRI::HandleType htri;
            if (BSFaceGenDB::TRI::Demand(apTRIFilename, htri, args) == BSResource::RC_OK)
                spMeshData->hTri = htri;
        }
    }
    return bResult;
}
}   // namespace ns_BSFaceGenModel_LoadModelMesh
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14067f540  shared/facegen/BSFaceGenModel.cpp:316
namespace ns_BSFaceGenModelExtraData_KillSDM {
// src: Bethesda's BSFixedString (constructor and destructor are imports)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
    void* data;
};

extern uint8_t BSFaceGenModelExtraData_sTag[];

void BSFixedString_operator_assign_2(void* target, const BSFixedString& value);

// Sets the global string to the empty string.
void BSFaceGenModelExtraData_KillSDM()
{
    BSFixedString_operator_assign_2(BSFaceGenModelExtraData_sTag, BSFixedString(NULL));
}
}   // namespace ns_BSFaceGenModelExtraData_KillSDM

// @f4 0x14067f7b0  shared/facegen/BSFaceGenModel.h:170
namespace ns_BSFaceGenModelExtraData_ctor {
// src: PC_PDB_2019 (Shared/FaceGen/BSFaceGenModel.cpp)
// Types used by BSFaceGenModelExtraData::BSFaceGenModelExtraData, with the layouts the
// 2019-10-20 PC development build reports. None of them is in include/ yet.



class NiExtraData {
public:
    virtual ~NiExtraData();                         // 0x141b96670
    NiExtraData();                                  // 0x141b965e0
    NiExtraData(const BSFixedString& rName);        // 0x141b96610

    BSFixedString m_Name;                           // +0x8
    NiExtraData* m_pNext;                           // +0x10
};



struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Ref>
class BSTSmartPointer {
public:
    T* m_pObject;                                   // +0x0
};


class BSFaceGenModel : public NiRefObject {
public:
    BSTSmartPointer<BSFaceGenModelMeshData, BSTSmartPointerIntrusiveRefCount> spMeshData;   // +0x10
    BSNonReentrantSpinLock MeshProtect;                                                     // +0x18
};

class BSFaceGenModelExtraData : public NiExtraData {
public:
    BSFaceGenModelExtraData(BSFaceGenModel* apModel);

    NiPointer<BSFaceGenModel> spModel;              // +0x18
    BSFixedString sBoneNames[128];                  // +0x20
};

extern const BSFixedString BSFaceGenModelExtraData_sTag;

// src: PC_PDB_2019 0x14067f7b0
BSFaceGenModelExtraData::BSFaceGenModelExtraData(BSFaceGenModel* apModel) : NiExtraData(BSFaceGenModelExtraData_sTag), spModel(apModel)
{
}
}   // namespace ns_BSFaceGenModelExtraData_ctor
