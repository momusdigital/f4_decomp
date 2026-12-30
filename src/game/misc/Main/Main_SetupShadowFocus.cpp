// Main::SetupShadowFocus: chooses what the focus shadow map follows. The player's 3D is the focus first; in the
// dialogue camera the two dialogue actors join it, and then every high actor within the focus distance is sorted
// by distance (actors in front of the player first) and set as a focus target in that order.
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/BSTArrayIterator.h"
#include "NiPointer.h"
#include "IMovementState.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/PositionPlayerEvent.h"


class BSFadeNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    bool GetAppCulled() const { return (uFlags & 1) != 0; }
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t uFlags;
};

class BSFadeNode : public NiAVObject
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pSinksA_pBuffer;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pParentCell;
    OBJ_REFR data;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

class Actor;

class TESRace
{
public:
    bool IsChild() const { return ((uiRaceFlags >> 7) & 1) != 0; }
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t pSpellData;
    uint64_t unk058;
    uint64_t pFormSkin;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pKeywordsA;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk0A8;
    uint64_t pProperties;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t Data_fHeight;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    unsigned int uiRaceFlags;
};


class Actor : public TESObjectREFR
{
public:
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    IMovementState MovementState;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    TESRace* pRace;
};

class PlayerCharacter : public Actor
{
};

namespace DrawWorld
{
    bool SetSunShadowFocusTarget(BSFadeNode* apFadeNode, bool abDialogue);
}


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// Q14: the reference handle with a copy constructor (an actor handle converts to it), so a converted handle is a temporary in memory
template <>
class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
    BSPointerHandle(const ActorHandle& arHandle) { iBits = arHandle.iBits; }
};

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
    // Q14: the handle manager's lookup, defined in this unit as in the game's header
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

template <class T1, class T2>
struct BSTTuple
{
    // Q14: both members taken by value (the handle argument is built in its own stack slot)
    BSTTuple(T1 aFirst, T2 aSecond) : First(aFirst), Second(aSecond) {}
    T1 First;
    T2 Second;
};



template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Buffer[N];
        Page* pNext;
    };

    class Iterator
    {
    public:
        Iterator(T* apCur, Page* apPage) : pCur(apCur), pPage(apPage) {}
        Iterator(const Iterator& arOther) : pCur(arOther.pCur), pPage(arOther.pPage) {}
        // Q14: the page is stored before the cursor is read again
        Iterator(Page* apPage, T* const& arpCur)
        {
            pPage = apPage;
            pCur = apPage ? arpCur : 0;
        }
        T& operator*() const { return *pCur; }
        T* operator->() const { return pCur; }
        Iterator& operator++()
        {
            ++pCur;
            if (pCur >= pPage->Buffer + N)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pCur = pPage->Buffer;
            }
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        T* pCur;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurrentPage(0), pFreePages(0), pWrite(0), pRead(0), uiSize(0) {}
    ~BSTObjectArena();

    T* QEndCursor() const
    {
        T* pEnd = pWrite;
        if (pCurrentPage && pWrite >= pCurrentPage->Buffer + N && pCurrentPage->pNext)
            pEnd = pCurrentPage->pNext->Buffer;
        return pEnd;
    }

    // Q14: the empty case first in one conditional (the read cursor stays in memory)
    Iterator begin() const { return pRead == pWrite ? end() : Iterator(pHead, pRead); }


    T* AllocateEntry()
    {
        if (!pCurrentPage || pWrite == pCurrentPage->Buffer + N)
        {

            Page* pPage = pFreePages;
            if (pPage)
                pFreePages = pPage->pNext;
            else
                pPage = static_cast<Page*>(Allocator::Allocate(sizeof(Page)));
            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
            }
            pCurrentPage = pPage;
            pWrite = pPage->Buffer;
            if (!pRead)
                pRead = pWrite;
        }
        ++uiSize;
        // Q14: the cursor post-incremented (register order of the new entry)
        return pWrite++;

    }

    void Add(const T& arItem)
    {
        T* pEntry = AllocateEntry();
        if (pEntry)
            new (pEntry) T(arItem);
    }

    Iterator end() const { return Iterator(QEndCursor(), 0); }

    Page* pHead;
    Page** ppTail;
    Page* pCurrentPage;
    Page* pFreePages;
    T* pWrite;
    T* pRead;
    unsigned int uiSize;
};

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) {}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESCameraState
{
public:
    virtual ~TESCameraState();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    uint64_t unk08;
    unsigned int uiRefCount;
    unsigned int unk14;
    uint64_t pCamera;
    unsigned int uiId;
};

class DialogueCameraState : public TESCameraState
{
public:
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t AnimatedBoneName_pData;
    uint64_t p3rdPersonCameraObj;
    uint64_t p3rdPersonFOVControl;
    uint64_t spAnimatedBone_m_pObject;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pCameraList;
    uint64_t pCamera;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t pImagespaceMod;
    uint64_t spDialoguePlayer_m_pObject;
    uint64_t spDialogueTarget_m_pObject;
    TESObjectREFR* pSpeaker;
    TESObjectREFR* pTarget;
};

