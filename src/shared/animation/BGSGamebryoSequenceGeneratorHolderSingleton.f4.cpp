// Functions of shared/animation/BGSGamebryoSequenceGeneratorHolderSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "BSTEventSource.h"
#include "shared/BSIRagdollDriver.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "NiAVObject.h"
#include "types/NiTimeController.h"

// @f4 0x14080b090  shared/animation/BGSGamebryoSequenceGeneratorHolderSingleton.cpp:152
namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_RetrieveEventsFromSequence {
// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* string);
    // src: PC_PDB_2019 0x141b41d70
    BSFixedString(const BSFixedString& other);
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    bool operator==(const BSFixedString& other) const { return data == other.data; }
    bool operator!=(const BSFixedString& other) const { return data != other.data; }

    const void* data;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& result, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    uint32_t Hash(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.data), 0);
        return hash;
    }
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                      // 00
    Value value;                  // 08
    BSTScatterTableEntry* next;   // 10
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t unk00;  // 00
    Entry* entries;  // 08
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel : public Traits::hash_policy
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* entries, uint32_t hash, const key_type& key) const
    {
        const entry_type* result = 0;
        if (entries) {
            const entry_type* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;              // 00
    uint32_t unk08;              // 08
    uint32_t capacity;           // 0C
    uint32_t free;               // 10
    uint32_t good;               // 14
    const entry_type* sentinel;  // 18
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAtImpl(const key_type& key, value_type& value) const
    {
        const entry_type* entry = this->GetAt(allocator.entries, this->Hash(key), key);
        // The game tests the found flag as a separate bool (setne/test) before reading the value.
        bool found = entry != 0;
        if (found) {
            value = entry->value;
        }
        return found;
    }

    typename Traits::allocator_type allocator;  // 20
};

// src: PC_PDB_2019
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    bool GetAt(const Key& key, Value& value) const { return this->GetAtImpl(key, value); }
};

// src: PC_PDB_2019 (class name)
class hkLoader : public hkReferencedObject
{
public:
    uint64_t m_loadedData_m_data;  // 10
    uint64_t unk18;  // 18
};

// src: PC_PDB_2019 (class name)
class BSAnimationDBData
{
public:
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

namespace BShkbHkxDB
{
    // src: PC_PDB_2019 (class name)
    class hkxDBData : public hkLoader
    {
    };

