#include "NiBound.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include "types/BSCompoundFrustum.h"

class NiRTTI;
class NiLight;
template <class T> class NiPointer
{
  public:
    T *m_pObject;
};
class BSPortalGraphEntry;
class BSCullingProcess
{
  public:
    struct Methods
    {
        void *previous[31];
        bool (*TestBaseVisibility)(BSCullingProcess *, const NiBound &);
    } *methods;
    char cullingState[0x150 - 8];
    BSPortalGraphEntry *pPortalGraphEntry;
};
class BSLight : public NiRefObject
{
  public:
    virtual void SetLight(NiLight *);
    virtual bool GetIsShadowLight() const;
    char lightData[8];
    unsigned usFrustumCull;
    char settings[0xb8 - 0x1c];
    NiPointer<NiLight> spLight;
    char shadowData[0x140 - 0xc0];
    BSCullingProcess *pCullingProcess;
    char portalData[0x173 - 0x148];
    bool bPortalStrict;
    float CalculateLuminanceToBound(const NiBound *) const;
};
template <class T> struct LightIterator
{
    T *current;
    LightIterator(T *first) : current(first)
    {
    }
    T &operator*() const
    {
        return *current;
    }
    LightIterator &operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const LightIterator &other) const
    {
        return current != other.current;
    }
};
template <class T> static inline LightIterator<T> begin(const BSTArray<T, BSTArrayHeapAllocator> &list)
{
    return list.size == 0 ? 0 : static_cast<T *>(list.data);
}
template <class T> static inline LightIterator<T> end(const BSTArray<T, BSTArrayHeapAllocator> &list)
{
    return list.size == 0 ? 0 : static_cast<T *>(list.data) + list.size;
}
class NiNode : public NiRefObject
{
  public:
    virtual const NiRTTI *GetRTTI() const;
    char objectState[0x28 - 0x10];
    NiNode *m_pkParent;
    char transforms[0xb0 - 0x30];
    NiBound m_kWorldBound;
    char properties[0x108 - 0xc0];
    uint64_t m_uFlags;
    char children[0x140 - 0x110];
};
class BSMultiBoundRoom : public NiNode
{
  public:
    char roomData[0x198 - 0x140];
    BSTArray<BSLight *, BSTArrayHeapAllocator> kLights;
};
class BSPortalSharedNode : public NiNode
{
  public:
    BSTArray<BSLight *, BSTArrayHeapAllocator> kLights;
};
class BSFadeNode : public NiNode
{
};
extern const NiRTTI BSMultiBoundRoom_ms_RTTI, BSPortalSharedNode_ms_RTTI;
class ScrapHeap
{
  public:
    void *Allocate(uint64_t size, uint64_t alignment);
    void Deallocate(void *memory);
};
// Light visibility uses the supplied bound and radius scale.
extern bool BSLight_BoundWithinLightRadius(const BSLight *, const NiBound &, NiLight *, float);
// The portal graph maps each room or portal to its visibility frustum.
extern BSCompoundFrustum *BSPortalGraphEntry_GetVisibilityFromMap(const BSPortalGraphEntry *, const void *);

extern int CompareLightLum(const void *, const void *);
class ShadowSceneNode : public NiNode
{
  public:
    struct LightListEntry
    {
        BSLight *light;
        float luminance;
    };
    bool bFrustumAddedToVis;
    float fStoredFarClip;
    unsigned uiVisibleNonShadowLights;
    unsigned uiVisibleShadowLights;
    unsigned uiVisibleAmbientLights;
    BSTArray<NiPointer<BSLight>, BSTArrayHeapAllocator> lLightList;

  protected:
    template <int Lock> static bool UpdateQueuedObjectLightingListT(BSFadeNode *, LightListEntry *);
    template <int Lock>
    static bool UpdateQueuedObjectLightingT(BSFadeNode *, const ShadowSceneNode *, const BSMultiBoundRoom *,
                                            const BSPortalSharedNode *);

  public:
    static bool UpdateQueuedObjectLightingStart(BSFadeNode *, const ShadowSceneNode *, bool, bool, bool, bool);
};

