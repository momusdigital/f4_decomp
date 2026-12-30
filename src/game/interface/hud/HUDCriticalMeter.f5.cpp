// Functions of game/interface/hud/HUDCriticalMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPointer.h"

// @f4 0x140a233f0  game/interface/hud/HUDCriticalMeter.cpp:58
// HUDCriticalMeter::SetPercent // src: PC_PDB_2019 0x140a233f0 (HUDCriticalMeter.obj; param abForce)

// src: PC_PDB_2019 class Scaleform::GFx::Value (size 0x20); constructors/destructor are the inline
// Scaleform SDK bodies (ext/scaleform_gfx_4328/Src/GFx/GFx_Player.h:818-838,1379-1384).
namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* pValue, void* pData);
            };

            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_Null = 0x01,
                VT_Boolean = 0x02,
                VT_Int = 0x03,
                VT_UInt = 0x04,
                VT_Number = 0x05,
                VT_String = 0x06,
                VT_StringW = 0x07,
                VT_Object = 0x08,
                VT_Array = 0x09,
                VT_DisplayObject = 0x0a,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ObjectInterface* pObjectInterface;   // 0x0
            ValueType Type;                      // 0x8
            ValueUnion mValue;                   // 0x10
            unsigned __int64 DataAux;            // 0x18
        };
    }
}

// src: PC_PDB_2019 class BSGFxObject (size 0x38: Scaleform::GFx::Value at 0x0, handler array at 0x20)
class BSGFxObject : public Scaleform::GFx::Value
{
public:
    bool Invoke(const char* name, Scaleform::GFx::Value* presult, const Scaleform::GFx::Value* pargs, unsigned int nargs);
    // src: PC_PDB_2019 0x140a23750 BSGFxObject::InvokeT<unsigned int, unsigned int> (apMemberName, aArg0, aArg1; local pargsA)
    template<class TArg0, class TArg1>
    void InvokeT(const char* apMemberName, TArg0 aArg0, TArg1 aArg1)
    {
        Scaleform::GFx::Value pargsA[2] = { Scaleform::GFx::Value(aArg0), Scaleform::GFx::Value(aArg1) };
        Invoke(apMemberName, 0, pargsA, 2);
    }
    unsigned char pad_0020[0x18];
};

// src: PC_PDB_2019 class BSGFxDisplayObject (size 0x50: vptr at 0x0, BSGFxObject at 0x8)
class BSGFxDisplayObject : public BSGFxObject
{
public:
    virtual ~BSGFxDisplayObject();
    unsigned char pad_0040[0x10];
};

// src: PC_PDB_2019 class BSGFxShaderFXTarget (size 0xb0: BSGFxDisplayObject at 0x0)
class BSGFxShaderFXTarget : public BSGFxDisplayObject
{
public:
    unsigned char pad_0050[0x60];
};

// src: PC_PDB_2019 class HUDComponentBase (size 0xf8: BSGFxShaderFXTarget at 0x0)
class HUDComponentBase : public BSGFxShaderFXTarget
{
public:
    unsigned char pad_00b0[0x48];
};

// src: PC_PDB_2019 class HUDMeterBase (size 0x320: HUDComponentBase at 0x0)
class HUDMeterBase : public HUDComponentBase
{
protected:
    void SetMeterFlashing(bool abFlashing);
public:
    unsigned char pad_00f8[0x228];
};

// src: PC_PDB_2019 class HUDMeter (size 0x330: HUDMeterBase at 0x0, fOldPercent at 0x320)
class HUDMeter : public HUDMeterBase
{
public:
    virtual void SetPercent(bool abForce);
    float fOldPercent;
    unsigned int uiDisplayTime;
    unsigned int eHUDMeterType;
    bool bForceVisible;
    unsigned char pad_0335[3];
};

// src: PC_PDB_2019 class PlayerCharacter (size 0xe10: uiVATSCriticalCount at 0xd4c)
class PlayerCharacter
{
public:
    unsigned char pad_0000[0xd4c];
    unsigned int uiVATSCriticalCount;
    unsigned int uiMaxVATSCriticalCount;
    unsigned char pad_0d54[0xe10 - 0xd54];
};


extern NiPointer<PlayerCharacter> pPlayer;

// src: PC_PDB_2019 class HUDCriticalMeter (size 0x3e0: HUDMeter at 0x0, CritMeterStars_mc at 0x330)
class HUDCriticalMeter : public HUDMeter
{
protected:
    virtual void SetPercent(bool abForce);
    BSGFxShaderFXTarget CritMeterStars_mc;
};

void HUDCriticalMeter::SetPercent(bool abForce)
{
    float oldPercent = fOldPercent;
    HUDMeter::SetPercent(abForce);
    if (oldPercent != fOldPercent || abForce)
    {
        if (oldPercent < 100.0f && fOldPercent >= 100.0f)
            SetMeterFlashing(true);
        else if (oldPercent >= 100.0f && fOldPercent < 100.0f)
            SetMeterFlashing(false);
        CritMeterStars_mc.InvokeT("SetCritStars", pPlayer->uiVATSCriticalCount, pPlayer->uiMaxVATSCriticalCount);
    }
}
