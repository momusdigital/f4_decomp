// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include "havok_base.h"
#include "shared/FormFactoryBase.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "hknpCollisionTypes.h"
#include "NiAVObject.h"
#include "shared/QueuedFile.h"
#include "types/QueuedChildren.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BSGeometry.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/NiNode.h"
#include "types/BSFadeNode.h"
#include "types/ScrapHeap.h"
#include "types/hkLocalFrame.h"

// @f4 0x1402fce40  shared/tesforms/objects/BGSStaticCollection.cpp:264
namespace ns_BGSStaticCollection_InitItemImpl {
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

int BSsprintf_char_uint64(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class TESFile {
public:
    bool GetSmallFile() const;

    char pad00[0x70];
    char cFileName[0x104];
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

extern char BSTScatterTableKernel_deadbeef_BGSStaticCollection[];

template <class Key, class Value>
class BSTScatterTableBase {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    class iterator {
    public:
        iterator(Entry* apTable, uint32_t auiSize) : pCur(0), pEnd(0)
        {
            if (apTable) {
                pCur = apTable;
                pEnd = apTable + auiSize;
                while (pCur < pEnd ? !pCur->pNext : false)
                    ++pCur;
            }
        }
        iterator(Entry* apEnd) : pCur(apEnd), pEnd(0) {}
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pCur != aRhs.pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    ~BSTScatterTableBase();
    BSTScatterTableBase() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator((Entry*)BSTScatterTableKernel_deadbeef_BGSStaticCollection), pTable(0) {}

    iterator begin() { return iterator(pTable, uiSize); }
    iterator end() { return iterator(pTable ? pTable + uiSize : 0); }

    template <class F>
    __forceinline void ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator e = end();
        int result = 1;
        for (; it != e && result == 1; ++it)
            result = arFunctor(it->key, it->value);
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk18;
    Entry* pTable;
};


class TESBoundObject;

template <class Key, class Value>
class BSTScatterTable_BSTScatterTableBase_dtor_BGSStaticCollection : public BSTScatterTableBase<Key, Value> {
public:
    ~BSTScatterTable_BSTScatterTableBase_dtor_BGSStaticCollection();
};

template <class Key, class Value>
class BSTHashMap {
public:
    BSTHashMap() {}

    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    uint64_t unk00;
    BSTScatterTable_BSTScatterTableBase_dtor_BGSStaticCollection<Key, Value> table;
};

class TESForm {
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    void SetInitialized(bool abInitialized);

    char pad08[0x08];
    uint32_t uiFormFlags;
    uint32_t uiFormID;
};

class BGSModelMaterialSwap {
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void GetModel();
    virtual void SetModel(const char* apModel);
};

class BGSStaticCollection;

inline bool TestBit(uint32_t auiFlags, int aiBit) { return (auiFlags >> aiBit) & 1; }


class BGSStaticCollection : public TESForm {
public:
    struct REF_COL_DATA;
    typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*> DataMap;

    struct CopyDataFunctor {
        __declspec(noalias) BSContainer::ForEachResult BGSStaticCollection_lambda_ecc785d9_operator_call(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList);
        BSContainer::ForEachResult operator()(TESBoundObject* apObject, BSSimpleList<REF_COL_DATA>* apList) { return BGSStaticCollection_lambda_ecc785d9_operator_call(apObject, apList); }

        BGSStaticCollection* pThis;
    };

    virtual void InitItemImpl();

    char pad18[0x68 - 0x18];
    BGSModelMaterialSwap modelSwap;
    char pad70[0xa8 - 0x70];
    DataMap* pDataMap;
};


// src: PC_PDB_2019 0x1402fce40
void BGSStaticCollection::InitItemImpl()
{
    MemoryContextScope context(0x62);
    if (TestBit(uiFormFlags, 3))
        return;
    char cid[0x104];
    TESFile* pFile = GetFile(0);
    const char* pFileName = pFile ? pFile->cFileName : "NONE";
    uint32_t uiMask = pFile && pFile->GetSmallFile() ? 0xfff : 0xffffff;
    BSsprintf_char_uint64(cid, 0x104, "SCOL\\%s\\CM%08X.NIF", pFileName, uiFormID & uiMask);
    modelSwap.SetModel(cid);
    if (pDataMap) {
        DataMap* pOld = pDataMap;
        pDataMap = new DataMap;
        CopyDataFunctor func = { this };
        pOld->table.ForEach(func);
        delete pOld;
    }
    SetInitialized(true);
}
}   // namespace ns_BGSStaticCollection_InitItemImpl

// @f4 0x1402fd9d0  shared/tesforms/objects/BGSStaticCollection.cpp:465
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSStaticCollection_QueueFiles {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1402fd9d0

enum IO_TASK_PRIORITY {};
enum ENUM_LOD_MULT {};
enum MEM_CONTEXT {};

extern "C" __declspec(thread) unsigned int ModelLoader_uiTextureLoadLevel;
extern unsigned char bUsePreCreatedSCOL_uValue_str;
extern bool bCombineStaticCollectionArtOnClone_uValue_str;

class QueuedFile;

class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        long newRefCount = _InterlockedDecrement(&iRefCount);
        if (newRefCount == 0)
            delete this;
    }

    unsigned __int64 iKey;             // 0x08
    IOTask* pLeft;                     // 0x10
    IOTask* pRight;                    // 0x18
    IOTask** ppRoot;                   // 0x20
    unsigned __int64 uiParentAndBlack; // 0x28
    volatile long iRefCount;           // 0x30
    int eState;                        // 0x34
    bool bPausable;                    // 0x38
};

class QueuedFile : public IOTask
{
public:
    void QueueMe();

    MEM_CONTEXT eContext;              // 0x40
    QueuedFile* spParent;              // 0x48
    QueuedChildren* pChildren;                   // 0x50
    volatile unsigned int uiState;     // 0x58
};

template<class T> struct BSTSmartPointerGamebryoRefCount
{
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    static void Release(T* apObject) { apObject->DecRefCount(); }
};

template<class T, template<class> class RefManager> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;    // 0x00
};

template<class T> class BSAutoQueuedResourceCollection
{
public:
    BSAutoQueuedResourceCollection(QueuedFile* apParent, IO_TASK_PRIORITY aePriority) : pParent(apParent), ePriority(aePriority) {}
    virtual ~BSAutoQueuedResourceCollection()
    {
        if (spCollection)
            spCollection->QueueMe();
    }
    const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount>& operator->();

    BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;   // 0x08
    QueuedFile* pParent;                                                // 0x10
    IO_TASK_PRIORITY ePriority;                                         // 0x18
};

namespace BSModelDB
{
    namespace DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;      // 0x00 // src: PDB 1.10.155
            unsigned int uiLoadLevel;        // 0x04
            char bPrepareAfterLoad : 1;      // 0x08
            char bFaceGenModel : 1;
            char bUseErrorMarker : 1;
            char bPerformProcess : 1;
            char bCreateFadeNode : 1;
            char bLoadTextures : 1;
        };
    }

    class QueuedHandles : public QueuedFile
    {
    public:
        unsigned char pad60[0x70];           // 0x60
    };
}

