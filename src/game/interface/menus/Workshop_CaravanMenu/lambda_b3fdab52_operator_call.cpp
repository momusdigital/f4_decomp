#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <new>
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "ActorValueOwner.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSKeyword.h"
#include "types/BSAnimationGraphEvent.h"

// src: PC_PDB_2019 0x140c02260 (function name, parameter and locals)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, enumerator, member, method, virtual function and template
// argument names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
};
extern float fPotentialVassalDistance_uValue_str;
class BGSLocation;
class TESObjectREFR;
class ActorValueInfo;
class TBO_InstanceData;
struct BSActiveGraphIfInactiveEvent;

namespace BGSInventoryListEvent
{
    struct Event;
}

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



// src: PDB 1.10.155 (class template over the shared array base and its heap allocator: begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }
};


// src: PC_PDB_2019 0x14037f0b0, 0x140381530 (FindLocationWithKeyword, AreLocationsLinked)
class BGSLocation
{
public:
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
    static bool AreLocationsLinked(const BGSLocation& arLocation1, const BGSLocation& arLocation2, const BGSKeyword& arKeyword);
};

// src: PDB 1.10.155 (class, base; the form array at +0x20; the size, 0x48)
class BGSListForm : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> ArrayOfForms;  // 20
};

// src: PDB 1.10.155 (the virtual destructor and HasKeyword in their slots); a private stand-in, because the shared
// header's IKeywordFormBase leaves HasKeyword unresolved
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 0x14040eff0 (GetCurrentLocation); src: PDB 1.10.155 (class and its bases in their order; the
// virtual lists are partial: only the slots this function reaches are declared)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
public:
    BGSLocation* GetCurrentLocation() const;
    TESWorldSpace* GetWorldspace();
};

#include "BSTSingletonImplicit.h"

