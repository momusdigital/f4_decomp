#include "f4_common.h"
#define HKVOLATILE_SPECIAL_MEMBERS
#include "hkbContext.h"
#include "shared/hkbProjectData.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbAnimationBindingSet.h"

// src: PC_PDB_2019 0x1418795d0
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int id) const;
    virtual int getInternal(int id) const;
};

class hkbCharacterSetup
{
public:
    const hkbSymbolIdMap* getCharacterPropertyIdMap() const;
};

class hkbRagdollDriver;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbCharacterData;
class hkbCharacterStringData;
class hkbCharacterController;
class hkbGeneratorSyncInfo;
class hkbVariableValueSet;
struct hkbNodeInfo;

// src: RTTI. Driver and setup fields describe the character's runtime state.
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    int m_currentLod;
    int m_numTracksInLod;
    hkStringPtr m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkbFootIkDriver* m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbAnimationBindingSet* m_animationBindingSet;
    hkbCharacterData* m_characterData;
    hkbProjectData* m_projectData;
    hkbCharacterStringData* m_stringData;
    hkbCharacterController* m_characterController;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
};

// src: RTTI. These fields describe the role, flags, and type of a bound value.
class hkbRoleAttribute
{
public:
    hkInt16 m_role;
    hkInt16 m_flags;
};

class hkbVariableInfo
{
public:
    hkbRoleAttribute m_role;
    hkInt8 m_type;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<hkReal> m_attributeDefaults;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
};

// src: PC_PDB_2019 0x1419b6250
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding
    {
        enum BindingType
        {
            BINDING_TYPE_VARIABLE,
            BINDING_TYPE_CHARACTER_PROPERTY
        };

        hkStringPtr m_memberPath;
        const hkClass* m_memberClass;
        int m_offsetInObjectPlusOne;
        int m_offsetInArrayPlusOne;
        int m_rootVariableIndex;
        int m_variableIndex;
        hkInt8 m_bitIndex;
        hkEnum<BindingType, hkInt8> m_bindingType;
        hkUint8 m_memberType;
        hkInt8 m_variableType;
        hkUint8 m_flags;
    };

    hkbVariableBindingSet()
        : m_indexOfBindingToEnable(-1), m_hasOutputBinding(false), m_initializedOffsets(false)
    {
    }

    virtual ~hkbVariableBindingSet();
    void addBinding(const char* memberPath, int variableIndex, Binding::BindingType bindingType, int bitIndex);

    hkArray<Binding> m_bindings;
    int m_indexOfBindingToEnable;
    bool m_hasOutputBinding;
    bool m_initializedOffsets;
};

// src: RTTI. The bindable base owns the bindings and the cache of nested bindables.
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkInt8 m_nodeType;
};

// src: PC_PDB_2019 0x141872490. Bone and partition masks describe the generated pose.
class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    hkInt16 m_numBones;
    hkInt16 m_numPartitions;
    hkInt16 m_numLodBones;
    hkInt16 m_numBonesInPartition;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorSyncInfo* m_syncInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorOutput* m_cachedOutput;
};

// src: PC_PDB_2019 0x14173d8a0
class hkbBehaviorGraph : public hkbGenerator
{
public:
    enum VariableMode : int;
    class GlobalTransitionData;

    hkbNode* getOrCreateNodeClone(const hkbContext& context, hkbNode* node, bool create);

    hkEnum<VariableMode, hkInt8> m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<hkUint16, class hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    class hkbPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
};

// src: PC_PDB_2019 0x1418d1690. The setup associates variable values with their maps and metadata.
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_rootVariableValues;
    hkbVariableValueSet* m_variableValues;
    hkbVariableValueSet* m_characterPropertyValues;
    const hkbSymbolIdMap* m_rootVariableIdMap;
    const hkbSymbolIdMap* m_variableIdMap;
    const hkbSymbolIdMap* m_characterPropertyIdMap;
    const hkbVariableInfo* m_rootVariableInfos;
    const hkbVariableInfo* m_variableInfos;
    const hkbVariableInfo* m_characterPropertyInfos;
    const hkbBehaviorGraph* m_rootBehavior;
};

