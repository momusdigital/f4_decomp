// Functions of Havok/behavior/behavior/generator/blender/hkbBlenderGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbAttachmentManager.h"

// @f4 0x1418cbf70  Havok/behavior/behavior/generator/blender/hkbBlenderGenerator.cpp:157
// hkbBlenderGenerator::updateSync  // src: PDB 1.10.155 ?updateSync@hkbBlenderGenerator@@UEAAXAEBVhkbContext@@@Z
// Layouts from PC_PDB_2019 facts (same unit as verified donors 1418cbf40/1418cbea0/1418ccca0/1418cd0d0);
// hkLocalArray body from Havok 2014.1.0 Source/Common/Base/Container/LocalArray/hkLocalArray.h.
// hkbBehaviorGraph::accessSyncInfo<> and hkbNode::TemplateOrClone from Project Anarchy 2013 Behavior headers;
// local array names from the PDB (activeGenerators, newGenerators, ...).

class hkbBehaviorGraph;
class hkbBoneWeightArray;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbContext;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGeneratorOutputListener;
class hkbHandIkDriver;
class hkbNodeInfo;
class hkbPhysicsInterface;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbSharedEventQueue;
struct hkbNodeInternalStateInfo;
struct hkbSyncVariableSetup;
enum hkbNodeType {};

// src: Havok 2014.1.0 Source/Common/Base/Container/LocalArray/hkLocalArray.h (hkLocalArray)
template <typename T>
class hkLocalArray : public hkArray<T>
{
    public:
        __forceinline hkLocalArray(int capacity)
            : m_initialCapacity(capacity)
        {
            this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
            this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
            m_localMemory = this->m_data;
        }

        __forceinline hkBool wasReallocated() const
        {
            return m_localMemory != this->m_data;
        }

        __forceinline ~hkLocalArray()
        {
            if (wasReallocated() != true)
            {
                hkArray<T>::clear();
            }
            hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
        }

        T* m_localMemory;
        int m_initialCapacity;
};


class hkbGeneratorSyncInfo
{
public:
	struct SyncPoint
	{
		int m_id;
		float m_time;
	};
	struct ActiveInterval
	{
		hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];
		float m_fraction;
	};

	hkbGeneratorSyncInfo();

	__forceinline void* __cdecl operator new(hk_size_t nbytes)
	{
		return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
	}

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
	// src: Project Anarchy 2013 Behavior/Node/hkbNode.h (TemplateOrClone)
	enum TemplateOrClone
	{
		NODE_IS_TEMPLATE,
		NODE_IS_CLONE,
	};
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

	__forceinline hkbGeneratorSyncInfo& accessSyncInfo()
	{
		if (!m_syncInfo)
		{
			m_syncInfo = new hkbGeneratorSyncInfo();
		}
		return *m_syncInfo;
	}
};

class hkbBlenderGeneratorChild;

class hkbBlenderGenerator : public hkbGenerator
{
public:
	struct ChildInternalState
	{
		hkBool m_isActive;
		hkBool m_syncNextFrame;
	};
	enum BlenderFlags
	{
		FLAG_SYNC = 0x0001,
		FLAG_SMOOTH_GENERATOR_WEIGHTS = 0x0004,
		FLAG_DONT_DEACTIVATE_CHILDREN_WITH_ZERO_WEIGHTS = 0x0008,
		FLAG_PARAMETRIC_BLEND = 0x0010,
		FLAG_IS_PARAMETRIC_BLEND_CYCLIC = 0x0020,
		FLAG_FORCE_DENSE_POSE = 0x0040,
		FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS = 0x0080,
		FLAG_USE_VELOCITY_SYNCHRONIZATION = 0x0100,
	};

	virtual void updateSync(const hkbContext& context);

	float m_referencePoseWeightThreshold;
	float m_blendParameter;
	float m_minCyclicBlendParameter;
	float m_maxCyclicBlendParameter;
	short m_indexOfSyncMasterChild;
	short m_flags;
	hkBool m_subtractLastChild;
	hkArray<hkbBlenderGeneratorChild *,hkContainerHeapAllocator> m_children;
	hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator> m_childrenInternalStates;
	hkArray<short,hkContainerHeapAllocator> m_sortedChildren;
	float m_endIntervalWeight;
	int m_numActiveChildren;
	short m_beginIntervalIndex;
	short m_endIntervalIndex;
	hkBool m_initSync;
	hkBool m_doSubtractiveBlend;
};

class hkbBlenderGeneratorChild : public hkbBindable
{
public:
	hkbGenerator* m_generator;
	hkRefPtr<hkbBoneWeightArray> m_boneWeights;
	float m_weight;
	float m_worldFromModelWeight;
	unsigned char pad_0048[0x8];
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
	hkbNode* getNodeClone(hkbNode* node) const;
	void setActiveGeneratorLocalTime(const hkbContext& context, hkbGenerator* generator, float localTime);