// src: PDB 1.10.155 (class, base and the members up to +0x3a0, as the shared ActorValue.h names them; the size, 0x478)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pABSORB_CHANCE;   // 0x0
    ActorValueInfo* pACTION_POINTS;   // 0x8
    ActorValueInfo* pAGGRESSION;   // 0x10
    ActorValueInfo* pAGILITY;   // 0x18
    ActorValueInfo* pAIM_STABILITY;   // 0x20
    ActorValueInfo* pALCHEMY;   // 0x28
    ActorValueInfo* pANIMATION_MULT;   // 0x30
    ActorValueInfo* pARMOR_PERKS;   // 0x38
    ActorValueInfo* pASSISTANCE;   // 0x40
    ActorValueInfo* pATTACK_DAMAGE_MULT;   // 0x48
    ActorValueInfo* pBLINDNESS;   // 0x50
    ActorValueInfo* pBLOCK;   // 0x58
    ActorValueInfo* pBLOODY_MESS;   // 0x60
    ActorValueInfo* pBOW_SPEED_BONUS;   // 0x68
    ActorValueInfo* pBOW_STAGGER_BONUS;   // 0x70
    ActorValueInfo* pBRAIN_CONDITION;   // 0x78
    ActorValueInfo* pCARRY_WEIGHT;   // 0x80
    ActorValueInfo* pCHARISMA;   // 0x88
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;   // 0x90
    ActorValueInfo* pCONFIDENCE;   // 0x98
    ActorValueInfo* pCRITICAL_CHANCE;   // 0xa0
    ActorValueInfo* pDAMAGE_RESISTANCE;   // 0xa8
    ActorValueInfo* pDEAFNESS;   // 0xb0
    ActorValueInfo* pENCHANTING;   // 0xb8
    ActorValueInfo* pENDURANCE;   // 0xc0
    ActorValueInfo* pENDURANCE_CONDITION;   // 0xc8
    ActorValueInfo* pEXPERIENCE;   // 0xd0
    ActorValueInfo* pHEALTH;   // 0xd8
    ActorValueInfo* pHEAL_RATE_MULT;   // 0xe0
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;   // 0xe8
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;   // 0xf0
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;   // 0xf8
    ActorValueInfo* pINTELLIGENCE;   // 0x100
    ActorValueInfo* pINVISIBILITY;   // 0x108
    ActorValueInfo* pKARMA;   // 0x110
    ActorValueInfo* pLEFT_ATTACK_CONDITION;   // 0x118
    ActorValueInfo* pLEFT_ITEM_CHARGE;   // 0x120
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;   // 0x128
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;   // 0x130
    ActorValueInfo* pLOCKPICKING;   // 0x138
    ActorValueInfo* pLUCK;   // 0x140
    ActorValueInfo* pMASS;   // 0x148
    ActorValueInfo* pMELEE_DAMAGE;   // 0x150
    ActorValueInfo* pMORALITY;   // 0x158
    ActorValueInfo* pMOVEMENT_NOISE_MULT;   // 0x160
    ActorValueInfo* pNIGHT_EYE_BONUS;   // 0x168
    ActorValueInfo* pPERCEPTION;   // 0x170
    ActorValueInfo* pPERCEPTION_CONDITION;   // 0x178
    ActorValueInfo* pPICKPOCKET;   // 0x180
    ActorValueInfo* pPOISON_RESISTANCE;   // 0x188
    ActorValueInfo* pPOWER_ARMOR_BATTERY;   // 0x190
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;   // 0x198
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;   // 0x1a0
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;   // 0x1a8
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;   // 0x1b0
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;   // 0x1b8
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;   // 0x1c0
    ActorValueInfo* pRAD_HEALTH_MAX;   // 0x1c8
    ActorValueInfo* pRADS;   // 0x1d0
    ActorValueInfo* pFATIGUE_AP_MAX;   // 0x1d8
    ActorValueInfo* pFATIGUE;   // 0x1e0
    ActorValueInfo* pREFLECT_DAMAGE;   // 0x1e8
    ActorValueInfo* pRESTORE_CONDITION_RATE;   // 0x1f0
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;   // 0x1f8
    ActorValueInfo* pRIGHT_ITEM_CHARGE;   // 0x200
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;   // 0x208
    ActorValueInfo* pROTATION_SPEED_CONDITION;   // 0x210
    ActorValueInfo* pSHIELD_PERKS;   // 0x218
    ActorValueInfo* pSHOUT_RECOVERY_MULT;   // 0x220
    ActorValueInfo* pSNEAK;   // 0x228
    ActorValueInfo* pSPEECHCRAFT;   // 0x230
    ActorValueInfo* pSPEED_MULT;   // 0x238
    ActorValueInfo* pSTAMINA;   // 0x240
    ActorValueInfo* pSTRENGTH;   // 0x248
    ActorValueInfo* pSUSPICIOUS;   // 0x250
    ActorValueInfo* pTELEKINESIS;   // 0x258
    ActorValueInfo* pUNARMED_DAMAGE;   // 0x260
    ActorValueInfo* pVANS_PERK;   // 0x268
    ActorValueInfo* pWARD_POWER;   // 0x270
    ActorValueInfo* pWAITING_FOR_PLAYER;   // 0x278
    ActorValueInfo* pWATER_BREATHING;   // 0x280
    ActorValueInfo* pWATER_WALKING;   // 0x288
    ActorValueInfo* pWEAPON_SPEED_MULT;   // 0x290
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;   // 0x298
    ActorValueInfo* pRESTORE_HEALTH_RATE;   // 0x2a0
    ActorValueInfo* pRESTORE_AP_RATE;   // 0x2a8
    ActorValueInfo* pAP_RATE_MULT;   // 0x2b0
    ActorValueInfo* pRESTORE_RADS_RATE;   // 0x2b8
    ActorValueInfo* pRADS_RATE_MULT;   // 0x2c0
    ActorValueInfo* pRESTORE_FATIGUE_RATE;   // 0x2c8
    ActorValueInfo* pFATIGUE_RATE_MULT;   // 0x2d0
    ActorValueInfo* pCONDITION_RATE_MULT;   // 0x2d8
    ActorValueInfo* pFIRE_RESISTANCE;   // 0x2e0
    ActorValueInfo* pELECTRICAL_RESISTANCE;   // 0x2e8
    ActorValueInfo* pFROST_RESISTANCE;   // 0x2f0
    ActorValueInfo* pMAGIC_RESISTANCE;   // 0x2f8
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;   // 0x300
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;   // 0x308
    ActorValueInfo* pENERGY;   // 0x310
    ActorValueInfo* pENERGY_RESISTANCE;   // 0x318
    ActorValueInfo* pPARALYSIS;   // 0x320
    ActorValueInfo* pATTACK_CONDITION_ALT1;   // 0x328
    ActorValueInfo* pATTACK_CONDITION_ALT2;   // 0x330
    ActorValueInfo* pATTACK_CONDITION_ALT3;   // 0x338
    ActorValueInfo* pPOWER_GENERATED;   // 0x340
    ActorValueInfo* pPOWER_RADIATION;   // 0x348
    ActorValueInfo* pPOWER_REQUIRED;   // 0x350
    ActorValueInfo* pRESOURCE_FOOD;   // 0x358
    ActorValueInfo* pRESOURCE_WATER;   // 0x360
    ActorValueInfo* pRESOURCE_SAFETY;   // 0x368
    ActorValueInfo* pRESOURCE_BED;   // 0x370
    ActorValueInfo* pRESOURCE_HAPPINESS;   // 0x378
    ActorValueInfo* pRESOURCE_ARTILLERY;   // 0x380
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;   // 0x388
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;   // 0x390
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;   // 0x398
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;   // 0x3a0
    static const ActorValueInfo& QWORKSHOP_PLAYER_OWNED() { return *QInstance().pWORKSHOP_PLAYER_OWNED; }
};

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

