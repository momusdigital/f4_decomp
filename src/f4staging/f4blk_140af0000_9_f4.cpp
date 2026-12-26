// src/f4staging/f4blk_140af0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include "BSFixedString.h"

// @f4 0x140af9200
namespace f4m_140af9200 {
// src: PC_PDB_2019 0x140af9200

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apInitState, uint32_t* apState);
    friend void* AllocateMemory(size_t auiSize, uint32_t auiAlignment);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* AllocateMemory(size_t auiSize, uint32_t auiAlignment)
{
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980.Allocate(auiSize, auiAlignment, true);
}

struct BSHandleRefObject
{
    uint64_t uiVTable;
    uint32_t uiRefCountAndHandle;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

class TESForm
{
public:
    void SetTemporary();
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR();

    BSPointerHandle<TESObjectREFR> GetHandle();
};

extern BSPointerHandle<TESObjectREFR> DAT_145a66cf0;

inline bool IsHandleValid(const BSUntypedPointerHandle<21, 5>& arHandle)
{
    uint32_t index = arHandle.uiHandle & 0x1fffff;
    HandleEntry& entry = DAT_1438cd030[index];
    if ((entry.uiBits & 0x4000000) && ((entry.uiBits ^ arHandle.uiHandle) & 0x3e00000) == 0)
        return (entry.pObject->uiRefCountAndHandle >> 11) == index;
    return false;
}

class MapMarker
{
public:
    static void CreatePlayerMarker();
};

void MapMarker::CreatePlayerMarker()
{
    if (!IsHandleValid(DAT_145a66cf0))
    {
        TESObjectREFR* marker = new (AllocateMemory(0x110, 0x10)) TESObjectREFR;
        DAT_145a66cf0 = marker->GetHandle();
        marker->SetTemporary();
    }
}
}   // namespace f4m_140af9200

// @f4 0x140af9300
namespace f4m_140af9300 {
class HandleManager;
class TESWorldSpace;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&iRefCount, -1) - 1) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class TESObjectREFR
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t uiFormData[0x20];
    BSHandleRefObject kHandleRef;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    uint8_t uiActorData[0x8B0 - 0x30];
    TESWorldSpace* pCachedWorldSpace;
};

extern PlayerCharacter* DAT_145aa4388;

class TESWorldSpace
{
public:
    TESWorldSpace* GetParentWorldSimple() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->kHandleRef.DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            if (apObject)
                apObject->kHandleRef.IncRefCount();
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->kHandleRef.DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// One slot of the reference handle table: the handle bits issued for it and the object's ref count block.
struct HandleTableEntry
{
    uint32_t iBits;
    BSHandleRefObject* pObject;
};

extern HandleTableEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const uint32_t iBits = arHandle.kHandle.iBits;
        if (iBits)
        {
            const uint32_t uiIndex = iBits & 0x1FFFFF;
            const uint32_t uiAge = iBits & 0x3E00000;
            HandleTableEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pRefObject = rEntry.pObject;
            arSmartPointer = pRefObject ? reinterpret_cast<T*>(reinterpret_cast<char*>(pRefObject) - 0x20) : 0;
            const uint32_t iEntryBits = rEntry.iBits;
            if ((iEntryBits & 0x4000000) && (iEntryBits & 0x3E00000) == uiAge
                && (static_cast<uint32_t>(arSmartPointer.pObject->kHandleRef.iRefCount) >> 11) == uiIndex)
                return true;
            arHandle.kHandle.iBits = 0;
        }
        arSmartPointer = 0;
        return false;
    }
};

// Reports whether a reference shares the player's worldspace or one of its parent worldspaces.
struct InPlayerWorldSpaceFunctor
{
    void FUN_140af9300(BSPointerHandle<TESObjectREFR>& arHandle) const;

    bool& rbSameWorld;
};

