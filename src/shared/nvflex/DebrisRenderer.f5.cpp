// Functions of shared/nvflex/DebrisRenderer in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <math.h>
#include <string.h>
#include <new>
#include "NiPointer.h"
#include "shared/NiTObjectArray.h"
#include "types/NiCamera.h"
#include "shared/NiQuaternion.h"

// @f4 0x140266340  shared/nvflex/DebrisRenderer.cpp:74
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_DebrisRenderer_AddDebris {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// Adds one piece of debris to the cell's debris node: the cell's node is made (and attached under the cell's
// 3D) on first use, the debris model is cloned and placed at the given position and orientation, and the clone
// is handed to the debris node as a rigid body.

class NiCloningProcess;
class NiNode;


class NiObject : public NiRefObject
{
public:
    // Q14: the scene-graph objects' heap form, aligned blocks from the memory manager
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0x10, true); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, true); }

    NiObject* Clone(NiCloningProcess& arCloning);
};

class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pCuller(0), uiFlags(0) {}
    float fTime;
    NiCamera* pCamera;
    void* pCuller;
    unsigned int uiFlags;
};

class NiAVObject : public NiObject
{
public:
    void Update(NiUpdateData& arData);

    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    uint64_t unk118;
};


class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildren);

    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i]; }
    NiAVObject* GetAtChecked(unsigned int i) const
    {
        return i < m_kChildren.m_usSize ? GetAt(i) : 0;
    }

    NiTObjectArray<NiAVObject*> m_kChildren;
};


namespace BSResource
{
enum ErrorCode
{
    RC_OK = 0
};
}

namespace BSModelDB
{
namespace DBTraits
{
struct ArgsType
{
    ArgsType() : uiLODFadeMult(1), bFaceGenModel(true), bLoadTextures(false), bAllowPostProcess(true),
        bPostProcess(true), bAllowLODModel(false), bAddToCache(true) {}
    uint64_t uiLODFadeMult;
    bool bFaceGenModel : 1;
    bool bLoadTextures : 1;
    bool bAllowPostProcess : 1;
    bool bPostProcess : 1;
    bool bAllowLODModel : 1;
    bool bAddToCache : 1;
};
}

BSResource::ErrorCode Demand(const char* apName, NiPointer<NiNode>& arspModel, const DBTraits::ArgsType& arArgs);
}

extern const char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[];
extern const char BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned int NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;
extern bool bNVFlexDrawDebris_uValue_str;
extern bool bNVFlexInstanceDebris_uValue_str;

void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(void* apTable);
void BSTScatterTableBase_dtor_NiObject_bool_256(void* apTable);

struct NiObjectCloneMapBase
{
    NiObjectCloneMapBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256), pEntries(0) {}
    ~NiObjectCloneMapBase() { BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(this); }
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

struct NiObjectProcessMapBase
{
    NiObjectProcessMapBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(BSTScatterTableKernel_deadbeef_NiObject_bool_256), pEntries(0) {}
    ~NiObjectProcessMapBase() { BSTScatterTableBase_dtor_NiObject_bool_256(this); }
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const void* pSentinel;
    uint64_t uiAllocatorPad;
    void* pEntries;
};

struct NiObjectCloneMap
{
    uint64_t unk00;
    NiObjectCloneMapBase kTable;
};

struct NiObjectProcessMap
{
    uint64_t unk00;
    NiObjectProcessMapBase kTable;
};

class NiCloningProcess
{
public:
    // Q14: the scale is set from its last component back, which orders the stores as in the game
    NiCloningProcess() : m_eCopyType(NiObjectNET_ms_eCopyType), m_cAppendChar(NiObjectNET_ms_cAppendCharacter)
    {
        m_kScale.z = 1.0f;
        m_kScale.y = 1.0f;
        m_kScale.x = 1.0f;
    }

    NiObjectCloneMap m_kCloneMap;
    NiObjectProcessMap m_kProcessMap;
    unsigned int m_eCopyType;
    char m_cAppendChar;
    NiPoint3 m_kScale;
};