	template <hkbNode::TemplateOrClone templateOrClone>
	hkbGeneratorSyncInfo& accessSyncInfo(const hkbGenerator* gen);
};

// src: Project Anarchy 2013 Behavior/BehaviorGraph/hkbBehaviorGraph.inl (hkbBehaviorGraph::accessSyncInfo)
template <hkbNode::TemplateOrClone templateOrClone>
__forceinline hkbGeneratorSyncInfo& hkbBehaviorGraph::accessSyncInfo(const hkbGenerator* gen)
{
	if (templateOrClone == hkbNode::NODE_IS_TEMPLATE)
	{
		gen = static_cast<hkbGenerator*>(getNodeClone(const_cast<hkbGenerator*>(gen)));
	}

	return const_cast<hkbGenerator*>(gen)->accessSyncInfo();
}

class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned long long m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
	hkStringPtr m_name;
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;
	hkRefPtr<hkbDockingDriver> m_dockingDriver;
	hkRefPtr<hkReferencedObject> m_aiControlDriver;
	hkRefPtr<hkbCharacterSetup> m_setup;
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;

	__forceinline hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph; }
};

class hkbContext
{
public:
	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
	hkbBehaviorGraph* m_behavior;
	const hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>* m_nodeToIndexMap;
	hkbEventQueue* m_eventQueue;
	hkbSharedEventQueue* m_sharedEventQueue;
	hkbGeneratorOutputListener* m_generatorOutputListener;
	hkbSyncVariableSetup* m_syncVariableSetup;
	hkBool m_eventTriggeredTransition;
	const hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* m_nodeIdToInternalState;
	hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
	hkbAttachmentManager* m_attachmentManager;

	__forceinline hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior; }
	__forceinline hkbCharacter* getCharacter() const { return m_character; }
};

struct hkbBlenderGeneratorUtils
{
	static float getGeneratorWeight(const hkbBlenderGenerator& generator, int index);
};

class hkbSyncUtils
{
public:
	static void computePlaybackSpeeds(hkbGeneratorSyncInfo** normalSyncInfos, float* normalWeights, int numNormal, hkbGeneratorSyncInfo** additiveSyncInfos, float* additiveWeights, int numAdditive, hkbGeneratorSyncInfo* syncInfo);
	static void computePlaybackSpeedsVelocityBased(hkbGenerator** normalGenerators, hkbGeneratorSyncInfo** normalSyncInfos, float* normalWeights, int numNormal, hkbGenerator** additiveGenerators, hkbGeneratorSyncInfo** additiveSyncInfos, float* additiveWeights, int numAdditive, hkbGeneratorSyncInfo* syncInfo);
};

// hkError::messageWarning
int hkError_messageWarning(int id, const char* description, const char* file, int line);

