#include "f4_common.h"
#include "hkbContext.h"
#include "havok_base.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbEvent.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbBindableCollector.h"
#include "types/hkbCharacterSetup.h"

// src: PDB 1.10.155 for the behavior graph layouts and member names.
class hkbBehaviorGraph;
class hkbCharacterControllerDriver;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbFootIkDriver;
class hkbGenerator;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbStateMachine;
struct hkbNodeChildInfo;

struct hkbNodeInfo
{
	enum Flags
	{
		FLAG_IGNORE_EVENTS = 0x1,
		FLAG_IS_GENERATOR = 0x2,
		FLAG_SYNC_TO_PARENT = 0x4,
		FLAG_STOPPED = 0x8,
		FLAG_HAS_ACTIVATE_BEEN_CALLED = 0x10,
		FLAG_TOUCHED = 0x20,
		FLAG_IS_MODIFIER_ENABLED = 0x40
	};

	hkbNode* m_nodeTemplate;                                                // 0x00
	hkbNode* m_nodeClone;                                                   // 0x08
	hkbBehaviorGraph* m_behavior;                                           // 0x10
	hkbNode* m_rootwardmostParentClone;                                     // 0x18
	hkbNode* m_parentClone;                                                 // 0x20
	hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> m_activeChildren;   // 0x28
	hkInt16 m_index;                                                        // 0x38
	hkUint8 m_numParents;                                                   // 0x3a
	hkUint8 m_countParents;                                                 // 0x3b
	hkFlags<Flags, hkInt8> m_flags;                                         // 0x3c

	// src: reasoned from the activation flag.
	bool isActive() const
	{
		// Q14: Keep the flag test in its shifted form.
		return ( ( static_cast<hkUint32>( m_flags.get() ) >> 4 ) & 1u ) != 0;
	}
};

class hkbBindable : public hkReferencedObject
{
public:
	virtual void collectBindables( hkbBindableCollector& collector );
	virtual hkUint32 copyVariablesToMembers( hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior, bool toMembers );
	virtual void copyVariableToEnable( hkbSyncVariableSetup& setup, hkbBehaviorGraph& behavior );

	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;                    // 0x10
	hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;       // 0x18
	hkBool m_areBindablesCached;                                            // 0x28
};

class hkbNode : public hkbBindable
{
public:
	struct ChildrenInfo;

	virtual void activate( const hkbContext& context );                      // 0x38
	virtual void update( const hkbContext& context, float timestep );        // 0x40
	virtual void handleEvent( const hkbContext& context, const hkbEvent& event );
	virtual void deactivate( const hkbContext& context );
	virtual int getMaxNumChildren( int flags );
	virtual void getChildren( int flags, ChildrenInfo& children );
	virtual bool isValid( const hkbCharacter* character, hkStringPtr& error ) const;
	virtual void precompute( const hkbContext& context );
	virtual hkbNode* cloneNode( hkbBehaviorGraph& behavior ) const;                // 0x78
	virtual hkReferencedObject* createInternalState();
	virtual void getInternalState( hkReferencedObject& internalState ) const;
	virtual void getInternalStateUser( const hkbBehaviorGraph& behavior, hkReferencedObject& internalState ) const;
	virtual void setInternalState( const hkReferencedObject& internalState );
	virtual void setInternalStateUser( const hkbContext& context, const hkReferencedObject& internalState,
	                                  hkPointerMap<hkInt16, const hkbNodeInternalStateInfo*>& nodeIdToInternalState );
	virtual void getActiveEvents( hkPointerMap<int, bool>& activeEvents ) const;
	virtual void getActiveVariablesSpecial( hkPointerMap<int, bool>& activeVariables ) const;

	hkUint64 m_userData;                                                     // 0x30
	hkStringPtr m_name;                                                      // 0x38
	hkUint16 m_id;                                                           // 0x40
	hkInt8 m_cloneState;                                                     // 0x42
	hkInt8 m_type;                                                           // 0x43
	hkbNodeInfo* m_nodeInfo;                                                 // 0x48
};