class TESObjectCELL
{
public:
    NiNode* Get3D() const;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class TaskQueueInterface
{
public:
    void QueueNodeAttach(NiAVObject* __restrict apObject, NiNode* __restrict apParent, bool abFlag1, bool abFlag2);
};

namespace BSPrecomputedVisibility
{
class MultiCellVisibilityData
{
public:
    void RegisterDynamicObject(NiAVObject* apObject);
};
}

extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;

class FlexExtAsset;

namespace NVFlex
{
class Simulation;

class DebrisNode : public NiNode
{
public:
    DebrisNode();
    void AttachRigidBody(NiAVObject* apObject);

    uint64_t unk140;
    uint64_t unk148;
};

struct DebrisTemplate
{
    char* path;
    FlexExtAsset* asset;
    float scale;
    float frequency;
    float normalVelocity;
    float randomVelocity;
    float lifetime;
};

struct NoOpPreviousValueFunctor
{
};

struct DebrisNodeEntry
{
    TESObjectCELL* key;
    NiPointer<DebrisNode> value;
    DebrisNodeEntry* pNext;
};

class DebrisNodeTable
{
public:
    // Q14: the scatter table's inline lookup, insert loop and kernel entry points
    static unsigned int Hash(TESObjectCELL* apKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, (unsigned __int64)apKey, 0);
        return uiCRC;
    }

    DebrisNodeEntry* GetEntryAt(unsigned int auiHash) const { return pEntries ? &pEntries[auiHash & (uiCapacity - 1)] : 0; }

    bool Find(TESObjectCELL* apKey, const DebrisNodeEntry*& arpFound) const
    {
        const unsigned int uiHash = Hash(apKey);
        arpFound = 0;
        const DebrisNodeEntry* pEntry = GetEntryAt(uiHash);
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key == apKey)
                {
                    arpFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
        return arpFound != 0;
    }