void InPlayerWorldSpaceFunctor::FUN_140af9300(BSPointerHandle<TESObjectREFR>& arHandle) const
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    TESWorldSpace* pPlayerWorld = DAT_145aa4388->GetWorldspace();
    if (!pPlayerWorld)
        pPlayerWorld = DAT_145aa4388->pCachedWorldSpace;
    while (spRef.pObject && !rbSameWorld && pPlayerWorld)
    {
        TESWorldSpace* pRefWorld = spRef.pObject->GetWorldspace();
        while (!rbSameWorld && pRefWorld)
        {
            rbSameWorld = pRefWorld == pPlayerWorld;
            pRefWorld = pRefWorld->GetParentWorldSimple();
        }
        pPlayerWorld = pPlayerWorld->GetParentWorldSimple();
    }
}
}   // namespace f4m_140af9300

// @f4 0x140af9a80
namespace f4m_140af9a80 {
class BGSInventoryItem;
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int&) const;
};
extern BGSInventoryInterface* DAT_1458d4980;

// Member names below are inferred from their uses.
template <uint32_t Bytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocalFlag;
    void* heapData; // Shares storage with the inline elements.
};

namespace BSContainer { enum ForEachResult { Stop, Continue }; }

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : current(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
    T* current;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    void Remove(unsigned int index, unsigned int count);
    iterator IteratorAt(unsigned int index) {
        if (!size) return iterator(0);
        return iterator(GetData() + index);
    }
    unsigned int IndexOf(iterator it) const
    {
        return static_cast<unsigned int>(it.current - GetData());
    }
    iterator RemoveAt(iterator position)
    {
        unsigned int index = IndexOf(position);
        Remove(index, 1);
        return IteratorAt(index);
    }
    template <class Functor>
    void ConditionalRemove(const Functor& predicate, bool fast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end() && result == BSContainer::Continue) {
            bool erase;
            result = predicate(*it, erase);
            if (erase) {
                if (fast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            } else {
                ++it;
            }
        }
    }
    iterator RemoveFast(iterator);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class InventoryUserUIInterfaceEntry {
public:
    void RemoveStackID(unsigned int);
    unsigned int hInvHandle;  // InventoryInterface::Handle
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

// Layout and names from PC_PDB_2019 (BSTEventSource<...>, 0x58 bytes).
struct InvInterfaceStateChangeEvent;
template <class Event> class BSTEventSink;

template <class Event>
class BSTEventSource {
protected:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
protected:
    unsigned int hInventoryRef;  // BSPointerHandle<TESObjectREFR>
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;
};

class BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
public:
    bool RemoveEntry(const BGSInventoryItem& arItem, unsigned int aStackID);
};

// Name is ours: the original is an anonymous lambda in BarterMenu.cpp.
struct RemoveMatchingStack {
    const BGSInventoryItem& item;
    const unsigned int& stackID;
    bool& removed;

    BSContainer::ForEachResult operator()(InventoryUserUIInterfaceEntry& entry, bool& erase) const
    {
        erase = false;
        if (DAT_1458d4980->RequestInventoryItem(entry.hInvHandle) == &item) {
            entry.RemoveStackID(stackID);
            removed = true;
            erase = entry.usStackIndexA.size == 0;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140af9a80
bool BarterMenuTentativeInventoryUIInterface::RemoveEntry(const BGSInventoryItem& arItem, unsigned int aStackID)
{
    bool removed = false;
    RemoveMatchingStack predicate = { arItem, aStackID, removed };
    StackedEntriesA.ConditionalRemove(predicate, false);
    return removed;
}
}   // namespace f4m_140af9a80

// @f4 0x140af9b70
namespace f4m_140af9b70 {
// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QBarterMenu();
}


namespace Scaleform {
// A counted pointer of Scaleform.  src: PC_PDB_2019 (class name)
template <class C>
class Ptr {
public:
    C* pObject;
};
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie scales to the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ScaleModeType {
        SM_NoScale = 0,
        SM_ShowAll = 1,
    };
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};

// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

class UIMessage;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    uint8_t pad48[0x10];
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[0x14];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct InvInterfaceStateChangeEvent;
class MenuOpenCloseEvent;

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and bases)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>,
    public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    ContainerMenuBase(const char* apMenuName);
    uint8_t padF0[0x340];
};


// A counter the container menu raises when it opens.  src: reasoned
struct ContainerMenuCounters {
    uint8_t pad000[0x1b0];
    unsigned int uiContainerMenusOpened;         // +1B0
};
extern ContainerMenuCounters* DAT_1467220e8;
// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The empty entry that ends every hash map's chains.  src: PC_PDB_2019 (deadbeef); use src: modding community
// (CommonLibF4: the sentinel)
extern void* DAT_14377c8b8;

class ItemBarterData;
// A hash map of the bartered items.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct BarteredItemsHashMap {
    struct Entry;
    BarteredItemsHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_14377c8b8), entries(0) {}

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