namespace TESModelDB
{
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    };
}

struct ModelEntry
{

    unsigned char pad00[0x0c];
    volatile unsigned int uiCtrl;            // 0x0c // src: PDB 1.10.155
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry* apEntry);
int BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(ModelEntry* apEntry);
int TES_GetLODMult(void* apObject);
void BSResource_REntryCache_NoOpFunctor_NiNode();

struct ModelReleaseQueue
{
    struct Bucket
    {
        void* pField00;
        void* pField08;
        void* pField10;
    };

    Bucket buckets[512];                     // 0x0000
    volatile unsigned int uiStep;            // 0x3000
};

struct ModelEntryDB
{
    unsigned char pad000[0x180];
    unsigned char eCache[0x88580];           // 0x180
    ModelReleaseQueue releaseQueue;          // 0x88700
};

extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryQueue_Push_NiNode(ModelReleaseQueue::Bucket* apBucket, ModelEntry* apEntry);

struct ModelHandle
{
    ModelHandle() : pEntry(nullptr) {}

    ModelEntry* pEntry;                      // 0x00
};

namespace
{
    class QueuedBGSStaticCollection : public TESModelDB::TESQueuedHandles
    {
    public:
        ModelHandle hCollectionHandle;       // 0xd0
    };
}


struct ID
{
    unsigned __int64 uiDataLow;              // 0x00
    unsigned int uiDir;                 // 0x08
};

struct ModelDataMap
{
    unsigned char pad00[8];
    unsigned char scatterTable[8];           // 0x08
};

class BGSStaticCollection
{
public:
    void QueueFiles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);    // src: PC_PDB_2019 0x1402fd9d0

    unsigned char pad00[0x68];
    BGSModelMaterialSwap modelSwap;          // 0x68
    ModelDataMap* pDataMap;                  // 0xa8
};

void TESModel_QueueChildData(BGSModelMaterialSwap* apModel, QueuedFile* apParent, unsigned int auiLevel);
int TESModelDB_Request(BGSModelMaterialSwap* apModel, ModelHandle* ahCollection, QueuedFile* apParent, BSModelDB::DBTraits::ArgsType* apArgs);
void BGSStaticCollection_GenerateNIFID(BGSStaticCollection* apCollection, ID* apID, bool abCombine);
ModelEntry* BSResource_REntryCache_Acquire_NiNode_BSModelDB(void* apCache, ID* apID, void* apNoOpFunctor);
void BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_bool(TESModelDB::TESQueuedHandles* apCollection, ModelHandle* ahCollection, bool abLoaded, const BSFixedString& arString);

struct QueueFunctor
{
    void* pQueuedCollection;                 // 0x00
    BSModelDB::DBTraits::ArgsType* pArgs;    // 0x08
};

void* BSTScatterTableBase_ForEachImpl_lambda_6d69de54(void* apTable, QueueFunctor* apFunctor);

