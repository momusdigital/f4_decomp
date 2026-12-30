// Functions of game/interface/hud/HUDRadiationModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140ab0bb0  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValueIfDifferent {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct CurrentRadsDisplayMagnitude;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent() throw();
    bool SetValueIfDifferent(const float& arValue);

    uint64_t unk00;
    BSTValueOptional<float> value;   // +0x08
    BSSpinLock lock;                 // +0x10
};

// src: PC_PDB_2019 0x140ab0bb0
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<CurrentRadsDisplayMagnitude>::SetValueIfDifferent(const float& arValue)
{
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(value == arValue);
    if (changed & changed) {
        value = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_SetValueIfDifferent

// @f4 0x140ab0c60  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_SetValueIfDifferent {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

struct CurrentRadsPercentOfLethal;

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent() throw();
    bool SetValueIfDifferent(const float& arValue);

    uint64_t unk00;
    BSTValueOptional<float> value;   // +0x08
    BSSpinLock lock;                 // +0x10
};

// src: PC_PDB_2019 0x140ab0c60
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<CurrentRadsPercentOfLethal>::SetValueIfDifferent(const float& arValue)
{
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(value == arValue);
    if (changed & changed) {
        value = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_SetValueIfDifferent
