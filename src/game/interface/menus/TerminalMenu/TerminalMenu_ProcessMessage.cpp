#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "BSScaleformExternalTexture.h"
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include <intrin.h>
#include <new>
#include "AIProcess.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSInventoryItem.h"
#include "types/BSInputDeviceManager.h"
#include "types/BGSMessage.h"

class BGSNote;
class HolotapeMenuItemHandler;
class NiCamera;
class PipboyManager;
class PlayerCharacter;
class PowerArmorGeometry;
class TESBoundObject;
class TESContainer;
class TESFurniture;
class TerminalMenu;

#define V4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)

// The per-thread memory context of the allocator.
extern __declspec(thread) unsigned int etMemContextS;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum UI_MESSAGE_TYPE { kUpdate, kShow, kReshow, kHide };
enum UI_MESSAGE_RESULTS { kHandled, kIgnore, kPassOn };

class IUIMessageData {
public:
    virtual ~IUIMessageData();
    char pad08[0x10];
};

class BSUIMessageData : public IUIMessageData {
public:
    void* pString;       // 0x18
    BSFixedString strID; // 0x20
    union {
        unsigned int u;
        float f;
    } data;
};

namespace Scaleform {
namespace GFx {
struct Event {
    int Type;
    int pad04;
    float x;
    float y;
};
struct KeyEvent {
    int Type;
    int pad04;
    int KeyCode;
};
struct Viewport {
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned int Flags;
    float Scale;
    float AspectRatio;
    Viewport()
    {
        BufferWidth = 0;
        BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
        Scale = AspectRatio = 1.0f;
    }
};
class Movie {
public:
    V4(m0)
    V4(m1)
    virtual void m2a();
    virtual void m2b();
    virtual bool GetVisible() const; // slot 10
    virtual void m2d();
    virtual void m3a();
    virtual void GetViewport(Viewport* apViewport) const; // slot 13
};
}
}
extern void Scaleform_GFx_Movie_Release(Scaleform::GFx::Movie* self); // Scaleform::GFx::Movie::Release

class BSUIScaleformData : public IUIMessageData {
public:
    Scaleform::GFx::Event* pEvent; // 0x18
};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual IUIMessageData* QData();
    virtual const IUIMessageData* QData() const;
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
};

class TutorialEvent {
public:
    BSFixedString name;
    BGSMessage* data;
    TutorialEvent(const BSFixedString& arName) : name(arName), data(0) {}
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& aMenuName);
    char pad00[0x120];
    char tutorialSource;
};


class NiAVObject : public NiRefObject {
public:
    virtual void n0c();
    virtual void n0d();
    V4(n1)
    V4(n2)
    V16(n3)
    V16(n4)
    virtual void n5a();
    virtual void SetAppCulled(bool abCulled); // slot 45
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct RemoveItemData;

// These calls use primary virtual slots 109, 139 and 178 beyond TESForm's 74 slots.
template<class Base>
class MenuReference : public Base {
public:
    V16(rA)
    V16(rB)
    virtual void rExtraA();
    virtual void rExtraB();
    virtual void rCa();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData); // slot 109
    virtual void rCc();
    virtual void rCd();
    V4(rD)
    V16(rE)
    V4(rF)
    virtual void rHa();
    virtual void rHb();
    virtual void rHc();
    virtual NiAVObject* Get3D1(bool abFirstPerson) const; // slot 139: Get3D(bool)
    V16(rI)
    V16(rJ)
    V4(rK)
    virtual void rLa();
    virtual void rLb();
    virtual NiAVObject* Get3D2() const; // slot 178: Get3D()
};

class BGSInventoryList {
public:
    char pad00[0x58];
    char kData[0x20];        // 0x58
    BSReadWriteLock kLock;   // 0x78
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock);
    ~BSAutoReadLock();
    BSReadWriteLock* pLock;
};
inline BSAutoReadLock::BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
inline BSAutoReadLock::~BSAutoReadLock()
{
    if (pLock)
        pLock->UnlockRead();
}

class PlayerCharacter : public MenuReference<Actor> {};

extern void BSTArrayBase_ctor(BSTArrayBase* self); // BSTArrayBase::BSTArrayBase
extern void BSTArrayBase_dtor(BSTArrayBase* self); // BSTArrayBase::~BSTArrayBase
// The small array passes the address of its leading allocator storage.
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);         // BSTSmallArrayHeapAllocatorCore::Deallocate

