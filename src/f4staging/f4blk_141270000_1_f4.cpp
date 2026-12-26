// src/f4staging/f4blk_141270000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <memory>
#include <new>

// @f4 0x1412710d0
namespace f4m_1412710d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class PlayerCharacter
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

extern PlayerCharacter* DAT_145aa4388;   // the player

TESContainer* FUN_1404011f0(PlayerCharacter* apRef);   // TESObjectREFR::HasContainer

class FavoritesManager;

// The lambda in FavoritesMenu.cpp that restores the quick keys of one item: what it captures, in order.
class lambda_917479537c31b15b443b66a1869088ef
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return FUN_1412724c0(arItem); }
    BSContainer::ForEachResult FUN_1412724c0(const BGSInventoryItem& arItem) const;   // operator(), out of line

    unsigned int& ruiQuickkeyFoundBitfield;
    FavoritesManager* pThis;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    lambda_917479537c31b15b443b66a1869088ef& rFunctor;
};

void FUN_141273460(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (FavoritesManager, 720 bytes)
class FavoritesManager
{
public:
    void FinishLoadGame(BGSLoadGameBuffer* apBuffer);
};

// After a load, re-checks the quick keys against the player's inventory.
// src: PC_PDB_2019 0x1412710d0
void FavoritesManager::FinishLoadGame(BGSLoadGameBuffer*)
{
    unsigned int quickkeyFoundBitfield = 0;
    lambda_917479537c31b15b443b66a1869088ef func = { quickkeyFoundBitfield, this };
    PlayerCharacter* pPlayer = DAT_145aa4388;
    BGSInventoryList* pList = pPlayer->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = FUN_1404011f0(pPlayer);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            FUN_141273460(pContainer, kVisitor);
        }
    }
}
}   // namespace f4m_1412710d0

// @f4 0x1412711c0
namespace f4m_1412711c0 {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  void assign(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils
typedef BSAutoQueuedResourceCollection<
    AnimationSystemUtils::TESModelAndAnimationHandles>
    ModelCollection;
class FavoritesManager;
class BGSInventoryInterface;
class TESObjectREFR;
class TBO_InstanceData;
struct ModelPart;
struct ModelMethods {
  void *operations[7];
  void (*queue)(ModelPart *, ModelCollection &, unsigned, QueuedFile *,
                TBO_InstanceData *);
};
struct ModelPart {
  ModelMethods *methods;
};
class TESBoundObject {
public:
  char formHeader[26];
  unsigned char type;
  char formData[229];
  ModelPart model;
};
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
void FUN_141b10830(unsigned &, const char *, unsigned);
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(hash, key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct PipboyArray : PipboyValue {
  BSTArray<PipboyValue *> Elements;
};
extern BSFixedString DAT_145a69378;
extern BSFixedString DAT_145a69380;
extern BGSInventoryInterface *DAT_1458d4980;
extern TESObjectREFR *DAT_145aa4388;
extern const PipboyObject *FUN_141271670(FavoritesManager *, int);
extern void FUN_140d243d0(void *);
extern TESBoundObject *FUN_1401a3740(const BGSInventoryInterface *,
                                     const unsigned &);
extern TBO_InstanceData *FUN_1403fe0e0(const TESObjectREFR *, TESBoundObject *,
                                       unsigned);
class FavoritesManager {
  char favoriteState[240];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>
      spBufferedFavGeometryA[12];

public:
  void PreloadFavoritesGeometry();
};
// src: PC_PDB_2019 0x1412711c0
void FavoritesManager::PreloadFavoritesGeometry() {
  for (int i = 0; i < 12; ++i) {
    if (static_cast<unsigned>(i) > 11)
      continue;
    const PipboyObject *entry = FUN_141271670(this, i);
    if (spBufferedFavGeometryA[i].ptr) {
      FUN_140d243d0(&spBufferedFavGeometryA[i]);
      spBufferedFavGeometryA[i].assign(0);
    }
    if (entry) {
      unsigned handle = entry->Get<PipboyUInt>(DAT_145a69378)->value;
      unsigned stackID =
          static_cast<PipboyUInt *>(
              entry->Get<PipboyArray>(DAT_145a69380)->Elements[0])
              ->value;
      TESBoundObject *object = FUN_1401a3740(DAT_1458d4980, handle);
      if (object && object->type == 43) {
        TBO_InstanceData *instance =
            FUN_1403fe0e0(DAT_145aa4388, object, stackID);
        spBufferedFavGeometryA[i].assign(
            new QueuedFile(IO_TASK_PRIORITY_DEFAULT, 0, true));
        QueuedFile *parent = spBufferedFavGeometryA[i].ptr;
        ModelCollection collection(parent, 3);
        object->model.methods->queue(&object->model, collection, 3, parent,
                                     instance);
      }
    }
  }
}
}   // namespace f4m_1412711c0

// @f4 0x141271790
namespace f4m_141271790 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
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
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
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
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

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
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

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

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFavoritesMenu();
}

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // Who asks for a change of the input.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum SENDER_ID {
        kSender_Menu = 2,
    };
}

