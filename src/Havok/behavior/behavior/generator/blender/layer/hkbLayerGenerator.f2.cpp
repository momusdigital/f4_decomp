// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eea3d0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:90
namespace ns_hkbLayerGenerator_activate {
class hkbContext;
class hkbBoneWeightArray;
class hkbLayer {
public:
    char generatorState[0x38];
    float m_weight;
    hkbBoneWeightArray* m_boneWeights;
    float m_fadeInDuration, m_fadeOutDuration;
    int m_onEventId, m_offEventId;
    hkBool m_onByDefault,m_useMotion;
    float initialWeight() const { if (m_onByDefault) return m_weight; return 0.0f; }
};
class hkbLayerGenerator  {
public:
    struct LayerInternalState {
        float m_weight, m_timeElapsed, m_onFraction;
        signed char m_fadingState;
        hkBool m_useMotion, m_syncNextFrame, m_isActive;
    };
    char generatorState[128];
    hkArray<hkbLayer*> m_layers;
    short m_indexOfSyncMasterChild;
    unsigned short m_flags;
    int m_numActiveLayers;
    hkArray<LayerInternalState> m_layerInternalStates;
    virtual void activate(const hkbContext& context);
};

extern void hkString_memSet(void*, int, int);

// src: PC_PDB_2019 0x141eea3d0
void hkbLayerGenerator::activate(const hkbContext& context)
{
    const int numLayers = m_layers.getSize();
    m_layerInternalStates.reserveExactly(numLayers);
    m_layerInternalStates.setSize(numLayers);
    hkString_memSet(m_layerInternalStates.begin(), 0, numLayers * sizeof(LayerInternalState));
    m_numActiveLayers = 0;
    for (int i = 0; i < numLayers; ++i) {
        m_layerInternalStates[i].m_weight = m_layers[i]->initialWeight();
        m_layerInternalStates[i].m_onFraction = m_layers[i]->m_onByDefault ? 1.0f : 0.0f;
        m_layerInternalStates[i].m_useMotion = m_layers[i]->m_useMotion;
        if (m_layerInternalStates[i].m_weight > 0.0f || i == m_indexOfSyncMasterChild) {
            ++m_numActiveLayers;
            m_layerInternalStates[i].m_syncNextFrame = true;
            m_layerInternalStates[i].m_isActive = true;
        }
    }
}
}   // namespace ns_hkbLayerGenerator_activate

// @f4 0x141eea7c0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:115
namespace ns_hkbLayerGenerator_update {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
struct TimerRecord {
    const char* name;
    unsigned ticks;
};
struct Monitor {
    void* start;
    char* end;
    void* capacity;
    char* limit;
    void timer(const char* name) { timerAt(name,end,limit); }
    void timerAt(const char* name, char* cursor, char* cap) {
        TimerRecord* command = reinterpret_cast<TimerRecord*>(cursor);
        if (cursor < cap) {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char*>(command + 1);
        }
    }
};

class hkbContext;
class hkbNode { public: virtual void update(const hkbContext&, float); };
class hkbBehaviorGraph {
public:
    void requestUpdateActiveNodes(const hkbContext&,hkbNode*,bool);
};
class hkbCharacter { public: char state[128]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* getRootBehavior() const {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }
};
class hkbBoneWeightArray;
class hkbLayer {
public:
    char generatorState[0x38];
    float m_weight;
    hkbBoneWeightArray* m_boneWeights;
    float m_fadeInDuration, m_fadeOutDuration;
    int m_onEventId, m_offEventId;
    hkBool m_onByDefault,m_useMotion;
};
class hkbLayerGenerator : public hkbNode {
public:
    struct LayerInternalState {
        float m_weight, m_timeElapsed, m_onFraction;
        signed char m_fadingState;
        hkBool m_useMotion, m_syncNextFrame, m_isActive;
    };
    char generatorState[128];
    hkArray<hkbLayer*> m_layers;
    short m_indexOfSyncMasterChild;
    unsigned short m_flags;
    int m_numActiveLayers;
    hkArray<LayerInternalState> m_layerInternalStates;
    virtual void update(const hkbContext&,float);
};

// src: PC_PDB_2019 0x141eea7c0
void hkbLayerGenerator::update(const hkbContext& context,float timestep)
{
    static_cast<Monitor*>(TlsGetValue(hkMonitorStream_m_instance))->timer("TthkbLayerGenerator::update");
    const int numLayers = m_layers.getSize();
    bool changed = false;
    m_numActiveLayers = 0;
    for (int i = 0; i < numLayers; ++i) {
        LayerInternalState& state = m_layerInternalStates[i];
        bool wasActive = state.m_isActive;
        if (state.m_fadingState) {
            state.m_timeElapsed += timestep;
            if (state.m_fadingState == 1) {
                if (state.m_timeElapsed >= m_layers[i]->m_fadeInDuration) {
                    state.m_weight = m_layers[i]->m_weight;
                    state.m_onFraction = 1;
                    state.m_fadingState = 0;
                    state.m_timeElapsed = 0;
                } else {
                    state.m_onFraction = state.m_timeElapsed / m_layers[i]->m_fadeInDuration;
                    state.m_weight = state.m_onFraction * m_layers[i]->m_weight;
                }
            } else if (state.m_timeElapsed >= m_layers[i]->m_fadeOutDuration) {
                state.m_weight = 0;
                state.m_timeElapsed = 0;
                state.m_onFraction = 0;
                state.m_fadingState = 0;
            } else {
                state.m_onFraction = 1 - state.m_timeElapsed / m_layers[i]->m_fadeOutDuration;
                state.m_weight = state.m_onFraction * m_layers[i]->m_weight;
            }
        } else {
            state.m_weight = m_layers[i]->m_weight * state.m_onFraction;
        }
        bool active = state.m_weight > 0;
        if (i == m_indexOfSyncMasterChild) {
            state.m_syncNextFrame = false;
            ++m_numActiveLayers;
        } else {
            state.m_syncNextFrame = !wasActive && active;
            changed |= active != static_cast<bool>(state.m_isActive);
            state.m_isActive = active;
            m_numActiveLayers += active ? 1 : 0;
        }
        state.m_useMotion = m_layers[i]->m_useMotion;
    }
    if (changed) context.getRootBehavior()->requestUpdateActiveNodes(context,this,true);
    static_cast<Monitor*>(TlsGetValue(hkMonitorStream_m_instance))->timer(str_Et);
}
}   // namespace ns_hkbLayerGenerator_update

