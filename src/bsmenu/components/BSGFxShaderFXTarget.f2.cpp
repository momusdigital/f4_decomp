// Functions of bsmenu/components/BSGFxShaderFXTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x1420f1e90  bsmenu/components/BSGFxShaderFXTarget.cpp:377
namespace Scaleform {
namespace Render {
class Cxform {
public:
    float rm, gm, bm, am;
    float ra, ga, ba, aa;
};
}
namespace GFx {
// Private layout until the shared headers define it.
class DisplayObjectBase {
public:
    const Render::Cxform& GetCxform() const;
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual bool GetVisible() const;  // slot 59
};

class DisplayObject : public DisplayObjectBase {
public:
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    DisplayObject* pParent;
};
}
}

using Scaleform::GFx::DisplayObject;

class BSGFxDisplayObject {
protected:
    const DisplayObject* const GetDisplayObject() const;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
    bool ShouldProvideQuads() const;
};

extern const float real_38d1b717;

static __forceinline bool IsShown(const DisplayObject* apObj)
{
    return apObj->GetVisible() && fabsf(apObj->GetCxform().am) > real_38d1b717;
}

// src: PC_PDB_2019 0x1420f1e90
bool BSGFxShaderFXTarget::ShouldProvideQuads() const
{
    const DisplayObject* pObj = GetDisplayObject();
    bool bResult = pObj && IsShown(pObj);
    while (bResult && pObj)
    {
        pObj = pObj->pParent;
        if (pObj)
            bResult = IsShown(pObj);
    }
    return bResult;
}
