#include "f4_common.h"
#include "NiObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <new>
#include "types/NiNode.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/TESModel.h"
#include "types/BGSModelMaterialSwap.h"






namespace BSResource
{
struct ModelEntry
{
    void* pNextInBucket;
    unsigned int uiCtrl;
    unsigned int uiFlags;
    const char* pName;
    void* pNextInQueue;
    NiPointer<NiNode> spData;
};

struct ModelEntryQueue
{
    ModelEntry* pHead;
    ModelEntry* pTail;
    unsigned int uiCount;
};
}

struct ModelHandle
{
    ModelHandle() : pEntry(nullptr) {}
    ModelHandle(ModelHandle& arRhs) : pEntry(arRhs.release()) {}
    BSResource::ModelEntry* release()
    {
        BSResource::ModelEntry* pTaken = pEntry;
        pEntry = nullptr;
        return pTaken;
    }
    BSResource::ModelEntry* pEntry;
};

struct HandleList
{
    explicit HandleList(ModelHandle& arHandle) : hItem(arHandle), pNext(nullptr) {}
    ModelHandle hItem;
    HandleList* pNext;
};

struct HandleListHead
{
    HandleList* pHead;
};

struct LOADED_REF_DATA
{
    HandleListHead HandleList;
};

namespace BSResource
{
void BSResource_EntryQueue_Push_NiNode(ModelEntryQueue* apQueue, ModelEntry* apEntry);

template <unsigned int BUCKETS>
struct ModelEntryBucketQueue
{
    void Push(ModelEntry* apEntry)
    {
        size_t uiSlot = uiStep + (BUCKETS - 1U);
        BSResource_EntryQueue_Push_NiNode(&Buckets[uiSlot & (BUCKETS - 1U)], apEntry);
    }

    ModelEntryQueue Buckets[BUCKETS];
    volatile unsigned int uiStep;
};
}

struct ModelDBState
{
    unsigned char Entries[0x88700];
    BSResource::ModelEntryBucketQueue<512> ReleaseQueue;
};

struct CloneScatterTable
{
    unsigned int uiPad;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pSentinel;
    void* pAllocator;
    void* pTable;
};

struct NiCloningProcess
{
    void* pVTable;
    CloneScatterTable CloneMap;
    void* pAllocator;
    CloneScatterTable ProcessMap;
    unsigned int eCopyType;
    char cAppendChar;
    NiPoint3 kScale;
};

namespace BGSMod
{
namespace Attachment
{

class LoadData
{
public:
    void* pArgs;
    NiPointer<NiNode> NodeStack[100];
    struct ModelSource
    {
        HandleListHead* pHandleList;
        TESObjectREFR* pReference;
        TESObjectREFR* GetReference() const { return pReference; }
        HandleListHead* GetList() const { return pHandleList; }
    } source;
    void* pExtra;
    unsigned int uiNodeCount;
    unsigned int uiFlags;
};

class Mod : public TESForm, public TESFullName, public TESDescription, public BGSModelMaterialSwap
{
public:
    NiNode* Demand3D(class LoadData& arData, bool abHighResLODModel, bool abFirstPerson) const;
};

}
}

extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern unsigned int NiObjectNET_ms_eCopyType;
extern char NiObjectNET_ms_cAppendCharacter;
extern ModelDBState* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitFence);

bool TESModelDB_ExistsIn(const char* apPath);
bool BGSMod_Attachment_Mod_GetHighResLODModel(const BGSMod::Attachment::Mod* apMod, char* apBuffer, unsigned int auiSize);
bool BGSMod_Attachment_Mod_GetFirstPersonModel(const BGSMod::Attachment::Mod* apMod, char* apBuffer, unsigned int auiSize);
int BSModelDB_Demand_BSResource(const char* apPath, ModelHandle* apHandle, void* apArgs);
float TESObjectREFR_GetScale(const TESObjectREFR* apReference);
NiObject* NiObject_Clone_NiCloningProcess(NiObject* apObject, NiCloningProcess* apProcess);
void BSTScatterTableBase_dtor_NiObject_bool_256(CloneScatterTable* apTable);
void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(CloneScatterTable* apTable);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::ModelEntry* apEntry);

// src: PC_PDB_2019 0x1402f2f80
NiNode* BGSMod::Attachment::Mod::Demand3D(class LoadData& arData, bool abHighResLODModel, bool abFirstPerson) const
{
    NiPointer<NiNode> spResult;

    if (cModel.QLength() != 0)
    {
            auto* source = &arData.source;
        char highResLODBuffer[0x104];
        const char* pModel = this->GetModel();

        if (abHighResLODModel &&
            (abFirstPerson && BGSMod_Attachment_Mod_GetFirstPersonModel(this, highResLODBuffer, 0x104) && TESModelDB_ExistsIn(highResLODBuffer) ||
             BGSMod_Attachment_Mod_GetHighResLODModel(this, highResLODBuffer, 0x104) && TESModelDB_ExistsIn(highResLODBuffer)))
        {
            pModel = highResLODBuffer;
        }

        ModelHandle hres;

        if (BSModelDB_Demand_BSResource(pModel, &hres, arData.pArgs) == 0)
        {
            spResult = hres.pEntry->spData;

            float fScale = 1.0f;
            if (arData.source.pReference != nullptr)
            {
                fScale = TESObjectREFR_GetScale(arData.source.pReference);

                HandleListHead* pHandleList = arData.source.pHandleList;
                if (pHandleList == nullptr && source->pReference != nullptr)
                    pHandleList = &source->pReference->pLoadedData->HandleList;

                if (pHandleList != nullptr)
                {
                    HandleList* pHead = pHandleList->pHead;
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* pMemory = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(sizeof(HandleList), 0, false);
                    HandleList* pNode = pMemory ? new (pMemory) HandleList(hres) : nullptr;

                    if (pHead != nullptr)
                    {
                        HandleList* pNext = pHead->pNext;
                        pHead->pNext = pNode;
                        pNode->pNext = pNext;
                    }
                    else
                    {
                        pHead = pNode;
                    }
                    pHandleList->pHead = pHead;
                }
            }

            NiCloningProcess cloneData;
            cloneData.CloneMap.pSentinel = &BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
            cloneData.kScale.z = fScale;
            cloneData.kScale.y = fScale;
            cloneData.kScale.x = fScale;
            cloneData.ProcessMap.pSentinel = &BSTScatterTableKernel_deadbeef_NiObject_bool_256;
            cloneData.CloneMap.uiSize = 0;
            cloneData.CloneMap.uiFree = 0;
            cloneData.eCopyType = NiObjectNET_ms_eCopyType;
            cloneData.CloneMap.uiLastFree = 0;
            cloneData.CloneMap.pTable = nullptr;
            cloneData.ProcessMap.uiSize = 0;
            cloneData.ProcessMap.uiFree = 0;
            cloneData.ProcessMap.uiLastFree = 0;
            cloneData.cAppendChar = NiObjectNET_ms_cAppendCharacter;
            cloneData.ProcessMap.pTable = nullptr;

            spResult = static_cast<NiNode*>(NiObject_Clone_NiCloningProcess(spResult, &cloneData));

            BSTScatterTableBase_dtor_NiObject_bool_256(&cloneData.ProcessMap);
            BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&cloneData.CloneMap);
        }

        arData.NodeStack[arData.uiNodeCount++] = spResult;

        if (hres.pEntry != nullptr)
        {
            ModelDBState* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            BSResource::ModelEntry* pEntry = hres.pEntry;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
                pDB->ReleaseQueue.Push(pEntry);
        }
    }

    return spResult;
}