template <class T>
class BSTSmartPointer
{
public:
    // Q14: acquire returns the pointer and the copy goes through the source (register choice of the state)
    static T* Acquire(T* apPtr) { if (apPtr) apPtr->IncRef(); return apPtr; }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        Acquire(arOther.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class PlayerCamera
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t spCameraRoot_m_pObject;
    BSTSmartPointer<TESCameraState> spCurrentState;
};


template <class T>
BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    // Q14: begin set as zero-then-assign, end as a conditional with the empty case first (block order)
    T* pFirst = 0;
    if (arArray.size)
        pFirst = static_cast<T*>(arArray.data);
    return BSTArrayIterator<T>(pFirst);
}

template <class T>
BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

class Main : public BSTEventSink<PositionPlayerEvent>
{
protected:
    void SetupShadowFocus();
public:
    BSTArray<BSTTuple<float, ActorHandle>, BSTArrayHeapAllocator> sortedVisibleHighActorsA;
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<INIPrefSettingCollection> fMaxFocusShadowMapDistance;

static Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

static bool IsFocusCandidate(TESObjectREFR* apRef)
{
    return apRef && apRef != pPlayer && AsActor(apRef);
}

// src: PC_PDB_2019 0x140d3dc10
void Main::SetupShadowFocus()
{
    bool bResult = true;
    BSTSmartPointer<TESCameraState> spState(BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState);
    bool bDialogue = spState.pPtr && spState->uiId == 12;
    if (pPlayer->Get3D(false) && !pPlayer->Get3D(false)->GetAppCulled())
    {
        bResult = DrawWorld::SetSunShadowFocusTarget(static_cast<BSFadeNode*>(pPlayer->Get3D(false)), bDialogue);
        if (!bResult)
            return;
    }

    if (bDialogue)
    {
        DialogueCameraState* pDialogueState = static_cast<DialogueCameraState*>(spState.pPtr);
        TESObjectREFR* pSpeaker = pDialogueState->pSpeaker;
        if (IsFocusCandidate(pSpeaker))
        {
            NiAVObject* p3D = pSpeaker->Get3D(false);
            if (p3D && (unsigned char)(p3D->uFlags >> 14) & 1)
            {
                BSFadeNode* pFadeNode = p3D->IsFadeNode();
                if (pFadeNode && !((unsigned char)(pFadeNode->uFlags >> 29) & 1))
                    bResult = DrawWorld::SetSunShadowFocusTarget(pFadeNode, bDialogue);
            }
        }
        TESObjectREFR* pTarget = pDialogueState->pTarget;
        if (IsFocusCandidate(pTarget))
        {
            if (!bResult)
                return;
            NiAVObject* p3D = pTarget->Get3D(false);
            if (p3D && (unsigned char)(p3D->uFlags >> 14) & 1)
            {
                BSFadeNode* pFadeNode = p3D->IsFadeNode();
                if (pFadeNode && !((unsigned char)(pFadeNode->uFlags >> 29) & 1))
                    bResult = DrawWorld::SetSunShadowFocusTarget(pFadeNode, bDialogue);
            }
        }
    }

    if (!bResult || !sortedVisibleHighActorsA.size)
        return;

    float fMaxDistanceSquared = fMaxFocusShadowMapDistance.Float() * fMaxFocusShadowMapDistance.Float();
    NiPoint3 rotation;
    pPlayer->MovementState.GetDirectionVector(rotation, true);
    BSTObjectArena<BSTTuple<float, ObjectRefHandle>, BSTObjectArenaScrapAlloc, 32> sortedActorArray;
    __m128 distVectorC;

    for (BSTArrayIterator<BSTTuple<float, ActorHandle> > it = begin(sortedVisibleHighActorsA), itEnd = end(sortedVisibleHighActorsA); it != itEnd; ++it)
    {
        // Q14: the iterator is reached through its address, which keeps it in its stack slot
        BSTArrayIterator<BSTTuple<float, ActorHandle> >* pIt = &it;
        BSTTuple<float, ActorHandle>* pIter = &**pIt;
        if (pIter->First >= fMaxDistanceSquared)
            break;
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pIter->Second, spactor);
        if (spactor && spactor->pRace && !spactor->pRace->IsChild())
        {
            // Q14: the direction read through a named reference (loads it before the difference)
            const NiPoint3& rDir = rotation;
            distVectorC = _mm_sub_ps(pPlayer->data.Location, spactor->data.Location);
            float fDistance = pIter->First;
            if (rDir.x * distVectorC.m128_f32[0] + rDir.y * distVectorC.m128_f32[1] > 0.6f)
                fDistance += -40000.0f;
            sortedActorArray.Add(BSTTuple<float, ObjectRefHandle>(fDistance, pIter->Second));

        }
    }

    for (BSTObjectArena<BSTTuple<float, ObjectRefHandle>, BSTObjectArenaScrapAlloc, 32>::Iterator it = sortedActorArray.begin(), itEnd = sortedActorArray.end(); it != itEnd; ++it)
    {
        NiPointer<TESObjectREFR> spactor;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(it->Second, spactor);
        if (spactor && spactor->Get3D())
        {
            BSFadeNode* pFadeNode = spactor->Get3D()->IsFadeNode();
            if (!((unsigned char)(pFadeNode->uFlags >> 29) & 1) && !DrawWorld::SetSunShadowFocusTarget(pFadeNode, bDialogue))
                break;
        }
    }
}
