#include "f4_common.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/ImageSpaceModifierInstance.h"
#include "types/TESObjectCELL.h"
#include "types/Sky.h"
#include "types/GridCellArray.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESRegion.h"
#include "types/BSParticleSystemManager.h"

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void operator delete(void* p)
{
    MemoryManager::GetSingleton().Deallocate(p, false);
}




typedef NiPointer<ImageSpaceModifierInstance> ImageSpaceModifierInstancePtr;

// The game's BSSimpleList<T>::Remove (out-of-line copy 0x1403986c0) and destructor (0x140106170).
template <>
class BSSimpleList<ImageSpaceModifierInstancePtr>
{
public:
    ~BSSimpleList();

    bool IsEmpty() const { return !m_pkNext && !m_item; }

    void Remove(const ImageSpaceModifierInstancePtr& item, void (*pfnCallback)(BSSimpleList*, void*) = 0, void* pData = 0)
    {
        if (!item)
            return;
        if (IsEmpty())
            return;
        BSSimpleList* pCur = this;
        BSSimpleList* pPrev = this;
        while (pCur && pCur->m_item != item)
        {
            pPrev = pCur;
            pCur = pCur->m_pkNext;
        }
        if (!pCur)
            return;
        if (pCur == this)
        {
            BSSimpleList* pNext = m_pkNext;
            if (pNext)
            {
                m_pkNext = pNext->m_pkNext;
                m_item = pNext->m_item;
                pNext->m_pkNext = 0;
                if (pfnCallback)
                    pfnCallback(pNext, pData);
                else
                    delete pNext;
            }
            else
            {
                m_item = 0;
            }
        }
        else
        {
            pPrev->m_pkNext = pCur->m_pkNext;
            pCur->m_pkNext = 0;
            if (pfnCallback)
                pfnCallback(pCur, pData);
            else
                delete pCur;
        }
    }

    ImageSpaceModifierInstancePtr m_item;
    BSSimpleList* m_pkNext;
};

class TESWorldSpace;

// Layout from PC_PDB_2019, declared up to listActiveImageSpaceModifiers.
class NiDirectionalLight;
class TES
{
public:
    void* pEventSinkVtblA;              // 0x00 BSTEventSink<StreamOpenedEvent> base
    void* pEventSinkVtblB;              // 0x08 BSTEventSink<PositionPlayerEvent> base
    void* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;
    TESObjectCELL** pInteriorBuffer;
    TESObjectCELL** pExteriorBuffer;
    unsigned int iTempInteriorBufferSize;
    unsigned int iTempExteriorBufferSize;
    int iSaveGridX;
    int iSaveGridY;
    void* pfnTACCallbackFunc;
    void* pTACCallbackData;
    TESRegion* pTACRegionFilter;
    Sky* pSky;
    BSSimpleList<ImageSpaceModifierInstancePtr> listActiveImageSpaceModifiers;   // 0xA0
};

extern TES* tes_2;   // TES singleton


extern BSParticleSystemManager* BSParticleSystemManager_spInstance;   // BSParticleSystemManager singleton

class ScreenSplatter
{
public:
    static void Clear();
};

namespace NVFlex
{
    void Reset();
}

class BGSSaveLoadGlobalData
{
protected:
    static void RevertEffects();
};

// src: PC_PDB_2019 0x140ce6bf0
void BGSSaveLoadGlobalData::RevertEffects()
{
    ScreenSplatter::Clear();
    BSParticleSystemManager_spInstance->ClearAllParticles();
    NVFlex::Reset();

    BSSimpleList<ImageSpaceModifierInstancePtr>* pIter = &tes_2->listActiveImageSpaceModifiers;
    while (pIter)
    {
        ImageSpaceModifierInstance* pModifier = pIter->m_item;
        if (pModifier && !(pModifier->uiFlags & 1))
        {
            ImageSpaceModifierInstancePtr spModifier = pModifier;
            pIter->Remove(spModifier);
        }
        else
        {
            if (pModifier)
                pModifier->fStrength = 0.0f;
            pIter = pIter->m_pkNext;
        }
    }
}
