// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "fields/hkbBlenderGenerator.h"

// @f4 0x1418cba00  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:318
namespace ns_hkbBlenderGenerator_update {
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
class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo() throw();
    static void* operator new(size_t n) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
    }
    char m_syncPoints[0x80];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_rest[0x1c];
};
class hkbNode;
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
class hkbNode { public: virtual void update(const hkbContext&, float); };
class hkbBlenderGenerator : public hkbNode {
public:
    char nodeData[0x70];
    hkbGeneratorSyncInfo* m_syncInfo;
    virtual void update(const hkbContext&, float);
private:
    bool updateChildrenActiveFlags();
};

// src: PC_PDB_2019 0x1418cba00
void hkbBlenderGenerator::update(const hkbContext& context, float timestep)
{
    static_cast<Monitor*>(TlsGetValue(hkMonitorStream_m_instance))->timer("TthkbBlenderGenerator::update");
    if (!m_syncInfo)
    {
        m_syncInfo = new hkbGeneratorSyncInfo();
    }
    hkbGeneratorSyncInfo& sync = *m_syncInfo;
    sync.m_localTime += timestep;
    if (sync.m_duration != 0.0f && sync.m_localTime > sync.m_duration)
    {
        sync.m_localTime -= static_cast<float>(static_cast<int>(sync.m_localTime / sync.m_duration)) * sync.m_duration;
    }
    if (updateChildrenActiveFlags())
    {
        context.getRootBehavior()->requestUpdateActiveNodes(context, this, true);
    }
    static_cast<Monitor*>(TlsGetValue(hkMonitorStream_m_instance))->timer(str_Et);
}
}   // namespace ns_hkbBlenderGenerator_update

// @f4 0x1418cbdc0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:408
namespace ns_hkbBlenderGenerator_isValid {
extern const char str_Non_parametric_blend_children_should_hav[];      // non-parametric blend weight message


class hkbCharacter;

class hkbGenerator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    char pad08[0x88 - 8];
};

class hkbBlenderGeneratorChild
{
public:
    char pad00[0x30];
    hkbGenerator* m_generator;                  // 0x30
    char pad38[8];
    float m_weight;                     // 0x40
    float m_worldFromModelWeight;       // 0x44
};

class hkbBlenderGenerator : public hkbGenerator
{
public:
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    char pad88[0x9a - 0x88];
    short m_flags;                      // 0x9a
    char pad9c[0xa0 - 0x9c];
    hkbBlenderGeneratorChild** m_childrenData;      // 0xa0
    int m_childrenSize;                 // 0xa8
};

