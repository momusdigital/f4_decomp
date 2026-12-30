#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "types/ActiveEffect.h"

struct PlayerRadiationDamageData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    ~PlayerRadiationDamageData() {
        ActiveEffect* effect = spEffect.pPtr;
        if (effect && !_InterlockedDecrement(reinterpret_cast<long*>(&effect->uiRefCount)))
            delete effect;
    }
};
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[8];
    } Buffer;
    void Deallocate();
};
struct DamageStorage : BSTSmallArrayHeapAllocatorCore {
    unsigned char extendedBuffer[120];
    PlayerRadiationDamageData* QBuffer() {
        return static_cast<PlayerRadiationDamageData*>(uiUsingInternalBuffer ? &Buffer : Buffer.heap);
    }
};
struct DamageArray : DamageStorage, BSTArrayBase {
    __forceinline void Clear() {
        if (QBuffer()) {
            unsigned count = size;
            PlayerRadiationDamageData* damage = QBuffer();
            if (count) {
                size_t remaining = count;
                do {
                    damage->~PlayerRadiationDamageData();
                    ++damage;
                } while (--remaining);
            }
            Deallocate();
            size = 0;
        }
    }
};

extern unsigned __int64 appTimer_uiLastTime;
extern unsigned uRadWarningDisplayTimeMS_uValue_str;
struct CountdownTimer {
    unsigned __int64 StartTime, EndTime;
    bool IsActive;
    void Start(unsigned duration) {
        StartTime = appTimer_uiLastTime;
        EndTime = appTimer_uiLastTime + duration;
        IsActive = true;
    }
    bool Expired() const { return appTimer_uiLastTime >= EndTime; }
};

template<class T> struct BSTOptional {
    T AlignedBuffer;
    bool hasValue;
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { hasValue = false; }
    void Set(T value) {
        if (hasValue) {
            AlignedBuffer = value;
        } else {
            AlignedBuffer = value;
            hasValue = true;
        }
    }
};

struct CurrentRadsDisplayMagnitude { typedef float Value; };
struct CurrentRadsPercentOfLethal { typedef float Value; };
class CurrentRadiationSourceCount { public: typedef unsigned Value; };
template<class Event> class BSTValueEventSource {
public:
    void* eventSink;
    BSTOptional<typename Event::Value> OptionalValue;
    BSSpinLock DataLock;
    bool SetValueIfDifferent(const typename Event::Value& arValue);
    void ClearValue();
    __forceinline bool HasValue() {
        BSAutoLock<BSSpinLock> guard(DataLock);
        return OptionalValue.hasValue;
    }
};
namespace nsStatsMenuUtils {
    float CalculateRadiationDamagePercentOfLethal();
}

class HUDRadiationModel {
public:
    void UpdateHUDModel();
private:
    friend struct SourceCount;
    void UpdateRadsSound();
    void* eventSinks[2];
    char CurrentRadiationSoundString[40];
    char RadSoundTierThresholds[120];
    BSTValueEventSource<CurrentRadsDisplayMagnitude> PerFrameRadsDosage;
    BSTValueEventSource<CurrentRadsPercentOfLethal> CurrentPlayerRadsPercent;
    BSTValueEventSource<CurrentRadiationSourceCount> EnvironmentalRadiationSourceCount;
    DamageArray EnvironmentalDamageA;
    DamageArray IngestionDamageA;
    CountdownTimer RadsSoundTimer;
    CountdownTimer RadWarningDisplayTimer;
    CountdownTimer IngestionRadiationTimer;
    unsigned __int64 RadsSoundHndl;
    unsigned CurrSoundTier;
    BSSpinLock RadiationDamageArrayLock;
};

template<class T, class Capture> struct LazyValue {
    BSTOptional<T> result;
    Capture capture;
};
typedef LazyValue<bool, HUDRadiationModel*> DamageTest;
typedef LazyValue<float, HUDRadiationModel*> DamageAmount;
struct EnvironmentalDisplay {
    DamageTest* hasEnvironmentalRadiation;
    BSTOptional<bool>* suppressShowingEnvironmentalDamage;
    bool operator()() const;
};
struct EnvironmentalTest : LazyValue<bool, EnvironmentalDisplay> {
    const bool& Get() {
        if (!result.hasValue)
            result.Set(capture());
        return result.AlignedBuffer;
    }
};