// src: PC_PDB_2019 0x1402fd9d0
void BGSStaticCollection::QueueFiles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    if (pDataMap == nullptr)
        return;

    unsigned int uiLoadLevel = ModelLoader_uiTextureLoadLevel;
    BSModelDB::DBTraits::ArgsType args;
    args.eLODFadeMult = (ENUM_LOD_MULT)TES_GetLODMult(this);
    args.uiLoadLevel = uiLoadLevel;
    args.bPrepareAfterLoad = 1;
    args.bFaceGenModel = 0;
    args.bUseErrorMarker = 0;
    args.bPerformProcess = 1;
    args.bCreateFadeNode = 1;
    args.bLoadTextures = 1;

    ModelHandle hcollection;

    if (!bUsePreCreatedSCOL_uValue_str || TESModelDB_Request(&modelSwap, &hcollection, apParent, &args) == 1)
    {
        ID id;
        id.uiDataLow = 0;
        id.uiDir = 0;
        BGSStaticCollection_GenerateNIFID(this, &id, bCombineStaticCollectionArtOnClone_uValue_str);
        int action = 8;
        ModelEntry* pCachedEntry = BSResource_REntryCache_Acquire_NiNode_BSModelDB(&BSTSingletonSDMBase_pinstanceS_BSModelDB->eCache, &id, (void*)&BSResource_REntryCache_NoOpFunctor_NiNode);
        if (pCachedEntry != nullptr)
        {
            if (hcollection.pEntry == pCachedEntry && hcollection.pEntry != nullptr)
            {
                ModelEntry* pEntry = hcollection.pEntry;
                hcollection.pEntry = nullptr;
                if (pEntry != nullptr)
                {
                    ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
                    {
                        unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
                        uiIndex &= 0x1ff;
                        ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
                        BSResource_EntryQueue_Push_NiNode(buckets + uiIndex, pEntry);
                    }
                }
            }
            action = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(pCachedEntry);
        }
        if (pCachedEntry != hcollection.pEntry)
        {
            ModelEntry* pOldEntry = hcollection.pEntry;
            hcollection.pEntry = pCachedEntry;
            if (pOldEntry != nullptr)
            {
                ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOldEntry))
                {
                    unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
                    uiIndex &= 0x1ff;
                    ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
                    BSResource_EntryQueue_Push_NiNode(buckets + uiIndex, pOldEntry);
                }
            }
        }
        if (action != 0)
        {
            BSAutoQueuedResourceCollection<QueuedBGSStaticCollection> queuedCollection(apParent, aePriority);
            QueuedBGSStaticCollection* pQueuedCollection = queuedCollection.operator->().pPtr;
            if (hcollection.pEntry != pQueuedCollection->hCollectionHandle.pEntry)
            {
                ModelEntry* pQueuedEntry = pQueuedCollection->hCollectionHandle.pEntry;
                pQueuedCollection->hCollectionHandle.pEntry = hcollection.pEntry;
                hcollection.pEntry = pQueuedEntry;
            }
            QueueFunctor functor;
            functor.pQueuedCollection = &queuedCollection;
            functor.pArgs = &args;
            BSTScatterTableBase_ForEachImpl_lambda_6d69de54((unsigned char*)pDataMap + 8, &functor);
        }
    }
    else
    {
        TESModel_QueueChildData(&modelSwap, apParent, uiLoadLevel);
        BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> queuedHandles(apParent, aePriority);
        TESModelDB::TESQueuedHandles* pHandles = queuedHandles.operator->().pPtr;
        bool bLoaded = false;
        if (hcollection.pEntry != nullptr)
        {
            unsigned int state = hcollection.pEntry->uiCtrl & 0x70000000;
            bLoaded = state == 0x10000000 || state == 0x20000000;
        }
        BSQueuedResourceCollection_BSResource_EntryDB_BSModelDB_DBTraits_2_Add_bool(pHandles, &hcollection, bLoaded, BSFixedString());
    }

    ModelEntry* pEntry = hcollection.pEntry;
    if (pEntry != nullptr)
    {
        ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
        {
            unsigned int uiIndex = pDB->releaseQueue.uiStep + 511;
            uiIndex &= 0x1ff;
            ModelReleaseQueue::Bucket* buckets = pDB->releaseQueue.buckets;
            BSResource_EntryQueue_Push_NiNode(buckets + uiIndex, pEntry);
        }
    }
}
}   // namespace ns_BGSStaticCollection_QueueFiles
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x1402fe090  shared/tesforms/objects/BGSStaticCollection.cpp:524
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSStaticCollection_Build3D {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1402fe090 (function name, parameters, locals and the layouts of BGSStaticCollection and BSFadeNode)

class NiNode;
enum COL_LAYER { COL_LAYER_UNIDENTIFIED = 0 };

namespace BSContainer
{
    enum ForEachResult
    {
        FOREACH_STOP = 0,
        FOREACH_CONTINUE = 1
    };
}

namespace SettingHandlerMap
{
    void SettingUpdated(const Setting& arSetting);
}

extern SettingT<INISettingCollection> bRenamePropertiesOnMaterialSwap;

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0x10, true); }
    static void operator delete(void* pvMem);

    virtual void GetRTTI();   // slot 2 (+0x10)
    virtual void unknown018();   // slot 3 (+0x18)
    virtual NiNode* IsNode();   // slot 4 (+0x20)
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();   // slot 8 (+0x40)
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
};

class NiExtraDataContainer;
struct CreateBSXFlags;

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetOrCreateExtraData(const BSFixedString& arKey, const CreateBSXFlags& arFunc);   // GetOrCreateExtraData

    BSFixedString m_kName;   // 0x10
    NiObject* m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;   // 0x20
};


class NiAVObject : public NiObjectNET
{
public:
    // Q14: one flag bit read through a shift
    bool GetFlagBit(unsigned int uiBit) const { return ((m_uFlags >> uiBit) & 1) != 0; }
    void SetFlags(uint64_t uiFlags) { m_uFlags |= uiFlags; }