// One layer of switched-off input.  src: PC_PDB_2019 (class name); layout src: reasoned (its index +0)
class BSInputEnableLayer {
public:
    unsigned int layerIndex;
};

// The layers of switched-off input.  src: PC_PDB_2019 (class name)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& layer, const char* debugName);
    // Switches kinds of input on or off in a layer.  src: reasoned
    void EnableUserEvent(const BSTSmartPointer<BSInputEnableLayer>& layer, unsigned int userEvents, bool enable,
        UserEvents::SENDER_ID sender)
    {
        EnableUserEvent(layer->layerIndex, userEvents, enable, sender);
    }

private:
    // src: PC_PDB_2019 (bound name)
    void EnableUserEvent(unsigned int layerIndex, unsigned int userEvents, bool enable, UserEvents::SENDER_ID sender);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* DAT_1458d0780;

// The input devices.  src: PC_PDB_2019 (class name)
class BSInputDeviceManager {
public:
    // BSInputDeviceManager::IsGamepadConnected  // src: PC_PDB_2019 0x141b2bf40
    bool FUN_141b2bf40();
};
// The input device manager singleton.  src: PC_PDB_2019 (BSInputDeviceManager* pinstanceS)
extern BSInputDeviceManager* DAT_145a5f668;

// The favorites menu's input layer.  src: PC_PDB_2019 (spInputLayer)
extern BSTSmartPointer<BSInputEnableLayer> DAT_145adb688;

// The favorites menu (the quick keys).  src: PC_PDB_2019 (class name and field names)
class FavoritesMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    FavoritesMenu(const UIMessage& arMessage);
    virtual ~FavoritesMenu();

    std::unique_ptr<BSGFxShaderFXTarget> FavEntryClipTargets[12];   // +E0
    bool PreviousMovementToDirectionalValue;                        // +140
};

// Builds the favorites menu: its movie, the shaded filter holder and an input layer that switches off all input but
// the menu's own; with no gamepad connected, the menu also keeps the cursor and switches off one more kind of input.
// src: PC_PDB_2019 0x141271790
FavoritesMenu::FavoritesMenu(const UIMessage&)
    : PreviousMovementToDirectionalValue(false)
{
    menuFlags |= 0x1a000;
    inputContext = 1;
    const char* name = InterfaceStrings::QFavoritesMenu().QString();
    if (DAT_1458de410->LoadMovie(*this, uiMovie, name, "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f)) {
        BSGFxObject::make_unique_ptr(filterHolder, menuObj);
        filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
        shaderFXObjects.push_back(filterHolder.get());
        DAT_1458d0780->AllocateNewLayer(DAT_145adb688, "Favorites Menu Input Layer");
        DAT_1458d0780->EnableUserEvent(DAT_145adb688, 0xffffffff, false, UserEvents::kSender_Menu);
        DAT_1458d0780->EnableUserEvent(DAT_145adb688, 0x44b, true, UserEvents::kSender_Menu);
    }
    if (!DAT_145a5f668->FUN_141b2bf40()) {
        menuFlags |= 0x8000000;
        DAT_1458d0780->EnableUserEvent(DAT_145adb688, 0x41, false, UserEvents::kSender_Menu);
    }
}
}   // namespace f4m_141271790