template<class T, class Capture> struct DisplayValue {
    struct State {
        T value;
        bool hasValue;
    } state;
    Capture capture;
    const T& Evaluate() {
        state.value = capture();
        state.hasValue = true;
        return state.value;
    }
};
struct CalculatePercent {
    float operator()() const { return nsStatsMenuUtils::CalculateRadiationDamagePercentOfLethal(); }
};
struct SourceCount {
    EnvironmentalTest* showEnvironmentalDamage;
    HUDRadiationModel* model;
    unsigned operator()() const {
        HUDRadiationModel* owner = model;
        return showEnvironmentalDamage->Get() ? owner->EnvironmentalDamageA.size : 0;
    }
};
struct WarningCondition {
    DamageTest* hasInstantDamage;
    EnvironmentalTest* showEnvironmentalDamage;
};
struct DisplayAmount {
    DamageTest* hasInstantDamage;
    DamageAmount* instantDamageValue;
    EnvironmentalTest* showEnvironmentalDamage;
    DamageAmount* environmentalDamage;
};

// Each call receives the address of its captures in the first argument.
extern bool HUDRadiationModel_lambda_96e7210c_operator_call(const EnvironmentalDisplay* capture);
extern bool HUDRadiationModel_lambda_39c2a02e_operator_call(const WarningCondition* capture);
extern float HUDRadiationModel_lambda_caf07508_operator_call(const DisplayAmount* capture);

struct CalculateDosage {
    DisplayAmount* amount;
    float operator()() const { return HUDRadiationModel_lambda_caf07508_operator_call(amount); }
};

inline bool EnvironmentalDisplay::operator()() const {
    return HUDRadiationModel_lambda_96e7210c_operator_call(this);
}

// src: PC_PDB_2019 0x140aaa390
void HUDRadiationModel::UpdateHUDModel()
{
    BSAutoLock<BSSpinLock> guard(RadiationDamageArrayLock);

    DamageTest hasInstantDamage;
    hasInstantDamage.capture = this;
    DamageAmount instantDamageValue;
    instantDamageValue.capture = this;
    BSTOptional<bool> suppressShowingEnvironmentalDamage;
    DamageTest hasEnvironmentalRadiation;
    hasEnvironmentalRadiation.capture = this;

    EnvironmentalTest showEnvironmentalDamage;
    EnvironmentalDisplay display = { &hasEnvironmentalRadiation, &suppressShowingEnvironmentalDamage };
    showEnvironmentalDamage.capture = display;
    DisplayValue<unsigned, SourceCount> numEnvironmentalSources;
    SourceCount count = { &showEnvironmentalDamage, this };
    numEnvironmentalSources.capture = count;
    DamageAmount environmentalDamage;
    environmentalDamage.capture = this;

    EnvironmentalRadiationSourceCount.SetValueIfDifferent(numEnvironmentalSources.Evaluate());
    if (showEnvironmentalDamage.Get())
        RadWarningDisplayTimer.Start(uRadWarningDisplayTimeMS_uValue_str);

    DisplayValue<bool, WarningCondition> showRadiationWarning;
    showRadiationWarning.state.hasValue = false;
    WarningCondition warning = { &hasInstantDamage, &showEnvironmentalDamage };
    showRadiationWarning.capture = warning;
    if (HUDRadiationModel_lambda_39c2a02e_operator_call(&showRadiationWarning.capture)) {
        DisplayAmount getRadDisplayAmount = {
            &hasInstantDamage, &instantDamageValue, &showEnvironmentalDamage, &environmentalDamage
        };
        DisplayValue<float, CalculateDosage> nextPerFrameRadsDosage;
        nextPerFrameRadsDosage.capture.amount = &getRadDisplayAmount;
        PerFrameRadsDosage.SetValueIfDifferent(nextPerFrameRadsDosage.Evaluate());
    } else if ((!RadWarningDisplayTimer.IsActive || RadWarningDisplayTimer.Expired()) &&
               PerFrameRadsDosage.HasValue()) {
        PerFrameRadsDosage.ClearValue();
    }

    DisplayValue<float, CalculatePercent> nextPlayerRadsPercentOfLethal;
    CurrentPlayerRadsPercent.SetValueIfDifferent(nextPlayerRadsPercentOfLethal.Evaluate());
    if (IngestionRadiationTimer.IsActive && IngestionRadiationTimer.Expired()) {
        IngestionDamageA.Clear();
        IngestionRadiationTimer.IsActive = false;
    }
    UpdateRadsSound();
}
