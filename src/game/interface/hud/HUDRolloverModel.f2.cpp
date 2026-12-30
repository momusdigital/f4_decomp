// Functions of game/interface/hud/HUDRolloverModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include "BSTEventSink.h"
#include "shared/BSInputEventUser.h"

// @f4 0x140ab8530  game/interface/hud/HUDRolloverModel.cpp:799
namespace BSStringPool
{
class Entry;
}

// src: PC_PDB_2019 0x140ab8530
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }

private:
    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 0x140ab8530
template <class T>
class BSTOptional
{
public:
    void operator=(const T& arValue)
    {
        if (bHasValue)
        {
            GetValue() = arValue;
        }
        else
        {
            new (&Storage) T(arValue);
            bHasValue = true;
        }
    }

    bool HasValue() const
    {
        return bHasValue;
    }

    T& GetValue()
    {
        return *reinterpret_cast<T*>(&Storage);
    }

    void Reset()
    {
        if (bHasValue)
        {
            GetValue().~T();
            bHasValue = false;
        }
    }

private:
    typename std::aligned_storage<sizeof(T), __alignof(T)>::type Storage;
    bool bHasValue;
};

// src: reasoned name for the input event base and its virtual queries
class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

private:
    uint32_t device;
    uint32_t eventType;
    InputEvent* next;
    std::aligned_storage<16, 8>::type EventState;
};

// src: PC_PDB_2019 0x140ab8530
class IDEvent : public InputEvent
{
private:
    BSFixedString userEvent;
    uint32_t idCode;
};

// src: PC_PDB_2019 0x140ab8530
class ButtonEvent : public IDEvent
{
public:
    bool IsJustPressed() const
    {
        return fValue != 0.0f && 0.0f == fHeldDownSecs;
    }

    bool IsJustReleased() const
    {
        return fValue == 0.0f && 0.0f <= fHeldDownSecs;
    }

public:
    float fValue;
    float fHeldDownSecs;
};

// src: PC_PDB_2019 0x140b7b4d0
class MultiActivateManager
{
public:
    enum BUTTON_INDEX : int;

    void OnButtonRelease(BUTTON_INDEX aeButtonIndex);
};

extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;



struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;

// src: PC_PDB_2019 0x140ab8530
class HUDRolloverModel : public BSTEventSink<TESCommandModeEnterEvent>,
                        public BSTEventSink<TESCommandModeExitEvent>,
                        public BSInputEventUser
{
    bool TryToHandleButtonEvent(const ButtonEvent* apEvent, const BSFixedString& arTestName,
                                MultiActivateManager::BUTTON_INDEX aeButtonIndex);

    // The intervening subobjects are opaque here. Their sizes follow the member layout.
    std::aligned_storage<648, 8>::type QuickContainerModel;
    std::aligned_storage<24, 8>::type ActivatePromptUpdateQueued;
    std::aligned_storage<216, 8>::type QuickContainerState;
    std::aligned_storage<24, 8>::type InitHUDValuesQueued;
    std::aligned_storage<88, 8>::type ViewCasterUpdate;
    std::aligned_storage<48, 8>::type AutoLoadDoorRollover;
    std::aligned_storage<32, 8>::type PlayerCurrentCommandType;
    std::aligned_storage<32, 8>::type MultiActivateUseRollover;
    std::aligned_storage<24, 8>::type CompanionMenuEnabledEvent;
    std::aligned_storage<32, 8>::type InventoryUpdate;
    std::aligned_storage<24, 8>::type QuickContainerNeedsUpdate;
    std::aligned_storage<24, 8>::type RolloverSuppressed;
    std::aligned_storage<24, 8>::type IsPipboyActive;
    std::aligned_storage<24, 8>::type InHUDCommandMode;
    std::aligned_storage<64, 8>::type CurrentRolloverState;
    std::aligned_storage<24, 8>::type CurrentCrosshairMode;
    std::aligned_storage<24, 8>::type RolloverIsCrime;
    std::aligned_storage<24, 8>::type ActivatePickRef;
    BSTOptional<BSFixedString> ButtonPressRegistered;
};

// src: PC_PDB_2019 0x140ab8530
bool HUDRolloverModel::TryToHandleButtonEvent(const ButtonEvent* apEvent, const BSFixedString& arTestName,
                                              MultiActivateManager::BUTTON_INDEX aeButtonIndex)
{
    const BSFixedString& rUserEvent = apEvent->QUserEvent();
    const bool bHandled = rUserEvent == arTestName;

    do
    {
        if (!bHandled)
        {
            break;
        }
        const float& fHeldDownSecs = apEvent->fHeldDownSecs;
        if ((apEvent->fValue != 0.0f && 0.0f == fHeldDownSecs))
        {
            ButtonPressRegistered = rUserEvent;
            break;
        }
        if (!(apEvent->fValue == 0.0f && !(0.0f > fHeldDownSecs)) || !ButtonPressRegistered.HasValue())
        {
            break;
        }
        if (ButtonPressRegistered.GetValue() == rUserEvent)
        {
            BSTSingletonSDMBase_pinstanceS_MultiActivateManager->OnButtonRelease(aeButtonIndex);
        }
        ButtonPressRegistered.Reset();
    } while (false);

    return bHandled;
}

// @f4 0x140aba4b0  game/interface/hud/HUDRolloverModel.cpp:304
extern void* pPlayer_2;

void* BSTCachedCalculation_lambda_d824e8ea_operator_call(void* arg);
void BGSEntryPoint_HandleEntryPoint(int code, void* data, void* out, float* result);

struct Cache {
    float value;
    bool valid;
    uint8_t unk05[3];
    void* source;
};

struct Holder {
    Cache* cache;
};

bool HUDRolloverModel_lambda_235c8588_operator_call(Holder* holder)
{
    Cache* cache = holder->cache;
    if (!cache->valid)
    {
        void* data = BSTCachedCalculation_lambda_d824e8ea_operator_call(cache->source);
        float result = 0.0f;
        BGSEntryPoint_HandleEntryPoint(0x4a, pPlayer_2, data, &result);
        cache->value = result;
        if (!cache->valid)
            cache->valid = true;
    }
    return 0.0f == cache->value;
}
