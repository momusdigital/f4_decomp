// src/f4staging/f4blk_140aa0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x140aaa290
namespace f4m_140aaa290 {
// src: PC_PDB_2019 0x140aaa290 (Game/Interface/HUD/HUDRadiationModel.cpp)
// HUDRadiationModel::~HUDRadiationModel: unregisters from the end-load-game and active-effect events, then destroys the
// damage arrays, the value event sources and the sound threshold array.

// BSTArrayBase::~BSTArrayBase (not declared in BSTArray.h yet)
void FUN_141b10fc0(BSTArrayBase* apArray);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (8-byte damage record)
struct PlayerRadiationDamageData
{
    float fAmount;     // 00
    float fTime;       // 04
};

template <>
BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::~BSTArray();

// src: PC_PDB_2019 (BSTEventSink<T>)
template <class T>
class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& aEvent, BSTEventSource<T>* apSource) = 0;
};

// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<T>* apSink);
};

struct EndLoadGameEvent;

// src: PC_PDB_2019 (BSTGlobalEvent::EventSource<T>: the global event's source after its vtable and lock)
class EndLoadGameEventSource
{
public:
    void* pVtable;                               // 00
    char unk08[0x10 - 0x08];
    BSTEventSource<EndLoadGameEvent> kSource;    // 10
};

// BSTGlobalEvent::EventSource<EndLoadGameEvent>::pInstance
extern EndLoadGameEventSource* DAT_145a60490;

// src: PC_PDB_2019
struct PlayerActiveEffectChanged
{
    struct Event;
};

// PlayerActiveEffectChanged::UnregisterSink (not bound yet)
void FUN_140e96ef0(BSTEventSink<PlayerActiveEffectChanged::Event>* apSink);

// src: PC_PDB_2019 (BSTValueEventSource<T>)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    char unk08[0x18 - 0x08];
};

struct CurrentRadsDisplayMagnitude;
struct CurrentRadsPercentOfLethal;
struct CurrentRadiationSourceCount;

// src: PC_PDB_2019 (BSStaticStringT<N>)
template <int N>
class BSStaticStringT
{
public:
    ~BSStaticStringT()
    {
        if (pString)
            pString = 0;
    }

    char cBuffer[0x18];       // 00
    const char* pString;      // 18
    unsigned int uiLength;    // 20
};

// src: PC_PDB_2019 (CountdownTimer)
struct CountdownTimer
{
    float fStart;       // 00
    float fRemaining;   // 04
    char unk08[0x18 - 0x08];
};

// src: PC_PDB_2019
class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>
{
public:
    virtual ~HUDRadiationModel();
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& aEvent,
                                              BSTEventSource<PlayerActiveEffectChanged::Event>* apSource);
    virtual BSEventNotifyControl ProcessEvent(const EndLoadGameEvent& aEvent, BSTEventSource<EndLoadGameEvent>* apSource);

    BSStaticStringT<22> CurrentRadiationSoundString;                                     // 010
    BSTSmallArray<float, 26> RadSoundTierThresholds;                                     // 038
    BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;                 // 0b0
    BSTValueEventSource<CurrentRadsPercentOfLethal> CurrentPlayerRadsPercent;            // 0c8
    BSTValueEventSource<CurrentRadiationSourceCount> EnvironmentalRadiationSourceCount;  // 0e0
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;                   // 0f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;                       // 188
    CountdownTimer RadsSoundTimer;                                                       // 218
    CountdownTimer RadWarningDisplayTimer;                                               // 230
    CountdownTimer IngestionRadiationTimer;                                              // 248
    BSSoundHandle RadsSoundHndl;                                                         // 260
    unsigned int CurrSoundTier;                                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                                 // 26c
};

HUDRadiationModel::~HUDRadiationModel()
{
    if (DAT_145a60490)
        DAT_145a60490->kSource.UnregisterSink(this);
    FUN_140e96ef0(this);
}
}   // namespace f4m_140aaa290

// @f4 0x140aaa960
namespace f4m_140aaa960 {
class ActorValueInfo;
class ActorValue {
public:
    void* precedingValues[0x300 / sizeof(void*)];
    ActorValueInfo* ingestionResistance;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class EffectSetting {
public:
    const ActorValueInfo* GetResistanceVariable() const;

    bool UsesResistanceVariable(const ActorValueInfo* resistance) const {
        return resistance == GetResistanceVariable();
    }
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
};

struct PlayerRadiationDamageData {
    ActiveEffect* effect;

