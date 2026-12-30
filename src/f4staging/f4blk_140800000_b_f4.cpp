// src/f4staging/f4blk_140800000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x14080b090
namespace f4m_14080b090 {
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
struct BSTScatterTableDefaultKVStorage;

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
    uint64_t unk10;  // 10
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

// src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource
{
public:
    uint64_t unk000;  // 000
    uint64_t unk008;  // 008
    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;

// src: PC_PDB_2019 (class name)
class BSIRagdollDriver
{
public:
    uint64_t unk00;  // 00
};

// src: PC_PDB_2019 (class name)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;  // 00
    uint32_t unk04;     // 04
};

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
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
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
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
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
    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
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
                        char splitToCompare[260];  // MAX_PATH: the game's frame reserves 0x110 bytes for it
                        size_t uiLength = pSplit - pKeys[i].m_kText.QString();
                        strncpy_s(splitToCompare, uiLength + 1, pKeys[i].m_kText.QString(), uiLength);
                        splitToCompare[pSplit - pKeys[i].m_kText.QString()] = '\0';
                        BSFixedString eventName(splitToCompare);
                        if (pEventMap->GetAt(eventName, iEventID)) {
                            arEventA.pushBack(BGSGamebryoSequenceTrigger(pKeys[i].m_fTime, iEventID, pSplit + 1));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14080b090

// @f4 0x14080b430
namespace f4m_14080b430 {
struct NiAVObject;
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
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28(float, int);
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

extern float DAT_142c48d60;
void* FUN_141b41d40(void*, const char*);
void FUN_141b41e60(void*);

struct MyFixedString
{
    void* pData;
    MyFixedString() {}
    ~MyFixedString() { FUN_141b41e60(this); }
};

extern "C" NiControllerSequence* FUN_14013ec10(NiControllerManager*, void*);
void FUN_14080b090(void*, BShkbAnimationGraph*, NiControllerSequence*, void*);
NiControllerManager* FUN_141c0f840(NiAVObject*);
extern "C" uint8_t FUN_141c15670(NiControllerSequence*, uint8_t, uint8_t, float, float, void*, uint8_t);

struct Lambda
{
    BGSGamebryoSequenceGenerator* pGen;
    BShkbAnimationGraph** ppGraph;
    float* pDuration;
    void* pThis;
    void* pEvents;
    uint8_t* pFound;

    int FUN_14080b430(NiAVObject* apObj) const;
};

int Lambda::FUN_14080b430(NiAVObject* apObj) const
{
    NiControllerManager* mgr = FUN_141c0f840(apObj);
    NiControllerSequence* seq = mgr ? FUN_14013ec10(mgr, FUN_141b41d40(&MyFixedString(), pGen->m_pSequence)) : 0;
    if (seq != 0)
    {
        uint16_t flags = mgr->m_uFlags;
        if (((uint8_t)(flags >> 3) & 1) != 0)
        {
            mgr->m_uFlags = flags & 0xfff7;
            for (uint32_t i = 0; i < mgr->m_controllerCount; ++i)
            {
                mgr->m_controllers[i]->Unk_28(0.0f, 0);
            }
        }
        _InterlockedIncrement(&seq->refCount);
        FUN_141c15670(seq, 0, 1, DAT_142c48d60, 0.0f, 0, 0);
        seq->m_uState = 0;
        pGen->seq = seq;
        pGen->m_bLooping = (seq->m_eCycleType == 0);
        (*ppGraph)->bControlsGamebryoAnimation = 1;
        *pDuration = (seq->m_fEndKeyTime - seq->m_fBeginKeyTime) / seq->m_fFrequency;
        FUN_14080b090(pThis, *ppGraph, seq, pEvents);
        *pFound = 1;
    }
    return *pFound != 0;
}
}   // namespace f4m_14080b430
