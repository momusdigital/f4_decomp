#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkbContext.h"
#include "havok_base.h"

extern const char str_null_2[];
extern const char str_Generator_Clip_hkbClipGenerator_cpp[];
extern const char str_Invalid_clip_generator_detected_behavior[];
extern const char str_s_s_s_Animation_control_exists_but_bindi[];
extern hkError* hkSingleton_hkError_s_instance;

class hkaSkeletonMapper;
class hkbGeneratorOutput;

// src: PDB 1.10.155
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;
};

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    hkArray<hkbAnimationBindingWithTriggers*> m_bindings;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    const hkaSkeletonMapper* getRetargetingSkeletonMapper(const char* skeletonName) const;

    hkArray<hkRefPtr<const hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
};

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<class hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    class hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
    struct PartitionInfo
    {
        unsigned int m_boneMask[8];
        unsigned int m_partitionMask[1];
        short m_numBones;
        short m_numMaxPartitions;
    };

    PartitionInfo m_partitionInfo;
    class hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
};

class hkbBehaviorGraph : public hkbGenerator {};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<class hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<class hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<class hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<class hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<class hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<class hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<class hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkbClipTriggerArray(const hkbClipTriggerArray& triggers);

private:
    hkArray<class hkbClipTrigger> m_triggers;
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    void setAnimationBinding(const hkaAnimationBinding* binding);

    float m_localTime;
    float m_weight;
    hkArray<unsigned char> m_transformTrackWeights;
    hkArray<unsigned char> m_floatTrackWeights;
    hkRefPtr<const hkaAnimationBinding> m_binding;
    hkArray<class hkaAnimationControlListener*> m_listeners;
    float m_motionTrackWeight;
};

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaDefaultAnimationControlMapperData(const hkaSkeletonMapper* mapper, const hkaAnimationBinding* binding);

private:
    const hkaSkeletonMapper* m_mapper;
    hkArray<short> m_srcBoneToTrackIndices;
    hkArray<short> m_dstBoneToTrackIndices;
    hkArray<short> m_dstTrackToBoneIndices;
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    hkaDefaultAnimationControl(const hkaAnimationBinding* binding, hkBool startEnabled, int maxCycles);

private:
    float m_masterWeight;
    float m_playbackSpeed;
    unsigned int m_overflowCount;
    unsigned int m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    float m_easeInvDuration;
    float m_easeT;
    int m_easeStatus;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    hkArray<class hkaDefaultAnimationControlListener*> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

class hkbClipGenerator : public hkbGenerator
{
public:
    virtual void activate(const hkbContext& context);

private:
    void activateInternal();
    void addTriggersFromBindingSet(const hkbContext& context, hkbAnimationBindingWithTriggers* binding);

    hkStringPtr m_animationBundleName;
    hkStringPtr m_animationName;
    hkRefPtr<hkbClipTriggerArray> m_triggers;
    unsigned int m_userPartitionMask;
    float m_cropStartAmountLocalTime;
    float m_cropEndAmountLocalTime;
    float m_startTime;
    float m_playbackSpeed;
    float m_enforcedDuration;
    float m_userControlledTimeFraction;
    short m_animationBindingIndex;
    signed char m_mode;
    char m_flags;
    hkArray<void*> m_animDatas;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;
    hkaDefaultAnimationControlMapperData* m_mapperData;
    const hkaAnimationBinding* m_binding;
};

class IAnimationClipLoaderSingleton
{
public:
    virtual ~IAnimationClipLoaderSingleton();
    virtual hkbAnimationBindingWithTriggers* GetBindingForClipGeneratorImpl(const hkbContext&, hkbClipGenerator*);
    virtual hkbAnimationBindingWithTriggers* GetBindingForDynamicClipImpl(const hkbContext&, hkbClipGenerator*);
};

extern IAnimationClipLoaderSingleton* IAnimationClipLoaderSingleton_pInstance;

void hkReferencedObject_removeReference(const hkReferencedObject* object);
void hkReferencedObject_addReference(const hkReferencedObject* object);
hkbAnimationBindingWithTriggers* getDefaultAnimation(const hkbContext& context, hkbClipGenerator* clip);

static_assert(sizeof(hkbGenerator) == 0x88, "hkbGenerator layout");
static_assert(sizeof(hkbClipTriggerArray) == 0x20, "hkbClipTriggerArray layout");
static_assert(sizeof(hkaDefaultAnimationControl) == 0xc0, "hkaDefaultAnimationControl layout");
static_assert(sizeof(hkaDefaultAnimationControlMapperData) == 0x48, "mapper data layout");