    __forceinline bool GetAt(TESObjectCELL* apKey, NiPointer<DebrisNode>& arValue) const
    {
        const DebrisNodeEntry* pEntry;
        const bool bFound = Find(apKey, pEntry);
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(DebrisNodeEntry* apEntries, unsigned int auiHash, TESObjectCELL* const& arKey,
        const NiPointer<DebrisNode>& arValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_DebrisNode();
    DebrisNodeEntry* GetNewEntry(DebrisNodeEntry* apIdeal);
    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2(DebrisNodeEntry* apEntries, unsigned int auiHash, DebrisNodeEntry* apSource);

    void SetAt(TESObjectCELL* const& arKey, const NiPointer<DebrisNode>& arValue)
    {
        const unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(pEntries, uiHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_DebrisNode();
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    DebrisNodeEntry* pSentinel;
    uint64_t uiAllocatorPad;
    DebrisNodeEntry* pEntries;
};

// Q14: same-unit body of the table's insert (the kernel's SetAt): it only reads the key and the value it is given
bool DebrisNodeTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer(DebrisNodeEntry* apEntries, unsigned int auiHash, TESObjectCELL* const& arKey,
    const NiPointer<DebrisNode>& arValue, NoOpPreviousValueFunctor&)
{
    if (!apEntries)
        return false;
    DebrisNodeEntry* pIdeal = &apEntries[auiHash & (uiCapacity - 1)];
    if (!pIdeal->pNext)
    {
        DebrisNodeEntry* pEnd = pSentinel;
        pIdeal->key = arKey;
        new (&pIdeal->value) NiPointer<DebrisNode>(arValue);
        pIdeal->pNext = pEnd;
        --uiFree;
        return true;
    }
    for (DebrisNodeEntry* pEntry = pIdeal; pEntry != pSentinel; pEntry = pEntry->pNext)
    {
        if (pEntry->key == arKey)
        {
            pEntry->value = arValue;
            return true;
        }
    }
    DebrisNodeEntry* pFree = GetNewEntry(pIdeal);
    if (!pFree)
        return false;
    DebrisNodeEntry* pHome = &apEntries[Hash(pIdeal->key) & (uiCapacity - 1)];
    if (pHome == pIdeal)
    {
        DebrisNodeEntry* pNext = pIdeal->pNext;
        pFree->key = arKey;
        new (&pFree->value) NiPointer<DebrisNode>(arValue);
        pFree->pNext = pNext;
        pIdeal->pNext = pFree;
    }
    else
    {
        DebrisNodeEntry* pPrev = pHome;
        while (pPrev->pNext != pIdeal)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(DebrisNodeEntry), pIdeal, sizeof(DebrisNodeEntry));
        pPrev->pNext = pFree;
        DebrisNodeEntry* pEnd = pSentinel;
        pIdeal->key = arKey;
        new (&pIdeal->value) NiPointer<DebrisNode>(arValue);
        pIdeal->pNext = pEnd;
    }
    return true;
}

// Q14: same-unit body of the table's rehash: doubles the entry block and re-inserts the used entries
void DebrisNodeTable::BSTScatterTableBase_Rehash_DebrisNode()
{
    unsigned int uiOldCapacity = uiCapacity;
    DebrisNodeEntry* pOldEntries = pEntries;
    unsigned int uiNewCapacity = uiOldCapacity ? uiOldCapacity * 2 : 8;
    DebrisNodeEntry* pNewEntries = static_cast<DebrisNodeEntry*>(
        MemoryManager::Instance().Allocate(uiNewCapacity * sizeof(DebrisNodeEntry), 0, false));
    uiCapacity = uiNewCapacity;
    uiFree = uiNewCapacity;
    pEntries = pNewEntries;
    uiGood = uiNewCapacity;
    if (pNewEntries)
    {
        for (unsigned int i = 0; i < uiNewCapacity; ++i)
            pNewEntries[i].pNext = 0;
    }
    if (pOldEntries)
    {
        for (DebrisNodeEntry* pEntry = pOldEntries; uiOldCapacity; --uiOldCapacity, ++pEntry)
        {
            if (pEntry->pNext)
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectCELL_NiPointer_DebrisRenderer_2(pEntries, Hash(pEntry->key), pEntry);
        }
        MemoryManager::Instance().Deallocate(pOldEntries, false);
    }
}

class DebrisRenderer : public NiRefObject
{
public:
    NiPointer<NiAVObject> AddDebris(TESObjectCELL* cell, const NiPoint3& position, const NiQuaternion& orientation,
        const DebrisTemplate& debris);

    uint64_t m_kName_pData;
    DebrisNodeTable m_debrisNodes;
    Simulation* m_sim;
};

// src: PC_PDB_2019 0x140266340
NiPointer<NiAVObject> DebrisRenderer::AddDebris(TESObjectCELL* cell, const NiPoint3& position,
    const NiQuaternion& orientation, const DebrisTemplate& debris)
{
    if (!bNVFlexDrawDebris_uValue_str)
        return new NiNode(0);

    NiPointer<DebrisNode> debrisNode;
    if (!m_debrisNodes.GetAt(cell, debrisNode))
    {
        debrisNode = new DebrisNode();
        m_debrisNodes.SetAt(cell, debrisNode);
        if (!bNVFlexInstanceDebris_uValue_str)
        {
            NiNode* pCellNode = cell->Get3D();
            TaskQueueInterface_pInstance->QueueNodeAttach(debrisNode, pCellNode ? static_cast<NiNode*>(pCellNode->GetAtChecked(4)) : 0, true, false);
            BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(debrisNode);
        }
    }

    NiPointer<NiNode> model;
    BSModelDB::DBTraits::ArgsType argstype;
    if (BSModelDB::Demand(debris.path, model, argstype) != BSResource::RC_OK || !model)
        return 0;

    NiCloningProcess cloneProcess;
    NiAVObject* pClone = static_cast<NiAVObject*>(model->Clone(cloneProcess));
    NiPointer<NiAVObject> spClone = pClone;
    pClone->m_kLocal.m_Translate = position;
    orientation.ToRotation(pClone->m_kLocal.m_Rotate);
    spClone->m_kLocal.m_fScale = fabsf(debris.scale);
    NiUpdateData updateData;
    spClone->Update(updateData);
    debrisNode->AttachRigidBody(spClone);
    return spClone;
}
}
}   // namespace ns_NVFlex_DebrisRenderer_AddDebris
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
