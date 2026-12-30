// Functions of Havok/behavior/custom/generator/bscyclicblendtransition/BSCyclicBlendTransitionGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "havok_base.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbBindableCollector.h"

// @f4 0x141f63e60  Havok/behavior/custom/generator/bscyclicblendtransition/BSCyclicBlendTransitionGenerator.cpp:138
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
extern const char str_TtBSCyclicBlendTransitionGenerator_updat[];
struct hkMonitorStream {
    struct TimerCommand {
        const char *name;
        unsigned ticks;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

struct hkbSyncVariableSetup;
class hkbBehaviorGraph;
class hkbGenerator : public hkReferencedObject {
public:
    virtual void collectBindables(hkbBindableCollector&);
    virtual unsigned copyVariablesToMembers(hkbSyncVariableSetup&, hkbBehaviorGraph&, bool);
    virtual void copyVariableToEnable(hkbSyncVariableSetup&, hkbBehaviorGraph&);
    virtual void activate(const hkbContext&);
    virtual void update(const hkbContext&, float);
    char bindableAndNodeState[0x33];
    unsigned char m_type;
    char generatorState[0x44];
};
class hkbBlenderGeneratorChild {
public:
    char nodeAndGenerator[0x40];
    float m_weight;
};
class hkbBlenderGenerator : public hkbGenerator {
public:
    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter, m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild;
    enum { FLAG_PARAMETRIC_BLEND = 0x10 };
    unsigned short m_flags;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};
class BSCyclicBlendTransitionGenerator : public hkbGenerator {
    char generatorAlignment[8];
    hkbGenerator* m_pBlenderGenerator;
    hkbEventProperty m_EventToFreezeBlendValue, m_EventToCrossBlend, m_TransitionOutEvent, m_TransitionInEvent;
    float m_fBlendParameter, m_fTransitionDuration;
    signed char m_eBlendCurve;
    hkArray<hkbBlenderGenerator*> m_pTransitionBlenderGeneratorsA;
    hkArray<short> m_sortedChildren;
    hkbGeneratorOutput* m_pTempOutput;
    signed char m_currentMode;
    hkbBlenderGenerator* GetActiveBlenderFromTemplate(const hkbContext&, hkbGenerator*);
public:
    virtual void update(const hkbContext& arContext, float afTimestep);
};
static float MaxBlendRateTimeMultiplier = 3.0f;

// src: PC_PDB_2019 0x141f63e60
void BSCyclicBlendTransitionGenerator::update(const hkbContext& arContext, float afTimestep)
{
    hkMonitorStream::getInstance().timer(str_TtBSCyclicBlendTransitionGenerator_updat);
    if (m_currentMode != 1 && m_currentMode != 4 && m_pBlenderGenerator->m_type == 3) {
        hkbBlenderGenerator* active = GetActiveBlenderFromTemplate(arContext, m_pBlenderGenerator);
        if (active->m_flags & hkbBlenderGenerator::FLAG_PARAMETRIC_BLEND) {
            active->m_blendParameter = m_fBlendParameter;
        } else {
            hkbBlenderGenerator* source = static_cast<hkbBlenderGenerator*>(m_pBlenderGenerator);
            int count = source->m_children.getSize();
            int next = 0;
            for (; next < count; ++next)
                if (m_fBlendParameter < source->m_children[m_sortedChildren[next]]->m_weight) break;
            int previous = count - 1;
            if (next) previous = next - 1;
            if (next == count) next = 0;
            float start = source->m_children[m_sortedChildren[previous]]->m_weight;
            float end = source->m_children[m_sortedChildren[next]]->m_weight;
            if (end < start) end += 1.0f;
            float nextWeight = hkMath::clamp((m_fBlendParameter - start) / (end - start), 0.0f, 1.0f);
            float previousWeight = 1.0f - nextWeight;
            if (m_currentMode == 0) {
                m_currentMode = 2;
                for (int i = 0; i < active->m_children.getSize(); ++i) {
                    float weight = i == previous ? previousWeight : i == next ? nextWeight : 0.0f;
                    active->m_children[m_sortedChildren[i]]->m_weight = weight;
                }
            } else {
                for (int i = 0; i < active->m_children.getSize(); ++i) {
                    float target = i == previous ? previousWeight : i == next ? nextWeight : 0.0f;
                    float& weight = active->m_children[m_sortedChildren[i]]->m_weight;
                    float low;
                    if (weight < target) {
                        low = target;
                        float high = weight + MaxBlendRateTimeMultiplier * afTimestep;
                        weight = _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&high), _mm_load_ss(&low)));
                    } else {
                        low = weight - MaxBlendRateTimeMultiplier * afTimestep;
                        float high = target;
                        weight = _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&low), _mm_load_ss(&high)));
                    }
                }
                float total = 0.0f;
                for (int i = 0; i < active->m_children.getSize(); ++i)
                    total += active->m_children[m_sortedChildren[i]]->m_weight;
                if (total > 0.0f) {
                    float scale = 1.0f / total;
                    for (int i = 0; i < active->m_children.getSize(); ++i)
                        active->m_children[m_sortedChildren[i]]->m_weight *= scale;
                }
            }
        }
        active->update(arContext, afTimestep);
    }
    hkMonitorStream::getInstance().timer(str_Et);
}
