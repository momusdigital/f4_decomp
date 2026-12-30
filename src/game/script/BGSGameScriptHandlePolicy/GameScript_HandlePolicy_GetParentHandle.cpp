#include "f4_common.h"
#include "TESObjectREFR.h"
#include "OBJ_REFR.h"
#include "types/EffectSetting.h"
#include "types/ActiveEffect.h"

// Stand-ins for the types the shared headers do not carry yet.
class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};

// src: PC_PDB_2019 0x14008f820
class ExtraDataList
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;
};


namespace BSScript
{
    // src: PC_PDB_2019 (vtable of GameScript::HandlePolicy at 0x142d924a8: slots 1..12)
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;   // slot 1
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& aruiType) const = 0;   // slot 2
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;   // slot 3
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;   // slot 4
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const = 0;   // slot 5
        virtual unsigned __int64 EmptyHandle() const = 0;   // slot 6
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const = 0;   // slot 7
        virtual bool HasParent(unsigned __int64 ahChildHandle) const = 0;   // slot 8
        virtual unsigned __int64 GetParentHandle(unsigned __int64 ahChildHandle) const = 0;   // slot 9
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 ahNewHandle) const = 0;   // slot 10
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 aSaveHandle) const = 0;   // slot 11
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const = 0;   // slot 12
    };
}

namespace GameScript
{
    // A script object handle (type id in bits 48-63) cut in the two halves the inventory object helpers take it in.
    struct HandleParts
    {
        unsigned __int64 uiHigh;   // bits 32-63: type id and unique id
        unsigned int uiLow;        // bits 0-31: the form id
    };

    inline HandleParts SplitHandle(unsigned __int64 ahHandle)
    {
        HandleParts parts;
        parts.uiHigh = ahHandle >> 32;
        parts.uiLow = static_cast<unsigned int>(ahHandle);
        return parts;
    }

    namespace
    {
        // src: PC_PDB_2019 0x1412e4c10
        TESForm* GetInventoryObjectBase(unsigned short ausUniqueID, unsigned int auiContainerID);
    }

    class HandlePolicy : public BSScript::IObjectHandlePolicy
    {
    public:
        virtual unsigned __int64 GetParentHandle(unsigned __int64 ahChildHandle) const;
    };
}

// src: PC_PDB_2019 0x1412e2650
unsigned __int64 GameScript::HandlePolicy::GetParentHandle(unsigned __int64 ahChildHandle) const
{
    unsigned __int64 hParentHandle = EmptyHandle();

    if (static_cast<unsigned short>(ahChildHandle >> 48) == 0)
    {
        TESObjectREFR* pRef = static_cast<TESObjectREFR*>(GetObjectForHandle(0x40, ahChildHandle));
        if (pRef)
        {
            TESForm* pParentForm = pRef->spExtraList.pPtr->GetLevCreaOriginalBase();
            if (!pParentForm)
                pParentForm = pRef->data.pObjectReference;
            if (pParentForm)
                hParentHandle = static_cast<unsigned __int64>(pParentForm->iFormID) | 0xffff00000000ULL;
        }
    }
    else if (static_cast<unsigned short>(ahChildHandle >> 48) == 1)
    {
        // Q14: the handle reaches the helper through its two halves (inlined), not through shifts at the call
        const HandleParts parts = SplitHandle(ahChildHandle);
        TESForm* pForm = GetInventoryObjectBase(static_cast<unsigned short>(parts.uiHigh), parts.uiLow);
        if (pForm)
            hParentHandle = static_cast<unsigned __int64>(pForm->iFormID) | 0xffff00000000ULL;
    }
    else if (static_cast<unsigned short>(ahChildHandle >> 48) == 2)
    {
        ActiveEffect* pEffect = static_cast<ActiveEffect*>(GetObjectForHandle(0xa3, ahChildHandle));
        if (pEffect && pEffect->QEffectSetting())
        {
            EffectSetting* pSetting = pEffect->QEffectSetting();
            hParentHandle = static_cast<unsigned __int64>(pSetting->iFormID) | 0xffff00000000ULL;
        }
    }

    return hParentHandle;
}
