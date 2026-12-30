// The function-local static of this function, written out as the compiler generates it (guard bit,
// construction, registration), because the checker binds only placeholders.
#include "f4_common.h"
#include <cmath>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "Workshop_ContextData.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"

class TESObjectREFR;
class Actor;


class PlayerCharacter;

// TESObjectREFR stand-in: only the form base, the handle-refcount base at
// 0x20 and the ash-pile test are used here; the rest is one gap to its size.
// src: PDB 1.10.155 (class layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static bool IsAshPile(const TESForm& arForm);
    Actor* IsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }   // kFormType
    const Actor* IsActor() const { return cFormType == 0x41 ? reinterpret_cast<const Actor*>(this) : 0; }
    uint8_t unknown030[0xE0];
};

// src: PDB 1.10.155 (base class)
class Actor : public TESObjectREFR
{
};

// src: PDB 1.10.155 (base class)
class PlayerCharacter : public Actor
{
};

extern NiPointer<PlayerCharacter> pPlayer;

enum INPUT_EVENT_TYPE {};

class ThumbstickEvent
{
public:
    uint8_t unknown000[0x10];
    INPUT_EVENT_TYPE eEventType;   // 0x10
    uint8_t unknown014[0x1C];
    int iIDCode;                   // 0x30
    uint8_t unknown034[0x4];
    float fXValue;                 // 0x38
    float fYValue;                 // 0x3c
};

class ViewCasterBase
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActivatePickRef() const;
};

extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

namespace Workshop
{
    void UpdateItemHoldDistance(const ContextData& arContextData, bool abDown, float afDistance);
    void UpdateItemPanDistance(const ContextData& arContextData, bool abLeft, float afDistance);
    void UpdateItemVerticalDistance(const ContextData& arContextData, bool abUp, float afDistance);
    void SetAdjustmentMode(const ContextData& arContextData, bool abAdjust);
}

// The menu's primary part before the event base (the event base table is the
// one this entry arrives through, at 0x10 in the menu object).
class WorkshopMenuPrimaryBase
{
public:
    virtual ~WorkshopMenuPrimaryBase();
    uint8_t unknown008[0x8];
};

// The base whose table carries the thumbstick event entry.
class IMenu
{
public:
    virtual ~IMenu();
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    uint8_t unknown008[0x8];
};

static NiPointer<TESObjectREFR> ResolvePickRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
{
    NiPointer<TESObjectREFR> spPickRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aHandle, spPickRef);
    return spPickRef;
}

class WorkshopMenu : public WorkshopMenuPrimaryBase, public IMenu
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    void UpdateButtonText();
protected:
    TESObjectREFR* GetWorkshopPickRef() const
    {
        NiPointer<TESObjectREFR> spPickRef = ResolvePickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
        return spPickRef;
    }
private:
    uint8_t unknown020[0x400];
public:
    double LastBudget;             // 0x420
    unsigned short uiTopMenuCount; // 0x428
    bool bInputAdjustMode;         // 0x42a
    bool bVerticalAdjustment;      // 0x42b
    bool bDisableAdjustOnThumbEvent; // 0x42c
    uint8_t unknown42d[0x13];
};

// src: PC_PDB_2019 0x140bf1680
void WorkshopMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    Workshop::ContextData workshopContext(*pPlayer);

    if (bInputAdjustMode)
    {
        if (apEvent->iIDCode == 11)
        {
            if (!bVerticalAdjustment)
            {
                Workshop::UpdateItemHoldDistance(workshopContext, apEvent->fYValue > 0.0f, std::fabs(apEvent->fYValue));
                Workshop::UpdateItemPanDistance(workshopContext, apEvent->fXValue < 0.0f, std::fabs(apEvent->fXValue));
            }
            else
            {
                Workshop::UpdateItemVerticalDistance(workshopContext, apEvent->fYValue > 0.0f, std::fabs(apEvent->fYValue));
            }
        }
    }
    else
    {
        if ((unsigned int)(apEvent->iIDCode - 11) <= 1)
        {
            if (apEvent->eEventType == 4 && bDisableAdjustOnThumbEvent)
            {
                Workshop::SetAdjustmentMode(workshopContext, false);
                bDisableAdjustOnThumbEvent = false;
            }
        }
    }

    static TESObjectREFR* pworkshopPickRef;   // pworkshopPickRef
    static unsigned int S6_WorkshopMenu;
    if ((S6_WorkshopMenu & 1) == 0)
    {
        S6_WorkshopMenu |= 1;
        pworkshopPickRef = GetWorkshopPickRef();
    }

    if (pworkshopPickRef == GetWorkshopPickRef())
        return;

    pworkshopPickRef = GetWorkshopPickRef();

    if (!pworkshopPickRef || pworkshopPickRef->IsActor() || TESObjectREFR::IsAshPile(*pworkshopPickRef))
        UpdateButtonText();
}