// A small array of four stack ids with its inline buffer.
struct StackDataArray {
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        unsigned int* pHeap;
        unsigned int kLocal[4];
    };
    BSTArrayBase kBase;

    StackDataArray()
    {
        uiCapacity = 0;
        bLocal = true;
        BSTArrayBase_ctor(&kBase);
    }
    ~StackDataArray()
    {
        if (QBuffer()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            kBase.size = 0;
        }
        BSTArrayBase_dtor(&kBase);
    }
    unsigned int* QBuffer() { return bLocal ? kLocal : pHeap; }
    void Add(unsigned int auiValue)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > kFunctor(reinterpret_cast<BSTSmallArrayHeapAllocator<16>*>(this));
        unsigned int uiIndex = kBase.AddUninitialized(kFunctor, uiCapacity, sizeof(unsigned int));
        if (uiIndex != 0xffffffff)
            new (&QBuffer()[uiIndex]) unsigned int(auiValue);
    }
};

struct RemoveItemData {
    RemoveItemData() : pObject(0), uiCount(1), eReason(0), pOtherContainer(0), pDropLoc(0), pRotate(0) {}
    RemoveItemData(TESBoundObject* apObject, unsigned int auiCount, int aeReason, TESObjectREFR* apOtherContainer)
        : pObject(apObject), uiCount(auiCount), eReason(aeReason), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0)
    {
    }
    StackDataArray kStackData;       // 0x00
    TESBoundObject* pObject;         // 0x20
    unsigned int uiCount;            // 0x28
    int eReason;                     // 0x2c
    TESObjectREFR* pOtherContainer;  // 0x30
    const NiPoint3* pDropLoc;        // 0x38
    const NiPoint3* pRotate;         // 0x40
};



template <class T>
struct PtrArray : BSTArray<T, BSTArrayHeapAllocator> {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() { return Iterator(!size ? 0 : static_cast<T*>(data)); }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

struct NoteOwner {
    char pad00[0x4a8];
    PtrArray<BGSNote*> NoteA;
};

struct CameraOwner {
    char pad00[0x140];
    NiCamera* pCamera;
};

namespace Interface3D {
class Renderer {
public:
    char pad00[0x1b0];
    NiCamera* pCamera;
};
}

struct HolotapeInsertFunctor {
    BSUIMessageData*& pData;
    RemoveItemData& kRemoveData;
};

struct QuestHolotapeFunctor {
    TerminalMenu* pMenu;
};

struct ContainerQuestHolotapeVisitor {
    BGSInventoryItem* pScratchItem;
    QuestHolotapeFunctor* pFunctor;
};

class IMenu {
public:
    virtual ~IMenu();
    virtual void i0b();
    virtual void i0c();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage); // slot 3
    V4(i1)
    V4(i2)
    virtual void i3a();
    virtual void i3b();
    virtual void i3c();
    virtual bool OnButtonEventRelease(const BSFixedString& arUserEvent); // slot 15
    char pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;     // 0x40
    BSFixedString customRendererName;   // 0x48
};

