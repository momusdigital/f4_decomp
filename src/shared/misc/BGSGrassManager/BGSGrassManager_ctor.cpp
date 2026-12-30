#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSNonReentrantSpinLock.h"
#include "NiRefObject.h"
#include "Setting.h"

enum MEM_CONTEXT { MC_LOD_LAND = 0x20 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine) { Enter(memContext, overridable, apFile, aiLine); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int) { iOldMemContext = (MEM_CONTEXT)etMemContextS; etMemContextS = (uint32_t)memContext; }
    void Leave() { etMemContextS = (uint32_t)iOldMemContext; }
    ~AutoMemContext() { Leave(); }
    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x14018faf0


inline void* operator new[](size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }

class GrassType;
extern char BSTScatterTableKernel_deadbeef_GrassType[];          // the scatter table's end-of-chain sentinel
class BSInstanceTriShape;

// Gamebryo scene graph node; only the members this constructor uses.  src: PC_PDB_2019 (NiNode::NiNode bound)
class NiNode : public NiRefObject
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 16, true); }
    NiNode(unsigned int uiChildCount);
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    // slot 65 (+0x208)  src: PC_PDB_2019 (NiNode::SetAt slot; parameter type as written here is unproven)
    virtual void SetAt(unsigned int uiIndex, NiNode* pChild);

    char cUnknown10[0xBC - 0x10]; // not modelled
    float fUnknownBC;
    char cUnknownC0[0x108 - 0xC0]; // not modelled
    uint64_t uiUnknown108;
    char cUnknown110[0x140 - 0x110]; // not modelled
};

// Gamebryo intrusive smart pointer.  src: reasoned
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

namespace BSResource {
    struct FileID {
        FileID(const char* pPath);
        unsigned uiFile;
        unsigned uiExt;
    };
    struct ID : FileID {
        ID(const char* pPath);
        unsigned uiDir;
    };
    namespace SDirectory2 {
        void ReplicateDirTo(const ID& kSource, const ID& kDest, bool bRecurse, unsigned int uiExt);
    }
}

class BSGrassShaderProperty
{
public:
    static void SetFadeParameters(float fNearStart, float fNearEnd, float fFarStart, float fFarEnd);
};

// Grass type map: a scatter table of 64-bit keys.  src: PC_PDB_2019 layout (size 48, members at their offsets)
struct GrassTypeMapEntry
{
    uint64_t uiKey;
    GrassType* pValue;
    GrassTypeMapEntry* pNext;
};

class GrassTypeMapTable
{
public:
    char cUnknown00[0x0C]; // not modelled
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    GrassTypeMapEntry* pTerminator;
    void* pUnknown20;
    GrassTypeMapEntry* pTable;
};

extern unsigned char bDrawShaderGrass_uValue_str;   // bDrawShaderGrass
extern const float real_3f000000;     // 0.5f
extern const float real_40000000;     // 2.0f
extern float fGrassMinStartFadeDistance_uValue_str;           // fGrassStartFadeDistance
extern float fGrassStartFadeDistance_uValue_str;           // fGrassMinStartFadeDistance
extern int iGrassCellRadiusINI_uValue_str;             // iGrassCellRadius (ini)
extern int BGSGrassManager_iGrassCellRadius;             // iGrassCellRadius
extern int TESObjectLAND_iGrassEvalSize;             // iGrassEvalSize
extern NiNode* BSShaderManager_St;         // shadow scene node
extern float fGrassFadeRange_uValue_str;           // fGrassFadeRange
extern unsigned int uGridsToLoad_uValue_str;    // uGridsToLoad
extern int iMinGrassSize_uValue_str;             // iMinGrassSize
extern unsigned char bAllowCreateGrass_uValue_str;   // bAllowCreateGrass
extern unsigned int NUM_FLOATS_PER_INSTANCE;    // NUM_FLOATS_PER_INSTANCE
extern bool bGenerateGrassDataFiles_uValue_str;            // bGenerateGrassDataFiles
extern BSResource::ID CellGrassDir;  // CellGrassDir

class BGSGrassManager;
extern BGSGrassManager* BSTSingletonSDMBase_pinstanceS_BGSGrassManager; // the singleton instance

class BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
class BSTSingletonSDMBase
{
};

// Registers the one instance of T.  src: PC_PDB_2019 (BGSGrassManager's base class)
template <class T, class Op>
class BSTSingletonSDM : public BSTSingletonSDMBase<T>, public Op
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BGSGrassManager = static_cast<T*>(this); }
};