// The counting lambda of nsWS_Caravan that this lambda reaches through its capture, written out as the closure the
// compiler generates (its capture and its call operator, bound by its map name).
// src: PDB 1.10.155 (class, capture)
class lambda_68481d895b0608c25fd6435dd0ff3933
{
public:
    bool operator()(TESObjectREFR* apWorkshop, BGSLocation* apLocation, TESObjectREFR* apScriptRef) const;

    unsigned int& count;
};

// The inner vassal-check lambda, written out as the closure the compiler generates (its captures and call operator,
// bound by its map name). Its body is provided as a second body below because the compiler's interprocedural analysis
// relies on seeing it in the same translation unit.
// src: PDB 1.10.155 (class, captures, constructor, call operator)
class lambda_ab131299b07137ee5991641e2f4c3c34
{
public:
    lambda_ab131299b07137ee5991641e2f4c3c34(bool& abCheckIsRaider, BGSKeyword*& arRaider)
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
        if (pWorkshop->HasKeyword(static_cast<const BGSKeyword*>(apForm), 0))
        {
            bHasKeyword = true;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders. The closure type is named lambda_<hash> after the PDB's lambda type with
// the angle brackets and the function scope dropped; the class key is the PDB's. Its call operator is the target,
// defined outside the class.
// src: PDB 1.10.155 (class, captures, constructor, call operator)
class lambda_b3fdab52188025129b123df
{
public:
    lambda_b3fdab52188025129b123df(
        nsWS_Caravan::MessageData& aData, BGSLocation*& apNPCAssignedWSLoc,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhComparisonWorkshop,
        lambda_68481d895b0608c25fd6435dd0ff3933& arFuncRef,
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aspscriptNPCRef)
        : arData(aData), pNPCAssignedWSLoc(apNPCAssignedWSLoc), arhComparisonWorkshop(arhComparisonWorkshop), arFunc(arFuncRef),
          spscriptNPCRef(aspscriptNPCRef)
    {
    }

    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOwnedWorkshop) const;

    nsWS_Caravan::MessageData& arData;
    BGSLocation*& pNPCAssignedWSLoc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhComparisonWorkshop;
    lambda_68481d895b0608c25fd6435dd0ff3933& arFunc;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& spscriptNPCRef;
};

// src: PC_PDB_2019 0x140c02260 (the lambda's call operator)
BSContainer::ForEachResult lambda_b3fdab52188025129b123df::operator()(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arhOwnedWorkshop) const
{
    bool bContinue = true;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spownedWorkshop(arhOwnedWorkshop);
    if (spownedWorkshop)
    {
        if (!arData.OnlyOwnedWorkshops ||
            spownedWorkshop->GetActorValue(ActorValue::QWORKSHOP_PLAYER_OWNED()) != 0.0f)
        {
            BGSLocation* pWorkshopLocation = 0;
            if (spownedWorkshop->GetCurrentLocation())
                pWorkshopLocation = spownedWorkshop->GetCurrentLocation()->FindLocationWithKeyword(Workshop_WorkshopLocationLinkKeyword_pForm);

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
                    if (!spownedWorkshop->HasKeyword(raider, 0) && !spownedWorkshop->HasKeyword(pVassalKeyword, 0))
                    {
                        bool bcheckIsRaider = true;
                        lambda_ab131299b07137ee5991641e2f4c3c34 validVassal(bcheckIsRaider, raider);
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
                    bContinue = arFunc(spownedWorkshop, pWorkshopLocation, spscriptNPCRef);
            }
        }
    }
    return bContinue ? BSContainer::Continue : BSContainer::Stop;
}

// @f4-second-body 0x140c02dc0
bool lambda_ab131299b07137ee5991641e2f4c3c34::operator()(
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aOwnedWorkshop,
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > aCompareWorkshop) const
{
    if (!aOwnedWorkshop || !aCompareWorkshop) return false;
    bool bSameWorld = false;
    TESWorldSpace* pWS = aOwnedWorkshop->GetWorldspace();
    while (pWS && !bSameWorld)
    {
        TESWorldSpace* pWS2 = aCompareWorkshop->GetWorldspace();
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
        if (!aCompareWorkshop->HasKeyword(raider, 0)) return false;
        if (aCompareWorkshop->GetActorValue(ActorValue::QWORKSHOP_PLAYER_OWNED()) == 0.0f) return false;
    }
    return fPotentialVassalDistance_uValue_str != 0.0f;
}
