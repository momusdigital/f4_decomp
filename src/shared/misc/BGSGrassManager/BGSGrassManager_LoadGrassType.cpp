#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSNonReentrantSpinLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <intrin.h>
#include "shared/NiTObjectArray.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTArray_inst.h"
#include "types/GrassParam.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// the thread's memory context id
extern __declspec(thread) unsigned int etMemContextS;

// Q14: stand-in for the scoped memory context the grass loader runs in
class ScrapMemoryContext
{
public:
    explicit ScrapMemoryContext(unsigned int auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScrapMemoryContext() throw() { etMemContextS = uiOldContext; }

    unsigned int uiOldContext;
};

template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>
{
    struct LockWait
    {
        LockWait() : uiSpins(0) {}
        void operator()()
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        unsigned int uiSpins;
    };
    static void Lock(BSNonReentrantSpinLock& arLock) throw()
    {
        LockWait wait;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0)
            wait();
        _mm_mfence();
    }
    static void Unlock(BSNonReentrantSpinLock& arLock) throw()
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};


namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}

namespace BSResource
{
    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apName, const char* apPrefix);

    struct FileID
    {
        FileID(unsigned int auiFile, unsigned int auiExt);

        unsigned int uiFile;   // 0x0
        unsigned int uiExt;    // 0x4
    };

    struct ID : public FileID
    {
        ID(const char* apName);
        // Q14: stand-in for the copy that takes another directory
        ID(const ID& arID, unsigned int auiDir) : FileID(arID.uiFile, arID.uiExt), uiDir(auiDir) {}

        unsigned int uiDir;    // 0x8
    };

    enum ErrorCode
    {
        EC_NONE = 0
    };

    struct EntryBase
    {
        uint64_t unk00;            // 0x0
        unsigned int unk08;        // 0x8
        // Q14: the entry's control word is changed with interlocked operations
        volatile unsigned int uiFlags;   // 0xc
        uint64_t unk10;            // 0x10
        uint64_t unk18;            // 0x18
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry) throw();
    };
}

class NiCloningProcess;
class NiNode;
class NiAVObject;
class BSShaderMaterial;
class NiShadeProperty;
class BSTriShape;
class BSInstanceTriShape;

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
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
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);   // slot 26 (+0xd0)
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void SetEffectState(NiObject* apEffect);   // slot 42 (+0x150)
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(void* apData);   // slot 52 (+0x1a0)
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData();
    virtual void SetSegmentData();
    virtual void GetCustomIndexBuffer();
    virtual void IsBSCombinedTriShape();
    virtual void IsBSMergeInstancedTriShape();
    virtual void IsMultiIndexTriShape();
};

class NiExtraDataContainer;
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;     // 0x10
    NiObject* m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;              // 0x20
};

void NiObjectNET_SetName(NiObjectNET* apObject, const BSFixedString& arName);

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;        // 0x28
    NiTransform m_kLocal;      // 0x30
};


class NiNode : public NiAVObject
{
public:
    virtual void SetAt(unsigned int auiIndex, NiAVObject* apChild);   // slot 65 (+0x208)

    NiPoint3 unk070;           // 0x70
    float unk07c;              // 0x7c
    uint64_t unk080;           // 0x80
    uint64_t unk088;           // 0x88
    uint64_t unk090;           // 0x90
    uint64_t unk098;           // 0x98
    uint64_t unk0a0;           // 0xa0
    uint64_t unk0a8;           // 0xa8
    uint64_t unk0b0;           // 0xb0
    uint64_t unk0b8;           // 0xb8
    uint64_t unk0c0;           // 0xc0
    uint64_t unk0c8;           // 0xc8
    uint64_t unk0d0;           // 0xd0
    uint64_t unk0d8;           // 0xd8
    uint64_t unk0e0;           // 0xe0
    uint64_t unk0e8;           // 0xe8
    uint64_t unk0f0;           // 0xf0
    uint64_t unk0f8;           // 0xf8
    uint64_t m_spCollisionObject_m_pObject;           // 0x100
    uint64_t m_uFlags_Flags;           // 0x108
    uint64_t uiUserData;           // 0x110
    uint64_t unk118;           // 0x118
    NiTObjectArray<NiAVObject*> m_kChildren;   // 0x120

    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.m_usSize <= uiIndex ? 0 : m_kChildren.m_pBase[uiIndex]; }
};

