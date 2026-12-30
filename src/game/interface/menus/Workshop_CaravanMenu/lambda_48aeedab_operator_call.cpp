#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "ActorValueOwner.h"
#include "BSTArray_inst.h"
#include "ActorValue.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSListForm.h"

// src: PC_PDB_2019 0x140c02750 (function name, parameter and locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, virtual function and template
// argument names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
};
extern float fPotentialVassalDistance_uValue_str;
class BGSLocation;
class ActorValueInfo;

// src: PDB 1.10.155 (enumeration, the enumerators)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

#include "BSPointerHandle.h"

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10; members iHandleEntryBits,
// spPointer; IsValid, QAge, IsInUse)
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

// src: PC_PDB_2019 0x14000ac90, 0x14000ab60 (GetSmartPointer, the two overloads); src: PDB 1.10.155 (class template,
// the typedef)
template <class T, class Manager>
struct BSPointerHandleManagerInterface
{
    typedef T ObjectType;

    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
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
    // the overload on a non-const handle also clears the handle when it went stale
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, base, the constructors from a handle)
template <class TInterface>
struct BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& arOther)
    {
        typename TInterface::ObjectType* pObj = arOther;
        if (pObj) pObj->IncRefCount();
        this->m_pObject = pObj;
    }
    BSPointerHandleSmartPointer(
        const BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        TInterface::GetSmartPointer(arHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        TInterface::GetSmartPointer(arHandle, *this);
    }
};


template <class T>
inline BSTArrayConstIterator<T> begin(const BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data));
}
template <class T>
inline BSTArrayConstIterator<T> end(const BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}


// src: PC_PDB_2019 0x14037f0b0, 0x140381530 (FindLocationWithKeyword, AreLocationsLinked)
class BGSLocation
{
public:
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
    static bool AreLocationsLinked(const BGSLocation& arLocation1, const BGSLocation& arLocation2, const BGSKeyword& arKeyword);
};


struct KeywordFormBaseView
{
    virtual ~KeywordFormBaseView();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};
inline bool HasKeyword(const TESObjectREFR* apRef, const BGSKeyword* apKeyword)
{
    const IKeywordFormBase* pBase = apRef;
    return reinterpret_cast<const KeywordFormBaseView*>(pBase)->HasKeyword(apKeyword, 0);
}
extern "C" BGSLocation* TESObjectREFR_GetCurrentLocation_(const TESObjectREFR*);
extern "C" TESWorldSpace* TESObjectREFR_GetWorldspace_TESObjectREFR_GetWorldSpace(TESObjectREFR*);

inline const ActorValueInfo& QWorkshopPlayerOwnedAV()
{
    return *ActorValue::QInstance().pWORKSHOP_PLAYER_OWNED;
}

namespace nsWS_Caravan
{
    // src: PDB 1.10.155 (class, members; the keywords and flags at their offsets)
    class MessageData
    {
    public:
        uint64_t unk00;                              // 00
        uint64_t unk08;                              // 08
        uint64_t unk10;                              // 10
        uint64_t unk18;                              // 18
        const BGSKeyword* pResultKW;                 // 20
        const BGSListForm* apIncludeList;            // 28
        const BGSListForm* apExcludeList;            // 30
        uint64_t unk38;                              // 38
        uint64_t unk40;                              // 40
        uint64_t unk48;                              // 48
        uint64_t unk50;                              // 50
        uint64_t unk58;                              // 58
        bool ExcludeZeroPopulation;                  // 60
        bool OnlyOwnedWorkshops;                     // 61
        uint8_t unk62;                               // 62
        bool OnlyPotentialVassalSettlements;         // 63
        uint32_t unk64;                              // 64
    };
}

// a keyword global with no name in the shared map: the workshop location link keyword's form (src: PDB 1.10.155)
extern BGSKeyword* Workshop_WorkshopLocationLinkKeyword_pForm;
// keyword globals with no names in the shared map, read through their placeholders (src: PDB 1.10.155)
extern BGSKeyword* WorkshopAssignCaravan_DO_pForm;
extern BGSKeyword* WorkshopAssignHome_DO_pForm;
extern BGSKeyword* Workshop_WorkshopLocationShareResourcesKeyword_pForm;
extern BGSKeyword* MapMarkerRaider_DO_pForm;
extern BGSKeyword* MapMarkerVassal_DO_pForm;
// BSUntypedPointerHandle<21, 5>::hNull (src: PDB 1.10.155)
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