    NiNode* m_pkParent;   // 0x28
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
    NiBound m_kWorldBound;   // 0xb0
    NiTransform m_kPreviousWorld;   // 0xc0
    NiObject* m_spCollisionObject;   // 0x100
    uint64_t m_uFlags;   // 0x108
    uint64_t uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;   // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel;   // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiChildArraySize);

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)

    void* m_kChildrenVtbl;   // 0x120
    NiPointer<NiAVObject>* m_pBase;   // 0x128
    unsigned short m_usMaxSize;   // 0x130
    unsigned short m_usSize;   // 0x132
    unsigned short m_usESize;   // 0x134
    unsigned short m_usGrowBy;   // 0x136
    unsigned int DirtyState;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
};

class BSFadeNode : public NiNode
{
public:
    uint64_t kLightData[5];   // 0x140 BSShaderPropertyLightData
    void* kGeomArrayData;   // 0x168
    uint32_t kGeomArrayCapacity;   // 0x170
    uint32_t kGeomArrayPad174;   // 0x174
    uint32_t kGeomArraySize;   // 0x178
    uint32_t kGeomArrayPad17c;   // 0x17c
    void* MergedGeomBoundsData;   // 0x180
    uint32_t MergedGeomBoundsCapacity;   // 0x188
    uint32_t MergedGeomBoundsPad18c;   // 0x18c
    uint32_t MergedGeomBoundsSize;   // 0x190
    uint32_t MergedGeomBoundsPad194;   // 0x194
    float fNearDistSqr;   // 0x198
    float fFarDistSqr;   // 0x19c
    float fCurrentFade;   // 0x1a0
    float fCurrentDecalFade;   // 0x1a4
    float fBoundRadius;   // 0x1a8
    float fTimeSinceUpdate;   // 0x1ac
    int iFrameCounter;   // 0x1b0
    float fPreviousMaxA;   // 0x1b4
    float fCurrentShaderLODLevel;   // 0x1b8
    float fPreviousShaderLODLevel;   // 0x1bc
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(this->data);
        if (pItems)
        {
            // Q14: the element count is tested, then counted down as a 64-bit value in a do-while
            uint32_t uiSize = size;
            if (uiSize)
            {
                uint64_t uiCount = uiSize;
                do
                {
                    pItems->~T();
                    ++pItems;
                } while (--uiCount);
            }
            this->Deallocate();
            size = 0;
        }
    }

    template <class U>
    unsigned int Add(U aItem);
};

// The extra data the root's flags live in.
class BSXFlags : public NiExtraData
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    BSXFlags();   // 0x141cade40

    uint32_t m_iValue;   // 0x18
};

// The closure of the creating lambda: it captures nothing
struct CreateBSXFlags
{
    CreateBSXFlags() {}   // Q14: an empty constructor, so the temporary is not zero-filled
    NiExtraData* operator()() const { return new BSXFlags; }
};
extern BSFixedString BSXFlags_TagS;

// Holds a BSReadWriteLock for writing while in scope
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

private:
    BSReadWriteLock* pLock;
};

class NiExtraDataContainer : public BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator>
{
    friend class NiObjectNET;

public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    ~NiExtraDataContainer() { BSAutoWriteLock kGuard(kLock); }

protected:
    NiExtraDataContainer(unsigned int auiSize);
    int FindIndex(const BSFixedString& arKey) const;
    NiExtraData* GetOrCreate(const BSFixedString& arKey, const CreateBSXFlags& arFunc);   // GetOrCreate

private:
    void CheckLargeSize() const;

    BSReadWriteLock kLock;   // 0x18
};

// NiExtraDataContainer::GetOrCreate, instantiated in this file for the creating lambda
NiExtraData* NiExtraDataContainer::GetOrCreate(const BSFixedString& arKey, const CreateBSXFlags& arFunc)
{
    BSAutoWriteLock kGuard(kLock);
    NiExtraData* pData;
    int iIndex = FindIndex(arKey);
    if (iIndex >= 0)
    {
        pData = static_cast<NiPointer<NiExtraData>*>(data)[static_cast<unsigned int>(iIndex)];
    }
    else
    {
        pData = arFunc();
        if (pData)
        {
            Add(pData);
            CheckLargeSize();
        }
    }
    return pData;
}

// Files the thread's allocations under another memory context while in scope
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiOld(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiOld; }

private:
    uint32_t uiOld;
};

// NiObjectNET::GetOrCreateExtraData, instantiated in this file for the creating lambda
NiExtraData* NiObjectNET::GetOrCreateExtraData(const BSFixedString& arKey, const CreateBSXFlags& arFunc)
{
    MemoryContextScope kContext(60);
    if (!pExtra)
    {
        NiExtraDataContainer* pContainer = new NiExtraDataContainer(1);
        if (_InterlockedCompareExchange64(reinterpret_cast<__int64*>(&pExtra), reinterpret_cast<__int64>(pContainer), 0) != 0)
            delete pContainer;
    }
    return pExtra->GetOrCreate(arKey, arFunc);
}
void NiObjectNET_SetName_2(NiObjectNET* apObject, const BSFixedString& arName);   // NiObjectNET::SetName