class BSShaderMaterial
{
public:
    uint64_t unk00;            // 0x0
    uint64_t unk08;            // 0x8
    uint64_t unk10;            // 0x10
    uint64_t unk18;            // 0x18
    uint64_t unk20;            // 0x20
    uint64_t unk28;            // 0x28
    uint64_t unk30;            // 0x30
    uint64_t unk38;            // 0x38
    uint64_t unk40;            // 0x40
    NiPointer<NiObject> spTexture;   // 0x48
    uint64_t unk50;            // 0x50
    uint64_t unk58;            // 0x58
    uint64_t unk60;            // 0x60
    uint64_t unk68;            // 0x68
    unsigned int uiClampMode;  // 0x70

    // Q14: the texture copy is inline in the game; forced so the large caller also inlines the smart pointer assignment
    __forceinline void SetTexture(NiObject* apTexture) { spTexture = apTexture; }
};

class NiShadeProperty : public NiObjectNET
{
public:
    float fAlpha;              // 0x28
    unsigned int unk2c;        // 0x2c
};

class BSShaderProperty : public NiShadeProperty
{
public:
    // Q14: the class allocator is inline in the game; forced so the large caller inlines it as the game does
    static __forceinline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

    virtual void SetClampMode(unsigned int auiMode);   // slot 65 (+0x208)

    void SetFlag(unsigned int auiFlag, bool abValue);
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    uint64_t uiFlags;          // 0x30
    uint64_t kRenderPassList_pPassList;            // 0x38
    uint64_t kDebugRenderPassList_pPassList;            // 0x40
    uint64_t pFadeNode;            // 0x48
    uint64_t pEffectData;            // 0x50
    BSShaderMaterial* pMaterial;   // 0x58
    uint64_t unk60;            // 0x60
    uint64_t unk68;            // 0x68
    uint64_t unk70;            // 0x70
    uint64_t unk78;            // 0x78
    uint64_t unk80;            // 0x80
    uint64_t unk88;            // 0x88
    uint64_t unk90;            // 0x90
    uint64_t unk98;            // 0x98
    uint64_t unka0;            // 0xa0
    uint64_t pDepthRenderPass;            // 0xa8
    uint64_t kForwardPassList_pPassList;            // 0xb0
    NiPoint3* pFadeColor;      // 0xb8
    uint64_t rootName_pData;            // 0xc0
    unsigned int fEmitColorScale;        // 0xc8
    unsigned int fForcedDarkness;        // 0xcc
    uint64_t unkd0;            // 0xd0
    uint64_t unkd8;            // 0xd8
    uint64_t unke0;            // 0xe0
    uint64_t TextureFilename_pData;            // 0xe8
    unsigned int TextureClampMode;        // 0xf0
    float fWavePeriod;         // 0xf4
    uint64_t unkf8;            // 0xf8
};
class BSGrassShaderProperty : public BSShaderProperty
{
public:
    BSGrassShaderProperty();

    uint64_t pDepthRenderPass;           // 0x100
    uint64_t unk108;           // 0x108
    uint64_t unk110;           // 0x110
    uint64_t kLightData_lLightList_pBuffer;           // 0x118
    uint64_t unk120;           // 0x120
    uint64_t unk128;           // 0x128
    uint64_t kDepthRenderPassList_pPassList;           // 0x130
};

class BSGeometry : public NiAVObject
{
public:
    void AttachProperty(NiShadeProperty* apProperty);

    NiPoint3 unk070;           // 0x70
    float unk07c;              // 0x7c
    uint64_t unk080;           // 0x80
    uint64_t unk088;           // 0x88
    uint64_t unk090;           // 0x90
    uint64_t unk098;           // 0x98
    uint64_t unk0a0;           // 0xa0
    uint64_t unk0a8;           // 0xa8
    uint64_t unk0b0;           // 0xb0
    uint64_t unk0b8;           // 0xb8
    uint64_t unk0c0;           // 0xc0
    uint64_t unk0c8;           // 0xc8
    uint64_t unk0d0;           // 0xd0
    uint64_t unk0d8;           // 0xd8
    uint64_t unk0e0;           // 0xe0
    uint64_t unk0e8;           // 0xe8
    uint64_t unk0f0;           // 0xf0
    uint64_t unk0f8;           // 0xf8
    uint64_t m_spCollisionObject_m_pObject;           // 0x100
    uint64_t m_uFlags_Flags;           // 0x108
    uint64_t uiUserData;           // 0x110
    uint64_t unk118;           // 0x118
    uint64_t unk120;           // 0x120
    uint64_t unk128;           // 0x128
    NiObject* spEffectState;   // 0x130
    BSShaderProperty* spShaderProperty;   // 0x138
};

