// Functions of Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkBitFieldBase.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkStringMapOperations.h"
#include "hkbContext.h"
#include "shared/hkbEvent.h"
#include "shared/hkbEventBase.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbVariableValue.h"
#include "types/hkClass.h"
#include "types/hkJob.h"

// @f4 0x141741790  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.cpp:2136
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?computeTimestepForActiveNodes@hkbBehaviorGraph@@AEAAXMPEAM@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/BehaviorGraph/hkbBehaviorGraph.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0, class T1> class hkStringMap;
class hkBitField;
class hkaBone;
class hkaFootPlacementIkSolver;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbCharacter;
class hkbCustomIdSelector;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutputListener;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
struct hkbRoleAttribute;
class hkbSharedEventQueue;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbTransitionEffect;
class hkbVariableInfo;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbBehaviorGraph : public hkbGenerator
{
public:
	class GenerateWorkingData;
	class GlobalTransitionData;
	enum VariableMode {};
	struct StateMachineInfo;
private:
	void computeTimestepForActiveNodes(float rootTimestep, float * nodeTimesteps);
public:
	hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;
	hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;
	hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
	hkPseudoRandomGenerator* m_pseudoRandomGenerator;
	hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;
	hkRefPtr<hkbGenerator> m_rootGenerator;
	hkRefPtr<hkbBehaviorGraphData> m_data;
	hkRefPtr<hkbBehaviorGraph> m_template;
	hkbGenerator* m_rootGeneratorClone;
	hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;
	hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;
	hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
	hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
	hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
	hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
	hkbVariableValueSet* m_variableValueSet;
	hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
	hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
	hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;
	hkbNodePartitionInfo* m_nodePartitionInfo;
	int m_numIntermediateOutputs;
	hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;
	hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;
	hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
	hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
	unsigned short m_nextUniqueId;
	hkBool m_isActive;
	hkBool m_isLinked;
	hkBool m_updateActiveNodes;
	hkBool m_updateActiveNodesForEnable;
	hkBool m_checkNodeValidity;
	hkBool m_stateOrTransitionChanged;
};
struct hkbNodeInfo
{
	enum Flags {};
	hkbNode* m_nodeTemplate;
	hkbNode* m_nodeClone;
	hkbBehaviorGraph* m_behavior;
	hkbNode* m_rootwardmostParentClone;
	hkbNode* m_parentClone;
	hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;
	short m_index;
	unsigned char m_numParents;
	unsigned char m_countParents;
	hkFlags<hkbNodeInfo::Flags,signed char> m_flags;
};
struct hkbNodeChildInfo
{
	hkbNode* m_node;
	hkbNode* m_nodeClone;
	hkBool m_ignoreEvents;
	hkBool m_reset;
	hkBool m_syncToParent;
	hkBool m_stopped;
};
class hkbGeneratorSyncInfo
{
public:
	struct ActiveInterval;
	struct SyncPoint;
	struct SyncPoint
	{
		uint32_t m_id;
		float m_time;
	};
	struct ActiveInterval
	{
		hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];
		float m_fraction;
	};
	hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];
	float m_duration;
	float m_localTime;
	float m_playbackSpeed;
	char m_numSyncPoints;
	hkBool m_isCyclic;
	hkBool m_isMirrored;
	hkBool m_isAdditive;
	hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;
	float m_nativePlaybackSpeed;
};
extern "C" int hkString_memSet(void const * buf1, void const * buf2, int n);
void hkbBehaviorGraph::computeTimestepForActiveNodes(float rootTimestep, float* nodeTimesteps)
{
    hkArray<hkbNodeInfo*>& nodes = *m_activeNodes;
    const int n = nodes.getSize();
    if ((float)rootTimestep == 0.0f)
    {
        hkString_memSet(nodeTimesteps, 0, n * 4);
        return;
    }
    hkbNodeInfo** const nodeData = nodes.begin();
    if (false)
    {
        hkString_memSet(nodeTimesteps, 0, n * 4);
        return;
    }
    hkbNodeInfo* last = nodes[n - 1];
    nodeTimesteps[n - 1] = hkBool(last->m_flags.get() & 8) ? 0.0f : rootTimestep;
    for (int i32 = n - 2; i32 >= 0; --i32)
    {
        int32_t i = i32;
        hkbNodeInfo* info = nodeData[i];
        float ts;
        ts = 0.0f;
        if (hkBool(info->m_flags.get() & 8))
        {
            ts = 0.0f;
            nodeTimesteps[i] = 0.0f;
        }
        else
        {
            hkbNodeInfo* parent = info->m_parentClone->m_nodeInfo;
            nodeTimesteps[i] = ts = (nodeTimesteps[parent->m_index] == 0.0f) ? 0.0f : rootTimestep;
        }
        if (info->m_activeChildren.getSize() == 0 && hkBool(info->m_flags.get() & 2))
        {
            hkbNode* node = info->m_nodeClone;
            hkbNodeInfo* nodeInfo = info;
            while (node)
            {
                if ((unsigned char)((int)node->m_type - 1) <= 0x3e)
                {
                    ts *= ((hkbGenerator*)node)->m_syncInfo->m_playbackSpeed;
                    nodeTimesteps[i] = ts;
                }
                node = node->m_nodeInfo->m_parentClone;
            }
        }
    }
}
