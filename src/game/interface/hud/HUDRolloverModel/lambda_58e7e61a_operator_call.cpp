#include "f4_common.h"
#include "Setting.h"
#include "TESObjectREFR.h"

// src: PC_PDB_2019 0x140abbd60
// Game/Interface/HUD/HUDRolloverModel.cpp: lambda that picks the rollover's display name.

extern SettingT<GameSettingCollection> sHUDDrink;


class BSFixedString
{
public:
    const char* c_str() const { return data ? data : ""; }

    const char* data;
};

// A value computed on first use and cached.
template <class F>
class BSTCachedCalculation
{
public:
    bool& operator()()
    {
        if (!bCalculated)
        {
            value = func();
            if (!bCalculated)
                bCalculated = true;
        }
        return value;
    }

    bool value;        // 0x00
    bool bCalculated;  // 0x01
    F    func;         // 0x08
};

struct HUDRolloverModel_lambda_b74c8fcc_operator_call_Lambda;
struct HUDRolloverModel_lambda_f4087031_operator_call_Lambda;
bool HUDRolloverModel_lambda_b74c8fcc_operator_call(HUDRolloverModel_lambda_b74c8fcc_operator_call_Lambda* lambda);
bool HUDRolloverModel_lambda_f4087031_operator_call(HUDRolloverModel_lambda_f4087031_operator_call_Lambda* lambda);

struct HUDRolloverModel_lambda_b74c8fcc_operator_call_Lambda
{
    bool operator()() { return HUDRolloverModel_lambda_b74c8fcc_operator_call(this); }
    void* pCapture;
};

struct HUDRolloverModel_lambda_f4087031_operator_call_Lambda
{
    bool operator()() { return HUDRolloverModel_lambda_f4087031_operator_call(this); }
    void* pCapture;
};

struct ShowRolloverCalculation
{
    bool operator()();
};
template <>
bool& BSTCachedCalculation<ShowRolloverCalculation>::operator()();

// Cached calculations whose lambda types have no names in the symbols.
struct BSTCachedCalculation_lambda_074410dc_operator_call_Calc;
struct BSTCachedCalculation_lambda_eb2c4bf4_operator_call_Calc;
struct BSTCachedCalculation_lambda_cb0ee611_operator_call_Calc;
struct BSTCachedCalculation_lambda_9c0f91c2_operator_call_Calc;
TESObjectREFR*& BSTCachedCalculation_lambda_074410dc_operator_call(BSTCachedCalculation_lambda_074410dc_operator_call_Calc* calc);
BSFixedString&  BSTCachedCalculation_lambda_eb2c4bf4_operator_call(BSTCachedCalculation_lambda_eb2c4bf4_operator_call_Calc* calc);
bool&           BSTCachedCalculation_lambda_cb0ee611_operator_call(BSTCachedCalculation_lambda_cb0ee611_operator_call_Calc* calc);
BSFixedString&  BSTCachedCalculation_lambda_9c0f91c2_operator_call(BSTCachedCalculation_lambda_9c0f91c2_operator_call_Calc* calc);

// The lambda's captures, in order.
struct HUDRolloverModel_lambda_58e7e61a_operator_call_Lambda
{
    BSTCachedCalculation<HUDRolloverModel_lambda_b74c8fcc_operator_call_Lambda>*    pShowDrink;      // 0x00
    BSTCachedCalculation<HUDRolloverModel_lambda_f4087031_operator_call_Lambda>*    pShowRefName;       // 0x08
    BSTCachedCalculation_lambda_074410dc_operator_call_Calc*                            pRef;              // 0x10
    BSTCachedCalculation<ShowRolloverCalculation>* pShowRollover;     // 0x18
    BSTCachedCalculation_lambda_eb2c4bf4_operator_call_Calc*                            pRolloverName;     // 0x20
    BSTCachedCalculation_lambda_cb0ee611_operator_call_Calc*                            pShowOtherName;       // 0x28
    BSTCachedCalculation_lambda_9c0f91c2_operator_call_Calc*                            pOtherName;          // 0x30

    const char* HUDRolloverModel_lambda_58e7e61a_operator_call();
};

const char* HUDRolloverModel_lambda_58e7e61a_operator_call_Lambda::HUDRolloverModel_lambda_58e7e61a_operator_call()
{
    if ((*pShowDrink)())
        return sHUDDrink.uValue.str;
    if ((*pShowRefName)())
        return BSTCachedCalculation_lambda_074410dc_operator_call(pRef)->GetDisplayFullName();
    if ((*pShowRollover)())
        return BSTCachedCalculation_lambda_eb2c4bf4_operator_call(pRolloverName).c_str();
    if (BSTCachedCalculation_lambda_cb0ee611_operator_call(pShowOtherName))
        return BSTCachedCalculation_lambda_9c0f91c2_operator_call(pOtherName).c_str();
    return nullptr;
}