template <class Space>
static __forceinline bool AffectsSpace(BSLight *light, const Space *space, BSFadeNode *node, const NiBound &bound,
                                       bool activeOnly)
{
    if (!light || (activeOnly && light->usFrustumCull == 0xff))
        return false;
    BSPortalGraphEntry *graph =
        light->bPortalStrict && light->pCullingProcess ? light->pCullingProcess->pPortalGraphEntry : 0;
    bool visible = (node->m_uFlags >> 11) & 1;
    if (!visible)
    {
        if (light->pCullingProcess)
            visible = light->pCullingProcess->methods->TestBaseVisibility(light->pCullingProcess, bound);
        else
            visible = BSLight_BoundWithinLightRadius(light, bound, light->spLight.m_pObject, 1.0f);
    }
    return !light->GetIsShadowLight() && visible && (!graph || BSPortalGraphEntry_GetVisibilityFromMap(graph, space));
}
// src: PC_PDB_2019 0x142810dd0
bool ShadowSceneNode::UpdateQueuedObjectLightingStart(BSFadeNode *apFadeNode, const ShadowSceneNode *apSceneNode,
                                                      bool __formal, bool abActiveLightsOnly,
                                                      bool abSingleLightList, bool abLockLightAdd)
{
    NiNode *parent = apFadeNode->m_pkParent;
    BSMultiBoundRoom *room = 0;
    BSPortalSharedNode *portal = 0;
    if (parent)
    {
        if (parent->GetRTTI() == &BSMultiBoundRoom_ms_RTTI)
            room = static_cast<BSMultiBoundRoom *>(parent);
        else if (parent->GetRTTI() == &BSPortalSharedNode_ms_RTTI)
            portal = static_cast<BSPortalSharedNode *>(parent);
    }
    if (abSingleLightList)
    {
        ScrapHeap *heap = MemoryManager::Instance().GetThreadScrapHeap();
        LightListEntry *entries;
        int count = 0;
        const NiBound &bound = apFadeNode->m_kWorldBound;
        if (room)
        {
            entries = static_cast<LightListEntry *>(
                heap->Allocate((room->kLights.size + 1) * sizeof(LightListEntry), 8));
            for (BSLight *light : room->kLights)
            {
                if (AffectsSpace(light, room, apFadeNode, bound, abActiveLightsOnly))
                {
                    entries[count].light = light;
                    entries[count].luminance = light->CalculateLuminanceToBound(&apFadeNode->m_kWorldBound);
                    ++count;
                }
            }
        }
        else if (portal)
        {
            entries = static_cast<LightListEntry *>(
                heap->Allocate((portal->kLights.size + 1) * sizeof(LightListEntry), 8));
            for (BSLight *light : portal->kLights)
            {
                if (AffectsSpace(light, portal, apFadeNode, bound, abActiveLightsOnly))
                {
                    entries[count].light = light;
                    entries[count].luminance = light->CalculateLuminanceToBound(&apFadeNode->m_kWorldBound);
                    ++count;
                }
            }
        }
        else
        {
            entries = static_cast<LightListEntry *>(
                heap->Allocate((apSceneNode->lLightList.size + 1) * sizeof(LightListEntry), 8));
            for (const NiPointer<BSLight> &ptr : apSceneNode->lLightList)
            {
                BSLight *light = ptr.m_pObject;
                if (!light)
                    continue;
                light->IncRefCount();
                if ((!abActiveLightsOnly || light->usFrustumCull != 0xff) &&
                    BSLight_BoundWithinLightRadius(light, bound, light->spLight.m_pObject, 1.0f) && !light->GetIsShadowLight())
                {
                    entries[count].light = light;
                    entries[count].luminance = light->CalculateLuminanceToBound(&bound);
                    ++count;
                }
                light->DecRefCount();
            }
        }
        if (count > 0)
            qsort(entries, count, sizeof(LightListEntry), CompareLightLum);
        entries[count].light = 0;
        if (abLockLightAdd)
            UpdateQueuedObjectLightingListT<1>(apFadeNode, entries);
        else
            UpdateQueuedObjectLightingListT<0>(apFadeNode, entries);
        heap->Deallocate(entries);
    }
    else if (abLockLightAdd)
        UpdateQueuedObjectLightingT<1>(apFadeNode, apSceneNode, room, portal);
    else
        UpdateQueuedObjectLightingT<0>(apFadeNode, apSceneNode, room, portal);
    return true;
}