namespace
{
// src: Reasoned name. Translate a binding index through the shared external ID space.
inline int remapBindingIndex(int index, const hkbSymbolIdMap* sourceMap,
                             const hkbSymbolIdMap* destinationMap)
{
    if (sourceMap == destinationMap)
    {
        return index;
    }
    if (sourceMap)
    {
        index = sourceMap->getExternal(index);
    }
    if (!destinationMap)
    {
        return index;
    }
    return destinationMap->getInternal(index);
}

// src: PC_PDB_2019 0x1419be4c0
class BindingInfo : public hkReferencedObject
{
public:
    virtual ~BindingInfo();

    hkbSyncVariableSetup m_syncVariableSetup;
    hkbVariableBindingSet m_bindingSet;
    hkArray<int> m_variableIds;
    hkArray<int> m_characterPropertyIds;
    hkArray<hkbVariableInfo> m_variableInfos;
    hkArray<hkbVariableInfo> m_characterPropertyInfos;
    const hkbVariableValueSet* m_originalVariableValues;
};
}

class hkbTransitionEffect : public hkbGenerator
{
public:
    enum SelfTransitionMode : int;
    enum EventMode : int;

    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& referenceBehavior);

    hkEnum<SelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkEnum<EventMode, hkInt8> m_eventMode;
    hkEnum<EventMode, hkInt8> m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

// src: PC_PDB_2019 0x1419be0c0
void hkbTransitionEffect::computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& referenceBehavior)
{
    hkbBehaviorGraph* rootBehavior = context.m_rootBehavior
        ? context.m_rootBehavior : context.m_character->m_behaviorGraph.val();
    const hkbSymbolIdMap* variableIdMap = rootBehavior->m_variableIdMap;
    const hkbSymbolIdMap* characterPropertyIdMap = context.m_character->m_setup->getCharacterPropertyIdMap();

    BindingInfo* patchedBindingInfo = new BindingInfo;

    rootBehavior = context.m_rootBehavior
        ? context.m_rootBehavior : context.m_character->m_behaviorGraph.val();
    hkbBehaviorGraph* referenceTemplate = const_cast<hkbBehaviorGraph*>(&referenceBehavior);
    const hkbBehaviorGraph* referenceClone = static_cast<hkbBehaviorGraph*>(
        rootBehavior->getOrCreateNodeClone(context, referenceTemplate, true));
    const hkbVariableBindingSet* bindings = m_variableBindingSet;

    for (int bindingIndex = 0; bindingIndex < bindings->m_bindings.getSize(); ++bindingIndex)
    {
        int patchedIndex = 0;
        const hkbVariableBindingSet::Binding& binding = bindings->m_bindings[bindingIndex];
        if (binding.m_bindingType == hkbVariableBindingSet::Binding::BINDING_TYPE_VARIABLE)
        {
            const hkbSymbolIdMap* sourceMap;
            if (referenceClone == nullptr)
            {
                sourceMap = referenceBehavior.m_variableIdMap;
            }
            else
            {
                sourceMap = referenceClone->m_variableIdMap;
            }
            const int variableId = remapBindingIndex(binding.m_variableIndex, sourceMap, variableIdMap);
            patchedIndex = patchedBindingInfo->m_variableIds.getSize();
            patchedBindingInfo->m_variableIds.pushBack(variableId);
            patchedBindingInfo->m_variableInfos.pushBack(
                referenceBehavior.m_data->m_variableInfos[binding.m_variableIndex]);
        }
        else if (binding.m_bindingType == hkbVariableBindingSet::Binding::BINDING_TYPE_CHARACTER_PROPERTY)
        {
            const hkbSymbolIdMap* sourceMap;
            if (referenceClone == nullptr)
            {
                sourceMap = referenceBehavior.m_characterPropertyIdMap;
            }
            else
            {
                sourceMap = referenceClone->m_characterPropertyIdMap;
            }
            const int propertyId = remapBindingIndex(binding.m_variableIndex, sourceMap, characterPropertyIdMap);
            patchedIndex = patchedBindingInfo->m_characterPropertyIds.getSize();
            patchedBindingInfo->m_characterPropertyIds.pushBack(propertyId);
            patchedBindingInfo->m_characterPropertyInfos.pushBack(
                referenceBehavior.m_data->m_characterPropertyInfos[binding.m_variableIndex]);
        }

        patchedBindingInfo->m_bindingSet.addBinding(binding.m_memberPath.cString(), patchedIndex,
                                                   binding.m_bindingType, binding.m_bitIndex);
    }

    m_patchedBindingInfo.setAndDontIncrementRefCount(patchedBindingInfo);
}
