// Functions of bsshader/ShadowSceneNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1428108a0  bsshader/ShadowSceneNode.cpp:1039
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_1428108a0
{
    explicit ScopedMemoryContext_1428108a0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_1428108a0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class NiAVObject
{
public:
    virtual void v0();
    char pad08[0x140 - 0x08];
};

class NiNode : public NiAVObject
{
};

class BSShaderPropertyLightData
{
public:
    void RemoveFromLights(class BSFadeNode* apFadeNode) throw();
    char pad[0x28];
};

class BSFadeNode : public NiNode
{
public:
    BSShaderPropertyLightData kLightData;   // 0x140
};

class BSGeometry
{
public:
    unsigned int UpdateShaderProperty() throw();
};

class BSPortalGraph
{
public:
    void DetachAlwaysRenderChild(NiAVObject* apObject) throw();
    void DetachQAlwaysRenderChild(NiAVObject* apObject) throw();
};

class ShadowSceneNode : public NiNode
{
public:
    char pad148[0x238 - 0x140];
    BSPortalGraph* pBSPortalGraph;          // 0x238

    void RemoveObject(BSFadeNode* apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach);
};

// src: PC_PDB_2019 0x1428108a0
void ShadowSceneNode::RemoveObject(BSFadeNode* apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach)
{
    if (apObject)
    {
        ScopedMemoryContext_1428108a0 scope(0x1e);
        ((BSGeometry*)apObject)->UpdateShaderProperty();
        if (abAlwaysRenderChild && pBSPortalGraph)
        {
            if (abQueueAlwaysRenderDetach)
                pBSPortalGraph->DetachAlwaysRenderChild(apObject);
            else
                pBSPortalGraph->DetachQAlwaysRenderChild(apObject);
        }
        BSShaderPropertyLightData* lightData = &apObject->kLightData;
        if (lightData)
            lightData->RemoveFromLights(apObject);
    }
}