namespace Workshop
{
    // Workshop::GetPopulation (src: PDB 1.10.155): the shared map has no name at this address.
    unsigned int GetPopulation(const TESObjectREFR& arWorkshop);
    // src: PC_PDB_2019 0x1401f65e0
    const BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

// The menu-populating callback lambda of nsWS_Caravan that this lambda reaches through its capture.
// Called via Workshop_CaravanMenu_lambda_830a8caa_operator_call because the 1.10.163 caller passes the 8-byte pointer directly in r9.
// src: PC_PDB_2019 0x140c019b0
class lambda_830a8caa0c7b4d97ea59150812389743
{
};
bool Workshop_CaravanMenu_lambda_830a8caa_operator_call(const lambda_830a8caa0c7b4d97ea59150812389743* apClosure, TESObjectREFR* apWorkshop, BGSLocation* apLocation, TESObjectREFR* apScriptRef);

// The inner vassal-check lambda, written out as the closure the compiler generates (its captures and call operator,
// bound by its map name). Its body is provided as a second body below because the compiler's interprocedural analysis
// relies on seeing it in the same translation unit.
// src: PC_PDB_2019 0x140c03060
class lambda_cee154a69a2c89ef8887db0d52f61c00
{
public:
    lambda_cee154a69a2c89ef8887db0d52f61c00(bool& abCheckIsRaider, BGSKeyword*& arRaider)
        : bcheckIsRaider(abCheckIsRaider), raider(arRaider)
    {
    }

    bool operator()(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aOwnedWorkshop,
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aCompareWorkshop) const;

    bool& bcheckIsRaider;
    BGSKeyword*& raider;
};

// The lambda of the keyword loops in this function, written out as the closure the compiler generates (its captures
// and its call operator), because the checker binds only placeholders.
struct HasKeywordVisit
{
    TESObjectREFR* pWorkshop;
    bool& bHasKeyword;

    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (HasKeyword(pWorkshop, static_cast<const BGSKeyword*>(apForm)))
        {
            bHasKeyword = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator).
// The closure type is named lambda_<hash> after the PDB's lambda type with the angle brackets and the function scope
// dropped; the class key is the PDB's. Its call operator is the target, defined outside the class.
// src: PC_PDB_2019 0x140c02750
class lambda_48aeedab92ba05d92af2b3787a010dd6
{
public:
    lambda_48aeedab92ba05d92af2b3787a010dd6(
        nsWS_Caravan::MessageData& aData, BGSLocation*& apNPCAssignedWSLoc,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhComparisonWorkshop,
        lambda_830a8caa0c7b4d97ea59150812389743& arFuncRef,
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aspscriptNPCRef)
        : arData(aData), pNPCAssignedWSLoc(apNPCAssignedWSLoc), arhComparisonWorkshop(arhComparisonWorkshop), arFunc(arFuncRef),
          spscriptNPCRef(aspscriptNPCRef)
    {
    }

    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOwnedWorkshop) const;