void hkbBlenderGenerator::updateSync(const hkbContext& context)
{
	hkbBehaviorGraph* behaviorGraph = context.m_rootBehavior ? context.m_rootBehavior : static_cast<hkbBehaviorGraph*>(context.m_character->m_behaviorGraph);

	hkbGeneratorSyncInfo& syncInfo = behaviorGraph->accessSyncInfo<hkbNode::NODE_IS_CLONE>(this);

	bool sync = (m_flags & FLAG_SYNC) != 0;
	int lastActiveChildIndex = -1;
	int lastAdditiveChildIndex = -1;

	hkLocalArray<hkbGenerator*> activeGenerators(m_numActiveChildren);
	hkLocalArray<hkbGenerator*> newGenerators(m_numActiveChildren);
	hkLocalArray<hkbGeneratorSyncInfo*> activeSyncInfos(m_numActiveChildren);
	hkLocalArray<hkbGeneratorSyncInfo*> newSyncInfos(m_numActiveChildren);
	hkLocalArray<float> activeBlendWeights(m_numActiveChildren);
	hkLocalArray<float> newBlendWeights(m_numActiveChildren);

	syncInfo.m_isCyclic = true;
	syncInfo.m_isAdditive = true;

	for (int i = 0; i < m_children.getSize(); ++i)
	{
		if (!m_childrenInternalStates[i].m_isActive)
		{
			continue;
		}

		hkbGenerator* childGenerator = m_children[i]->m_generator;
		hkbGeneratorSyncInfo& childSyncInfo = behaviorGraph->accessSyncInfo<hkbNode::NODE_IS_TEMPLATE>(childGenerator);

		if (!childSyncInfo.m_isCyclic)
		{
			syncInfo.m_isCyclic = false;
		}

		lastActiveChildIndex = i;
		if (childSyncInfo.m_isAdditive)
		{
			lastAdditiveChildIndex = i;
		}
		else
		{
			syncInfo.m_isAdditive = false;
		}

		if (childSyncInfo.m_duration == 0.0f)
		{
			continue;
		}

		float weight = 0.0f;
		if (m_indexOfSyncMasterChild != -1)
		{
			if (i == m_indexOfSyncMasterChild)
			{
				weight = 1.0f;
			}
			else
			{
				weight = 0.0f;
			}
		}
		else if (!childSyncInfo.m_isAdditive && !(m_subtractLastChild && i == m_children.getSize() - 1))
		{
			weight = hkbBlenderGeneratorUtils::getGeneratorWeight(*this, i);
		}

		if (m_childrenInternalStates[i].m_syncNextFrame)
		{
			newGenerators.pushBack(m_children[i]->m_generator);
			newSyncInfos.pushBack(&childSyncInfo);
			newBlendWeights.pushBack(weight);
			m_childrenInternalStates[i].m_syncNextFrame = false;
		}
		else
		{
			activeGenerators.pushBack(m_children[i]->m_generator);
			activeSyncInfos.pushBack(&childSyncInfo);
			activeBlendWeights.pushBack(weight);
		}
	}

	if (sync)
	{
		if (m_flags & FLAG_USE_VELOCITY_SYNCHRONIZATION)
		{
			hkbSyncUtils::computePlaybackSpeedsVelocityBased(activeGenerators.begin(), activeSyncInfos.begin(), activeBlendWeights.begin(), activeSyncInfos.getSize(), newGenerators.begin(), newSyncInfos.begin(), newBlendWeights.begin(), newSyncInfos.getSize(), &syncInfo);
		}
		else
		{
			hkbSyncUtils::computePlaybackSpeeds(activeSyncInfos.begin(), activeBlendWeights.begin(), activeSyncInfos.getSize(), newSyncInfos.begin(), newBlendWeights.begin(), newSyncInfos.getSize(), &syncInfo);

			if (m_indexOfSyncMasterChild >= 0)
			{
				hkbGenerator* masterGenerator = m_children[m_indexOfSyncMasterChild]->m_generator;
				hkbGenerator* masterClone = static_cast<hkbGenerator*>(behaviorGraph->getNodeClone(masterGenerator));
				hkbGeneratorSyncInfo* masterSyncInfo = &masterClone->accessSyncInfo();
				if (masterSyncInfo && syncInfo.m_numSyncPoints != masterSyncInfo->m_numSyncPoints && masterSyncInfo->m_numSyncPoints > 0)
				{
					for (int i = 0; i < masterSyncInfo->m_numSyncPoints; ++i)
					{
						syncInfo.m_syncPoints[syncInfo.m_numSyncPoints].m_id = masterSyncInfo->m_syncPoints[i].m_id;
						syncInfo.m_syncPoints[syncInfo.m_numSyncPoints].m_time = masterSyncInfo->m_syncPoints[i].m_time / masterSyncInfo->m_playbackSpeed;
						syncInfo.m_numSyncPoints++;
					}
				}
			}
		}

		for (int i = 0; i < newGenerators.getSize(); ++i)
		{
			if (newSyncInfos[i]->m_activeInterval.m_fraction != -1.0f)
			{
				behaviorGraph->setActiveGeneratorLocalTime(context, newGenerators[i], newSyncInfos[i]->m_localTime);
			}
		}
	}
	else
	{
		syncInfo.m_numSyncPoints = 0;
		syncInfo.m_playbackSpeed = 1.0f;
		syncInfo.m_nativePlaybackSpeed = 1.0f;
		syncInfo.m_activeInterval.m_fraction = -1.0f;
		syncInfo.m_duration = 0.0f;
		syncInfo.m_localTime = 0.0f;
	}

	const bool subtractLastChild = m_subtractLastChild && lastActiveChildIndex == m_children.getSize() - 1;
	const bool lastChildIsAdditive = lastAdditiveChildIndex == lastActiveChildIndex;
	m_doSubtractiveBlend = subtractLastChild && !lastChildIsAdditive && !syncInfo.m_isAdditive;

	if (subtractLastChild && lastChildIsAdditive)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "We do not support subtracting an additive child";
		hkError_messageWarning(0xabe00008, assertBuf, "Generator\\Blender\\hkbBlenderGenerator.cpp", 305);
	}

	if (m_doSubtractiveBlend && syncInfo.m_isAdditive)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "We do not support subtracting from additive poses.";
		hkError_messageWarning(0xabe00009, assertBuf, "Generator\\Blender\\hkbBlenderGenerator.cpp", 306);
	}

	syncInfo.m_isAdditive = syncInfo.m_isAdditive || m_doSubtractiveBlend;
}