// @f4 0x141271950
namespace f4m_141271950 {
extern "C" {
extern const unsigned char DAT_142d87578[];
extern const unsigned char DAT_142d87628[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DAT_145adb688;

int FUN_141b22460(void* apLayer);  // BSInputEnableLayer::DecRef
void FUN_141b0f450(void* apBuffer, unsigned* apInitState);  // MemoryManager::UpdateInitState
void FUN_141b0f2e0(void* apBuffer, void* apMemory, bool aDeallocate);  // MemoryManager::Deallocate
void FUN_140b325a0(void* apThis);  // GameMenuBase::~GameMenuBase
}

struct BSGFxShaderFXTarget
{
    virtual ~BSGFxShaderFXTarget() {}
};

struct ClipArray
{
    std::unique_ptr<BSGFxShaderFXTarget> clips[12];
};

struct FavoritesMenu
{
    const void* vftableCodeHandler;  // 0x00
    unsigned char pad08[8];          // 0x08
    const void* vftableInputUser;    // 0x10
    unsigned char pad18[0xC8];       // 0x18
    ClipArray favEntryClipTargets;   // 0xE0
    bool previousMovementToDirectionalValue;  // 0x140
};

// FavoritesMenu::~FavoritesMenu  // src: PDB 1.10.155
void FUN_141271950(FavoritesMenu* apThis)
{
    apThis->vftableCodeHandler = DAT_142d87578;
    apThis->vftableInputUser = DAT_142d87628;

    unsigned __int64 layer = DAT_145adb688;
    if (layer)
    {
        DAT_145adb688 = 0;
        if (FUN_141b22460((void*)layer) == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, (void*)layer, false);
        }
    }

    apThis->favEntryClipTargets.~ClipArray();

    FUN_140b325a0(apThis);
}
}   // namespace f4m_141271950

// @f4 0x141271a20
namespace f4m_141271a20 {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
    static void GlobalDeallocate(void* apMemory);
};

// The engine heap and its initialization state.
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(auiSize, 0, false);
}

inline void MemoryManager::GlobalDeallocate(void* apMemory)
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(apMemory, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141271a20Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& aItem)
    {
        Unknown141271a20Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        T* slot = static_cast<T*>(data) + index;
        if (slot) {
            *slot = aItem;
        }
    }
};

namespace Scaleform {
namespace GFx {
class Movie;

// The base of the Flash callback handlers.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler
class FunctionHandler {
public:
    virtual ~FunctionHandler();

    void* pRefCountImpl;
};

// A user-interface value.  src: PC_PDB_2019 Scaleform::GFx::Value; f4decomp_symbols.json (ObjectInterface members)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    enum ValueType {
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { UInt = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    Value& operator=(uint32_t v)
    {
        SetUInt(v);
        return *this;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }
    void SetUInt(uint32_t v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        UInt = v;
    }

    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(pData, name, val, IsDisplayObject()); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        uint32_t UInt;
    };
    uint64_t DataAux;
};
}
}

class BSGFxFunctionBase;
class ButtonHintBar;

// src: PC_PDB_2019 UsesBSGFXFunctionHandler (layout)
class UsesBSGFXFunctionHandler {
public:
    BSTArray<BSGFxFunctionBase*> pFunctionsA;
};

// src: PC_PDB_2019 BSGFxObject (bases)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
};

// A display object of a movie.  src: PC_PDB_2019 BSGFxDisplayObject (layout)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // src: PC_PDB_2019 BSGFxDisplayObject::InitialDisplayState
    struct InitialDisplayState {
        float OriginalWidth;
        float OriginalHeight;
    };

    virtual ~BSGFxDisplayObject();

    BSGFxDisplayObject* pParentDisplayObject;
    InitialDisplayState InitialState;
};

// src: PC_PDB_2019 BSTEventSink<ApplyColorUpdateEvent>
class Unknown141271a20ColorSink {
public:
    virtual ~Unknown141271a20ColorSink();
};

// src: PC_PDB_2019 NiRect<float>
struct Unknown141271a20Rect {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

// src: PC_PDB_2019 NiColorA
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 UIShaderColors (layout)
struct UIShaderColors {
    Unknown141271a20Rect BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int32_t EnabledStates;
};

// A display object whose colors follow the HUD colors.  src: PC_PDB_2019 BSGFxShaderFXTarget (layout)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public Unknown141271a20ColorSink {
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);

    static void* operator new(size_t auiSize) { return MemoryManager::GlobalAllocate(auiSize); }
    static void operator delete(void* apMemory) { MemoryManager::GlobalDeallocate(apMemory); }

    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    uint32_t eHUDColorType;
    uint32_t eBackgroundColorType;
};