    nsWS_Caravan::MessageData& arData;
    BGSLocation*& pNPCAssignedWSLoc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhComparisonWorkshop;
    lambda_830a8caa0c7b4d97ea59150812389743& arFunc;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& spscriptNPCRef;
};

// src: PC_PDB_2019 0x140c02750 (the lambda's call operator)
BSContainer::ForEachResult lambda_48aeedab92ba05d92af2b3787a010dd6::operator()(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOwnedWorkshop) const
{
    bool bContinue = true;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spownedWorkshop(arhOwnedWorkshop);
    if (spownedWorkshop)
    {
        if (!arData.OnlyOwnedWorkshops ||
            spownedWorkshop->GetActorValue(QWorkshopPlayerOwnedAV()) != 0.0f)
        {
            BGSLocation* pWorkshopLocation = 0;
            if (TESObjectREFR_GetCurrentLocation_(spownedWorkshop))
                pWorkshopLocation = TESObjectREFR_GetCurrentLocation_(spownedWorkshop)->FindLocationWithKeyword(Workshop_WorkshopLocationLinkKeyword_pForm);

            // Q14: Empty if-branch with else keeps the compiler's prologue save order instead of shrink-wrapping.
            if (arData.OnlyOwnedWorkshops && !pWorkshopLocation)
            {
            }
            else
            {
                bool bWorkshopValid = true;
                if (arData.pResultKW == WorkshopAssignHome_DO_pForm || arData.pResultKW == WorkshopAssignCaravan_DO_pForm)
                    bWorkshopValid = !(pNPCAssignedWSLoc && pNPCAssignedWSLoc == pWorkshopLocation);

                if (bWorkshopValid && arData.pResultKW == WorkshopAssignCaravan_DO_pForm)
                    bWorkshopValid = !(pNPCAssignedWSLoc && BGSLocation::AreLocationsLinked(*pNPCAssignedWSLoc, *pWorkshopLocation, *Workshop_WorkshopLocationShareResourcesKeyword_pForm));

                if (bWorkshopValid && arData.apIncludeList)
                {
                    bool hasKeyword = false;
                    const HasKeywordVisit hasKeywordVisit = { spownedWorkshop, hasKeyword };
                    for (TESForm* apForm : arData.apIncludeList->ArrayOfForms)
                    {
                        if (hasKeywordVisit(apForm) == BSContainer::Stop) break;
                    }
                    bWorkshopValid = hasKeyword;
                }

                if (bWorkshopValid && arData.apExcludeList)
                {
                    bool hasKeyword = false;
                    const HasKeywordVisit hasKeywordVisit = { spownedWorkshop, hasKeyword };
                    for (TESForm* apForm : arData.apExcludeList->ArrayOfForms)
                    {
                        if (hasKeywordVisit(apForm) == BSContainer::Stop) break;
                    }
                    bWorkshopValid = !hasKeyword;
                }

                if (bWorkshopValid && arData.ExcludeZeroPopulation)
                    bWorkshopValid = Workshop::GetPopulation(*spownedWorkshop) != 0;

                if (bWorkshopValid && arData.OnlyPotentialVassalSettlements)
                {
                    BGSKeyword* raider = MapMarkerRaider_DO_pForm;
                    const BGSKeyword* pVassalKeyword = MapMarkerVassal_DO_pForm;
                    if (!HasKeyword(spownedWorkshop, raider) && !HasKeyword(spownedWorkshop, pVassalKeyword))
                    {
                        bool bcheckIsRaider = true;
                        lambda_cee154a69a2c89ef8887db0d52f61c00 validVassal(bcheckIsRaider, raider);
                        if (!(arhComparisonWorkshop == BSUntypedPointerHandle_21_5_hNull))
                        {
                            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcheckWorkshop(
                                arhComparisonWorkshop);
                            bcheckIsRaider = false;
                            bWorkshopValid = validVassal(spownedWorkshop, spcheckWorkshop);
                        }
                        else
                        {
                            // Q14: Jumping out of the range-for scope runs the smart-pointer destructor before setting bWorkshopValid.
                            for (const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahWorkshop : Workshop::QAllWorkshopsArray())
                            {
                                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcheckWorkshop(ahWorkshop);
                                if (validVassal(spownedWorkshop, spcheckWorkshop))
                                    goto vassal_found;
                            }
                            bWorkshopValid = false;
                            goto vassal_done;
                        vassal_found:
                            bWorkshopValid = true;
                        vassal_done:;
                        }
                    }
                }

                if (pWorkshopLocation && bWorkshopValid)
                    bContinue = Workshop_CaravanMenu_lambda_830a8caa_operator_call(&arFunc, spownedWorkshop, pWorkshopLocation, spscriptNPCRef);
            }
        }
    }
    return bContinue ? BSContainer::Continue : BSContainer::Stop;
}

// @f4-second-body 0x140c03060
bool lambda_cee154a69a2c89ef8887db0d52f61c00::operator()(
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aOwnedWorkshop,
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aCompareWorkshop) const
{
    if (!aOwnedWorkshop || !aCompareWorkshop) return false;
    bool bSameWorld = false;
    TESWorldSpace* pWS = TESObjectREFR_GetWorldspace_TESObjectREFR_GetWorldSpace(aOwnedWorkshop);
    while (pWS && !bSameWorld)
    {
        TESWorldSpace* pWS2 = TESObjectREFR_GetWorldspace_TESObjectREFR_GetWorldSpace(aCompareWorkshop);
        while (pWS2 && !bSameWorld)
        {
            bSameWorld = (pWS2 == pWS);
            pWS2 = pWS2->GetParentWorldSimple();
        }
        pWS = pWS->GetParentWorldSimple();
    }
    if (!bSameWorld || aCompareWorkshop == aOwnedWorkshop) return false;
    if (bcheckIsRaider)
    {
        if (!HasKeyword(aCompareWorkshop, raider)) return false;
        if (aCompareWorkshop->GetActorValue(QWorkshopPlayerOwnedAV()) == 0.0f) return false;
    }
    return fPotentialVassalDistance_uValue_str != 0.0f;
}