// The handle of a game object.  src: PC_PDB_2019 (class name BSPointerHandle)
struct ObjectHandle {
    ObjectHandle() : handle(0) {}
    uint32_t handle;
};

// The menus' view of an inventory.  src: PC_PDB_2019 (class name)
class InventoryUserUIInterface {
public:
    // src: PC_PDB_2019 (bound name)
    InventoryUserUIInterface();
    uint8_t pad00[0x80];
};
// The view of an inventory with the items being traded.  src: PC_PDB_2019 (class name)
class BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
};

// The barter menu.  src: PC_PDB_2019 (class name and field names)
class BarterMenu : public ContainerMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    BarterMenu(const UIMessage& arMessage);
    virtual ~BarterMenu();

    BarteredItemsHashMap BarteredItems;                              // +430
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferInfo_mc;       // +460
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferBackground_mc; // +468
    ObjectHandle hVendorChestRef;                                    // +470
    ObjectHandle hVendorActor;                                       // +474
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;      // +478
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;   // +4F8
    bool ConfirmingTrade;                                            // +578
};

// Builds the barter menu: the caps transfer panel and its shaded background, both kept with the menu's shaded
// objects, and counts the opening.
// src: PC_PDB_2019 0x140af9b70
BarterMenu::BarterMenu(const UIMessage&)
    : ContainerMenuBase(InterfaceStrings::QBarterMenu().QString()), ConfirmingTrade(false)
{
    BSGFxShaderFXTarget& menu = *filterHolder;
    BSGFxObject::make_unique_ptr(pCapsTransferBackground_mc, menu, "Menu_mc.CapsTransferInfo_mc.Background_mc");
    pCapsTransferBackground_mc->EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    shaderFXObjects.push_back(pCapsTransferBackground_mc.get());
    BSGFxObject::make_unique_ptr(pCapsTransferInfo_mc, menu, "Menu_mc.CapsTransferInfo_mc");
    pCapsTransferInfo_mc->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(pCapsTransferInfo_mc.get());
    ++DAT_1467220e8->uiContainerMenusOpened;
}
}   // namespace f4m_140af9b70

// @f4 0x140af9d50
namespace f4m_140af9d50 {
class SWFToCodeFunctionHandler {
    unsigned int refs;
public:
    virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
    bool inputEnabled;
public:
    virtual ~BSInputEventUser();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
    char menuState[0x50];
};
class GameMenuBase : public IMenu {
    char gameMenuState[0x70];
};
struct InvInterfaceStateChangeEvent;
class MenuOpenCloseEvent;
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent>,
                          public BSTEventSink<MenuOpenCloseEvent> {
    char containerMenuState[0x340];
public:
    virtual ~ContainerMenuBase();
};

extern void FUN_141b10fc0(BSTArrayBase*);
extern void FUN_141b11250(BSTArrayHeapAllocator*);
extern void FUN_140aa1470(void* self, bool abFreeMemory);
struct StackedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    ~StackedEntryArray() {
        FUN_140aa1470(this, true);
        FUN_141b10fc0(&count);
        FUN_141b11250(&allocator);
    }
};
template<class Event> struct BSTEventSource {
    char eventState[0x58];
    ~BSTEventSource();
};
struct InventoryUserUIInterface : BSTEventSource<InvInterfaceStateChangeEvent> {
    unsigned hInventoryRef;
    StackedEntryArray StackedEntriesA;
    bool bEntriesInvalid;
};
struct BarterMenuTentativeInventoryUIInterface : InventoryUserUIInterface {};