    // src: PC_PDB_2019 (class name)
    class ProjectDBData : public hkxDBData, public BSAnimationDBData
    {
    public:
        uint64_t unk030;  // 030
        uint64_t unk038;  // 038
        uint64_t unk040;  // 040
        uint64_t unk048;  // 048
        uint64_t unk050;  // 050
        uint64_t unk058;  // 058
        uint64_t unk060;  // 060
        uint64_t unk068;  // 068
        uint64_t unk070;  // 070
        uint64_t unk078;  // 078
        uint64_t unk080;  // 080
        uint64_t unk088;  // 088
        uint64_t unk090;  // 090
        uint64_t unk098;  // 098
        uint64_t unk0A0;  // 0A0
        BSTHashMap<BSFixedString, int> eventNameToID;  // A8  src: reasoned name
    };
}


struct BSActiveGraphIfInactiveEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;



// src: PC_PDB_2019 (class name)
class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent>
{
public:
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t CharacterInstance_m_nearbyCharacters_m_data;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t CharacterInstance_m_userData;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t CharacterInstance_m_generatorOutput;  // 1F8
    uint64_t CharacterInstance_m_name_m_stringAndFlag;  // 200
    uint64_t CharacterInstance_m_ragdollDriver_m_pntr;  // 208
    uint64_t CharacterInstance_m_ragdollInterface_m_pntr;  // 210
    uint64_t CharacterInstance_m_characterControllerDriver_m_pntr;  // 218
    uint64_t CharacterInstance_m_footIkDriver_m_pntr;  // 220
    uint64_t CharacterInstance_m_handIkDriver_m_pntr;  // 228
    uint64_t CharacterInstance_m_dockingDriver_m_pntr;  // 230
    uint64_t CharacterInstance_m_aiControlDriver_m_pntr;  // 238
    uint64_t CharacterInstance_m_setup_m_pntr;  // 240
    uint64_t CharacterInstance_m_behaviorGraph_m_pntr;  // 248
    uint64_t CharacterInstance_m_projectData_m_pntr;  // 250
    uint64_t CharacterInstance_m_animationBindingSet_m_pntr;  // 258
    uint64_t CharacterInstance_m_spatialQueryInterface;  // 260
    uint64_t CharacterInstance_m_world;  // 268
    uint64_t CharacterInstance_m_boneAttachments_m_data;  // 270
    uint64_t unk278;  // 278
    uint64_t CharacterInstance_m_eventQueue;  // 280
    uint64_t CharacterInstance_m_characterLuaState;  // 288
    uint64_t CharacterInstance_m_assetManager;  // 290
    uint64_t unk298;  // 298
    uint64_t BoneMappingA_pBuffer;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t NonTransControllerA_pBuffer;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t BoneLODA_pBuffer;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t fInterpolationTimeOffsetA;  // 350
    uint64_t unk358;  // 358
    uint64_t ProjectName_pData;  // 360
    uint64_t ProjectHandle_pEntry;  // 368
    BShkbHkxDB::ProjectDBData* pProjectDBData;  // 370  src: reasoned name
};

// src: PC_PDB_2019 (class name)
class NiTextKey
{
public:
    float m_fTime;          // 00
    BSFixedString m_kText;  // 08
};

// src: PC_PDB_2019 (class name)
class NiTextKeyExtraData : public NiExtraData
{
public:
    unsigned int m_uiNumKeys;  // 18
    NiTextKey* m_pKeys;        // 20
};

// src: PC_PDB_2019 (class name)
class NiControllerSequence : public NiObject
{
public:
    uint64_t m_kName_pData;  // 010
    uint64_t unk018;  // 018
    uint64_t m_pkInterpArray;  // 020
    uint64_t m_pkIDTagArray;  // 028
    uint64_t unk030;  // 030
    NiTextKeyExtraData* m_spTextKeys;  // 38
};

// src: PC_PDB_2019 (class name)
class hkbEventPayload : public hkReferencedObject
{
};

// src: PC_PDB_2019 (class name)
class hkbEventBase
{
public:
    int m_id;                             // 00
    hkRefPtr<hkbEventPayload> m_payload;  // 08
};

// src: PC_PDB_2019 (class name)
class hkbEventProperty : public hkbEventBase
{
};

// src: PC_PDB_2019 (class name)
class BGSGamebryoSequenceTrigger
{
public:
    // src: PC_PDB_2019 0x14171d6f0
    BGSGamebryoSequenceTrigger(float afTime, int aiEventID);
    // src: PC_PDB_2019 0x14171d710
    BGSGamebryoSequenceTrigger(float afTime, int aiEventID, const char* apPayload);
    // src: PC_PDB_2019 0x14171d840
    BGSGamebryoSequenceTrigger(const BGSGamebryoSequenceTrigger& arCopy);