inline hkbBehaviorGraph* GetRootBehavior(const hkbContext& context)
{
    return context.m_rootBehavior ? context.m_rootBehavior : context.m_character->m_behaviorGraph.val();
}

// src: PC_PDB_2019 0x1418aa790
void hkbClipGenerator::activate(const hkbContext& context)
{
    const hkbCharacterSetup* setup = context.m_character->m_setup.val();
    m_originalTriggers = m_triggers;
    if (m_triggers.val()) {
        m_triggers.setAndDontIncrementRefCount(new hkbClipTriggerArray(*m_triggers));
    }

    const short bindingIndex = m_animationBindingIndex;
    const hkUlong externalClip = 4;
    const hkUlong dynamicClip = 8;
    if (bindingIndex == -1 && m_userData != externalClip && m_userData != dynamicClip) {
        if (!m_animationControl.val()) {
            hkStringBuf errStr;
            errStr.printf(str_Invalid_clip_generator_detected_behavior, GetRootBehavior(context) ? GetRootBehavior(context)->m_name.cString() : str_null_2,
                          m_name.cString(), m_animationName.cString());
            hkSingleton_hkError_s_instance->message(hkError::MESSAGE_WARNING, static_cast<int>(0xa781b89f), errStr.cString(),
                                   str_Generator_Clip_hkbClipGenerator_cpp, 342);
            m_animationControl.setAndDontIncrementRefCount(new hkaDefaultAnimationControl(m_binding, true, -1));
        }

        if (!m_animationControl->m_binding.val()) {
            m_animationBindingIndex = -2;
            hkbAnimationBindingWithTriggers* fallback = getDefaultAnimation(context, this);
            m_animationControl->setAnimationBinding(fallback->m_binding.val());
            addTriggersFromBindingSet(context, fallback);
            hkReferencedObject_removeReference(fallback);
        }

        if (!m_animationControl->m_binding.val()) {
            hkStringBuf errStr;
            errStr.printf(str_s_s_s_Animation_control_exists_but_bindi, GetRootBehavior(context) ? GetRootBehavior(context)->m_name.cString() : str_null_2,
                          m_name.cString(), m_animationName.cString());
            hkSingleton_hkError_s_instance->message(hkError::MESSAGE_WARNING, static_cast<int>(0xa781b89f), errStr.cString(),
                                   str_Generator_Clip_hkbClipGenerator_cpp, 363);
        }
    } else {
        hkbAnimationBindingSet* bindingSet = context.m_character->m_animationBindingSet.val();
        if (!bindingSet) {
            bindingSet = context.m_character->m_setup.val()
                ? context.m_character->m_setup->m_animationBindingSet.val() : nullptr;
        }

        hkbAnimationBindingWithTriggers* binding = nullptr;
        if (m_userData == dynamicClip) {
            if (IAnimationClipLoaderSingleton_pInstance) {
                binding = IAnimationClipLoaderSingleton_pInstance->GetBindingForDynamicClipImpl(context, this);
            }
        } else if (m_userData != externalClip) {
            if (bindingIndex < bindingSet->m_bindings.getSize() &&
                (binding = bindingSet->m_bindings[bindingIndex])->m_binding.val()) {
                hkReferencedObject_addReference(binding);
            } else {
                binding = getDefaultAnimation(context, this);
            }
        } else if (IAnimationClipLoaderSingleton_pInstance) {
            binding = IAnimationClipLoaderSingleton_pInstance->GetBindingForClipGeneratorImpl(context, this);
        }

        if (!binding) {
            binding = getDefaultAnimation(context, this);
        }
        m_animationControl.setAndDontIncrementRefCount(new hkaDefaultAnimationControl(binding->m_binding.val(), true, 2));
        addTriggersFromBindingSet(context, binding);
        if (m_userData != externalClip && m_userData != dynamicClip) {
            binding->removeReference();
        }
    }

    const hkaAnimationBinding* activeBinding = m_animationControl->m_binding.val();
    m_binding = activeBinding;
    if (activeBinding && activeBinding->m_originalSkeletonName.cString() && setup->m_animationSkeleton.val() &&
        hkString::strCmp(setup->m_animationSkeleton->m_name.cString(), activeBinding->m_originalSkeletonName.cString())) {
        const hkaSkeletonMapper* mapper = setup->getRetargetingSkeletonMapper(activeBinding->m_originalSkeletonName.cString());
        if (mapper) {
            m_mapperData = new hkaDefaultAnimationControlMapperData(mapper, activeBinding);
        }
    }
    activateInternal();
}