class BSTriShape : public BSGeometry
{
};

class BSInstanceTriShape : public BSTriShape
{
};

class BSMultiStreamInstanceTriShape : public BSInstanceTriShape
{
public:
    // Q14: the class allocator is inline in the game; forced so the large caller inlines it as the game does
    static __forceinline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0x10, true); }

    BSMultiStreamInstanceTriShape(BSTriShape* apSource, unsigned int auiFlags);

    uint64_t spSkinInstance_m_pObject;           // 0x140
    uint64_t pRendererData;           // 0x148
    uint64_t uiVertexDesc;           // 0x150
    uint64_t unk158;           // 0x158
    uint64_t unk160;           // 0x160
    uint64_t unk168;           // 0x168
    uint64_t GroupsA_pBuffer;           // 0x170
    uint64_t unk178;           // 0x178
    uint64_t unk180;           // 0x180
    uint64_t unk188;           // 0x188
    float fGrassRadius;        // 0x190
    unsigned int unk194;       // 0x194
    uint64_t pfInstanceDataBuffer;           // 0x198
    uint64_t unk1a0;           // 0x1a0
    uint64_t unk1a8;           // 0x1a8
};

// the scatter table of a hash map
struct BSTScatterTableBaseData
{
    // Q14: the sentinel is the instantiation's own static
    explicit BSTScatterTableBaseData(const void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pTable(0) {}

    unsigned int unk00;        // 0x0
    unsigned int uiCapacity;   // 0x4
    unsigned int uiFree;       // 0x8
    unsigned int uiGood;       // 0xc
    const void* pSentinel;     // 0x10
    uint64_t unk18;            // 0x18
    void* pTable;              // 0x20
};

extern const unsigned int BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern const unsigned int BSTScatterTableKernel_deadbeef_NiObject_bool_256;
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(BSTScatterTableBaseData* apTable) throw();
void BSTScatterTableBase_dtor_NiObject_bool_256(BSTScatterTableBaseData* apTable) throw();

struct NiCloneMapTable : public BSTScatterTableBaseData
{
    NiCloneMapTable() : BSTScatterTableBaseData(&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256) {}
    ~NiCloneMapTable() throw() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }
};

struct NiProcessMapTable : public BSTScatterTableBaseData
{
    NiProcessMapTable() : BSTScatterTableBaseData(&BSTScatterTableKernel_deadbeef_NiObject_bool_256) {}
    ~NiProcessMapTable() throw() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }
};

template <class TTable>
struct BSTHashMap
{
    uint64_t unk00;            // 0x0
    TTable kTable;             // 0x8
};

extern unsigned int NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;
extern const NiPoint3 NiPoint3_UNIT_ALL;

class NiCloningProcess
{
public:
    NiCloningProcess() : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter), m_kScale(NiPoint3_UNIT_ALL) {}

    BSTHashMap<NiCloneMapTable> m_pkCloneMap;       // 0x0
    BSTHashMap<NiProcessMapTable> m_pkProcessMap;   // 0x30
    unsigned int m_eCopyType;  // 0x60
    char m_cAppendChar;        // 0x64
    NiPoint3 m_kScale;         // 0x68
};

namespace BSResource
{
    struct ModelEntry : public EntryBase
    {
        NiPointer<NiNode> spData;   // 0x20
        unsigned int uiPostProcessState;   // 0x28
    };

    struct ModelEntryQueue
    {
        uint64_t unk00;        // 0x0
        uint64_t unk08;        // 0x8
        uint64_t unk10;        // 0x10
    };

    struct ModelEntryDB
    {
        uint64_t aunk00[0x110e0];   // 0x0
        ModelEntryQueue kReleaseQueues[512];   // 0x88700
        // Q14: the release-queue cursor is volatile in the ring buffer (prevents folding +511 into dec)
        volatile unsigned int uiReleaseQueue;   // 0x8b700