template <class T, class Allocator, unsigned int PAGE_COUNT>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char cBuffer[sizeof(T) * PAGE_COUNT];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        T& operator*() const { return *pPos; }
        bool operator!=(const const_iterator& arRhs) const { return pPos != arRhs.pPos; }
        const_iterator& operator++()
        {
            ++pPos;
            if (reinterpret_cast<char*>(pPos) >= pPage->cBuffer + sizeof(pPage->cBuffer))
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<T*>(pPage);
            }
            return *this;
        }

    private:
        T* pPos;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    bool empty() const { return uiSize == 0; }

    const_iterator end() const
    {
        T* pPos = pEnd;
        if (pTail && reinterpret_cast<char*>(pEnd) >= pTail->cBuffer + sizeof(pTail->cBuffer) && pTail->pNext)
            pPos = reinterpret_cast<T*>(pTail->pNext);
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const { return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::FOREACH_CONTINUE;
        Page* pPage = pHead;
        T* pPos = pBegin;
        T* pPageEnd = reinterpret_cast<T*>(pPage->cBuffer + sizeof(pPage->cBuffer));
        for (unsigned int uiCount = uiSize; uiCount-- && eResult == BSContainer::FOREACH_CONTINUE; )
        {
            eResult = arFunctor(*pPos);
            ++pPos;
            if (pPos >= pPageEnd)
            {
                pPage = pPage->pNext;
                if (pPage)
                {
                    pPos = reinterpret_cast<T*>(pPage);
                    pPageEnd = reinterpret_cast<T*>(pPage->cBuffer + sizeof(pPage->cBuffer));
                }
            }
        }
        return eResult;
    }

    void pop_front()
    {
        pBegin->~T();
        ++pBegin;
        if (reinterpret_cast<char*>(pBegin) >= pHead->cBuffer + sizeof(pHead->cBuffer))
            FreeHeadPage();
        --uiSize;
    }

    void FreeUsedPages()
    {
        while (pHead)
            FreeHeadPage();
        pTail = 0;
        pEnd = 0;
        ppNext = &pHead;
        pBegin = 0;
    }

    void FreeSparePages()
    {
        while (pFree)
        {
            Page* pNext = pFree->pNext;
            this->Deallocate(pFree);
            pFree = pNext;
        }
    }

private:
    void FreeHeadPage()
    {
        Page* pNext = pHead->pNext;
        if (pHead == pTail)
        {
            pEnd = 0;
            pBegin = 0;
            ppNext = &pHead;
            pTail = 0;
        }
        else
        {
            pBegin = reinterpret_cast<T*>(pNext);
        }
        this->Deallocate(pHead);
        pHead = pNext;
    }

    Page* pHead;    // 08
    Page** ppNext;  // 10
    Page* pTail;    // 18
    Page* pFree;    // 20
    T* pEnd;        // 28
    T* pBegin;      // 30
    unsigned int uiSize;  // 38
};

class BSMeshCombiner
{
public:
    struct DescEntry
    {
        ~DescEntry();

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
    };

    BSMeshCombiner() : bCombined(false) {}

    NiNode* DoCombine(const char* apName);

    BSTArray<DescEntry, BSTArrayHeapAllocator> kDescA;   // 0x00
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kObjectA;   // 0x18
    bool bCombined;   // 0x30
};


class TESBoundObject : public TESForm
{
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
};


template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;
        Value value;
        Entry* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd)
        {
            while (good() && !pEntry->pNext)
                ++pEntry;
        }
        bool good() const { return pEntry < pEnd; }

        explicit const_iterator(Entry* apEnd) : pEntry(apEnd), pEnd(apEnd) {}

        Entry* operator->() const { return pEntry; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const_iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

    private:
        Entry* pEntry;
        Entry* pEnd;
    };

    uint32_t size() const { return uiSize - uiFree; }

    const_iterator begin() const
    {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pTable)
        {
            pFirst = pTable;
            pLast = pTable + uiSize;
        }
        return const_iterator(pFirst, pLast);
    }
    const_iterator end() const
    {
        if (pTable)
            return const_iterator(pTable + uiSize);
        return const_iterator(0);
    }

    static bool ShouldSkip(Entry* p, Entry* end) { return p < end && !p->pNext; }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor) const
    {
        Entry* pEntry = 0;
        Entry* pLast = 0;
        if (pTable)
        {
            pEntry = pTable;
            pLast = pTable + uiSize;
            while (ShouldSkip(pEntry, pLast)) ++pEntry;
        }
        Entry* pStop = pTable ? pTable + uiSize : 0;
        BSContainer::ForEachResult eResult = BSContainer::FOREACH_CONTINUE;
        while (pEntry != pStop && eResult == BSContainer::FOREACH_CONTINUE)
        {
            eResult = static_cast<BSContainer::ForEachResult>(arFunctor(pEntry->key, pEntry->value));
            do
                ++pEntry;
            while (pEntry < pLast && !pEntry->pNext);
        }
        return eResult;
    }

    uint64_t unk00;   // 0x00
    uint32_t unk08;   // 0x08
    uint32_t uiSize;   // 0x0c
    uint32_t uiFree;   // 0x10
    uint32_t uiLastFree;   // 0x14
    Entry* pSentinel;   // 0x18
    uint64_t unk20;   // 0x20
    Entry* pTable;   // 0x28
};