// @f4 0x141eeadd0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:379
namespace ns_hkbLayerGenerator_isValid {
class hkbCharacter;

class hkbLayer {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    void* m_generator;
    float m_weight;
};

class hkbGenerator {
public:
    virtual ~hkbGenerator();
    virtual bool isValid(hkbCharacter const* character, hkStringPtr& errorString) const;
    uint64_t unk08;
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
};

class hkbLayerGenerator : public hkbGenerator {
public:
    virtual bool isValid(hkbCharacter const* character, hkStringPtr& errorString) const;
    hkArray<hkbLayer*> m_layers;
};

extern const char str_At_least_one_child_needs_to_have_a_weigh[];

// src: PC_PDB_2019 0x141eeadd0
bool hkbLayerGenerator::isValid(hkbCharacter const* character, hkStringPtr& errorString) const {
    (void)character;
    if (m_layers.getSize() == 0) {
        errorString = "A layer generator must have at least one layer.";
        return false;
    }

    bool atLeastOnePositiveWeight = false;
    for (int i = 0; i < m_layers.getSize(); ++i) {
        hkbLayer* layer = m_layers[i];
        if (!layer || !layer->m_generator) {
            errorString = "One of the layer generator is unspecified";
            return false;
        }
        atLeastOnePositiveWeight |= (layer->m_weight > 0.0f);
    }

    if (!atLeastOnePositiveWeight) {
        errorString = str_At_least_one_child_needs_to_have_a_weigh;
    }

    return true;
}
}   // namespace ns_hkbLayerGenerator_isValid

// @f4 0x141eebc10  Havok/behavior/behavior/generator/blender/layer/hkbLayerGenerator.cpp:577
class hkbVariableBindingSet : public hkReferencedObject
{
};

class hkbBindable : public hkReferencedObject
{
public:
    __forceinline hkbBindable() : m_areBindablesCached(false), m_hasEnableChanged(false) {}
    virtual void collectBindables(void* collector);
    virtual hkBool32 copyVariablesToMembers(void* setup, void* graph, bool reverse);
    virtual void copyVariableToEnable(void* setup, void* graph);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbBoneWeightArray : public hkbBindable
{
public:
    __forceinline hkbBoneWeightArray() {}
    hkArray<hkReal> m_boneWeights;
};

class hkbGenerator;

class hkbLayer : public hkbBindable
{
public:
    char m_pad[0x38 - sizeof(hkbBindable)];
    hkReal m_weight;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
};

class hkbLayerGenerator
{
public:
    void setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight);

    char m_pad[0x88];
    hkArray<hkbLayer*> m_layers;
};

// src: PC_PDB_2019 0x141eebc10
void hkbLayerGenerator::setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight)
{
    hkbLayer* layer = m_layers[generatorIndex];
    if (!layer->m_boneWeights.val())
    {
        layer->m_boneWeights.setAndDontIncrementRefCount(new hkbBoneWeightArray());
    }
    hkArray<hkReal>& weights = layer->m_boneWeights->m_boneWeights;
    if (weights.getSize() <= boneIndex)
    {
        weights.setSize(boneIndex + 1, 1.0f);
    }
    weights[boneIndex] = hkMath::min2(1.0f, hkMath::max2(0.0f, boneWeight));

    int last = weights.getSize() - 1;
    while (last >= 0 && weights[last] == 1.0f)
    {
        --last;
    }
    weights.setSize(last + 1);
}