static_assert(sizeof(BSGFxShaderFXTarget) == 176, "BSGFxShaderFXTarget");

// The data some user-interface messages carry.  src: PC_PDB_2019 IUIMessageData
class IUIMessageData;

// What a user-interface message asks of a menu.  src: PC_PDB_2019 UI_MESSAGE_TYPE
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_RESET = 2,
    UI_MESSAGE_HIDE = 3,
    UI_MESSAGE_USER_EVENT = 7
};

// How a menu handled a message.  src: PC_PDB_2019 UI_MESSAGE_RESULTS
enum UI_MESSAGE_RESULTS {
    UI_MESSAGE_RESULT_HANDLED = 0
};

// A message to a menu.  src: PC_PDB_2019 UIMessage (layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unk08();
    virtual IUIMessageData* QData();

    const char* Menu;
    UI_MESSAGE_TYPE eType;
};

// src: PC_PDB_2019 IUIMessageData
class IUIMessageData : public UIMessage {
};

// A message data holding a string, a fixed string or one value.  src: PC_PDB_2019 BSUIMessageData (layout)
class BSUIMessageData : public IUIMessageData {
public:
    void* pString;
    const char* FixedString;
    uint32_t uiData;
};

// The data of a user event message: the event's ID.
class Unknown141271a20EventData : public IUIMessageData {
public:
    uint32_t uiEventID;
};

// The user event that refreshes the favorites.
extern uint32_t DAT_145aa4390;

// src: PC_PDB_2019 SWFToCodeFunctionHandler
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
};

// The input handler part of a menu.  src: PC_PDB_2019 BSInputEventUser (layout)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    bool InputEventHandlingEnabled;
};

// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    const char* CustomRendererName;
    const char* MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// src: PC_PDB_2019 UIShaderFXInfo
struct UIShaderFXInfo;

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock (layout)
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown141271a20HUDMode {
    double AlignedBuffer;
    bool hasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    BSTArray<UIShaderFXInfo*> CachedColorFXInfosA;
    BSTArray<UIShaderFXInfo*> CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown141271a20HUDMode MenuHUDMode;
};

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

// The favorites wheel.  src: PC_PDB_2019 FavoritesMenu (layout)
class FavoritesMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    void PopulateFavorites();

public:
    std::unique_ptr<BSGFxShaderFXTarget> FavEntryClipTargets[12];
    bool PreviousMovementToDirectionalValue;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(FavoritesMenu) == 328, "FavoritesMenu");

// src: PC_PDB_2019 0x141271a20
UI_MESSAGE_RESULTS FavoritesMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = UI_MESSAGE_RESULT_HANDLED;
    switch (arMessage.eType) {
    case UI_MESSAGE_SHOW: {
        Scaleform::GFx::Value favCross;
        MenuObj.GetMember("Cross_mc", &favCross);
        for (uint32_t i = 0; i < 12; ++i) {
            Scaleform::GFx::Value entryClip;
            Scaleform::GFx::Value entryIdxVal(i);
            favCross.Invoke("GetEntryClip", &entryClip, &entryIdxVal, 1);
            if (entryClip.IsDisplayObject()) {
                std::unique_ptr<BSGFxShaderFXTarget>& rTarget = FavEntryClipTargets[i];
                rTarget = std::unique_ptr<BSGFxShaderFXTarget>(new BSGFxShaderFXTarget(entryClip));
                ShaderFXObjectsA.Add(rTarget.get());
            }
        }
        PopulateFavorites();
        if (arMessage.QData()) {
            Scaleform::GFx::Value startingSelectionVal;
            startingSelectionVal = static_cast<BSUIMessageData*>(arMessage.QData())->uiData;
            MenuObj.SetMember("selectedIndex", startingSelectionVal);
        }
        UIUtils::PlayMenuSound("UIPipBoyFavoriteMenuUp");
        break;
    }
    case UI_MESSAGE_HIDE:
        UIUtils::PlayMenuSound("UIPipBoyFavoriteMenuDown");
        break;
    case UI_MESSAGE_USER_EVENT:
        if (arMessage.QData() && static_cast<Unknown141271a20EventData*>(arMessage.QData())->uiEventID == DAT_145aa4390) {
            PopulateFavorites();
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_141271a20