class BGSStaticCollection;

// Q14: the closure of the gathering lambda, under the name the game's code calls it by
class lambda_f59c794cfdc9024edeac6cb1065b3371;

class BGSStaticCollection : public TESBoundObject, public BGSModelMaterialSwap
{
public:
    struct REF_COL_DATA;

    class RootFacade : public BSFadeNode
    {
    public:
        RootFacade(unsigned int auiChildCount);

        uint64_t unk1c0;
        uint64_t unk1c8;
    };

protected:
    BSFadeNode* Build3D(bool abLOD, bool abMergeShapes) const;

    typedef BSTHashMap<TESBoundObject*, BSSimpleList<REF_COL_DATA>*, BSTDefaultScatterTable> MapType;
    MapType* pDataMap;   // 0xa8
};

class lambda_f59c794cfdc9024edeac6cb1065b3371
{
public:
    // Q14: the captures taken by a constructor, as the compiler's closure does
    lambda_f59c794cfdc9024edeac6cb1065b3371(const bool* apabLOD, const BGSStaticCollection* apThis,
        BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>* apstaticObjMergeListA,
        const bool* apabMergeShapes, BSMeshCombiner* apshapemerger, BSFadeNode** approot,
        BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>* apspattachA,
        BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>* aphavoklist,
        BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>* apcollisionLayersA)
        : pabLOD(apabLOD), pThis(apThis), pstaticObjMergeListA(apstaticObjMergeListA), pabMergeShapes(apabMergeShapes),
          pshapemerger(apshapemerger), pproot(approot), pspattachA(apspattachA), phavoklist(aphavoklist),
          pcollisionLayersA(apcollisionLayersA)
    {
    }

    int operator()(TESBoundObject* apObject, BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList) const;

    const bool* pabLOD;
    const BGSStaticCollection* pThis;
    BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>* pstaticObjMergeListA;
    const bool* pabMergeShapes;
    BSMeshCombiner* pshapemerger;
    BSFadeNode** pproot;
    BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>* pspattachA;
    BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>* phavoklist;
    BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32>* pcollisionLayersA;
};

// Q14: the closure of the collision lambda; its call operator is called through its address name
struct CollisionLayerClosure;
int BGSStaticCollection_lambda_e6d70c67_operator_call(const CollisionLayerClosure* apClosure, COL_LAYER aeLayer);
struct CollisionLayerClosure
{
    BSContainer::ForEachResult operator()(COL_LAYER aeLayer) const
    {
        return static_cast<BSContainer::ForEachResult>(BGSStaticCollection_lambda_e6d70c67_operator_call(this, aeLayer));
    }

    BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>* phavoklist;
    BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>* pspattachA;
    hknpMaterial* pdefaultPhysicsStaticMaterial;
};