// src: PC_PDB_2019 0x1418cbdc0
bool hkbBlenderGenerator::isValid(const hkbCharacter* character, hkStringPtr& errorString) const
{
    if (m_childrenSize == 0) {
        errorString = "A blender must have at least one child.";
        return false;
    }
    for (int i = 0; i < m_childrenSize; ++i) {
        hkbBlenderGeneratorChild* child = m_childrenData[i];
        if (!child || !child->m_generator) {
            errorString = "One of the children is unspecified";
            return false;
        }
        if (child->m_worldFromModelWeight < 0.0f || child->m_worldFromModelWeight > 1.0f) {
            errorString = "Motion weight needs to be between 0 and 1.0";
            return false;
        }
        if (!(m_flags & 0x10)) {
            if (child->m_weight < 0.0f || child->m_weight > 1.0f) {
                errorString = str_Non_parametric_blend_children_should_hav;
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkbBlenderGenerator_isValid

// @f4 0x1418cbf40  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:447
uint8_t hkbBlenderGenerator_canRecycleOutput(int64_t self)
{
  if ((((fields::hkbBlenderGenerator *)self)->m_numActiveChildren == 1) && (((fields::hkbBlenderGenerator *)self)->m_referencePoseWeightThreshold == 0.0)) {
    return 1;
  }
  return 0;
}

// @f4 0x1418cce60  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:495
namespace ns_hkbBlenderGenerator_setBoneWeight {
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

class hkbBlenderGeneratorChild : public hkbBindable
{
public:
    hkbGenerator* m_generator;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
};

class hkbBlenderGenerator
{
public:
    void setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight);

    char m_generatorState[0x88];
    float m_referencePoseWeightThreshold, m_blendParameter, m_minCyclicBlendParameter, m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild, m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};

// src: PC_PDB_2019 0x1418cce60
void hkbBlenderGenerator::setBoneWeight(int generatorIndex, int boneIndex, hkReal boneWeight)
{
    hkbBlenderGeneratorChild* child = m_children[generatorIndex];
    if (!child->m_boneWeights.val())
    {
        child->m_boneWeights.setAndDontIncrementRefCount(new hkbBoneWeightArray());
    }
    hkArray<hkReal>& weights = child->m_boneWeights->m_boneWeights;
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
}   // namespace ns_hkbBlenderGenerator_setBoneWeight

// @f4 0x1418cd0d0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:535
namespace ns_hkbBlenderGenerator_updateChildrenActiveFlags {
// hkbBlenderGenerator::updateChildrenActiveFlags  // src: PDB 1.10.155
// Recomputes each child's active flag from its generator weight and counts the active ones.

class hkbBlenderGenerator;

struct hkbBlenderGeneratorUtils
{
    static float getGeneratorWeight(const hkbBlenderGenerator& generator, int index);
};

struct ChildInternalState
{
    unsigned char m_isActive;        // +0
    unsigned char m_syncNextFrame;   // +1
};

class hkbBlenderGenerator
{
public:
    bool updateChildrenActiveFlags();

private:
    void computeEndInterval();

    unsigned char unk_00[0x98];             // +0x00
    short m_syncChildIndex;                 // +0x98
    unsigned char m_flags;                  // +0x9a
    unsigned char unk_9b[0x0d];             // +0x9b
    int m_numChildren;                      // +0xa8
    unsigned char unk_ac[0x04];             // +0xac
    ChildInternalState* m_childStates;     // +0xb0
    unsigned char unk_b8[0x1c];             // +0xb8
    int m_numActiveChildren;                // +0xd4
};

bool hkbBlenderGenerator::updateChildrenActiveFlags()
{
    int numChildren = m_numChildren;
    bool changed = false;

    m_numActiveChildren = 0;

    if (m_flags & 0x10)
    {
        computeEndInterval();
    }

    for (int i = 0; i < numChildren; ++i)
    {
        ChildInternalState* child = &m_childStates[i];

        if (m_flags & 0x08)
        {
            child->m_isActive = 1;
        }
        else if (i == m_syncChildIndex)
        {
            child->m_isActive = 1;
            child->m_syncNextFrame = 0;
        }
        else
        {
            float weight = hkbBlenderGeneratorUtils::getGeneratorWeight(*this, i);
            bool wasActive = child->m_isActive != 0;
            bool active = weight != 0.0f;

            child->m_isActive = active;
            bool newlyActive = !wasActive && active;
            child->m_syncNextFrame = newlyActive;
            changed = changed || (wasActive != active);
        }

        m_numActiveChildren += child->m_isActive != 0 ? 1 : 0;
    }

    return changed;
}
}   // namespace ns_hkbBlenderGenerator_updateChildrenActiveFlags

// @f4 0x1418cd1e0  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:597
namespace ns_hkbBlenderGenerator_computeEndInterval {
class hkbBlenderGeneratorChild {
    char m_bindable[48];
    void *m_generator, *m_boneWeights;
public:
    float m_weight;
};
struct LessThan {
    hkbBlenderGeneratorChild **m_children;
};
extern void hkAlgorithm_bubbleSort_short_LessThan(short *pArr, int iSize, LessThan cmpLess);
class hkbBlenderGenerator {
    char m_generator[136];
    float m_referencePoseWeightThreshold, m_blendParameter, m_minCyclicBlendParameter, m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild, m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild *> m_children;
    struct ChildInternalState;
    hkArray<ChildInternalState> m_childrenInternalStates;
    hkArray<short> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
    short m_beginIntervalIndex, m_endIntervalIndex;
    float childWeight(int i) const { return m_children[m_sortedChildren[i]]->m_weight; }
    void computeEndInterval();
};

// src: PC_PDB_2019 0x1418cd1e0
void hkbBlenderGenerator::computeEndInterval() {
    int numChildren = m_children.getSize();
    if (m_sortedChildren.getSize() != numChildren) {
        m_sortedChildren.reserveExactly(numChildren);
        m_sortedChildren.setSize(numChildren);
        for (short i = 0; i < numChildren; ++i) m_sortedChildren[i] = i;
    }
    LessThan less = {m_children.begin()};
    hkAlgorithm_bubbleSort_short_LessThan(m_sortedChildren.begin(), numChildren, less);
    short cyclic = m_flags & 32;
    float low, high;
    if (cyclic) { low = m_minCyclicBlendParameter; high = m_maxCyclicBlendParameter; }
    else { low = childWeight(0); high = childWeight(numChildren - 1); }
    float value;
    if (m_blendParameter <= low) value = low;
    else if (m_blendParameter >= high) value = cyclic ? low : high;
    else value = m_blendParameter;
    int end = 0;
    for (; end < numChildren; ++end)
        if (value < childWeight(end)) break;
    if (end == 0 && cyclic) {
        float first = childWeight(0), last = childWeight(numChildren - 1);
        m_endIntervalWeight = 1.0f - (first - value) /
            ((m_maxCyclicBlendParameter - last) + (first - m_minCyclicBlendParameter));
    } else if (end >= numChildren) {
        if (cyclic) {
            float last = childWeight(numChildren - 1), first = childWeight(0);
            m_endIntervalWeight = (value - last) /
                ((first - m_minCyclicBlendParameter) + (m_maxCyclicBlendParameter - last));
            end = 0;
        } else {
            end = static_cast<short>(numChildren - 1);
            m_endIntervalWeight = 1.0f;
        }
    } else {
        float beginWeight = childWeight(end - 1);
        m_endIntervalWeight = (value - beginWeight) / (childWeight(end) - beginWeight);
    }
    m_endIntervalIndex = m_sortedChildren[end];
    m_beginIntervalIndex = m_sortedChildren[end == 0 ? numChildren - 1 : end - 1];
}
}   // namespace ns_hkbBlenderGenerator_computeEndInterval