extern void TerminalMenu_InitMenu(TerminalMenu* self, IUIMessageData* apShowMessageData); // TerminalMenu::InitMenu
extern void TerminalMenu_SwapMovies(TerminalMenu* self, Scaleform::GFx::Movie& arMovieToAdd, Scaleform::GFx::Movie& arMovieToRemove); // TerminalMenu::SwapMovies
// The mode travels as a 32-bit value, including values from message data.
extern void TerminalMenu_SetMode(TerminalMenu* self, int aeNewMode); // TerminalMenu::SetMode
extern BSFixedString const& InterfaceStrings_QTerminalMenu(); // InterfaceStrings::QTerminalMenu
extern bool BSSoundHandle_Stop(BSSoundHandle* self); // BSSoundHandle::Stop
extern bool BSSoundHandle_Release(BSSoundHandle* self, bool abImmediate); // BSSoundHandle::Release
extern BGSNote* TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(ObjectRefHandle& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID, unsigned short& arusCurrentHolotapeRefID); // TerminalMenuUtils::GetCurrentHolotape
extern bool PlayerCharacter_IsHolotapePlaying(PlayerCharacter const* self, BGSNote* apHolotape); // PlayerCharacter::IsHolotapePlaying
extern void PlayerCharacter_StopHolotape(PlayerCharacter* self, BGSNote* apHolotape); // PlayerCharacter::StopHolotape
extern TESContainer* TESObjectREFR_HasContainer(TESObjectREFR const* self); // TESObjectREFR::HasContainer
extern BGSInventoryItem& BGSInventoryItem_GetScratchItem(); // BGSInventoryItem::GetScratchItem
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab(void* self, QuestHolotapeFunctor* apFunctor); // the inventory list's walk with the quest holotape functor
extern void TESContainer_ForEachContainerObject_lambda_4ef44d26(TESContainer* self, ContainerQuestHolotapeVisitor const& arVisitor); // TESContainer::ForEachContainerObject
// The two below return a handle through a caller slot; the member form (object in rcx, slot in rdx) is declared flat.
extern ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* self, ObjectRefHandle* apResult); // TESObjectREFR::GetHandle
extern ObjectRefHandle* AIProcess_GetOccupiedFurniture(AIProcess const* self, ObjectRefHandle* apResult); // AIProcess::GetOccupiedFurniture
extern bool TESFurniture_Activate(TESFurniture* self, TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObject, int aiActionData); // TESFurniture::Activate
extern void PipboyManager_PlayPipboyCloseAnim(PipboyManager* self, bool abNoAnim); // PipboyManager::PlayPipboyCloseAnim
extern BSFixedString const& InterfaceStrings_QPipboyMenu(); // InterfaceStrings::QPipboyMenu
extern void BSUIMessageData_SendUIBoolMessage(BSFixedString const& arMenuName, UI_MESSAGE_TYPE aeType, bool abFlag); // BSUIMessageData::SendUIBoolMessage
// The event source is embedded in UI and passed by address.
extern void BSTEventSource_TutorialEvent_Notify(void* self, TutorialEvent const& arEvent); // BSTEventSource<TutorialEvent>::Notify
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut); // GetSmartPointer
// The first argument is the address of the global reference, passed without a copy.
extern void TESObjectREFR_Events_SendHolotapeChatter(MenuReference<TESObjectREFR>* const& aspRef, NiPointer<TESObjectREFR> const& aspTapeRef, unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, char const* apChatter, float afNumericData); // TESObjectREFR_Events::SendHolotapeChatter
extern BSFixedString const& UserEvents_QCancel(); // UserEvents::QCancel
extern bool TerminalMenu_OnHolotapeActivate(TerminalMenu* self); // TerminalMenu::OnHolotapeActivate
extern int TerminalMenu_lambda_2b4f0ff9_operator_call(HolotapeInsertFunctor* self, BGSNote* apNote); // the holotape insert functor's call
extern void UIUtils_PlayMenuSound_char(char const* apSoundNameA); // UIUtils::PlayMenuSound
extern void HolotapeMenuItemHandler_SetActiveHolotape(HolotapeMenuItemHandler* self, BGSNote* apHolotape); // HolotapeMenuItemHandler::SetActiveHolotape
// Each key selects a 32-bit direction code.
extern void HackingGame_MoveSelection(int aeDirection); // HackingGame::MoveSelection
extern bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager const* self); // BSInputDeviceManager::IsGamepadConnected
extern bool PowerArmor_QActorInPowerArmor(Actor const& arActor); // PowerArmor::QActorInPowerArmor
class NiNode : public NiAVObject {};
extern NiPointer<NiNode>& PowerArmorGeometry_GetPipboyPAGeometry(PowerArmorGeometry* self); // PowerArmorGeometry::GetPipboyPAGeometry
extern Interface3D::Renderer* Interface3D_Renderer_GetByName(BSFixedString const& astrName); // Interface3D::Renderer::GetByName
extern NiAVObject* BSUtilities_GetObjectByName(NiAVObject* apScene, BSFixedString const& aName, bool bTestScenegraph, bool abDefer); // BSUtilities::GetObjectByName
extern void UIUtils_SetScreenGeometry(NiAVObject* apMouseTarget); // UIUtils::SetScreenGeometry
extern bool UIUtils_PickScreen(NiCamera* pCamera, bool pickFirstPersonSceneGraph, float aScreenThickness, float aRefractStrength); // UIUtils::PickScreen
extern bool UIUtils_GetMouseScreenPos(float& afU, float& afV); // UIUtils::GetMouseScreenPos
extern bool UIUtils_GetRefractionOffset(float& aX, float& aY); // UIUtils::GetRefractionOffset