BSFadeNode* BGSStaticCollection::Build3D(bool abLOD, bool abMergeShapes) const
{
    bool bOldRename = bRenamePropertiesOnMaterialSwap.uValue.b;
    bRenamePropertiesOnMaterialSwap.uValue.b = true;
    SettingHandlerMap::SettingUpdated(bRenamePropertiesOnMaterialSwap);

    BSFadeNode* proot = 0;
    if (pDataMap)
    {
        BSMeshCombiner shapemerger;
        proot = new RootFacade(pDataMap->size());
        NiObjectNET_SetName_2(proot, BSFixedString(GetFormEditorID()));
        static_cast<BSXFlags*>(proot->GetOrCreateExtraData(BSXFlags_TagS, CreateBSXFlags()))->m_iValue |= 2;

        BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32> havoklist;
        NiTransform identtrans;
        identtrans.m_fScale = 1.0f;   // Q14: the unit scale the transform's constructor sets
        identtrans.MakeIdentity();
        BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> staticObjMergeListA;
        BSTObjectArena<COL_LAYER, BSTObjectArenaScrapAlloc, 32> collisionLayersA;
        BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32> spattachA;

        pDataMap->ForEach(lambda_f59c794cfdc9024edeac6cb1065b3371(&abLOD, this, &spattachA, &abMergeShapes,
                                                                  &shapemerger, &proot, &havoklist, &staticObjMergeListA,
                                                                  &collisionLayersA));

        if (!staticObjMergeListA.empty())
        {
            hknpMaterial defaultPhysicsStaticMaterial;
            defaultPhysicsStaticMaterial.m_restitution.setReal<true>(0.4f);
            CollisionLayerClosure attach = { &staticObjMergeListA, &havoklist, &defaultPhysicsStaticMaterial };
            collisionLayersA.ForEach(attach);
        }

        // Q14: the merge list emptied front to back, then its used and spare pages released
        while (!spattachA.empty())
            spattachA.pop_front();
        spattachA.FreeUsedPages();
        spattachA.FreeSparePages();

        if (abMergeShapes)
        {
            NiPointer<NiNode> spmerged = shapemerger.DoCombine(GetFormEditorID());
            proot->AttachChild(spmerged, true);
            if (spmerged->GetFlagBit(12))
                proot->SetFlags(0x1000);
        }

        if (!havoklist.empty())
        {
            NiPointer<NiNode> spnode = new NiNode(0);
            // Q14: the end iterator taken once, after the begin iterator
            for (BSTObjectArena<NiPointer<NiNode>, BSTObjectArenaScrapAlloc, 32>::const_iterator it = havoklist.begin(),
                 itEnd = havoklist.end(); it != itEnd; ++it)
                spnode->AttachChild(*it, true);
            proot->AttachChild(spnode, true);
        }
    }

    bRenamePropertiesOnMaterialSwap.uValue.b = bOldRename;
    SettingHandlerMap::SettingUpdated(bRenamePropertiesOnMaterialSwap);
    return proot;
}
}   // namespace ns_BGSStaticCollection_Build3D
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1403009e0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd {




namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint8_t pad00[0x20];
    };

    struct EntryDBBaseUtil {
        enum RequestAction {
            kAction_None = 0,
            kAction_Create = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class TTraits>
    class EntryDB {};

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TData, class TArgs>
    class Entry : public EntryBase {
    public:
        TData data;
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        TEntry* pEntry;
    };
}

struct BGSStaticCollectionCreateModel;

class BGSStaticCollection {
protected:
    BSFadeNode* Build3D(bool abArg1, bool abArg2) const;

    friend struct BGSStaticCollectionCreateModel;
};

struct BGSStaticCollectionCreateModel {
    const BGSStaticCollection* pThis;
    bool bArg2;
    bool bArg1;

    void operator()(NiPointer<NiNode>& arObject) const {
        arObject = pThis->Build3D(bArg1, bArg2);
    }
};

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs
> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

// src: PC_PDB_2019 0x1403009e0
bool BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd(
    ModelEntryDB*,
    const ModelHandle& arHandle,
    const BGSStaticCollectionCreateModel& arCreate) {
    bool bResult = false;
    if (arHandle.pEntry) {
        if (BSResource::EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) ==
            BSResource::EntryDBBaseUtil::kAction_Create) {
            NiPointer<NiNode> spObject;
            arCreate(spObject);
            arHandle.pEntry->data = spObject;
            BSResource::EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd

// @f4 0x140301c60  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_ctor {
// The constructor of ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 37 (0x25); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSStaticCollection;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSStaticCollection, 37, 69, 9>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_ctor

// @f4 0x140302000  shared/tesforms/objects/BGSStaticCollection.cpp:97
namespace ns_BGSStaticCollection_RootFacade_ctor_uint {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool aligned);

static inline void* HeapAllocate(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

class Collection_BSFadeNode_ctor {
public:
    Collection_BSFadeNode_ctor();
    virtual ~Collection_BSFadeNode_ctor();
    uint8_t unk08[0x1b8];
};

class BGSStaticCollection {
public:
    class RootFacade : public Collection_BSFadeNode_ctor {
    public:
        class HandleArray {
        public:
            HandleArray(uint32_t count);
            static void* operator new(size_t size) { return HeapAllocate(size); }
            uint32_t refCount;
            uint32_t unk04;
            void* unk08[3];
        };

        RootFacade(uint32_t count);
        virtual ~RootFacade() {}

        HandleArray* handles;
        void* unk1c8;
    };
};

BGSStaticCollection::RootFacade::RootFacade(uint32_t auiHandleCount)
{
    HandleArray* array = new HandleArray(auiHandleCount);
    handles = array;
    if (array)
        _InterlockedIncrement((long*)&array->refCount);
    unk1c8 = 0;
}
}   // namespace ns_BGSStaticCollection_RootFacade_ctor_uint

// @f4 0x1403023b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor {

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};




// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1403023b0
template <>
BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1403028a0
namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_dtor {
// The destructor of ConcreteFormFactory<BGSStaticCollection, 37>: clears the factory slot of form type 37 (0x25), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSStaticCollection;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSStaticCollection, 37>::ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSStaticCollection_37_69_9_dtor

// @f4 0x140302950  Havok/common/base/container/localarray/hklocalarray.h:54
template <class T> class hkLocalArray : public hkArray<T> {
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    ~hkLocalArray();

    T *m_localMemory;
    int m_initialCapacity;
};


// stand-in: body construction info (0x60 bytes); only the members with destructors are laid out
struct hknpBodyCinfo {
    char m_header[0x20];
    hkStringPtr m_name;
    char m_body[0x30];
    hkRefPtr<const hkLocalFrame> m_localFrame;
};

// src: PC_PDB_2019 0x140302950
template <class T> hkLocalArray<T>::~hkLocalArray() {
    if (wasReallocated() != true) {
        hkArray<T>::clear();
    }
    hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
}

template hkLocalArray<hknpBodyCinfo>::~hkLocalArray();

// @f4 0x140302c50  shared/tesforms/objects/BGSStaticCollection.cpp:452
namespace ns_QueuedBGSStaticCollection_dtor {
class NiNode;


enum IO_TASK_PRIORITY;
enum BS_TASK_STATE;

// The resource system's entry database types this file needs (BSResource/EntryDB.h, BSResource/EntryQueue.h). Not in include/ yet.
namespace BSResource
{
    // One entry of the database: its state word (interlocked) and the link the queues thread it on.
    struct EntryBase
    {
        unsigned int unk00;
        unsigned int unk04;
        unsigned int unk08;
        unsigned int uiState;   // 0x0c: interlocked; ReleaseEntryAction decides on it
        unsigned char unk10[8];
        EntryBase* pNext;   // 0x18
    };

    template <class TDBTraits, class TEntryDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class TDBTraits>
    class EntryDB;

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    // A locked list of entries on one queue: spin lock, then the intrusive chain's first and last link.
    template <class T>
    class EntryQueue
    {
    public:
        void Push(T* apEntry);   // EntryQueue<T>::Push, 0x14000e6f0

    private:
        unsigned int uiLock;   // 0x00
        T* pFirst;             // 0x08
        T* pLast;              // 0x10
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);   // 0x141b6e100
    };

    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();   // 0x141b6d090
            virtual bool DoOnNotify() = 0;   // slot 1: BSQueuedResourceCollectionBase overrides it (0x141ca8a50)
            virtual void unresolved_vfunc_2() = 0;   // slot 2: the override at 0x141ca8b50 releases the owning task

        private:
            unsigned char unk68[0x10];   // the notifier's own state
        };
    };
}

// The model database's traits (BSModelDB/BSModelDB.h): its resource is a node model. Not in include/ yet.
namespace BSModelDB
{
    struct DBTraits
    {
        typedef NiPointer<NiNode> T;
    };
}

namespace BSResource
{
    // The model database: released entries wait in a ring of queues until the next flush.
    template <class TDBTraits>
    class EntryDB
    {
    public:
        typedef Entry<typename TDBTraits::T, typename EntryDBTraits<TDBTraits, EntryDB<TDBTraits> >::CArgs> TEntry;
        typedef EntryQueue<TEntry> TReleaseQueue;

        static const unsigned int kNumReleaseQueues = 512;

        unsigned char unk0000[0x88700];   // the entry database (IEntryDB, the entry cache, the streamer): not modelled
        TReleaseQueue releaseQueues[kNumReleaseQueues];   // 0x88700
        unsigned int uiReleaseQueue;   // 0x8b700: the queue the next flush takes
    };
}


class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify
{
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abArg);   // 0x141ca8880

protected:
    virtual bool DoOnNotify();   // 0x141ca8a50

private:
    unsigned int uiBusyCount;   // 0x78: zeroed by DoOnNotify
    unsigned int uiState;   // 0x7c: 5 when constructed
    bool b80;   // 0x80: true when constructed
    unsigned char unk81[7];
};

