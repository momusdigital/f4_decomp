// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include <math.h>
#include "BSTSingletonSDM.h"
#include "types/PipboyLightEvent.h"
#include "types/PlayerWeaponReloadEvent.h"
#include "types/CurrentRadsPercentOfLethal.h"
#include "types/SimpleAnimationGraphManagerHolder.h"
#include "types/ManualCountdownTimer.h"
#include "types/ThrottleMessageData.h"
#include "types/FlashLocationText.h"

// @f4 0x14127b2b0  game/interface/menus/HUDMenu.cpp:815
// PowerArmorGeometry::UpdateRadsMeter (0x14127b2b0)

class TESImageSpaceModifier;
namespace PreloadPowerArmor {
    struct Event;
}
namespace ExitPowerArmor {
    struct Event;
}

// The value an event carried, and whether one has arrived.  src: PC_PDB_2019 (layout)
template <class T>
struct BSTEventValue
{
    T value;
    bool bValid;
};


struct PlayerAmmoCountEvent
{
    unsigned int uiClipCount;
    unsigned int uiAmmoCount;
};


struct CurrentRadsDisplayMagnitude
{
    float fMagnitude;
};


struct CurrentRadiationSourceCount
{
    unsigned int uiCount;
};

// An event sink that keeps the last value it received.  src: PC_PDB_2019 (layout)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    BSTEventValue<T> value;
    bool bDirty;
    BSSpinLock lock;
};




class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder,
                           public BSTEventSink<PreloadPowerArmor::Event>,
                           public BSTEventSink<ExitPowerArmor::Event>,
                           public BSIntrusiveRefCounted,
                           public BSTSingletonSDM<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSTValueEventSink<PipboyLightEvent> PipboySpotLightEvent;   // 0x30
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;   // 0x48
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloaded;   // 0x68
    BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;   // 0x80
    BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;   // 0xa0
    BSTValueEventSink<CurrentRadiationSourceCount> RadiationSourceCount;   // 0xc0
    TESImageSpaceModifier* pPAPipboyEffect;   // 0xe0
    unsigned char unused0E8[0x78];   // spPADashDials, spPipboyPAGlass, the dash lights, pPlane, pCompass, Queued3D, ValidHUDModes
    float fRadiationSmoother;   // 0x160

    void UpdateRadsMeter();
};

// src: PC_PDB_2019 0x14081d410
extern bool IAnimationGraphManagerHolder_SetGraphVariable_float(IAnimationGraphManagerHolder* apThis, const BSFixedString& arName, float afValue);

// src: PC_PDB_2019 0x141b41d40
extern void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);

namespace {
// The name of the rads dial variable.  src: PC_PDB_2019 0x14127cfe0
const BSFixedString& QfHUD_RadsDial();
}

extern "C" int atexit(void (*)());

// Q14: the function-local static "fHUD_RadsDial" and its guard are not in the symbol map
extern BSFixedString fHUD_RadsDialStr;
extern unsigned int S23_HUDMenu;
extern void atexit_anonymous_namespace_QfHUD_RadsDial_fHUD_RadsDialStr();

// src: PC_PDB_2019 0x14127b2b0
void PowerArmorGeometry::UpdateRadsMeter()
{
    // The last value read from a sink
    struct __declspec(align(16)) RadsSnapshot
    {
        float fMagnitude;
        bool bValid;
    };
    struct __declspec(align(16)) CountSnapshot
    {
        unsigned int uiCount;
        bool bValid;
    };

    RadsSnapshot currentRads;
    CountSnapshot radiationSourceCount;
    RadsSnapshot* pRads = &currentRads;
    CountSnapshot* pCount = &radiationSourceCount;
    {
        BSAutoLock<BSSpinLock> lock(RadsCount.lock);
        pRads->bValid = false;
        if (RadsCount.value.bValid) {
            pRads->fMagnitude = RadsCount.value.value.fMagnitude;
            pRads->bValid = true;
        }
        RadsCount.bDirty = false;
    }
    {
        BSAutoLock<BSSpinLock> lock(RadiationSourceCount.lock);
        pCount->bValid = false;
        if (RadiationSourceCount.value.bValid) {
            pCount->uiCount = RadiationSourceCount.value.value.uiCount;
            pCount->bValid = true;
        }
        RadiationSourceCount.bDirty = false;
    }

    unsigned int uiSourceCount = pCount->bValid ? pCount->uiCount : 0;
    if (pRads->bValid) {
        float fRads = pRads->fMagnitude * 0.1f;
        if (fRads > 1.0f)
            fRads = 1.0f;
        else if (!(fRads >= 0.0f))
            fRads = 0.0f;

        // Q14: static BSFixedString fHUD_RadsDialStr("fHUD_RadsDial");
        unsigned int uiGuard = S23_HUDMenu;
        float fSmoother = fRadiationSmoother * 9.0f;
        fSmoother = fSmoother + fRads;
        fSmoother = fSmoother * 0.1f;
        fRadiationSmoother = fSmoother;

        if (!(uiGuard & 1)) {
            uiGuard |= 1;
            S23_HUDMenu = uiGuard;
            BSFixedString_ctor_char(&fHUD_RadsDialStr, "fHUD_RadsDial");
            atexit(atexit_anonymous_namespace_QfHUD_RadsDial_fHUD_RadsDialStr);
        }
        IAnimationGraphManagerHolder_SetGraphVariable_float(this, fHUD_RadsDialStr, fRadiationSmoother);
    } else if (uiSourceCount == 0 && fRadiationSmoother > 0.0f) {
        fRadiationSmoother = fRadiationSmoother * 9.0f * 0.1f;
        if (!(fabsf(fRadiationSmoother) > 0.001f))
            fRadiationSmoother = 0.0f;
        IAnimationGraphManagerHolder_SetGraphVariable_float(this, QfHUD_RadsDial(), fRadiationSmoother);
    }
}