extern Scaleform::GFx::Movie* TerminalMenuUtils_pHolotapeMovie;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern MenuReference<TESObjectREFR>* TerminalMenuUtils_spTerminalRef;
extern PlayerCharacter* pPlayer_2;
extern void* TerminalMenuUtils_pDefaultTerminalObj;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern BSFixedString TerminalRunResultsCallback_sCallbackTypeC;
extern BSFixedString TerminalMenuUtils_strBackLevel;
extern BSFixedString TerminalMenuUtils_strHolotapeActivate;
extern NoteOwner* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern HolotapeMenuItemHandler TerminalMenuUtils_holotapeMenuItemHandler;
extern unsigned char HackingGame_ucFlags;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern CameraOwner* Main_spWorldRoot;
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern float fPipboyScreenGlassDepth_uValue_str;
extern float fPipboyScreenGlassRefractStrength_uValue_str;
extern float fPipboyScreenGlassDepth_PowerArmor_uValue_str;
extern float fPipboyScreenGlassRefractStrength_PowerArmor_uValue_str;

inline UIMessageQueue* GetUIMessageQueue() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }
inline UI* GetUI() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }

class HolotapeMenuItemHandler {
};

class TerminalMenu : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    char pad50[0x168];
    PtrArray<NiPointer<NiAVObject> > CulledObjectsA; // 0x1b8
    PtrArray<class BGSTerminal*> HistoryA;
    char pad1e8[0x38];
    BSScaleformExternalTexture DisplayImage;
    BSSoundHandle hCharScrollLoop;      // 0x238
    int eMode;                          // 0x240
    char pad244[0x1c];
    bool bAutoEjectHolotapeOnExit;      // 0x260
    bool CancelPressRegistered;         // 0x261
    bool AutoLoadHolotape;              // 0x262
};

