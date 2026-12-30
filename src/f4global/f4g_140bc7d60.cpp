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

class AIProcess;
class BGSInventoryItem;
class BGSNote;
class BSInputDeviceManager;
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
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Tags allocations made in its scope.
struct MemoryContextScope {
    unsigned int uiPrevious;
    MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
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
extern void FUN_142107210(Scaleform::GFx::Movie* self); // Scaleform::GFx::Movie::Release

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
    void* data;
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

extern void FUN_141b10d00(BSTArrayBase* self); // BSTArrayBase::BSTArrayBase
extern void FUN_141b10fc0(BSTArrayBase* self); // BSTArrayBase::~BSTArrayBase
// The small array passes the address of its leading allocator storage.
extern void FUN_141b11be0(void* self);         // BSTSmallArrayHeapAllocatorCore::Deallocate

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
        FUN_141b10d00(&kBase);
    }
    ~StackDataArray()
    {
        if (QBuffer()) {
            FUN_141b11be0(this);
            kBase.size = 0;
        }
        FUN_141b10fc0(&kBase);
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

struct BSTArrayIteratorBase { ~BSTArrayIteratorBase() {} };

template <class T>
struct BSTArrayIterator : BSTArrayIteratorBase {
    T* pCurrent;
    explicit BSTArrayIterator(T* p) : pCurrent(p) {}
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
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

extern void FUN_140bc8ea0(TerminalMenu* self, IUIMessageData* apShowMessageData); // TerminalMenu::InitMenu
extern void FUN_140bcaff0(TerminalMenu* self, Scaleform::GFx::Movie& arMovieToAdd, Scaleform::GFx::Movie& arMovieToRemove); // TerminalMenu::SwapMovies
// The mode travels as a 32-bit value, including values from message data.
extern void FUN_140bc87c0(TerminalMenu* self, int aeNewMode); // TerminalMenu::SetMode
extern BSFixedString const& FUN_14204c570(); // InterfaceStrings::QTerminalMenu
extern bool FUN_141ac8110(BSSoundHandle* self); // BSSoundHandle::Stop
extern bool FUN_141ac88c0(BSSoundHandle* self, bool abImmediate); // BSSoundHandle::Release
extern BGSNote* FUN_140bcb820(ObjectRefHandle& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID, unsigned short& arusCurrentHolotapeRefID); // TerminalMenuUtils::GetCurrentHolotape
extern bool FUN_140eb99d0(PlayerCharacter const* self, BGSNote* apHolotape); // PlayerCharacter::IsHolotapePlaying
extern void FUN_140eb9cd0(PlayerCharacter* self, BGSNote* apHolotape); // PlayerCharacter::StopHolotape
extern TESContainer* FUN_1404011f0(TESObjectREFR const* self); // TESObjectREFR::HasContainer
extern BGSInventoryItem& FUN_1401a5f80(); // BGSInventoryItem::GetScratchItem
extern void FUN_140bcfb90(void* self, QuestHolotapeFunctor* apFunctor); // the inventory list's walk with the quest holotape functor
extern void FUN_140bcfef0(TESContainer* self, ContainerQuestHolotapeVisitor const& arVisitor); // TESContainer::ForEachContainerObject
// The two below return a handle through a caller slot; the member form (object in rcx, slot in rdx) is declared flat.
extern ObjectRefHandle* FUN_140411410(TESObjectREFR* self, ObjectRefHandle* apResult); // TESObjectREFR::GetHandle
extern ObjectRefHandle* FUN_140e753a0(AIProcess const* self, ObjectRefHandle* apResult); // AIProcess::GetOccupiedFurniture
extern bool FUN_140315610(TESFurniture* self, TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObject, int aiActionData); // TESFurniture::Activate
extern void FUN_140c1fa60(PipboyManager* self, bool abNoAnim); // PipboyManager::PlayPipboyCloseAnim
extern BSFixedString const& FUN_14204bd30(); // InterfaceStrings::QPipboyMenu
extern void FUN_14204fb60(BSFixedString const& arMenuName, UI_MESSAGE_TYPE aeType, bool abFlag); // BSUIMessageData::SendUIBoolMessage
// The event source is embedded in UI and passed by address.
extern void FUN_140b14510(void* self, TutorialEvent const& arEvent); // BSTEventSource<TutorialEvent>::Notify
extern bool FUN_14000ab60(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut); // GetSmartPointer
// The first argument is the address of the global reference, passed without a copy.
extern void FUN_1404362d0(MenuReference<TESObjectREFR>* const& aspRef, NiPointer<TESObjectREFR> const& aspTapeRef, unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, char const* apChatter, float afNumericData); // TESObjectREFR_Events::SendHolotapeChatter
extern BSFixedString const& FUN_140b03dc0(); // UserEvents::QCancel
extern bool FUN_140bcac60(TerminalMenu* self); // TerminalMenu::OnHolotapeActivate
extern int FUN_140bce1a0(HolotapeInsertFunctor* self, BGSNote* apNote); // the holotape insert functor's call
extern void FUN_1412be320(char const* apSoundNameA); // UIUtils::PlayMenuSound
extern void FUN_140bd32f0(HolotapeMenuItemHandler* self, BGSNote* apHolotape); // HolotapeMenuItemHandler::SetActiveHolotape
// Each key selects a 32-bit direction code.
extern void FUN_140bcdb50(int aeDirection); // HackingGame::MoveSelection
extern bool FUN_141b2bf40(BSInputDeviceManager const* self); // BSInputDeviceManager::IsGamepadConnected
extern bool FUN_1409cc980(Actor const& arActor); // PowerArmor::QActorInPowerArmor
class NiNode : public NiAVObject {};
extern NiPointer<NiNode>& FUN_14127ac70(PowerArmorGeometry* self); // PowerArmorGeometry::GetPipboyPAGeometry
extern Interface3D::Renderer* FUN_140ae5ca0(BSFixedString const& astrName); // Interface3D::Renderer::GetByName
extern NiAVObject* FUN_141c93980(NiAVObject* apScene, BSFixedString const& aName, bool bTestScenegraph, bool abDefer); // BSUtilities::GetObjectByName
extern void FUN_1412c1820(NiAVObject* apMouseTarget); // UIUtils::SetScreenGeometry
extern bool FUN_1412c1830(NiCamera* pCamera, bool pickFirstPersonSceneGraph, float aScreenThickness, float aRefractStrength); // UIUtils::PickScreen
extern bool FUN_1412c1780(float& afU, float& afV); // UIUtils::GetMouseScreenPos
extern bool FUN_1412c17d0(float& aX, float& aY); // UIUtils::GetRefractionOffset

extern Scaleform::GFx::Movie* DAT_145a68e48;
extern UIMessageQueue* DAT_1458d0ac8;
extern MenuReference<TESObjectREFR>* DAT_145a68e40;
extern PlayerCharacter* DAT_145aa4388;
extern void* DAT_145a68d48;
extern PipboyManager* DAT_1459d9dd0;
extern UI* DAT_1458d0898;
extern ObjectRefHandle DAT_1438cce04;
extern BSFixedString DAT_145a68d88;
extern BSFixedString DAT_145a68e50;
extern BSFixedString DAT_145a68e58;
extern NoteOwner* DAT_1458d0af0;
extern HolotapeMenuItemHandler DAT_145a68e18;
extern unsigned char DAT_145a68d46;
extern BSInputDeviceManager* DAT_145a5f668;
extern CameraOwner* DAT_145aa4358;
extern PowerArmorGeometry* DAT_145a601b0;
extern float DAT_1438c9570;
extern float DAT_1438c9588;
extern float DAT_1438ca110;
extern float DAT_1438ca128;

inline UIMessageQueue* GetUIMessageQueue() { return DAT_1458d0ac8; }
inline UI* GetUI() { return DAT_1458d0898; }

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
        FUN_140bc8ea0(this, arMessage.QData());
        break;
    case kReshow:
        if (DAT_145a68e48) {
            FUN_140bcaff0(this, *uiMovie, *DAT_145a68e48);
            if (DAT_145a68e48)
                FUN_142107210(DAT_145a68e48);
            DAT_145a68e48 = 0;
            if (!AutoLoadHolotape)
                FUN_140bc87c0(this, 3);
            else
                GetUIMessageQueue()->AddMessage(FUN_14204c570(), kHide);
        }
        break;
    case kHide: {
        if (DAT_145a68e48) {
            if (uiMovie->GetVisible()) {
                FUN_140bcaff0(this, *DAT_145a68e48, *uiMovie);
                eResult = kIgnore;
            } else {
                FUN_140bcaff0(this, *uiMovie, *DAT_145a68e48);
            }
            break;
        }
        FUN_141ac8110(&hCharScrollLoop);
        FUN_141ac88c0(&hCharScrollLoop, true);
        unsigned int uitapebaseID;
        ObjectRefHandle htaperef;
        htaperef.iBits = 0;
        unsigned short ustapeuniqueID;
        BGSNote* pHolotape = FUN_140bcb820(htaperef, uitapebaseID, ustapeuniqueID);
        if (pHolotape) {
            if (FUN_140eb99d0(DAT_145aa4388, pHolotape))
                FUN_140eb9cd0(DAT_145aa4388, pHolotape);
            if (DAT_145a68e40) {
                if (!bAutoEjectHolotapeOnExit) {
                    QuestHolotapeFunctor kFunctor = { this };
                    BGSInventoryList* pList = DAT_145a68e40->pInventoryList;
                    if (pList) {
                        BSAutoReadLock kLock(pList->kLock);
                        FUN_140bcfb90(pList->kData, &kFunctor);
                    } else {
                        TESContainer* pContainer = FUN_1404011f0(DAT_145a68e40);
                        if (pContainer) {
                            ContainerQuestHolotapeVisitor kVisitor = { &FUN_1401a5f80(), &kFunctor };
                            FUN_140bcfef0(pContainer, kVisitor);
                        }
                    }
                }
                if (bAutoEjectHolotapeOnExit) {
                    RemoveItemData removeData(reinterpret_cast<TESBoundObject*>(pHolotape), 1, 4, DAT_145aa4388);
                    removeData.kStackData.Add(0);
                    DAT_145a68e40->RemoveItem(removeData);
                }
            }
        }
        for (NiPointer<NiAVObject> spObject : CulledObjectsA)
            spObject->SetAppCulled(false);
        if (DAT_145a68e40) {
            AIProcess* pProcess = DAT_145aa4388->pCurrentProcess;
            ObjectRefHandle hTerminal;
            ObjectRefHandle hFurniture;
            if (pProcess && *FUN_140e753a0(pProcess, &hFurniture) == *FUN_140411410(DAT_145a68e40, &hTerminal))
                FUN_140315610(reinterpret_cast<TESFurniture*>(DAT_145a68e40->data.pObjectReference), DAT_145a68e40, DAT_145aa4388, 0, 0);
        } else if (DAT_145a68d48) {
            FUN_140c1fa60(DAT_1459d9dd0, true);
        } else if (!GetUI()->GetMenuOpen(FUN_14204bd30())) {
            FUN_14204fb60(FUN_14204bd30(), kShow, true);
        }
        if (eMode == 1)
            FUN_140b14510(&DAT_1458d0898->tutorialSource, TutorialEvent(BSFixedString("HackingExited")));
        break;
    }
    case 12:
        if (arMessage.QData() && eMode == 6) {
            unsigned int uitapebaseID = 0;
            unsigned short ustapeuniqueID = 0;
            ObjectRefHandle htaperef = DAT_1438cce04;
            if (FUN_140bcb820(htaperef, uitapebaseID, ustapeuniqueID)) {
                BSUIMessageData* pmessageData = static_cast<BSUIMessageData*>(arMessage.QData());
                NiPointer<TESObjectREFR> sptaperef;
                FUN_14000ab60(htaperef, sptaperef);
                FUN_1404362d0(DAT_145a68e40, sptaperef, uitapebaseID, ustapeuniqueID, pmessageData->strID.QString(), pmessageData->data.f);
            }
        }
        break;
    case 6:
        if (arMessage.QData()) {
            MemoryContextScope kMemoryContext(0x42);
            BSUIMessageData* data = dynamic_cast<BSUIMessageData*>(arMessage.QData());
            if (data) {
                if (eMode == 7 && data->strID.pData == DAT_145a68d88.pData) {
                    FUN_140bc87c0(this, data->data.u);
                } else if (data->strID.pData == DAT_145a68e50.pData) {
                    CancelPressRegistered = true;
                    OnButtonEventRelease(FUN_140b03dc0());
                } else if (data->strID.pData == DAT_145a68e58.pData) {
                    FUN_140bcac60(this);
                } else {
                    RemoveItemData removeData;
                    HolotapeInsertFunctor kFunctor = { data, removeData };
                    for (BGSNote* pNote : DAT_1458d0af0->NoteA) {
                        if (FUN_140bce1a0(&kFunctor, pNote) != 1)
                            break;
                    }
                    if (removeData.pObject) {
                        FUN_1412be320("UITerminalHolotapeIn");
                        DAT_145aa4388->RemoveItem(removeData);
                        FUN_140bd32f0(&DAT_145a68e18, reinterpret_cast<BGSNote*>(removeData.pObject));
                        bAutoEjectHolotapeOnExit = true;
                        FUN_140bc87c0(this, 6);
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
            if (pEvent->Type == 5 && eMode == 1 && (DAT_145a68d46 & 1) && !(DAT_145a68d46 & 4)) {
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
                FUN_140bcdb50(eDirection);
                break;
            }
            if (!FUN_141b2bf40(DAT_145a5f668)) {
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
                    if (DAT_145a68e40) {
                        pRoot = DAT_145a68e40->Get3D2();
                        pCamera = DAT_145aa4358->pCamera;
                    } else if (!FUN_1409cc980(*DAT_145aa4388)) {
                        pRoot = DAT_145aa4388->Get3D1(true);
                        fScreenThickness = DAT_1438c9570;
                        fRefractStrength = DAT_1438c9588;
                        bFirstPerson = true;
                        pCamera = DAT_145aa4358->pCamera;
                    } else {
                        pRoot = FUN_14127ac70(DAT_145a601b0).m_pObject;
                        Interface3D::Renderer* pRenderer = FUN_140ae5ca0(customRendererName);
                        if (pRenderer)
                            pCamera = pRenderer->pCamera;
                        fScreenThickness = DAT_1438ca110;
                        fRefractStrength = DAT_1438ca128;
                    }
                    NiAVObject* pScreen = FUN_141c93980(pRoot, BSFixedString("Screen:0"), true, true);
                    if (pScreen && pCamera) {
                        FUN_1412c1820(pScreen);
                        if (FUN_1412c1830(pCamera, bFirstPerson, fScreenThickness, fRefractStrength)) {
                            float newY;
                            float newX;
                            FUN_1412c1780(newX, newY);
                            float refractOffsetY;
                            float refractOffsetX;
                            FUN_1412c17d0(refractOffsetX, refractOffsetY);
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
