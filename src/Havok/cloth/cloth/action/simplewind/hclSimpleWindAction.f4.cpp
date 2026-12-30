// Functions of Havok/cloth/cloth/action/simplewind/hclSimpleWindAction in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e24c50  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.cpp:19
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hclAction : public hkReferencedObject
{
public:
    hclAction();  // hclAction_ctor
};

class hclSimpleWindAction : public hclAction
{
public:
    hclSimpleWindAction(hkVector4f const& windDirection);
    virtual ~hclSimpleWindAction();

    hkVector4f m_windDirection;   // 0x10
    float m_windMinSpeed;         // 0x20
    float m_windMaxSpeed;         // 0x24
    float m_windFrequency;        // 0x28
    float m_maximumDrag;          // 0x2c
    hkVector4f m_airVelocity;     // 0x30
    float m_currentTime;          // 0x40

protected:
    void _updateAirVelocity();  // _updateAirVelocity
};

// src: PC_PDB_2019 0x141e24c50
hclSimpleWindAction::hclSimpleWindAction(hkVector4f const& windDirection)
    : hclAction()
    , m_windDirection(windDirection)
{
    m_windDirection.normalizeIfNotZero<3>();
    m_currentTime = 0.0f;
    m_windMaxSpeed = 5.0f;
    m_windMinSpeed = -1.0f;
    m_windFrequency = 0.5f;
    m_maximumDrag = 3.0f;
    _updateAirVelocity();
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
