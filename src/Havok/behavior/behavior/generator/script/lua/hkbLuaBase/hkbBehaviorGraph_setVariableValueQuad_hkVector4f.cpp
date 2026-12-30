#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableValue.h"
#include "types/hkbBehaviorGraphData.h"
#include "shared/hkPseudoRandomGenerator.h"

class hkbGeneratorSyncInfo;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};


class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;
};


class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
    hkArray<hkVector4f> m_quadVariableValues;
    hkArray<hkRefVariant> m_variantVariableValues;
};

// Member names and extents follow the executable's class reflection.
class hkbBehaviorGraph : public hkbGenerator
{
public:
    template<class Quad>
    void setVariableValueQuad(int externalId, const Quad& value);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    void* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    void* m_globalTransitionData;
    const hkbSymbolIdMap* m_eventIdMap;
    const hkbSymbolIdMap* m_attributeIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    hkRefPtr<hkbVariableValueSet> m_variableValueSet;
};

static_assert(sizeof(hkbVariableValueSet) == 0x40, "Variable value set size");
static_assert(offsetof(hkbVariableValueSet, m_quadVariableValues) == 0x20, "Quad variable array");
static_assert(offsetof(hkbBehaviorGraph, m_variableIdMap) == 0x100, "Variable ID map");
static_assert(offsetof(hkbBehaviorGraph, m_variableValueSet) == 0x110, "Behavior variable values");

// src: PC_PDB_2019 0x141a01c50
template<>
void hkbBehaviorGraph::setVariableValueQuad<hkVector4f>(int externalId, const hkVector4f& value)
{
    const int internalId = m_variableIdMap->getInternal(externalId);
    const int quadIndex = m_variableValueSet->m_wordVariableValues[internalId].m_value;
    m_variableValueSet->m_quadVariableValues[quadIndex] = value;
}