class hkbGenerator : public hkbNode
{
public:
	virtual void generate( const hkbContext& context, const hkbGeneratorOutput** inputs, hkbGeneratorOutput& output,
	                       float timeOffset ) const;
	virtual bool canRecycleOutput() const;
	virtual void updateSync( const hkbContext& context );
	virtual void setLocalTime( const hkbContext& context, float localTime );
	virtual void startEcho( float duration );
	virtual void preUpdate( const hkbContext& context, float timestep );
	virtual void computePartitionInfo( const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& children,
	                                   const hkbContext& context );

	hkbGeneratorPartitionInfo m_partitionInfo;                               // 0x50
	hkbGeneratorSyncInfo* m_syncInfo;                                        // 0x78
	hkUint32 m_generatorFlags;                                              // 0x80
};

class hkbTransitionEffect : public hkbGenerator
{
public:
	virtual bool isDone();                                                   // 0xf0
	virtual float getFromGeneratorBlendOutTime();
	virtual float getToGeneratorBlendInTime();
	virtual void setParentStateMachine( const hkbContext& context, const hkbStateMachine* stateMachine );
	virtual void computePatchedBindings( const hkbContext& context, const hkbBehaviorGraph& behavior );

	hkInt8 m_selfTransitionMode;                                             // 0x88
	hkInt8 m_eventMode;                                                      // 0x89
	hkInt8 m_defaultEventMode;                                               // 0x8a
	hkRefPtr<hkReferencedObject> m_patchedBindingInfo;                       // 0x90
	hkbGenerator* m_fromGenerator;                                           // 0x98
	hkbGenerator* m_toGenerator;                                             // 0xa0
};

class hkbStateMachine
{
public:
	struct TransitionInfoReference
	{
		TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

		hkInt16 m_fromStateIndex;
		hkInt16 m_transitionIndex;
		hkInt16 m_stateMachineId;
	};

	struct ActiveTransitionInfo
	{
		ActiveTransitionInfo();
		~ActiveTransitionInfo();

		hkbTransitionEffect* m_transitionEffect;                              // 0x00
		hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;       // 0x08
		TransitionInfoReference m_transitionInfoReference;                   // 0x10
		TransitionInfoReference m_transitionInfoReferenceForTE;              // 0x16
		int m_fromStateId;                                                   // 0x1c
		int m_toStateId;                                                     // 0x20
		hkBool m_isReturnToPreviousState;                                    // 0x24
	};
};

inline hkbStateMachine::ActiveTransitionInfo::ActiveTransitionInfo()
	: m_transitionEffectInternalStateInfo(0)
{
}

class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;     // 0x10
	hkUint64 m_userData;                                                     // 0x20
	hkInt16 m_currentLod;                                                    // 0x28
	hkInt16 m_numTracksInLod;                                                // 0x2a
	hkbGeneratorOutput* m_generatorOutput;                                   // 0x30
	hkStringPtr m_name;                                                      // 0x38
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                              // 0x40
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                        // 0x48
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;      // 0x50
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;                                // 0x58
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;                                // 0x60
	hkRefPtr<hkbDockingDriver> m_dockingDriver;                              // 0x68
	hkRefPtr<hkReferencedObject> m_aiControlDriver;                          // 0x70
	hkRefPtr<hkbCharacterSetup> m_setup;                                     // 0x78
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                              // 0x80
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
	hkbNode* getNodeClone( hkbNode* node ) const;
	hkUint16 getUniqueIdForTransitionEffect();
	void requestUpdateActiveNodes( const hkbContext& context, hkbNode* node, bool includeChildren );
};

class hkbManualSelectorGenerator : public hkbGenerator
{
public:
	virtual void update( const hkbContext& context, float timestep );
private:
	// src: PC_PDB_2019 0x141eedf00
	hkInt16 getSelectedGeneratorIndex( const hkbContext& context );

public:
	hkArray<hkbGenerator*, hkContainerHeapAllocator> m_generators;          // 0x88
	hkInt16 m_selectedGeneratorIndex;                                        // 0x98
	hkRefPtr<hkbCustomIdSelector> m_indexSelector;                           // 0xa0
	hkBool m_selectedIndexCanChangeAfterActivate;                            // 0xa8
	hkbTransitionEffect* m_generatorChangedTransitionEffect;                  // 0xb0
	hkInt16 m_currentGeneratorIndex;                                         // 0xb8
	hkInt16 m_generatorIndexAtActivate;                                      // 0xba
	hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;   // 0xc0
};