struct BarterTableBase;
extern void FUN_140b02780(BarterTableBase*);
struct BarterTableBase {
    char tableState[0x28];
    ~BarterTableBase() { FUN_140b02780(this); }
};
struct BarterTable {
    void* mapState;
    BarterTableBase table;
};
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};
class BarterMenu : public ContainerMenuBase {
    BarterTable BarteredItems;
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferInfo_mc;
    std::unique_ptr<BSGFxShaderFXTarget> pCapsTransferBackground_mc;
    unsigned hVendorChestRef, hVendorActor;
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv, ContainerTentativeInv;
    bool ConfirmingTrade;
public:
    virtual ~BarterMenu();
};
class ImageSpaceManager {
public:
    char effectState[0x1b0];
    unsigned ForceNoBokehDepthOfField;
};
class TESDataHandler;
extern ImageSpaceManager* DAT_1467220e8;
extern TESDataHandler* DAT_1458cf080;
extern void FUN_140af9fc0(BarterMenu* self);
extern void FUN_14011a350(TESDataHandler* self);

// src: PC_PDB_2019 0x140af9d50
BarterMenu::~BarterMenu() {
    --DAT_1467220e8->ForceNoBokehDepthOfField;
    FUN_140af9fc0(this);
    FUN_14011a350(DAT_1458cf080);
}
}   // namespace f4m_140af9d50

// @f4 0x140af9e70
namespace f4m_140af9e70 {
enum UI_MESSAGE_TYPE {
    kShow = 1
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& menu);
};

class UIMessageQueue {
public:
    bool HasMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type) const;

    template <class Message>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<Message>& message);
};

namespace InterfaceStrings {
const BSFixedString& QBarterMenu();
}

extern UI* DAT_1458d0898;
extern UIMessageQueue* DAT_1458d0ac8;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern __declspec(thread) unsigned DAT_146a8c9c0;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned alignment, bool aligned);
    void Deallocate(void* storage, bool aligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* storage, unsigned* state);
};

class AutoMemContext {
public:
    explicit AutoMemContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    unsigned previous;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();

    void StopCurrentDialogue(bool force)
    {
        virtualFunctions->stopCurrentDialogue(this, force);
    }

private:
    struct VirtualFunctions {
        void (*precedingVirtuals[97])();
        void (*stopCurrentDialogue)(Actor*, bool);
    };

    const VirtualFunctions* virtualFunctions;
};

class UIMessage {
public:
    virtual ~UIMessage();

    static void operator delete(void* storage)
    {
        MemoryManager::GetSingleton().Deallocate(storage, false);
    }

protected:
    UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};

class IUIMessageData : public UIMessage {};

class OpenBarterMenuMessage : public IUIMessageData {
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    explicit OpenBarterMenuMessage(Actor& vendor) : vendorHandle(vendor.GetActorHandle()) {}

private:
    BSPointerHandle<Actor> vendorHandle;
};

class BarterMenu {
public:
    static void OpenBarterMenu(Actor& vendor);
};

// src: PC_PDB_2019 0x140af9e70
void BarterMenu::OpenBarterMenu(Actor& vendor)
{
    UIMessageQueue* queue = DAT_1458d0ac8;
    if (queue->HasMessage(InterfaceStrings::QBarterMenu(), kShow))
        return;

    UI* ui = DAT_1458d0898;
    if (ui->GetMenuOpen(InterfaceStrings::QBarterMenu()))
        return;

    const unsigned interfaceContext = 0x42;
    AutoMemContext context(interfaceContext);
    vendor.StopCurrentDialogue(false);
    std::unique_ptr<OpenBarterMenuMessage> message(new OpenBarterMenuMessage(vendor));
    queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QBarterMenu(), kShow, message);
}
}   // namespace f4m_140af9e70