struct AttachQueueData
{
    BSTArrayHeapAllocator Allocator;
    BSTArrayBase Base;
};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSGrassManager();

    bool bSavingData;
    GrassTypeMapTable GrassTypeMap;
    BSNonReentrantSpinLock GrassTypeMapLock;
    BSNonReentrantSpinLock AttachQueueLock;
    AttachQueueData AttachQueue;
    float fGrassRadius;
    NiPointer<NiNode> spGrassNode;
    int iGrassEvalRadius;
    int iGrassEvalSquared;
    unsigned int uiEvalChunkRadius;
    unsigned short* pInstanceData;
    bool bEnabled;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& kAllocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* pArray);              // BSTArrayBase::BSTArrayBase

// src: PC_PDB_2019 0x14018faf0
BGSGrassManager::BGSGrassManager()
{
    unsigned int uiCapacity = 1;
    for (unsigned int i = 31; uiCapacity < 64 && i--;)
        uiCapacity *= 2;
    GrassTypeMap.uiSize = uiCapacity;
    GrassTypeMap.uiFree = uiCapacity;
    GrassTypeMap.pTerminator = reinterpret_cast<GrassTypeMapEntry*>(BSTScatterTableKernel_deadbeef_GrassType);
    GrassTypeMap.uiLastFree = uiCapacity;
    GrassTypeMapEntry* pEntry = static_cast<GrassTypeMapEntry*>(MemoryManager::Instance().Allocate(uiCapacity * sizeof(GrassTypeMapEntry), 0, false));
    GrassTypeMap.pTable = pEntry;
    if (pEntry) {
        for (unsigned int i = GrassTypeMap.uiSize; i != 0; --i, ++pEntry)
            pEntry->pNext = 0;
    }
    GrassTypeMapLock.uiLock = 0;
    AttachQueueLock.uiLock = 0;
    AttachQueueData* pQueue = &AttachQueue; // Q14: the attach queue, kept for the bytes (the PDB lists no such local); 853 B with it, 853 B without but the two queue base address computations differ
    BSTArrayHeapAllocator_ctor(pQueue->Allocator);
    BSTArrayBase_ctor(&pQueue->Base);
    pQueue->Base.InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&pQueue->Allocator), 64, sizeof(NiPointer<BSInstanceTriShape>));
    spGrassNode.m_pObject = 0;

    AutoMemContext memContext(MC_LOD_LAND, true, "", 0);
    bEnabled = bDrawShaderGrass_uValue_str && fGrassStartFadeDistance_uValue_str >= real_3f000000 + fGrassMinStartFadeDistance_uValue_str;
    BGSGrassManager_iGrassCellRadius = iGrassCellRadiusINI_uValue_str;

    spGrassNode = new NiNode(64);
    NiNode* pGrassNode = spGrassNode;
    pGrassNode->uiUnknown108 |= 0x800;
    pGrassNode->fUnknownBC = 1.0f;
    BSShaderManager_St->SetAt(6, spGrassNode);

    iGrassEvalRadius = TESObjectLAND_iGrassEvalSize;
    int iEvalSize = TESObjectLAND_iGrassEvalSize;  // Q14: the eval size, kept for the bytes (the PDB lists no such local); 853 B with it, 857 B without
    iGrassEvalSquared = iEvalSize * iEvalSize;
    uiEvalChunkRadius = iEvalSize * 128;

    fGrassRadius = fGrassFadeRange_uValue_str + fGrassStartFadeDistance_uValue_str;
    if (fGrassRadius > static_cast<float>(uGridsToLoad_uValue_str << 12))
        fGrassRadius = static_cast<float>(uGridsToLoad_uValue_str << 12);
    float fFarStart = fGrassStartFadeDistance_uValue_str;
    if (fFarStart > fGrassRadius)
        fFarStart = fGrassRadius;
    BSGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, fFarStart, fGrassRadius);

    unsigned int uiGrassPerSide = static_cast<unsigned int>(static_cast<float>(uiEvalChunkRadius) * real_40000000 / static_cast<float>(iMinGrassSize_uValue_str));
    if (bAllowCreateGrass_uValue_str)
        pInstanceData = new unsigned short[NUM_FLOATS_PER_INSTANCE * uiGrassPerSide * uiGrassPerSide];
    else
        pInstanceData = 0;

    bSavingData = bGenerateGrassDataFiles_uValue_str;
    BSResource::ID kGrassDir("meshes\\landscape\\grass\\");
    BSResource::SDirectory2::ReplicateDirTo(kGrassDir, CellGrassDir, true, BSResource::FileID(".nif").uiExt);
}