        void Release(ModelEntry*& arpEntry);
    };
}

void BSResource_EntryQueue_Push_NiNode(BSResource::ModelEntryQueue* apQueue, BSResource::ModelEntry* apEntry) throw();
extern BSResource::ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

inline void BSResource::ModelEntryDB::Release(ModelEntry*& arpEntry) throw()
{
    if (EntryDBBaseUtil::ReleaseEntryAction(arpEntry))
    {
        unsigned int uiSum = uiReleaseQueue + 511U;
        BSResource_EntryQueue_Push_NiNode(&kReleaseQueues[static_cast<size_t>(uiSum) & 511U], arpEntry);
    }
}

class ModelHandle
{
public:
    ModelHandle() : pEntry(0) {}
    ~ModelHandle() throw()
    {
        if (pEntry)
            BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(pEntry);
    }
    void Move(ModelHandle& arHandle) throw()
    {
        BSResource::ModelEntry* pOld = pEntry;
        if (arHandle.pEntry != pOld)
        {
            pEntry = arHandle.pEntry;
            arHandle.pEntry = 0;
            if (pOld)
                BSTSingletonSDMBase_pinstanceS_BSModelDB->Release(pOld);
        }
    }
    static bool IsLoaded(BSResource::ModelEntry* apEntry)
    {
        unsigned int uiState = apEntry->uiFlags & 0x70000000;
        return uiState == 0x30000000 || uiState == 0x40000000;
    }
    bool QLoaded() const { return pEntry && IsLoaded(pEntry); }
    bool QFailed() const
    {
        if (!pEntry)
            return false;
        unsigned int uiState = pEntry->uiFlags & 0x70000000;
        return uiState == 0 || uiState == 0x50000000;
    }

    BSResource::ModelEntry* pEntry;
};

BSResource::ErrorCode BGSGrassManagerDemandGrassModel(const BSResource::ID& arID, ModelHandle& arHandle);
extern unsigned int CellGrassDir_uiDir;
extern "C" const char str_meshes[];

struct GrassType
{
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

    GrassType() {}

    BSInstanceTriShape* pShape;   // 0x0
    ModelHandle hModel;        // 0x8
};

struct GrassTypeEntry
{
    unsigned __int64 uiKey;    // 0x0
    GrassType* pValue;         // 0x8
    GrassTypeEntry* pNext;     // 0x10
};