// src: PC_PDB_2019 0x140bc7d60
UI_MESSAGE_RESULTS TerminalMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS eResult = kHandled;
    switch (arMessage.type) {
    case kShow:
        TerminalMenu_InitMenu(this, arMessage.QData());
        break;
    case kReshow:
        if (TerminalMenuUtils_pHolotapeMovie) {
            TerminalMenu_SwapMovies(this, *uiMovie, *TerminalMenuUtils_pHolotapeMovie);
            if (TerminalMenuUtils_pHolotapeMovie)
                Scaleform_GFx_Movie_Release(TerminalMenuUtils_pHolotapeMovie);
            TerminalMenuUtils_pHolotapeMovie = 0;
            if (!AutoLoadHolotape)
                TerminalMenu_SetMode(this, 3);
            else
                GetUIMessageQueue()->AddMessage(InterfaceStrings_QTerminalMenu(), kHide);
        }
        break;
    case kHide: {
        if (TerminalMenuUtils_pHolotapeMovie) {
            if (uiMovie->GetVisible()) {
                TerminalMenu_SwapMovies(this, *TerminalMenuUtils_pHolotapeMovie, *uiMovie);
                eResult = kIgnore;
            } else {
                TerminalMenu_SwapMovies(this, *uiMovie, *TerminalMenuUtils_pHolotapeMovie);
            }
            break;
        }
        BSSoundHandle_Stop(&hCharScrollLoop);
        BSSoundHandle_Release(&hCharScrollLoop, true);
        unsigned int uitapebaseID;
        ObjectRefHandle htaperef;
        htaperef.iBits = 0;
        unsigned short ustapeuniqueID;
        BGSNote* pHolotape = TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(htaperef, uitapebaseID, ustapeuniqueID);
        if (pHolotape) {
            if (PlayerCharacter_IsHolotapePlaying(pPlayer_2, pHolotape))
                PlayerCharacter_StopHolotape(pPlayer_2, pHolotape);
            if (TerminalMenuUtils_spTerminalRef) {
                if (!bAutoEjectHolotapeOnExit) {
                    QuestHolotapeFunctor kFunctor = { this };
                    BGSInventoryList* pList = TerminalMenuUtils_spTerminalRef->pInventoryList;
                    if (pList) {
                        BSAutoReadLock kLock(pList->kLock);
                        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bab6dcab(pList->kData, &kFunctor);
                    } else {
                        TESContainer* pContainer = TESObjectREFR_HasContainer(TerminalMenuUtils_spTerminalRef);
                        if (pContainer) {
                            ContainerQuestHolotapeVisitor kVisitor = { &BGSInventoryItem_GetScratchItem(), &kFunctor };
                            TESContainer_ForEachContainerObject_lambda_4ef44d26(pContainer, kVisitor);
                        }
                    }
                }
                if (bAutoEjectHolotapeOnExit) {
                    RemoveItemData removeData(reinterpret_cast<TESBoundObject*>(pHolotape), 1, 4, pPlayer_2);
                    removeData.kStackData.Add(0);
                    TerminalMenuUtils_spTerminalRef->RemoveItem(removeData);
                }
            }
        }
        for (NiPointer<NiAVObject> spObject : CulledObjectsA)
            spObject->SetAppCulled(false);
        if (TerminalMenuUtils_spTerminalRef) {
            AIProcess* pProcess = pPlayer_2->pCurrentProcess;
            ObjectRefHandle hTerminal;
            ObjectRefHandle hFurniture;
            if (pProcess && *AIProcess_GetOccupiedFurniture(pProcess, &hFurniture) == *TESObjectREFR_GetHandle(TerminalMenuUtils_spTerminalRef, &hTerminal))
                TESFurniture_Activate(reinterpret_cast<TESFurniture*>(TerminalMenuUtils_spTerminalRef->data.pObjectReference), TerminalMenuUtils_spTerminalRef, pPlayer_2, 0, 0);
        } else if (TerminalMenuUtils_pDefaultTerminalObj) {
            PipboyManager_PlayPipboyCloseAnim(BSTSingletonSDMBase_pinstanceS_PipboyManager, true);
        } else if (!GetUI()->GetMenuOpen(InterfaceStrings_QPipboyMenu())) {
            BSUIMessageData_SendUIBoolMessage(InterfaceStrings_QPipboyMenu(), kShow, true);
        }
        if (eMode == 1)
            BSTEventSource_TutorialEvent_Notify(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorialSource, TutorialEvent(BSFixedString("HackingExited")));
        break;
    }
    case 12:
        if (arMessage.QData() && eMode == 6) {
            unsigned int uitapebaseID = 0;
            unsigned short ustapeuniqueID = 0;
            ObjectRefHandle htaperef = BSUntypedPointerHandle_21_5_hNull;
            if (TerminalMenuUtils_GetCurrentHolotape_BSPointerHandle(htaperef, uitapebaseID, ustapeuniqueID)) {
                BSUIMessageData* pmessageData = static_cast<BSUIMessageData*>(arMessage.QData());
                NiPointer<TESObjectREFR> sptaperef;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(htaperef, sptaperef);
                TESObjectREFR_Events_SendHolotapeChatter(TerminalMenuUtils_spTerminalRef, sptaperef, uitapebaseID, ustapeuniqueID, pmessageData->strID.QString(), pmessageData->data.f);
            }
        }
        break;
    case 6:
        if (arMessage.QData()) {
            MemoryContextScope kMemoryContext(0x42);
            BSUIMessageData* data = dynamic_cast<BSUIMessageData*>(arMessage.QData());
            if (data) {
                if (eMode == 7 && data->strID.pData == TerminalRunResultsCallback_sCallbackTypeC.pData) {
                    TerminalMenu_SetMode(this, data->data.u);
                } else if (data->strID.pData == TerminalMenuUtils_strBackLevel.pData) {
                    CancelPressRegistered = true;
                    OnButtonEventRelease(UserEvents_QCancel());
                } else if (data->strID.pData == TerminalMenuUtils_strHolotapeActivate.pData) {
                    TerminalMenu_OnHolotapeActivate(this);
                } else {
                    RemoveItemData removeData;
                    HolotapeInsertFunctor kFunctor = { data, removeData };
                    for (BGSNote* pNote : BSTSingletonSDMBase_pinstanceS_PipboyDataManager->NoteA) {
                        if (TerminalMenu_lambda_2b4f0ff9_operator_call(&kFunctor, pNote) != 1)
                            break;
                    }
                    if (removeData.pObject) {
                        UIUtils_PlayMenuSound_char("UITerminalHolotapeIn");
                        pPlayer_2->RemoveItem(removeData);
                        HolotapeMenuItemHandler_SetActiveHolotape(&TerminalMenuUtils_holotapeMenuItemHandler, reinterpret_cast<BGSNote*>(removeData.pObject));
                        bAutoEjectHolotapeOnExit = true;
                        TerminalMenu_SetMode(this, 6);
                    }
                }
            }
        }
        break;
    case 5:
        if (!arMessage.QData())
            break;
        {
            Scaleform::GFx::Event* pEvent = static_cast<BSUIScaleformData*>(arMessage.QData())->pEvent;
            if (pEvent->Type == 5 && eMode == 1 && (HackingGame_ucFlags & 1) && !(HackingGame_ucFlags & 4)) {
                int iKey = reinterpret_cast<Scaleform::GFx::KeyEvent*>(pEvent)->KeyCode;
                int eDirection;
                if (iKey == 0x26)
                    eDirection = 1;
                else if (iKey == 0x28)
                    eDirection = 3;
                else if (iKey == 0x25)
                    eDirection = 4;
                else if (iKey == 0x27)
                    eDirection = 2;
                else
                    break;
                HackingGame_MoveSelection(eDirection);
                break;
            }
            if (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
                switch (pEvent->Type) {
                case 1:
                case 2:
                case 3:
                case 4: {
                    float fScreenThickness = 0.0f;
                    bool bFirstPerson = false;
                    NiCamera* pCamera = 0;
                    float fRefractStrength = 0.0f;
                    NiAVObject* pRoot;
                    if (TerminalMenuUtils_spTerminalRef) {
                        pRoot = TerminalMenuUtils_spTerminalRef->Get3D2();
                        pCamera = Main_spWorldRoot->pCamera;
                    } else if (!PowerArmor_QActorInPowerArmor(*pPlayer_2)) {
                        pRoot = pPlayer_2->Get3D1(true);
                        fScreenThickness = fPipboyScreenGlassDepth_uValue_str;
                        fRefractStrength = fPipboyScreenGlassRefractStrength_uValue_str;
                        bFirstPerson = true;
                        pCamera = Main_spWorldRoot->pCamera;
                    } else {
                        pRoot = PowerArmorGeometry_GetPipboyPAGeometry(BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry).m_pObject;
                        Interface3D::Renderer* pRenderer = Interface3D_Renderer_GetByName(customRendererName);
                        if (pRenderer)
                            pCamera = pRenderer->pCamera;
                        fScreenThickness = fPipboyScreenGlassDepth_PowerArmor_uValue_str;
                        fRefractStrength = fPipboyScreenGlassRefractStrength_PowerArmor_uValue_str;
                    }
                    NiAVObject* pScreen = BSUtilities_GetObjectByName(pRoot, BSFixedString("Screen:0"), true, true);
                    if (pScreen && pCamera) {
                        UIUtils_SetScreenGeometry(pScreen);
                        if (UIUtils_PickScreen(pCamera, bFirstPerson, fScreenThickness, fRefractStrength)) {
                            float newY;
                            float newX;
                            UIUtils_GetMouseScreenPos(newX, newY);
                            float refractOffsetY;
                            float refractOffsetX;
                            UIUtils_GetRefractionOffset(refractOffsetX, refractOffsetY);
                            Scaleform::GFx::Viewport viewport;
                            uiMovie->GetViewport(&viewport);
                            pEvent->x = (refractOffsetX + newX) * static_cast<float>(viewport.BufferWidth);
                            pEvent->y = (refractOffsetY + newY) * static_cast<float>(viewport.BufferHeight);
                        } else if (pEvent->Type == 3) {
                            pEvent->x = 1.17549435e-38f;
                            pEvent->y = 1.17549435e-38f;
                        }
                    }
                    break;
                }
                }
            }
        }
        eResult = IMenu::ProcessMessage(arMessage);
        break;
    default:
        eResult = IMenu::ProcessMessage(arMessage);
        break;
    }
    return eResult;
}