void hkbManualSelectorGenerator::update( const hkbContext& context, float timestep )  // src: PC_PDB_2019 0x141eed110
{
	// src: reasoned from the context root and character fallback.
	const auto getRootBehavior = [&context]() -> hkbBehaviorGraph*
	{
		hkbBehaviorGraph* behavior = context.m_rootBehavior;
		if ( behavior )
		{
			return behavior;
		}
		return context.m_character->m_behaviorGraph;
	};

	// Drop the active transitions whose effect has left the graph or has finished playing.
	for ( int i = m_activeTransitions.getSize() - 1; i >= 0; --i )
	{
		hkbTransitionEffect* transitionEffect = m_activeTransitions[i].m_transitionEffect;
		hkbBehaviorGraph* rootBehavior = context.m_rootBehavior;
		if ( !rootBehavior )
		{
			rootBehavior = context.m_character->m_behaviorGraph;
		}

		hkbNode* transitionEffectClone = rootBehavior->getNodeClone( transitionEffect );
		if ( transitionEffectClone == 0
			|| transitionEffectClone->m_nodeInfo == 0
			|| !transitionEffectClone->m_nodeInfo->isActive()
			|| transitionEffect->isDone() )
		{
			// The transition is gone: shift the from state ids of the transitions behind it.
			for ( int j = 0; j < m_activeTransitions.getSize(); ++j )
			{
				if ( i != j )
				{
					int fromStateId = m_activeTransitions[j].m_fromStateId;
					if ( fromStateId == -1 - i )
					{
						m_activeTransitions[j].m_fromStateId = m_activeTransitions[i].m_toStateId;
					}
					else if ( -1 - i > fromStateId )
					{
						m_activeTransitions[j].m_fromStateId = fromStateId + 1;
					}
				}
			}

			m_activeTransitions.removeAtAndCopy( i );

			getRootBehavior()->requestUpdateActiveNodes( context, this, true );
		}
	}

	// Start a transition effect when the selected generator changed during this frame.
	int previousGeneratorIndex = m_currentGeneratorIndex;
	if ( m_selectedIndexCanChangeAfterActivate )
	{
		m_currentGeneratorIndex = getSelectedGeneratorIndex( context );
	}
	if ( previousGeneratorIndex == m_currentGeneratorIndex )
	{
		return;
	}

	if ( hkbTransitionEffect* transitionEffect = m_generatorChangedTransitionEffect )
	{
		hkbBehaviorGraph* rootBehavior = getRootBehavior();
		hkbTransitionEffect* transitionEffectClone =
			static_cast<hkbTransitionEffect*>( transitionEffect->cloneNode( *rootBehavior ) );

		hkbGenerator* fromGenerator;
		if ( m_activeTransitions.getSize() > 0 )
		{
			fromGenerator = m_activeTransitions.back().m_transitionEffect;
		}
		else
		{
			fromGenerator = m_generators[previousGeneratorIndex];
		}
		hkbGenerator* toGenerator = m_generators[m_currentGeneratorIndex];
		transitionEffectClone->m_fromGenerator = fromGenerator;
		transitionEffectClone->m_toGenerator = toGenerator;

		transitionEffectClone->m_id = getRootBehavior()->getUniqueIdForTransitionEffect();

		hkbStateMachine::ActiveTransitionInfo& activeTransition = m_activeTransitions.expandOne();
		if ( m_activeTransitions.getSize() > 1 )
		{
			activeTransition.m_fromStateId = 1 - m_activeTransitions.getSize();
		}
		else
		{
			activeTransition.m_fromStateId = previousGeneratorIndex;
		}
		// Q14: Save the destination state before assigning the transition effect.
		const int toStateId = m_currentGeneratorIndex;
		activeTransition.m_transitionEffect = transitionEffectClone;
		activeTransition.m_toStateId = toStateId;
		getRootBehavior()->requestUpdateActiveNodes( context, this, true );
		return;
	}

	getRootBehavior()->requestUpdateActiveNodes( context, this, true );
}