    float fTime;             // 00
    hkbEventProperty kEvent;  // 08
};

// src: PC_PDB_2019 (class name)
class BGSGamebryoSequenceGeneratorHolderSingleton
{
protected:
    void RetrieveEventsFromSequence(const BShkbAnimationGraph& arhkbAnimationGraph, const NiControllerSequence& arSequence, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>& arEventA);
};

// src: PC_PDB_2019 0x14080b090
void BGSGamebryoSequenceGeneratorHolderSingleton::RetrieveEventsFromSequence(const BShkbAnimationGraph& arhkbAnimationGraph, const NiControllerSequence& arSequence, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>& arEventA)
{
    const BShkbHkxDB::ProjectDBData* pProjectDBData = arhkbAnimationGraph.pProjectDBData;
    const NiTextKeyExtraData* pTextKeys = arSequence.m_spTextKeys;
    // The game null-checks the map address itself after offsetting the project data pointer.
    const BSTHashMap<BSFixedString, int>* pEventMap = pProjectDBData ? &pProjectDBData->eventNameToID : 0;
    if (pEventMap && pTextKeys) {
        unsigned int uiNumKeys = pTextKeys->m_uiNumKeys;
        const NiTextKey* pKeys = pTextKeys->m_pKeys;
        if (pKeys) {
            for (unsigned int i = 0; i < uiNumKeys; ++i) {
                BSFixedString textToCompare(pKeys[i].m_kText);
                int iEventID;
                if (pEventMap->GetAt(textToCompare, iEventID)) {
                    arEventA.pushBack(BGSGamebryoSequenceTrigger(pKeys[i].m_fTime, iEventID));
                } else {
                    const char* pSplit = strchr(pKeys[i].m_kText.QString(), '.');
                    if (pSplit) {
                        char eventName[260];  // MAX_PATH: the game's frame reserves 0x110 bytes for it
                        size_t uiLength = pSplit - pKeys[i].m_kText.QString();
                        strncpy_s(eventName, uiLength + 1, pKeys[i].m_kText.QString(), uiLength);
                        eventName[pSplit - pKeys[i].m_kText.QString()] = '\0';
                        BSFixedString splitToCompare(eventName);
                        if (pEventMap->GetAt(splitToCompare, iEventID)) {
                            arEventA.pushBack(BGSGamebryoSequenceTrigger(pKeys[i].m_fTime, iEventID, pSplit + 1));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingleton_RetrieveEventsFromSequence

// @f4 0x14080b430  shared/animation/BGSGamebryoSequenceGeneratorHolderSingleton.cpp:53
namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_bbf62e76_operator_call {
struct NiControllerSequence;

struct BGSGamebryoSequenceGenerator
{
    uint8_t pad0[0x30];
    NiControllerSequence* seq;
    uint8_t pad38[0x50];
    char* m_pSequence;
    uint8_t pad90[0x25];
    uint8_t m_bLooping;
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x3c8];
    uint8_t bControlsGamebryoAnimation;
};

struct NiController
{
    virtual void Unk_00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Deactivate(float, int);
};

struct NiControllerManager
{
    uint8_t pad0[0x10];
    uint16_t m_uFlags;
    uint8_t pad12[0x4e];
    NiController** m_controllers;
    uint32_t pad68;
    uint32_t m_controllerCount;
};

struct NiControllerSequence
{
    uint8_t pad0[0x8];
    long refCount;
    uint8_t padc[0x34];
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    uint8_t pad50[0x1c];
    uint32_t m_uState;
};

extern float real_3f800000;
void* BSFixedString_ctor_char(void*, const char*);
void BSFixedString_dtor(void*);

struct MyFixedString
{
    void* pData;
    MyFixedString() {}
    ~MyFixedString() { BSFixedString_dtor(this); }
};

extern "C" NiControllerSequence* NiControllerManager_GetSequenceByName(NiControllerManager*, void*);
void BGSGamebryoSequenceGeneratorHolderSingleton_RetrieveEventsFromSequence(void*, BShkbAnimationGraph*, NiControllerSequence*, void*);
NiControllerManager* NiControllerManager_GetNiControllerManager(NiAVObject*);
extern "C" uint8_t NiControllerSequence_Activate(NiControllerSequence*, uint8_t, uint8_t, float, float, void*, uint8_t);

struct Lambda
{
    BGSGamebryoSequenceGenerator* pGen;
    BShkbAnimationGraph** ppGraph;
    float* pDuration;
    void* pThis;
    void* pEvents;
    uint8_t* pFound;

    int BGSGamebryoSequenceGeneratorHolderSingle_lambda_bbf62e76_operator_call(NiAVObject* apObj) const;
};

int Lambda::BGSGamebryoSequenceGeneratorHolderSingle_lambda_bbf62e76_operator_call(NiAVObject* apObj) const
{
    NiControllerManager* mgr = NiControllerManager_GetNiControllerManager(apObj);
    NiControllerSequence* seq = mgr ? NiControllerManager_GetSequenceByName(mgr, BSFixedString_ctor_char(&MyFixedString(), pGen->m_pSequence)) : 0;
    if (seq != 0)
    {
        uint16_t flags = mgr->m_uFlags;
        if (((uint8_t)(flags >> 3) & 1) != 0)
        {
            mgr->m_uFlags = flags & 0xfff7;
            for (uint32_t i = 0; i < mgr->m_controllerCount; ++i)
            {
                mgr->m_controllers[i]->Deactivate(0.0f, 0);
            }
        }
        _InterlockedIncrement(&seq->refCount);
        NiControllerSequence_Activate(seq, 0, 1, real_3f800000, 0.0f, 0, 0);
        seq->m_uState = 0;
        pGen->seq = seq;
        pGen->m_bLooping = (seq->m_eCycleType == NiTimeController::LOOP);
        (*ppGraph)->bControlsGamebryoAnimation = 1;
        *pDuration = (seq->m_fEndKeyTime - seq->m_fBeginKeyTime) / seq->m_fFrequency;
        BGSGamebryoSequenceGeneratorHolderSingleton_RetrieveEventsFromSequence(pThis, *ppGraph, seq, pEvents);
        *pFound = 1;
    }
    return *pFound != 0;
}
}   // namespace ns_BGSGamebryoSequenceGeneratorHolderSingle_lambda_bbf62e76_operator_call