    bool IsIngestionEffect() const {
        bool isIngestion = false;
        if (effect) {
            const EffectSetting* setting = effect->QEffectSetting();
            isIngestion = setting->UsesResistanceVariable(
                BSTSingletonImplicit<ActorValue>::QInstance().ingestionResistance);
        }
        return isIngestion;
    }

    bool operator==(const PlayerRadiationDamageData& other) const { return effect == other.effect; }
};

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
protected:
    enum { kInlineStorage = 0x80000000u };
    uint32_t capacityAndFlags;
    union {
        unsigned char inlineStorage[InlineBytes];
        void* heapStorage;
    };

    const void* GetData() const {
        return capacityAndFlags & kInlineStorage ? static_cast<const void*>(inlineStorage) : heapStorage;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T&);
    void Clear(bool);

    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->GetData())[index]; }
};

template <class T, class Allocator>
uint32_t FindEffect(const BSTArray<T, Allocator>& effects, const T& effect)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < effects.size && found == uint32_t(-1); ++index) {
        if (effects[index] == effect) {
            found = index;
        }
    }
    return found;
}

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;
extern uint64_t DAT_145b5b6d8;

struct RadiationDisplayTimer {
    uint64_t start;
    uint64_t expiry;
    bool active;

    void Start(uint32_t duration) {
        start = DAT_145b5b6d8;
        expiry = DAT_145b5b6d8 + duration;
        active = true;
    }
};

class HUDRadiationModel {
    void AddActiveEffect(const PlayerRadiationDamageData&);

    void* modelStorage[0xf8 / sizeof(void*)];
    BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> > activeEffects;
    BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> > ingestionEffects;
    RadiationDisplayTimer otherTimers[2];
    RadiationDisplayTimer ingestionTimer;
    uint32_t soundState;
    uint32_t displayState;
    uint32_t pendingState;
    BSSpinLock effectsLock;
};

// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& data)
{
    BSAutoLock<BSSpinLock> lock(effectsLock);
    if (data.IsIngestionEffect()) {
        if (!bAccumulateInstantDamage.uValue.b) {
            ingestionEffects.Clear(true);
        }
        ingestionEffects.Add(data);
        ingestionTimer.Start(uInstantRadiationDisplayDurationMS.uValue.u);
        return;
    }
    if (FindEffect(activeEffects, data) == uint32_t(-1)) {
        activeEffects.Add(data);
    }
}
}   // namespace f4m_140aaa960

// @f4 0x140aaaf90
namespace f4m_140aaaf90 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class PlayerRadiationDamageData
{
public:
    float GetDamageAmount() const;

    float fAmount;
    uint32_t uiStartTime;
};

class RadiationDamageArray : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const PlayerRadiationDamageData* apEntry) : pEntry(apEntry) {}
        const PlayerRadiationDamageData& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        const PlayerRadiationDamageData* pEntry;
    };

    const PlayerRadiationDamageData* GetData() const
    {
        return static_cast<const PlayerRadiationDamageData*>((capacity & 0x80000000) ? static_cast<const void*>(local) : heap);
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }
};

class HUDRadiationModel
{
public:
    uint8_t unk000[0x188];
    RadiationDamageArray IngestionDamageA;
    uint8_t unk218[0x54];
    BSSpinLock RadiationDamageArrayLock;

private:
    float CalculateIngestionDamage();
};

// src: PC_PDB_2019 0x140aaaf90
float HUDRadiationModel::CalculateIngestionDamage()
{
    BSAutoLock<BSSpinLock> locker(RadiationDamageArrayLock);
    float total = 0.0f;
    RadiationDamageArray::const_iterator it = IngestionDamageA.begin();
    const RadiationDamageArray::const_iterator& current = it;
    RadiationDamageArray::const_iterator last = IngestionDamageA.end();
    for (; current != last; ++it)
    {
        total += (*current).GetDamageAmount();
    }
    return total;
}
}   // namespace f4m_140aaaf90