template <class TEntryDB>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
{
private:
    unsigned int unk88;   // 0x88: 0x80000000 when constructed
    unsigned char unk8C[0x34];
    unsigned int uiHandleCount;   // 0xc0: the handle array (BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>>) starts here
    unsigned char unkC4[4];
};

namespace BSModelDB
{
    // The queued handles of a model request (BSModelDB/BSModelDB.h).
    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits> >
    {
    public:
        virtual ~QueuedHandles();   // 0x141c8e4a0
    };
}

namespace TESModelDB
{
    // The queued handles of a form's models (TESModelDB/TESModelDB.h): the model database's handles with the form requests.
    class TESQueuedHandles : public BSModelDB::QueuedHandles
    {
    public:
        TESQueuedHandles(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);   // 0x14007a160
        virtual ~TESQueuedHandles() {}

    private:
        int unkC8;   // 0xc8: -1 when constructed
    };
}

namespace
{
    // The queued models of a static collection (Shared/TESForms/Objects/BGSStaticCollection.cpp): the form's queued handles
    // plus the collection's own entry in the model database.
    class QueuedBGSStaticCollection : public TESModelDB::TESQueuedHandles
    {
    public:
        QueuedBGSStaticCollection(IO_TASK_PRIORITY aePriority, QueuedFile* apParent);   // 0x140301ea0
        virtual ~QueuedBGSStaticCollection();   // src: PC_PDB_2019 0x140302c50

    private:
        BSResource::EntryDB<BSModelDB::DBTraits>::TEntry* pEntry;   // 0xd0: the collection's model entry
    };
}

namespace
{
    typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;   // the model database (BSModelDB::DBTraits)
}

extern ModelDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;   // BSResource::EntryDB<BSModelDB::DBTraits>::pinstanceS (not named in the shared map)

QueuedBGSStaticCollection::~QueuedBGSStaticCollection()
{
    ModelDB::TEntry* pQueuedEntry = pEntry;
    if (pQueuedEntry)
    {
        ModelDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pQueuedEntry))
        {
            // The queue before the one the next flush takes, wrapping round the ring: (uiReleaseQueue + 512 - 1) & 511.
            // Q14: the mask is written in this form on purpose: as a plain `t & 511` the compiler folds the + 511 into a
            // decrement (`dec`, then `and`), where the game's code keeps `add 511`, then `and 511`.
            unsigned long long t = (unsigned int)(pDB->uiReleaseQueue + 0x1ff);
            const unsigned long long idx = t ^ (t & 0xfffffffffffffe00ull);
            pDB->releaseQueues[idx].Push(pQueuedEntry);
        }
    }
}
}   // namespace ns_QueuedBGSStaticCollection_dtor

// @f4 0x142b63700
namespace ns_atexit_sStaticCollFactory {
// Destroys the global ConcreteFormFactory<BGSStaticCollection, 37>: clears the factory slot of form type 37 (0x25), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSStaticCollection;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSStaticCollection (form type 37).
extern ConcreteFormFactory<BGSStaticCollection, 37> sStaticCollFactory;

// Destroys the global factory at shutdown.
void atexit_sStaticCollFactory()
{
    sStaticCollFactory.ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sStaticCollFactory
