// src/f4staging/f4blk_1409c0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <new>

// @f4 0x1409c4630
namespace f4m_1409c4630 {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString() {}
    BSFixedString(const BSFixedString&);
    ~BSFixedString() throw();
    BSStringPool::Entry* pData;
};

class LipSynchAnim
{
public:
    unsigned frameCount;
    int uiUnknown04;
    unsigned channelCount;
};

namespace LipSynchAnimDB { struct DBTraits; }
namespace BSResource
{
    class Stream;
    struct FileID { unsigned file, extension; };
    struct ID : FileID { unsigned uiDir; };
    struct EntryBase
    {
        ID id;
        volatile unsigned control;
        Stream* stream;
    };
    template<class T, class Args> class Entry : public EntryBase
    {
    public:
        Entry* next;
        T resource;
    };
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType
    {
    public:
        T* entry;
    };
}
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs LipArgs;
typedef BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, LipArgs>, LipDB> LipHandle;

namespace FaceEmotionalIdles
{
    struct InstanceData
    {
        InstanceData();
        ~InstanceData() throw();
        unsigned handle;
    };
}

namespace BSFaceGenAnimationUtils
{
    struct UpdateChannelsFromLipFile
    {
        UpdateChannelsFromLipFile(const LipHandle&, BSSoundHandle, float*, unsigned, float);
        const LipHandle& lip;
        BSSoundHandle sound;
        float* channels;
        float* emotionalChannels;
        unsigned channelCount;
        float time;
        float fadeIn;
        float fadeOut;
        unsigned sex;
    };
    enum UpdateFromLipResult { kUpdated = 0 };
    UpdateFromLipResult UpdateChannelsFromLip(UpdateChannelsFromLipFile&, float,
        const FaceEmotionalIdles::InstanceData&);
}

namespace AnimationSystemUtils
{
    template<class T> struct SetGraphVariableFunctor
    {
        SetGraphVariableFunctor() {}
        SetGraphVariableFunctor(const BSFixedString& variableName, const T& variableValue)
            : name(variableName), value(variableValue), success(true) {}
        BSFixedString name;
        T value;
        bool success;
    };
}

class BSAnimationGraphManager
{
public:
    template<class F> void ForEachAnimationGraph(F&);
};

namespace
{
    struct EachGraphMgrFunctor
    {
        AnimationSystemUtils::SetGraphVariableFunctor<float>& setFunctor;
    };

    struct SetStorage
    {
        void* p;
        unsigned char bytes[sizeof(AnimationSystemUtils::SetGraphVariableFunctor<float>) - sizeof(void*)];
        ~SetStorage() throw() {}
    };

    struct NMFM_InternalInstanceData
    {
        NMFM_InternalInstanceData* next;
        BSAnimationGraphManager* manager;
        float* channels;
        BSFixedString* names;
        LipHandle lip;
        BSSoundHandle sound;
        unsigned channelCount;
        float time;
    };
}

extern NMFM_InternalInstanceData* DAT_145a5e410;
void FUN_1409c5010(BSAnimationGraphManager*, EachGraphMgrFunctor&);

namespace NonMorphFaceManagement
{
     
    // src: PC_PDB_2019 0x1409c4630
    void Update(float afDeltaTime)
    {
        using namespace BSFaceGenAnimationUtils;
        NMFM_InternalInstanceData* data = DAT_145a5e410;
        for (; data; data = data->next)
        {
            if (!data->lip.entry)
                continue;
            unsigned state = data->lip.entry->control & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000)
                continue;
            if (data->lip.entry->resource->channelCount != data->channelCount)
                continue;

            UpdateChannelsFromLipFile update(data->lip, data->sound, data->channels,
                data->channelCount, data->time);
            FaceEmotionalIdles::InstanceData unusedEmotional;
            bool changed = UpdateChannelsFromLip(update, afDeltaTime, unusedEmotional) == kUpdated;
            if (!changed)
            {
                for (unsigned i = 0; i < data->channelCount; ++i)
                {
                    if (data->channels[i] != 0.0f)
                    {
                        i = data->channelCount;
                        memset(data->channels, 0, data->channelCount * sizeof(float));
                        changed = true;
                    }
                }
            }
            if (changed)
            {
                const unsigned count = data->channelCount;
                if (count)
                {
                    SetStorage storage;
                    AnimationSystemUtils::SetGraphVariableFunctor<float>& setFunctor = *reinterpret_cast<AnimationSystemUtils::SetGraphVariableFunctor<float>*>(&storage);
                    EachGraphMgrFunctor f = { setFunctor };
                    for (unsigned i = 0; i < count; ++i)
                    {
                        new (&setFunctor) AnimationSystemUtils::SetGraphVariableFunctor<float>(data->names[i], data->channels[i]);
                        data->manager->ForEachAnimationGraph(setFunctor);
                        FUN_1409c5010(data->manager, f);
                        setFunctor.name.~BSFixedString();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1409c4630