// @f4 0x14127c7d0  game/interface/menus/HUDMenu.cpp:1063
// Private types (not in shared include/ yet, flagged Q5)



struct BSTObjectArenaPage {  // src: PDB 1.10.155
    char cBuffer[192];
    BSTObjectArenaPage* pNext;
};

struct BSTObjectArena_ThrottleMessageData {  // src: PDB 1.10.155
    BSTObjectArenaPage* pHead;
    BSTObjectArenaPage** ppTail;
    BSTObjectArenaPage* pCurr;
    BSTObjectArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};


struct HUDLocationText : FlashLocationText {  // src: PDB 1.10.155
    BSTObjectArena_ThrottleMessageData ThrottleA;  // offset 0x110
};

// Callees

void BSFixedString_dtor(BSFixedString* thisptr);  // BSFixedString::~BSFixedString, src: PDB 1.10.155
void FlashLocationText_UpdateDisplayObject(FlashLocationText* thisptr);  // FlashLocationText::UpdateDisplayObject, src: PDB 1.10.155

extern float appTimer_fRealTimeDelta;  // appTimer.fRealTimeDelta

// The target function

void HUDLocationText_UpdateDisplayObject(HUDLocationText* thisptr)  // src: PDB 1.10.155
{
    void** vftable = *(void***)thisptr;

    if (((bool(__fastcall*)(FlashLocationText*))vftable[7])(thisptr))
    {
        BSTObjectArena_ThrottleMessageData* pArena = &thisptr->ThrottleA;
        BSTObjectArenaPage* pHead = pArena->pHead;
        unsigned int size = pArena->Size;
        char* pCurrHeadPos = pArena->pCurrHeadPos;
        char* pNextLimit = (char*)&pHead->pNext;

        while (size != 0)
        {
            --size;
            float v7 = *(float*)(pCurrHeadPos + 8) - appTimer_fRealTimeDelta;
            *(float*)(pCurrHeadPos + 8) = v7;
            if (v7 < 0.0f)
            {
                *(int*)(pCurrHeadPos + 8) = 0;
            }
            pCurrHeadPos += 24;
            if (pCurrHeadPos >= pNextLimit)
            {
                pHead = pHead->pNext;
                if (pHead != nullptr)
                {
                    pCurrHeadPos = (char*)pHead;
                    pNextLimit = (char*)&pHead->pNext;
                }
            }
        }

        while (thisptr->ThrottleA.Size != 0)
        {
            char* entry = thisptr->ThrottleA.pCurrHeadPos;
            if (entry[16] == 0)
                break;
            if (*(float*)(entry + 8) != 0.0f)
                break;
            BSFixedString_dtor((BSFixedString*)pArena->pCurrHeadPos);
            pHead = pArena->pHead;
            pArena->pCurrHeadPos += 24;
            char** ppNext = (char**)&pHead->pNext;
            if (pArena->pCurrHeadPos >= (char*)&pHead->pNext)
            {
                char* v11 = *ppNext;
                if (pHead == pArena->pCurr)
                {
                    pArena->pCurrAddPos = nullptr;
                    pArena->pCurrHeadPos = nullptr;
                    pArena->ppTail = &pArena->pHead;
                    pArena->pCurr = nullptr;
                }
                else
                {
                    pArena->pCurrHeadPos = v11;
                }
                *ppNext = pArena->pAvail->cBuffer;
                pHead = pArena->pHead;
                pArena->pHead = (BSTObjectArenaPage*)v11;
                pArena->pAvail = pHead;
            }
            --pArena->Size;
        }
    }
    FlashLocationText_UpdateDisplayObject(thisptr);
}