struct GrassTypeTable;
bool BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(GrassTypeTable* apTable, GrassTypeEntry* apEntries, unsigned int auiHash, const unsigned __int64& arKey, GrassType* const& arValue, NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_GrassType(GrassTypeTable* apTable);

struct GrassTypeTable
{
    unsigned int unk00;        // 0x0
    unsigned int uiCapacity;   // 0x4
    unsigned int uiFree;       // 0x8
    unsigned int uiGood;       // 0xc
    GrassTypeEntry* pSentinel;   // 0x10
    uint64_t unk18;            // 0x18
    GrassTypeEntry* pTable;    // 0x20

    static unsigned int CalculateHash(const unsigned __int64& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
    bool GetAt(const unsigned __int64& arKey, GrassType*& arValue)
    {
        unsigned int uiHash = CalculateHash(arKey);
        GrassTypeEntry* pEntry = 0;
        if (pTable)
        {
            GrassTypeEntry* pIter = &pTable[uiHash & (uiCapacity - 1)];
            if (pIter && pIter->pNext != pEntry)
            {
                do
                {
                    if (pIter->uiKey == arKey)
                    {
                        pEntry = pIter;
                        break;
                    }
                    pIter = pIter->pNext;
                } while (pIter && pIter != pSentinel);
            }
        }
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->pValue;
        return bFound;
    }
    // Q14: the map insert is inline in the game; forced so the large caller inlines it and keeps SetAt as a call
    __forceinline void Insert(const unsigned __int64& auiKey, GrassType* const& arValue)
    {
        unsigned int uiHash = CalculateHash(auiKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(this, pTable, uiHash, auiKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_GrassType(this);
    }
};

GrassTypeEntry* BSTScatterTableKernel_GetNewEntry_GrassType(GrassTypeTable* apTable, GrassTypeEntry* apEntries);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* apDest, size_t auiDestSize, const void* apSrc, size_t auiCount);

// @f4-second-body 0x140194400
bool BSTScatterTableKernel_SetAt_uint64_GrassType_NoOpPreviousValueFunctor(GrassTypeTable* apTable, GrassTypeEntry* apEntries, unsigned int auiHash, const unsigned __int64& arKey, GrassType* const& arValue, NoOpPreviousValueFunctor& arFunctor)
{
    if (apEntries)
    {

        GrassTypeEntry* pEntry = &apEntries[auiHash & (apTable->uiCapacity - 1)];
        if (!pEntry->pNext)
        {
            pEntry->uiKey = arKey;
            pEntry->pNext = apTable->pSentinel;
            pEntry->pValue = arValue;
            --apTable->uiFree;
            return true;
        }

        GrassTypeEntry* pIter = pEntry;
        do
        {
            if (pIter->uiKey == arKey)
            {
                pIter->pValue = arValue;
                return true;
            }
            pIter = pIter->pNext;
        } while (pIter != apTable->pSentinel);

        GrassTypeEntry* pFree = BSTScatterTableKernel_GetNewEntry_GrassType(apTable, apEntries);
        if (!pFree)
            return false;

        GrassTypeEntry* pHome = &apEntries[GrassTypeTable::CalculateHash(pEntry->uiKey) & (apTable->uiCapacity - 1)];
        if (pHome == pEntry)
        {
            pFree->uiKey = arKey;
            pFree->pNext = pEntry->pNext;
            pFree->pValue = arValue;
            pEntry->pNext = pFree;
        }
        else
        {
            GrassTypeEntry* pPrev = pHome;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(GrassTypeEntry), pEntry, sizeof(GrassTypeEntry));
            pPrev->pNext = pFree;
            pEntry->uiKey = arKey;
            pEntry->pNext = apTable->pSentinel;
            pEntry->pValue = arValue;
        }
        return true;
    }
    return false;
}


void BSTArray_Add_BSInstanceTriShape(BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>* apArray, BSInstanceTriShape* apShape);


union GrassTypeKey
{
    struct
    {
        unsigned int uiGrassID;   // 0x0
        unsigned short usX;    // 0x4
        unsigned short usY;    // 0x6
    };
    unsigned __int64 uiKey;
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>
{
private:
    BSInstanceTriShape* LoadGrassType(GrassParam* apParam, int aiGrassX, int aiGrassY, unsigned __int64& auiKey, BSFixedString& aGrassName);

    bool bSavingData;          // 0x1
    BSTHashMap<GrassTypeTable> GrassTypeMap;   // 0x8
    BSNonReentrantSpinLock GrassTypeMapLock;   // 0x38
    BSNonReentrantSpinLock AttachQueueLock;    // 0x3c
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;   // 0x40
    float fGrassRadius;        // 0x58
    NiPointer<NiNode> spGrassNode;   // 0x60
    int iGrassEvalRadius;      // 0x68
    int iGrassEvalSquared;     // 0x6c
    unsigned int uiEvalChunkRadius;   // 0x70
    unsigned short* pInstanceData;   // 0x78
    bool bEnabled;             // 0x80
};

// src: PC_PDB_2019 0x140192910
BSInstanceTriShape* BGSGrassManager::LoadGrassType(GrassParam* apParam, int aiGrassX, int aiGrassY, unsigned __int64& auiKey, BSFixedString& aGrassName)
{
    ScrapMemoryContext ctx(0x20);
    BSAutoLock<BSNonReentrantSpinLock> kLock(GrassTypeMapLock);

    GrassTypeKey key;
    key.uiGrassID = apParam->iGrassID;
    key.usX = static_cast<unsigned short>(aiGrassX);
    key.usY = static_cast<unsigned short>(aiGrassY);
    unsigned __int64 cellGrassID = key.uiKey;
    auiKey = cellGrassID;

    struct NameCtx { char acBuffer[260]; const char* pName; } nameCtx;
    nameCtx.pName = BSResource::PrepareName(nameCtx.acBuffer, 260, apParam->pcGeomFilename, str_meshes);
    BSFixedString grassName(nameCtx.pName);
    aGrassName = grassName;

    GrassType* ptype;
    if (!GrassTypeMap.kTable.GetAt(cellGrassID, ptype))
    {
        ptype = new GrassType;
        ptype->pShape = 0;
        GrassTypeMap.kTable.Insert(key.uiKey, ptype);
    }

    if (!ptype->hModel.QLoaded() && !ptype->hModel.QFailed())
    {
        NiPointer<BSTriShape> spShape;
        ModelHandle hmodel;
        BSResource::ID grassID(nameCtx.pName);
        if (BGSGrassManagerDemandGrassModel(BSResource::ID(grassID, CellGrassDir_uiDir), hmodel) == BSResource::EC_NONE)
        {
            BSResource::ModelEntry* pEntry = hmodel.pEntry;
            NiNode* pNode = pEntry->spData;
            if (pNode)
            {
                unsigned int uiState = ModelHandle::IsLoaded(pEntry) ? hmodel.pEntry->uiPostProcessState : 0;
                bool bCreate;
                for (;;)
                {
                    if (uiState == 0)
                    {
                        if (!ModelHandle::IsLoaded(pEntry) || (uiState = _InterlockedCompareExchange(reinterpret_cast<long*>(&hmodel.pEntry->uiPostProcessState), 1, 0)) == 0)
                        {
                            bCreate = true;
                            break;
                        }
                    }
                    else if (uiState == 2)
                    {
                        bCreate = false;
                        break;
                    }
                }
                if (bCreate)
                {
                    BSTriShape* pSource = static_cast<BSTriShape*>(pNode->GetAt(0));
                    BSShaderProperty* pSourceShader = pSource->spShaderProperty;
                    NiObject* pEffect = pSource->spEffectState;
                    BSMultiStreamInstanceTriShape* pInstance = new BSMultiStreamInstanceTriShape(pSource, 0);
                    spShape = pInstance;
                    static_cast<BSMultiStreamInstanceTriShape*>(static_cast<BSTriShape*>(spShape))->fGrassRadius = fGrassRadius;
                    BSGrassShaderProperty* pShader = new BSGrassShaderProperty;
                    NiObjectNET_SetName(pShader, pSourceShader->m_kName);
                    pShader->pMaterial->SetTexture(pSourceShader->pMaterial->spTexture);
                    pShader->SetClampMode(pSourceShader->pMaterial->uiClampMode);
                    pShader->SetMaterial(pSourceShader->pMaterial, false);
                    pShader->uiFlags = pSourceShader->uiFlags;
                    *pShader->pFadeColor = *pSourceShader->pFadeColor;
                    pShader->fEmitColorScale = pSourceShader->fEmitColorScale;
                    spShape->AttachProperty(pShader);
                    spShape->SetEffectState(pEffect);
                    pNode->SetAt(0, spShape);
                    if (ModelHandle::IsLoaded(pEntry))
                        _InterlockedCompareExchange(reinterpret_cast<long*>(&hmodel.pEntry->uiPostProcessState), 2, 1);
                    ptype->hModel.Move(hmodel);
                }
                else
                {
                    spShape = static_cast<BSTriShape*>(pNode->GetAt(0));
                    ptype->hModel.Move(hmodel);
                }
                if (spShape)
                {
                    NiCloningProcess kclone;
                    ptype->pShape = static_cast<BSInstanceTriShape*>(spShape->CreateClone(kclone));
                    BSShaderProperty* pShader = ptype->pShape->spShaderProperty;
                    pShader->SetMaterial(spShape->spShaderProperty->pMaterial, true);
                    pShader->fWavePeriod = apParam->fWavePeriod;
                    pShader->SetFlag(0x2a, apParam->bVertexLighting);
                    pShader->SetFlag(0x2b, apParam->bUniformScaing);
                    pShader->SetFlag(0x2c, apParam->bFitToSlope);
                    ptype->pShape->m_kLocal.m_Translate = NiPoint3(static_cast<float>(aiGrassX * 0xc000), static_cast<float>(aiGrassY * 0xc000), 0.0f);
                    ptype->pShape->UpdateWorldData(0);
                    ptype->pShape->UpdateWorldData(0);
                    BSAutoLock<BSNonReentrantSpinLock> kQueueLock(AttachQueueLock);
                    BSTArray_Add_BSInstanceTriShape(&AttachQueue, ptype->pShape);
                }
            }
        }
    }
    return ptype->pShape;
}
