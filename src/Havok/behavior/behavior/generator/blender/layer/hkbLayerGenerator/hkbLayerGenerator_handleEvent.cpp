#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "shared/hkbEventBase.h"
#include "havok_base.h"

class hkbBehaviorGraph;
class hkbBoneWeightArray;
class hkbEventPayload;
class hkbGenerator;
class hkbNode;

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbCharacter : public hkReferencedObject
{
public:
    void* m_nearbyCharacters_m_data;
    void* unk18;
    void* m_userData;
    void* unk28;
    hkbGeneratorOutput* m_generatorOutput;
    void* m_name_m_stringAndFlag;
    hkbRagdollDriver* m_ragdollDriver_m_pntr;
    hkbRagdollInterface* m_ragdollInterface_m_pntr;
    hkbCharacterControllerDriver* m_characterControllerDriver_m_pntr;
    hkbFootIkDriver* m_footIkDriver_m_pntr;
    hkbHandIkDriver* m_handIkDriver_m_pntr;
    hkbDockingDriver* m_dockingDriver_m_pntr;
    hkReferencedObject* m_aiControlDriver_m_pntr;
    hkbCharacterSetup* m_setup_m_pntr;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
};

class hkbBehaviorGraph
{
public:
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool force);
};


class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
};

class hkbVariableBindingSet;
class hkbLayer : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet_m_pntr;
    void* m_cachedBindables_m_data;
    void* unk20;
    void* unk28;
    hkbGenerator* m_generator;         // 0x30
    float m_weight;                    // 0x38
    hkbBoneWeightArray* m_boneWeights; // 0x40
    float m_fadeInDuration;            // 0x48
    float m_fadeOutDuration;           // 0x4c
    int m_onEventId;                   // 0x50
    int m_offEventId;                  // 0x54
    hkBool m_onByDefault;              // 0x58
    hkBool m_useMotion;                // 0x59
    hkBool m_forceFullFadeDurations;   // 0x5a
};

class hkbNodeInfo;
class hkbNode : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet_m_pntr;
    void* m_cachedBindables_m_data;
    void* unk20;
    void* unk28;
    void* m_userData;
    void* m_name_m_stringAndFlag;
    void* unk40;
    hkbNodeInfo* m_nodeInfo;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
};

class hkbGenerator : public hkbNode
{
public:
};

class hkbLayerGenerator : public hkbGenerator
{
public:
    enum LayerFlagBits
    {
        FLAG_SYNC = 1
    };

    enum FadingState
    {
        FADING_STATE_NONE = 0,
        FADING_STATE_IN = 1,
        FADING_STATE_OUT = 2
    };

    struct LayerInternalState
    {
        float m_weight;                        // 0x0
        float m_timeElapsed;                   // 0x4
        float m_onFraction;                    // 0x8
        hkEnum<FadingState, hkUint8> m_fadingState;   // 0xc
        hkBool m_useMotion;                    // 0xd
        hkBool m_syncNextFrame;                // 0xe
        hkBool m_isActive;                     // 0xf
    };

    hkArray<hkbLayer*, hkContainerHeapAllocator> m_layers;                         // 0x88
    short m_indexOfSyncMasterChild;                                                // 0x98
    hkFlags<LayerFlagBits, unsigned short> m_flags;                                // 0x9a
    int m_numActiveLayers;                                                         // 0x9c
    hkArray<LayerInternalState, hkContainerHeapAllocator> m_layerInternalStates;   // 0xa0
    hkBool m_initSync;                                                             // 0xb0

    virtual void handleEvent(const hkbContext& context, hkbEvent e);
};

// src: PC_PDB_2019 0x141eeabd0
void hkbLayerGenerator::handleEvent(const hkbContext& context, hkbEvent e)
{
    m_numActiveLayers = 0;
    bool activeNodesChanged = false;

    const int numLayers = m_layers.getSize();
    for (int i = 0; i < numLayers; i++) {
        hkbLayer* layer = m_layers[i];
        LayerInternalState& state = m_layerInternalStates[i];
        bool wasActive = state.m_isActive;

        if (state.m_weight > 0.0f) {
            if (layer->m_offEventId == e.m_id) {
                if (layer->m_fadeOutDuration > 0.0f) {
                    if (layer->m_fadeInDuration > 0.0f) {
                        if (layer->m_forceFullFadeDurations) {
                            if (state.m_fadingState != FADING_STATE_OUT) {
                                // Q14: indexing m_layerInternalStates[i] for the fade-timer resets keeps 0 in ebp and e/context in r14/r15
                                m_layerInternalStates[i].m_timeElapsed = 0.0f;
                            }
                        } else if (state.m_fadingState == FADING_STATE_IN) {
                            state.m_timeElapsed = (1.0f - state.m_onFraction) * layer->m_fadeOutDuration;
                        }
                    }
                    state.m_fadingState = FADING_STATE_OUT;
                } else {
                    state.m_weight = 0.0f;
                    state.m_onFraction = 0.0f;
                }
            } else if (layer->m_onEventId == e.m_id) {
                if (layer->m_fadeInDuration > 0.0f) {
                    if (layer->m_fadeOutDuration > 0.0f) {
                        if (layer->m_forceFullFadeDurations) {
                            if (state.m_fadingState != FADING_STATE_IN) {
                                // Q14: matches fade-timer reset form above
                                m_layerInternalStates[i].m_timeElapsed = 0.0f;
                            }
                        } else if (state.m_fadingState == FADING_STATE_OUT) {
                            state.m_timeElapsed = layer->m_fadeInDuration * state.m_onFraction;
                        }
                    }
                    state.m_fadingState = FADING_STATE_IN;
                } else {
                    state.m_weight = layer->m_weight;
                    state.m_onFraction = 1.0f;
                }
            }
        } else if (layer->m_onEventId == e.m_id) {
            if (layer->m_fadeInDuration > 0.0f) {
                // Q14: matches fade-timer reset form above
                m_layerInternalStates[i].m_timeElapsed = 0.0f;
                state.m_fadingState = FADING_STATE_IN;
            } else {
                state.m_weight = layer->m_weight;
                state.m_onFraction = 1.0f;
            }
        }

        bool isActive = (state.m_weight > 0.0f);
        if (i == m_indexOfSyncMasterChild) {
            state.m_syncNextFrame = false;
            m_numActiveLayers++;
        } else {
            state.m_syncNextFrame = (!wasActive && isActive);
            activeNodesChanged |= (isActive != (bool)state.m_isActive);
            state.m_isActive = isActive;
            m_numActiveLayers += (state.m_isActive ? 1 : 0);
        }
    }

    if (activeNodesChanged) {
        hkbBehaviorGraph* rootBehavior = context.m_rootBehavior;
        if (rootBehavior == 0) {
            rootBehavior = context.m_character->m_behaviorGraph.val();
        }
        rootBehavior->requestUpdateActiveNodes(context, this, true);
    }
}
