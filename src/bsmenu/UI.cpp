// Functions of bsmenu/UI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include <new>
#include <string.h>
#include "BSTArray_inst.h"
#include <memory>
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/HashMap.h"
#include "shared/ObjectSlot.h"
#include "shared/Part.h"
#include "shared/ScatterTable.h"
#include "shared/IMenu.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "shared/Cursor.h"
#include "types/UIMessage.h"
#include "types/InputEvent.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/MenuModeCounterChangedEvent.h"
#include "types/TutorialEvent.h"
#include "types/UIMessageQueue.h"
#include "types/BSScaleformRenderer.h"
#include "types/UIMenuEntry.h"
#include "types/MenuModeChangeEvent.h"
#include "shared/Counted.h"
#include "enums/BSContainer.h"

// @f4 0x1420419c0  bsmenu/UI.cpp:88
namespace ns_UI_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct UIArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  UIArray() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
  }
};
struct UILock {
  volatile BSSpinLock lock;
  UILock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
template <class Event> struct MenuEventSource {
  UILock lock;
  UIArray sinks, pendingRegisters, pendingUnregisters;
  bool notifying;
  MenuEventSource() : notifying(false) {}
};
class UI;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
struct UISingletonStorage {};
struct UISingletonTraits {};
struct UISingleton : UISingletonTraits, UISingletonStorage {
  UISingleton();
};
class BSInputEventReceiver {
public:
  virtual void PerformInputProcessing(const InputEvent *) = 0;
  unsigned currInputTimeCount;
  BSInputEventReceiver() : currInputTimeCount(~0u) {}
};
struct MenuMapEntry;
struct MenuAtomicCounter {
  unsigned value;
  MenuAtomicCounter(unsigned n = 0) : value(n) {}
};
extern const char BSTScatterTableKernel_deadbeef_UIMenuEntry;
struct MenuMap {
  unsigned __int64 allocatorState;
  unsigned reserved, capacity, freeCount, lastFree;
  const void *end;
  void *allocator;
  MenuMapEntry *entries;
  MenuMap()
      : capacity(0), freeCount(0), lastFree(0), end(&BSTScatterTableKernel_deadbeef_UIMenuEntry),
        entries(0) {}
};
struct BSTimer {
  __int64 iHighPrecisionInitTime;
  float clamp, clampRemainder, delta, realTimeDelta;
  unsigned __int64 lastTime, firstTime, disabledLastTime, disabledFirstTime;
  unsigned uiDisableCounter;
  bool bUseGlobalTimeMultiplierTarget;
  BSTimer(bool start);
};
extern void BSTimer_Init(BSTimer *, bool);
inline BSTimer::BSTimer(bool start) { BSTimer_Init(this, start); }
extern UIMessageQueue BSTSingletonSDMOpStaticBuffer_UIMessageQueue_QBuffer_cBuffer;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern UIMessageQueue *UIMessageQueue_ctor(UIMessageQueue *);
extern __declspec(thread) unsigned etMemContextS;
struct UIMemoryContext {
  unsigned old;
  UIMemoryContext() : old(etMemContextS) { etMemContextS = 66; }
  void restore() const { etMemContextS = old; }
};
// src: RTTI identifies UI and its input receiver base.
class UI : public UISingleton,
           public BSInputEventReceiver,
           public MenuEventSource<MenuOpenCloseEvent>,
           public MenuEventSource<MenuModeChangeEvent>,
           public MenuEventSource<MenuModeCounterChangedEvent>,
           public MenuEventSource<TutorialEvent> {
public:
  UI();
  virtual void PerformInputProcessing(const InputEvent *);
  virtual ~UI();
  UIArray releasedMovies, menuStack;
  MenuMap menuMap;
  UILock processMessagesLock;
  unsigned menuMode;
  MenuAtomicCounter itemMenuMode, pauseMenuDisableCt;
  unsigned freezeFrameMenuBG, freezeFramePause;
  unsigned savingDisabled, disablesCompanion, largeCacheRenderModeCount,
      movementToDirectionalCount;
  BSTimer timer;
  bool menuSystemVisible, closingAllMenus, freezeFrameScreenshotReady;
};
inline UISingleton::UISingleton() { BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = static_cast<UI *>(this); }
UI::UI()
    : menuMode(0), itemMenuMode(0), pauseMenuDisableCt(0), freezeFrameMenuBG(0),
      freezeFramePause(0), savingDisabled(0), disablesCompanion(0),
      largeCacheRenderModeCount(0), movementToDirectionalCount(0), timer(false),
      menuSystemVisible(true), closingAllMenus(false),
      freezeFrameScreenshotReady(false) {
  UIMemoryContext context;
  if (!BSTSingletonSDMBase_pinstanceS_UIMessageQueue)
    BSTSingletonSDMBase_pinstanceS_UIMessageQueue = UIMessageQueue_ctor(&BSTSingletonSDMOpStaticBuffer_UIMessageQueue_QBuffer_cBuffer);
  context.restore();
}
}   // namespace ns_UI_ctor

// @f4 0x142041c70  bsmenu/UI.cpp:96
namespace ns_UI_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct UI;
struct Object2;

struct UI
{
    ~UI();
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x57];
    unsigned char m70; // +0x70
    uint8_t pad71[0x57];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x57];
    unsigned char m120; // +0x120
    uint8_t pad121[0x57];
    unsigned char m178; // +0x178
    uint8_t pad179[0x17];
    unsigned char m190; // +0x190
    uint8_t pad191[0x1f];
    unsigned char m1b0; // +0x1b0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char UI_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* BSFixedString_dtor(void*);
void* BSTScatterTableBase_KillTable_UIMenuEntry(void*, void (*)(), unsigned char);
void* BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_dtor(void*);
void* BSTEventSource_MenuModeChangeEvent_dtor(void*);
void* BSTEventSource_MenuModeCounterChangedEvent_dtor(void*);
void* BSTEventSource_MenuOpenCloseEvent_dtor(void*);
void* BSTEventSource_TutorialEvent_dtor(void*);
void BSTScatterTableKernel_NoOpFunctor_UIMenuEntry();

// src: PC_PDB_2019 0x142041c70
UI::~UI()
{
    this->m0 = UI_vftable;
    BSTScatterTableBase_KillTable_UIMenuEntry(&this->m1b0, BSTScatterTableKernel_NoOpFunctor_UIMenuEntry, 1);
    BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_dtor(&this->m190);
    Object2* sub = (Object2*)&this->m178;
    void* value11 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value9 = sub->m0;
        if (sub->m10 != 0)
        {
            int value4 = sub->m10;
            void* value5 = sub->m0;
            void* cur = value5;
            unsigned __int64 cur2 = (unsigned int)value4;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value9 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value11 = value9;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    BSTEventSource_TutorialEvent_dtor(&this->m120);
    BSTEventSource_MenuModeCounterChangedEvent_dtor(&this->mc8);
    BSTEventSource_MenuModeChangeEvent_dtor(&this->m70);
    BSTEventSource_MenuOpenCloseEvent_dtor(&this->m18);
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = 0;
}
}   // namespace ns_UI_dtor

// @f4 0x142042030  bsmenu/UI.cpp:146
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt1E4Positive(const uint32_t* fields) {
    return fields[121] > 0;
}

// @f4 0x142042050  bsmenu/UI.cpp:151
struct UI_OnEnterExitItemMenu_Struct
{
    uint8_t unk00[0x1e4];
    volatile long refCount;
};

extern "C" void UI_OnEnterExitItemMenu(UI_OnEnterExitItemMenu_Struct* self, uint8_t flag)
{
    if (flag != 0)
    {
        _InterlockedIncrement(&self->refCount);
        return;
    }

    _InterlockedDecrement(&self->refCount);
}

// @f4 0x142042070  bsmenu/UI.cpp:1121
namespace ns_UI_IsMenuVisible {

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiKey, unsigned int auiStart);
}

namespace Scaleform {
    class RefCountVImpl {
    public:
        void AddRef();
        void Release();

        void* pVtbl;
        int32_t iRefCount;
    };

}

class IMenu : public Scaleform::RefCountVImpl {
public:
    uint8_t kMovieData[0x48];   // movie view, menu object and depth data
    uint32_t uiMenuFlags;       // 0x58
    uint8_t kInputData[0x5];
    bool bMenuVisible;          // 0x61
};

struct UIMenuEntry {
    IMenu* spMenu;
    void* pCreateFunc;
    void* pUnused;
};

struct UIMenuMapEntry {
    BSFixedString kKey;
    UIMenuEntry kValue;
    UIMenuMapEntry* pNext;
};

class UIMenuMap {
public:
    UIMenuMapEntry* Find(const BSFixedString& arKey, unsigned int auiHash) const
    {
        UIMenuMapEntry* pFound = 0;
        if (pEntries) {
            UIMenuMapEntry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey.pData == arKey.pData) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiCapacity;        // 0x0c
    uint32_t uiPad10;
    uint32_t uiPad14;
    UIMenuMapEntry* pSentinel;  // 0x18
    void* pAllocatorPad;
    UIMenuMapEntry* pEntries;   // 0x28
};

extern BSReadWriteLock MenuMapRWLock;

class UI {
public:
    bool IsMenuVisible(const BSFixedString& aMenuName);

    uint8_t kBaseData[0x1a8];
    UIMenuMap MenuMap;          // 0x1a8
};

// src: PC_PDB_2019 0x142042070
bool UI::IsMenuVisible(const BSFixedString& aMenuName)
{
    IMenu* pMenu = 0;
    MenuMapRWLock.LockForRead();

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aMenuName.pData, 0);

    UIMenuMapEntry* pFound = MenuMap.Find(aMenuName, uiHash);

    if (pFound) {
        if (pFound->kValue.spMenu)
            pFound->kValue.spMenu->AddRef();
        pMenu = pFound->kValue.spMenu;
    }
    MenuMapRWLock.UnlockRead();

    bool bVisible = pMenu && (pMenu->uiMenuFlags & 0x40) > 0 && pMenu->bMenuVisible;
    if (pMenu)
        pMenu->Release();
    return bVisible;
}
}   // namespace ns_UI_IsMenuVisible

// @f4 0x142042160  bsmenu/UI.cpp:1138
namespace ns_UI_GetMenuOpen_BSFixedString {
struct Item {
    char pad00[0x58];
    unsigned char flags; // +0x58
};
struct Entry {
    __int64 key;      // +0x00
    Item* value;      // +0x08
    char pad10[0x10];
    Entry* next;      // +0x20
};
struct UI {
    char pad000[0x1B4];
    unsigned int MenuMap_uiSize; // +0x1B4 (power of two)
    char pad1B8[0x08];
    Entry* MenuMap_pTerminator;       // +0x1C0 end-of-chain sentinel
    char pad1C8[0x08];
    Entry* MenuMap_pTable;        // +0x1D0 bucket array
    int GetMenuOpen(__int64* keyArg);
};
struct It { Entry* e; Entry* end; };

extern unsigned char MenuMapRWLock_global[]; // lock guarding the map
void BSCRC32_GenerateCRC_uint64(int* outHash, __int64 key, int seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void Scaleform_RefCountImpl_AddRef(Item* item, Entry* entries);
void Scaleform_RefCountImpl_Release(Item* item);

inline It Find(UI* owner, const __int64* keyPtr, unsigned int hash)
{
    It r; r.e = 0; r.end = 0;
    Entry* entries = owner->MenuMap_pTable;
    if (!entries) return r;
    Entry* e = &entries[(owner->MenuMap_uiSize - 1) & hash];
    if (!e || !e->next) return r;
    __int64 key = *keyPtr; // Q14: key is re-read here, after the empty-bucket checks
    do {
        if (e->key == key) { r.e = e; return r; }
        e = e->next;
    } while (e && e != owner->MenuMap_pTerminator);
    return r;
}

int UI::GetMenuOpen(__int64* aMenuName)
{
    UI* owner = this; // Q14: copying the parameters frees their home slots for the hash local
    __int64* keyPtr = aMenuName;
    int hash;
    Item* item = 0;

    BSReadWriteLock_LockForRead(MenuMapRWLock_global);
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    It it = Find(owner, keyPtr, hash);
    if (it.e) {
        if (it.e->value) Scaleform_RefCountImpl_AddRef(it.e->value, owner->MenuMap_pTable);
        item = it.e->value;
    }
    BSReadWriteLock_UnlockRead(MenuMapRWLock_global);

    unsigned char result = (item && (unsigned char)(item->flags & 0x40) > 0) ? 1 : 0; // Q14: unsigned byte compare gives the original jbe
    if (item) Scaleform_RefCountImpl_Release(item);
    return result;
}
}   // namespace ns_UI_GetMenuOpen_BSFixedString

// @f4 0x142042250  bsmenu/UI.cpp:1154
namespace ns_UI_GetMenuOpen_BSTArray {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void BSTArray_ForEach_Scaleform(void* self, void* args);
extern "C" char MenuStackRWLock;

struct UI {
    uint8_t unk00[0x190];
};

struct Args {
    void* unk00;
    void* unk08;
};

extern "C" uint8_t UI_GetMenuOpen_BSTArray(UI* self, void* arMenusNamesA)
{
    BSReadWriteLock_LockForRead(&MenuStackRWLock);
    uint8_t flag = 0;
    Args searchFunc;
    searchFunc.unk00 = &flag;
    searchFunc.unk08 = arMenusNamesA;
    BSTArray_ForEach_Scaleform(&self->unk00[0x190], &searchFunc);
    uint8_t result = flag;
    BSReadWriteLock_UnlockRead(&MenuStackRWLock);
    return result;
}
}   // namespace ns_UI_GetMenuOpen_BSTArray

// @f4 0x1420422c0  bsmenu/UI.cpp:1311
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt1ECPositive(const uint32_t* fields) {
    return fields[123] > 0;
}

// @f4 0x1420422e0  bsmenu/UI.cpp:1316
// UI_UseFreezeFrameDuringGamePause: true when the counter at +0x1f0 is non-zero.

struct CountedState
{
    bool UI_UseFreezeFrameDuringGamePause() const;

    unsigned char pad00[0x1f0];
    unsigned int count;
};

bool CountedState::UI_UseFreezeFrameDuringGamePause() const
{
    return count > 0;
}

// @f4 0x142042300  bsmenu/UI.cpp:1324
namespace ns_UI_GetSavingAllowed {
// UI_GetSavingAllowed: whether the 32-bit value at +0x1F4 is zero.
// src: reasoned (name unknown)
struct UI {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t mLock;  // 120
    uint64_t pSinksA_pBuffer;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t pPendingRegistersA_pBuffer;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t pPendingUnregistersA_pBuffer;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t ReleasedMoviesA_pBuffer;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t MenuStack_pBuffer;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t MenuMap_pTerminator;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t MenuMap_pTable;  // 1D0
    uint64_t ProcessMessagesLock;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint32_t uiFreezeFramePause;  // 1F0
    uint32_t uiSavingDisabled;  // 1F4

    bool UI_GetSavingAllowed();
};

bool UI::UI_GetSavingAllowed()
{
    return uiSavingDisabled == 0;
}
}   // namespace ns_UI_GetSavingAllowed

// @f4 0x142042320  bsmenu/UI.cpp:1216
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt1FCPositive(const uint32_t* fields) {
    return fields[127] > 0;
}

// @f4 0x1420437b0  bsmenu/UI.cpp:1000
namespace ns_UI_BeginRender {
struct Menu;
struct MenuRenderer;

struct InterfaceManager
{
    void* vtable;
    void* inputManager;
    void* menuStack;
    MenuRenderer* renderer;
};

struct MenuRefreshVisitor
{
};

extern InterfaceManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern __declspec(thread) int32_t etMemContextS;

void BSScaleformRenderer_BeginFrame(MenuRenderer* renderer);
void UI_RemoveMoviesQueuedForRemoval(Menu* menu);
void UI_EnumerateMenuStack_lambda_608bdc14(Menu* menu, const MenuRefreshVisitor& visitor);

void UI_BeginRender(Menu* menu)
{
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x42;

    BSScaleformRenderer_BeginFrame(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->renderer);
    UI_RemoveMoviesQueuedForRemoval(menu);
    const MenuRefreshVisitor preDisplayRenderFunc;
    UI_EnumerateMenuStack_lambda_608bdc14(menu, preDisplayRenderFunc);

    *context = previous;
}
}   // namespace ns_UI_BeginRender

// @f4 0x142043830  bsmenu/UI.cpp:905
void UI_EnumerateMenuStack_lambda_b9571ee6(void* object, void** data);

bool UI_CustomRendererHasQuads(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    UI_EnumerateMenuStack_lambda_b9571ee6(object, data);
    return result;
}

// @f4 0x142043870  bsmenu/UI.cpp:925
void UI_EnumerateMenuStack_lambda_b5de1dde(void* object, void** data);

bool UI_CustomRenderHasMenus(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    UI_EnumerateMenuStack_lambda_b5de1dde(object, data);
    return result;
}

// @f4 0x1420438b0  bsmenu/UI.cpp:945
void UI_EnumerateMenuStack_lambda_cac9fe86(void* object, void** data);

bool UI_CopyQuadsToCustomRenderer(void* object, void* source)
{
    bool result;
    void* data[2];
    data[0] = &result;
    data[1] = source;
    result = false;
    UI_EnumerateMenuStack_lambda_cac9fe86(object, data);
    return result;
}

// @f4 0x1420438f0  bsmenu/UI.cpp:970
namespace ns_UI_ImageSpace_RenderMenus {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Manager { char pad[0x18]; void* inner; };
extern Manager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

void BSScaleformRenderer_SetCurrentRenderTarget(void* inner) throw();

struct Capture
{
    bool* result;
    bool* flag;
    void* arg;
};

void UI_EnumerateMenuStack_lambda_98c18928(void* self, Capture* capture) throw();

struct UI
{
    bool UI_ImageSpace_RenderMenus(void* arg, bool flag);
};

bool UI::UI_ImageSpace_RenderMenus(void* arg, bool abRenderMenu)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x45;
    BSScaleformRenderer_SetCurrentRenderTarget(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->inner);
    bool result = false;
    Capture customRenderFunc = { &result, &abRenderMenu, arg };
    UI_EnumerateMenuStack_lambda_98c18928(this, &customRenderFunc);
    bool r = result;
    etMemContextS = saved;
    return r;
}
}   // namespace ns_UI_ImageSpace_RenderMenus

// @f4 0x142043980  bsmenu/UI.cpp:1025
namespace ns_UI_ScreenSpace_SetRenderTarget {
namespace BSGraphics {
// src: PC_PDB_2019 0x141d0b770
class Renderer {
public:
    void ResetState();
    void SetClearColor(float red, float green, float blue, float alpha);
    void Flush();
};

// src: Reasoned names for render target setup arguments.
enum SetRenderTargetMode {
    PreserveTarget = 0,
    ClearTarget = 3
};

// src: PC_PDB_2019 0x141d318b0
class RenderTargetManager {
public:
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    int QCurrentRenderTarget() const;
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentViewportForceToRenderTargetDimensions();
};

// src: Reasoned names from the change to the cached blend state.
struct RendererShadowState {
    enum DirtyFlag {
        AlphaBlendDirty = 4
    };

    unsigned int dirtyFlags;
    std::aligned_storage<0xa4, 4>::type otherState;
    unsigned int alphaBlendMode;

    // src: Reasoned name for the cached blend mode update.
    void SetAlphaBlendMode(unsigned int mode)
    {
        if (alphaBlendMode != mode) {
            dirtyFlags |= AlphaBlendDirty;
            alphaBlendMode = mode;
        }
    }
};

// src: Reasoned layout of the per-thread render context.
class Context {
public:
    std::aligned_storage<0x1b70, 16>::type contextData;
    RendererShadowState shadowState;
};
}

// src: Reasoned name for the availability check when picking the default target.
struct ScreenTargetState {
    std::aligned_storage<0x68, 8>::type screenData;
    void* alternateTarget;
};


// src: PC_PDB_2019 0x142110430
class BSScaleformManager {
public:
    std::aligned_storage<0x18, 8>::type managerData;
    BSScaleformRenderer* renderer;
};

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern ScreenTargetState* ImageSpaceManager_pInstance;
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// src: PC_PDB_2019 0x142043980
class UI {
public:
    void ScreenSpace_SetRenderTarget();
};

// src: PC_PDB_2019 0x142043980
void UI::ScreenSpace_SetRenderTarget()
{
    BSGraphics_gRenderer.ResetState();
    BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    BSGraphics::Context* context = BSGraphics_pCurContext;
    BSGraphics::RendererShadowState& state =
        context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
    state.SetAlphaBlendMode(0);

    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::ClearTarget, 0, false);
    if (BSGraphics_gRenderTargetManager.QCurrentRenderTarget() == -1) {
        if (ImageSpaceManager_pInstance->alternateTarget)
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 1, BSGraphics::PreserveTarget);
        else
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0, BSGraphics::PreserveTarget);
    }
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();

    BSGraphics_gRenderer.Flush();
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->renderer->SetCurrentRenderTarget();
}
}   // namespace ns_UI_ScreenSpace_SetRenderTarget

// @f4 0x142043a80  bsmenu/UI.cpp:852
namespace ns_UI_ScreenSpace_RenderMenus {
struct MenuManager;
struct MenuRefreshVisitor {};

extern __declspec(thread) int32_t etMemContextS;

void UI_ScreenSpace_SetRenderTarget(MenuManager* manager);
void UI_EnumerateMenuStack_lambda_5be6560c(MenuManager* manager, MenuRefreshVisitor* visitor);
void DebugText_ScaleformDisplayDebugText();

struct AllocationContextScope
{
    int32_t* slot;
    int32_t previous;

    void Enter(int32_t context)
    {
        slot = &etMemContextS;
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() { *slot = previous; }
};

void UI_ScreenSpace_RenderMenus(MenuManager* manager)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    UI_ScreenSpace_SetRenderTarget(manager);
    MenuRefreshVisitor screenSpaceRenderFunc;
    UI_EnumerateMenuStack_lambda_5be6560c(manager, &screenSpaceRenderFunc);
    DebugText_ScaleformDisplayDebugText();

    scope.Leave();
}
}   // namespace ns_UI_ScreenSpace_RenderMenus

// @f4 0x142043af0  bsmenu/UI.cpp:1049
namespace ns_UI_EndRender {
struct Local10;
struct Type;

struct Local10
{
	char pad00[0x8];
};

struct Type
{
	char pad00[0x18];
	unsigned __int64 u18;
};

extern __declspec(thread) unsigned int etMemContextS;
extern Type* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
void UI_EnumerateMenuStack_lambda_ea11dcdf(unsigned __int64, void*);
void UI_EnumerateMenuStack_lambda_fbafdd68(unsigned __int64, void*);
void BSScaleformRenderer_EndFrame(unsigned __int64);

void UI_EndRender(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x42;
	UI_EnumerateMenuStack_lambda_ea11dcdf(auiArg0, &kLocal10);
	UI_EnumerateMenuStack_lambda_fbafdd68(auiArg0, &kLocal10);
	BSScaleformRenderer_EndFrame(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->u18);
	etMemContextS = v0;
}
}   // namespace ns_UI_EndRender

// @f4 0x142043b70  bsmenu/UI.cpp:686
namespace ns_UI_BeginMenuStateChange {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

class IMenu
{
public:
    void SetCaptureThreadID();
};


struct MenuMapEntry
{
    uint64_t m_key;
    IMenu* m_menu;
    uint64_t m_pad10[2];
    MenuMapEntry* m_next;
};

static bool IsEmptySlot(const MenuMapEntry* cur, const MenuMapEntry* last)
{
    return cur < last && cur->m_next == 0;
}

class MenuMapIterator
{
public:
    MenuMapIterator(MenuMapEntry* cur, MenuMapEntry* last) : m_cur(cur), m_last(last) {}
    bool operator!=(const MenuMapIterator& other) const { return m_cur != other.m_cur; }
    MenuMapEntry& operator*() const { return *m_cur; }
    MenuMapIterator& operator++()
    {
        do
        {
            ++m_cur;
        } while (m_cur < m_last && m_cur->m_next == 0);
        return *this;
    }

    MenuMapEntry* m_cur;
    MenuMapEntry* m_last;
};

struct MenuMap
{
    uint8_t m_pad00[0xc];
    uint32_t m_capacity;
    uint8_t m_pad10[0x18];
    MenuMapEntry* m_entries;

    MenuMapIterator begin()
    {
        MenuMapEntry* first = 0;
        MenuMapEntry* last = 0;
        if (m_entries)
        {
            first = m_entries;
            last = m_entries + m_capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return MenuMapIterator(first, last);
    }

    MenuMapIterator end()
    {
        MenuMapEntry* last = 0;
        if (m_entries)
            last = m_entries + m_capacity;
        return MenuMapIterator(last, last);
    }
};

class UI
{
public:
    void BeginMenuStateChange();

    uint8_t m_pad00[0x1a8];
    MenuMap MenuMap;
};

extern BSReadWriteLock MenuMapRWLock;
extern BSSpinLock GFxStateChangeLock;
extern uint32_t currCaptureThreadId;

// src: PC_PDB_2019 0x142043b70
void UI::BeginMenuStateChange()
{
    unsigned long threadId = GetCurrentThreadId();
    if (GFxStateChangeLock.owningThread == threadId)
    {
        _InterlockedIncrement((long*)&GFxStateChangeLock.lockCount);
    }
    else
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)&GFxStateChangeLock.lockCount, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        GFxStateChangeLock.owningThread = threadId;
        _mm_mfence();
    }

    if (currCaptureThreadId != GetCurrentThreadId())
    {
        MenuMapRWLock.LockForRead();

        for (MenuMapEntry& entry : MenuMap)
        {
            if (entry.m_menu)
                entry.m_menu->SetCaptureThreadID();
        }

        currCaptureThreadId = GetCurrentThreadId();
        MenuMapRWLock.UnlockRead();
    }
}
}   // namespace ns_UI_BeginMenuStateChange

// @f4 0x142043cc0  bsmenu/UI.cpp:703
namespace ns_UI_EndMenuStateChange {
extern "C" volatile long GFxStateChangeLock_uiLockCount;
extern "C" uint32_t GFxStateChangeLock;

// Releases one reference and clears the owner when it is the last one.
extern "C" void UI_EndMenuStateChange()
{
    long count = GFxStateChangeLock_uiLockCount;
    long next = count - 1;
    if (next == 0)
    {
        GFxStateChangeLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&GFxStateChangeLock_uiLockCount, next, count);
    }
    else
    {
        _InterlockedDecrement(&GFxStateChangeLock_uiLockCount);
    }
}
}   // namespace ns_UI_EndMenuStateChange

// @f4 0x142043e20  bsmenu/UI.cpp:1102
namespace ns_UI_IsMenuRegistered {
// src: PC_PDB_2019 0x142043e20
// bool UI::IsMenuRegistered(const BSFixedString& aMenuName) (BSMenu/UI.cpp): looks the name up in the menu map
// under the map's read lock.


// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int seed);
}

namespace Scaleform {

class RefCountVImpl;
void Scaleform_RefCountImpl_AddRef(RefCountVImpl* object);   // reference count increment
void Scaleform_RefCountImpl_Release(RefCountVImpl* object);   // reference count decrement

// src: Scaleform SDK (RefCountVImpl)
class RefCountVImpl
{
public:
    void AddRef() { Scaleform_RefCountImpl_AddRef(this); }
    void Release() { Scaleform_RefCountImpl_Release(this); }
};

// src: Scaleform SDK (Ptr<C>)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

}

// src: PC_PDB_2019 (IMenu, reduced)
class IMenu : public Scaleform::RefCountVImpl
{
};

// src: PC_PDB_2019 (UIMenuEntry, reduced)
struct UIMenuEntry
{
    Scaleform::Ptr<IMenu> menu;
    void* create;
    void* pfStaticUpdate;

    UIMenuEntry() : create(0), pfStaticUpdate(0) {}
};

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, UIMenuEntry>)
struct MenuMapEntry
{
    BSFixedString key;      // 00
    UIMenuEntry value;      // 08
    MenuMapEntry* next;     // 20
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable>, reduced)
struct MenuMap
{
    __forceinline MenuMapEntry* find(const BSFixedString& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, (unsigned __int64)key.pData, 0);
        MenuMapEntry* pResult = 0;
        if (entries) {
            MenuMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key.pData == key.pData) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(const BSFixedString& key, UIMenuEntry& arEntry) const
    {
        MenuMapEntry* pEntry = find(key);
        bool bFound = pEntry != 0;
        if (bFound)
            arEntry.menu = pEntry->value.menu;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;       // 0c
    char pfStaticUpdate[0x8];
    MenuMapEntry* sentinel;      // 18
    char unk20[0x8];
    MenuMapEntry* entries;       // 28
};

extern BSReadWriteLock MenuMapRWLock;   // the menu map's lock

// src: PC_PDB_2019 (UI, reduced)
class UI
{
public:
    bool IsMenuRegistered(const BSFixedString& aMenuName) throw();

    char unk000[0x1a8];
    MenuMap MenuMap;             // 1a8
};

bool UI::IsMenuRegistered(const BSFixedString& aMenuName) throw()
{
    UIMenuEntry entry;
    bool bRegistered;
    {
        BSAutoReadLock lock(MenuMapRWLock);
        bRegistered = MenuMap.GetAt(aMenuName, entry);
    }
    return bRegistered;
}
}   // namespace ns_UI_IsMenuRegistered

// @f4 0x142043f00  bsmenu/UI.cpp:1260
namespace ns_UI_UpdateControllerType {

// The kinds of message a menu can get.  src: modding community (CommonLibF4 UI_MESSAGE_TYPE)
enum UI_MESSAGE_TYPE {
    kUpdate,
    kShow,
    kReshow,
    kHide,
    kForceHide,
    kScaleformEvent,
    kUserEvent,
    kInventoryUpdate,
    kUserProfileChange,
    kMUStatusChange,
    kResumeCaching,
    kUpdateController
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

const BSFixedString& InterfaceStrings_QTopMenu();
void UIMessageQueue_AddMessage(UIMessageQueue* queue, const BSFixedString& menu, UI_MESSAGE_TYPE type);

// The menu manager.  src: modding community (CommonLibF4 UI)
class UI {
public:
    void UpdateControllerType();
};

// Tells the menu that the controller type changed.  src: modding community (CommonLibF4 + Address Library)
void UI::UpdateControllerType()
{
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(queue, InterfaceStrings_QTopMenu(), kUpdateController);
}
}   // namespace ns_UI_UpdateControllerType

// @f4 0x142043f30  bsmenu/UI.cpp:1299
namespace ns_UI_CloseAllMenus {

extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern BSReadWriteLock MenuStackRWLock;
extern BSReadWriteLock MenuMapRWLock;

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
const BSFixedString& InterfaceStrings_QButtonBarMenu();
const BSFixedString& InterfaceStrings_QClosingAllMenus();
const BSFixedString& InterfaceStrings_QCursorMenu();
const BSFixedString& InterfaceStrings_QDebugTextMenu();
const BSFixedString& InterfaceStrings_QHUDMenu();
const BSFixedString& InterfaceStrings_QPowerArmorHUDMenu();
bool UIMessageQueue_HasMessage(void* queue, const BSFixedString& menuName, int32_t messageType);
void BSUIMessageData_SendUIStringMessage(const BSFixedString& menuName, int32_t messageType, const BSFixedString& messageData);

struct UIMenuEntry {
    BSFixedString key;
    void* menu;
    void* createFn;
    void* unk18;
    UIMenuEntry* next;
};

struct UIMenuMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* sentinel;
    uint64_t allocator;
    UIMenuEntry* entries;
};

template <class T>
struct UIMenuArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Find(const T& value) const {
        uint32_t result = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && result == 0xFFFFFFFFu; ++i) {
            if (static_cast<const T*>(data)[i] == value) {
                result = i;
            }
        }
        return result;
    }
};

class UI {
public:
    void CloseAllMenus();

    uint64_t base00[50];
    UIMenuArray<void*> menuStack;
    UIMenuMap menuMap;
    BSSpinLock processMessagesLock;
    uint32_t menuMode;
    uint32_t itemMenuMode;
    uint32_t pauseMenuDisableCount;
    uint32_t freezeFrameMenuBG;
    uint32_t freezeFramePause;
    uint32_t savingDisabled;
    uint32_t disablesCompanion;
    uint32_t largeCacheRenderModeCount;
    uint32_t movementToDirectionalCount;
    uint64_t uiTimer[8];
    bool menuSystemVisible;
    bool closingAllMenus;
    bool freezeFrameScreenshotReady;
};

static inline bool IsEmptySlot(const UIMenuEntry* entry, const UIMenuEntry* end) {
    return entry < end && entry->next == nullptr;
}

// src: PC_PDB_2019 0x142043f30
void UI::CloseAllMenus() {
    BSReadWriteLock_LockForRead(&MenuStackRWLock);
    closingAllMenus = true;
    BSReadWriteLock_LockForRead(&MenuMapRWLock);

    UIMenuEntry* entry = nullptr;
    UIMenuEntry* afterLast = nullptr;
    if (menuMap.entries != nullptr) {
        entry = menuMap.entries;
        afterLast = menuMap.entries + menuMap.capacity;
        while (IsEmptySlot(entry, afterLast)) {
            ++entry;
        }
    }

    UIMenuEntry* end = menuMap.entries != nullptr ? (menuMap.entries + menuMap.capacity) : nullptr;
    while (entry != end) {
        if (entry->key.pData != InterfaceStrings_QHUDMenu().pData
            && entry->key.pData != InterfaceStrings_QPowerArmorHUDMenu().pData
            && entry->key.pData != InterfaceStrings_QDebugTextMenu().pData
            && entry->key.pData != InterfaceStrings_QCursorMenu().pData
            && entry->key.pData != InterfaceStrings_QButtonBarMenu().pData) {
            if (menuStack.Find(entry->menu) != 0xFFFFFFFFu
                || UIMessageQueue_HasMessage(BSTSingletonSDMBase_pinstanceS_UIMessageQueue, entry->key, 1)) {
                const BSFixedString& closing = InterfaceStrings_QClosingAllMenus();
                BSUIMessageData_SendUIStringMessage(entry->key, 3, closing);
            }
        }

        do {
            ++entry;
        } while (entry < afterLast && entry->next == nullptr);
    }

    BSReadWriteLock_UnlockRead(&MenuMapRWLock);
    BSReadWriteLock_UnlockRead(&MenuStackRWLock);
}
}   // namespace ns_UI_CloseAllMenus

// @f4 0x1420440d0  bsmenu/UI.cpp:1353
namespace ns_UI_UpdateMenuMode {
extern "C" {
    signed int __fastcall BSReadWriteLock_LockForRead(__int64 a1);
    void __fastcall BSReadWriteLock_UnlockRead(__int64 a1);
    __int64 __fastcall BSTEventSource_MenuModeChangeEvent_Notify(__int64 a1, __int64 a2);
    __int64 __fastcall BSTEventSource_MenuModeCounterChangedEvent_Notify(__int64 a1, __int64 a2);
    void* __fastcall BSFixedString_ctor_2(void* a1, __int64* a2) throw();
    void __fastcall BSFixedString_dtor(void* a1) throw();
}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

// The shared BSFixedString header declares only pData, so equality is a free operator here.
inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// The shared BSReadWriteLock header declares no methods, so LockForRead/UnlockRead are called by FUN_ names above.

namespace Scaleform {
    // src: Scaleform SDK (class and member names)
    class RefCountVImpl {
    public:
        virtual ~RefCountVImpl() throw();

        void AddRef() throw();
        void Release() throw();
    };

    // src: Scaleform SDK (class name)
    template <class T>
    class Ptr {
    public:
        Ptr() : pObject(nullptr) {}
        Ptr(const Ptr& arPtr) throw() : pObject(arPtr.pObject)
        {
            if (pObject) {
                pObject->AddRef();
            }
        }
        ~Ptr() throw()
        {
            if (pObject) {
                pObject->Release();
            }
        }
        Ptr& operator=(const Ptr& arPtr) throw()
        {
            if (arPtr.pObject) {
                arPtr.pObject->AddRef();
            }
            if (pObject) {
                pObject->Release();
            }
            pObject = arPtr.pObject;
            return *this;
        }

        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class IMenu : public Scaleform::RefCountVImpl {
public:
    void ReleaseMenu();

    uint8_t unk08[0x58 - 0x08];
    uint32_t uiMenuFlags;  // 58
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
struct UIMenuEntry {
    Scaleform::Ptr<IMenu> spMenu;  // 00
    void* pCreateFunc;             // 08
    void* pStaticUpdateFunc;       // 10
};

// The engine's hash map (BSTScatterTable): buckets of { key, value, next }, chains end at a sentinel.
// src: PC_PDB_2019 (class name).  Reasoned layout of the members used here.
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };

    Entry* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        Entry* pFound = nullptr;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            const bool bHasChain = pEntry && pEntry->pNext;
            if (bHasChain) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    unsigned int uiSize;      // 00
    unsigned int uiCapacity;  // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0C
    Entry* pSentinel;         // 10
    void* pAllocator;         // 18
    Entry* pEntries;          // 20
};

extern BSReadWriteLock MenuMapRWLock;  // UI's menu map lock

// The shared BSTEventSource header declares no Notify, so Notify is called by FUN_ names above.

// src: PC_PDB_2019 (class and member names)
class MenuModeChangeEvent {
public:
    MenuModeChangeEvent(const BSFixedString& arMenuName, bool abEnteringMenuMode) throw()
    {
        BSFixedString_ctor_2(&sMenuName, (__int64*)&arMenuName);
        bEnteringMenuMode = abEnteringMenuMode;
    }

    ~MenuModeChangeEvent() throw()
    {
        BSFixedString_dtor(&sMenuName);
    }

    BSFixedString sMenuName;
    bool bEnteringMenuMode;
};

// src: PC_PDB_2019 (class and member names)
class MenuModeCounterChangedEvent {
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) throw()
    {
        BSFixedString_ctor_2(&sMenuName, (__int64*)&arMenuName);
        bIncrementing = abIncrementing;
    }

    ~MenuModeCounterChangedEvent() throw()
    {
        BSFixedString_dtor(&sMenuName);
    }

    BSFixedString sMenuName;
    bool bIncrementing;
};

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class UI {
public:
    void UpdateMenuMode(const BSFixedString& arName, bool abEnable);

protected:
    void RemoveMenuEntry(const BSFixedString& arName);

public:
    uint8_t unk00[0x70];
    BSTEventSource<MenuModeChangeEvent> kMenuModeChangeSource;               // 070
    BSTEventSource<MenuModeCounterChangedEvent> kMenuModeCounterChangeSource;  // 0C8
    uint8_t unk120[0x1B0 - 0x120];
    BSTHashMap<BSFixedString, UIMenuEntry> kMenuMap;  // 1B0
    uint8_t unk1D8[0x1E0 - 0x1D8];
    union {
        uint32_t uiMenuMode;       // 1E0
        uint32_t uiMenuModeCopy;   // 1E0
    };
};

// src: PC_PDB_2019 0x1420440d0
void UI::UpdateMenuMode(const BSFixedString& aMenuName, bool abFlag)
{
    typedef BSTHashMap<BSFixedString, UIMenuEntry>::Entry Entry;
    IMenu* pMenu = nullptr;
    Entry* pEntry;
    BSReadWriteLock_LockForRead((__int64)&MenuMapRWLock);
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aMenuName.pData), 0);
    auto findEntry = [&]() -> Entry* {
        Entry* pFound = nullptr;
        if (kMenuMap.pEntries) {
            Entry* pCur = &kMenuMap.pEntries[uiHash & (kMenuMap.uiCapacity - 1)];
            if (pCur && pCur->pNext) {
                do {
                    if (pCur->key == aMenuName) {
                        pFound = pCur;
                        break;
                    }
                    pCur = pCur->pNext;
                } while (pCur && pCur != kMenuMap.pSentinel);
            }
        }
        return pFound;
    };
    pEntry = findEntry();
    if (pEntry) {
        if (pEntry->value.spMenu.pObject) {
            pEntry->value.spMenu.pObject->AddRef();
        }
        pMenu = pEntry->value.spMenu.pObject;
    }
    BSReadWriteLock_UnlockRead((__int64)&MenuMapRWLock);
    if (pMenu) {
        const bool bPausesGame = (pMenu->uiMenuFlags & 1) > 0;
        if (bPausesGame != abFlag) {
            const uint32_t uiOldMenuMode = uiMenuMode;
            if (abFlag) {
                pMenu->uiMenuFlags |= 1;
                ++uiMenuMode;
                BSTEventSource_MenuModeCounterChangedEvent_Notify((__int64)&kMenuModeCounterChangeSource, (__int64)&MenuModeCounterChangedEvent(aMenuName, true));
            } else {
                pMenu->uiMenuFlags &= ~1u;
                --uiMenuMode;
                BSTEventSource_MenuModeCounterChangedEvent_Notify((__int64)&kMenuModeCounterChangeSource, (__int64)&MenuModeCounterChangedEvent(aMenuName, false));
            }
            bool bEnteringMenuMode;
            if (uiOldMenuMode == 0) {
                uint32_t uiCurMenuMode = [&]() -> uint32_t {
                    if (abFlag) {
                        return uiMenuMode;
                    }
                    return uiMenuModeCopy;
                }();
                if (uiCurMenuMode == 0) {
                    goto Release;
                }
                bEnteringMenuMode = true;
            } else {
                if (uiMenuMode != 0) {
                    goto Release;
                }
                bEnteringMenuMode = false;
            }
            BSTEventSource_MenuModeChangeEvent_Notify((__int64)&kMenuModeChangeSource, (__int64)&MenuModeChangeEvent(aMenuName, bEnteringMenuMode));
        }
    Release:
        pMenu->Release();
    }
}
}   // namespace ns_UI_UpdateMenuMode

// @f4 0x142044640  bsmenu/UI.cpp:209
namespace ns_UI_AddToMenuStack {
// src: PC_PDB_2019 0x142044640

class IMenu;

namespace Scaleform {

template <class T>
class Ptr {
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

}

class IMenu {
public:
    virtual void Unk00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
};

struct UIMenuEntry {
    Scaleform::Ptr<IMenu> spMenu;
    void* pfCreate;
    void* pfStaticUpdate;
};


template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { T* items = static_cast<T*>(data); return items[index]; }
    bool Insert(uint32_t index, const T& item);
    uint32_t Add(const T& item);
};

class UI {
protected:
    void AddToMenuStack(UIMenuEntry& menuEntry);
    void OnMenuStackChanged();
private:
    uint8_t unk000[0x190];
public:
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuStack;
};

extern BSReadWriteLock MenuStackRWLock;

int MenuStackCompare_Scaleform_Ptr(UIMenuEntry& menuEntry, Scaleform::Ptr<IMenu>& stackItem);

void UI::AddToMenuStack(UIMenuEntry& menuEntry)
{
    MenuStackRWLock.LockForWrite();

    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>* stack = &MenuStack;
    uint32_t index = 0xFFFFFFFFu;
    if (stack->size != 0) {
        uint32_t last = stack->size - 1;
        uint32_t lo = 0;
        uint32_t hi = last;
        if (last != 0) {
            Scaleform::Ptr<IMenu>* items = static_cast<Scaleform::Ptr<IMenu>*>(stack->data);
            while (lo != hi) {
                uint32_t mid = lo + (hi - lo) / 2;
                if (MenuStackCompare_Scaleform_Ptr(menuEntry, items[mid]) < 0) {
                    if (mid <= lo)
                        break;
                    hi = mid - 1;
                } else {
                    lo = mid + 1;
                }
            }
        }
        index = lo;
        if (MenuStackCompare_Scaleform_Ptr(menuEntry, MenuStack[index]) >= 0) {
            if (index == last)
                index = 0xFFFFFFFFu;
            else
                index++;
        }
    }
    if (index == 0xFFFFFFFFu)
        stack->Add(menuEntry.spMenu);
    else
        stack->Insert(index, menuEntry.spMenu);

    MenuStackRWLock.UnlockWrite();

    menuEntry.spMenu->OnAddedToMenuStack();
    OnMenuStackChanged();
}
}   // namespace ns_UI_AddToMenuStack

// @f4 0x142044740  bsmenu/UI.cpp:227
namespace ns_UI_RemoveFromMenuStack {

extern BSReadWriteLock MenuStackRWLock;

bool UI_GetMenuOpen_BSTArrayIterator(void* self, void* item, void** out);
void BSReadWriteLock_LockForWrite(void* lock);
void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Remove(void* arr, int64_t index, int flag);
void UI_OnMenuStackChanged(void* self);
void Scaleform_RefCountImpl_Release(void* item);

struct ItemBase {
    void** vtbl;
};

struct Item {
    ItemBase* base;
};

struct UI {
    uint8_t data[0x190];
    uint8_t* MenuStack_pBuffer;
    bool RemoveFromMenuStack(Item* item);
};

bool UI::RemoveFromMenuStack(Item* item)
{
    void* found;
    bool result = UI_GetMenuOpen_BSTArrayIterator(this, item->base, &found);
    if (result)
    {
        BSReadWriteLock_LockForWrite(&MenuStackRWLock);
        uint8_t** arr = &MenuStack_pBuffer;
        BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Remove(arr, ((uint8_t*)found - *arr) >> 3, 1);
        MenuStackRWLock.UnlockWrite();
        ItemBase* b = item->base;
        ((void(*)(ItemBase*))b->vtbl[12])(b);
        UI_OnMenuStackChanged(this);
    }
    if (item->base)
    {
        Scaleform_RefCountImpl_Release(item->base);
    }
    return result;
}
}   // namespace ns_UI_RemoveFromMenuStack

// @f4 0x142044af0  bsmenu/UI.cpp:1331
namespace ns_UI_RemoveMenuEntry {

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw() { pLock->UnlockRead(); }
    BSReadWriteLock *pLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw() { pLock->UnlockWrite(); }
    BSReadWriteLock *pLock;
};

extern BSReadWriteLock MenuMapRWLock;

extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();

class BSFixedString {
public:
    const char *pString;
    bool operator==(const BSFixedString &arRhs) const throw() { return pString == arRhs.pString; }
};

namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef() throw();
    void Release() throw();
};
template <class C> class Ptr {
public:
    Ptr() throw() : pObject(0) {}
    Ptr(const Ptr &arRhs) throw() : pObject(arRhs.pObject) {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr() throw() {
        if (pObject)
            pObject->Release();
    }
    Ptr &operator=(const Ptr &arRhs) throw() {
        if (arRhs.pObject)
            arRhs.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = arRhs.pObject;
        return *this;
    }
    Ptr &operator=(C *apObject) throw() {
        if (apObject)
            apObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = apObject;
        return *this;
    }
    C *operator->() const throw() { return pObject; }
    operator C *() const throw() { return pObject; }
    C *pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    void ReleaseMenu() throw();
};

struct UIMenuEntry {
    UIMenuEntry() throw() : pCreate(0), pMovie(0) {}
    Scaleform::Ptr<IMenu> spMenu;
    void *pCreate;
    void *pMovie;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry *next;
    BSTScatterTableEntry(const K &aKey, const V &aValue, BSTScatterTableEntry *apNext) throw()
        : key(aKey), value(aValue), next(apNext) {}
    void Init(const K &aKey, const V &aValue, BSTScatterTableEntry *apNext) throw() {
        new (this) BSTScatterTableEntry(aKey, aValue, apNext);
    }
};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
    typedef typename Traits::Key K;
    typedef typename Traits::Value V;
    typedef typename Traits::Entry Entry;
    struct NoOpPreviousValueFunctor {};
    unsigned int traits, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    static unsigned int Hash(const K &key) throw() {
        unsigned int hash;
        BSCRC32_GenerateCRC_uint64(hash, *(const unsigned __int64 *)&key, 0);
        return hash;
    }
    Entry *GetNewEntry(Entry *apTable) throw();
    template <class Previous>
    bool SetAt(Entry *apTable, unsigned int auiHashValue, const K &aKey, const V &aValue, Previous &arPreviousValueHandler) throw() {
        if (!apTable)
            return false;
        Entry *pTarget = &apTable[auiHashValue & (capacity - 1)];
        if (!pTarget->next) {
            pTarget->Init(aKey, aValue, sentinel);
            --freeCount;
            return true;
        }
        for (Entry *pEntry = pTarget; pEntry != sentinel; pEntry = pEntry->next) {
            if (pEntry->key == aKey) {
                pEntry->value = aValue;
                return true;
            }
        }
        Entry *pFresh = GetNewEntry(apTable);
        if (!pFresh)
            return false;
        Entry *pHome = &apTable[Hash(pTarget->key) & (capacity - 1)];
        if (pHome == pTarget) {
            pFresh->Init(aKey, aValue, pTarget->next);
            pTarget->next = pFresh;
        } else {
            while (pHome->next != pTarget)
                pHome = pHome->next;
            memcpy(pFresh, pTarget, sizeof(Entry));
            pHome->next = pFresh;
            pTarget->Init(aKey, aValue, sentinel);
        }
        return true;
    }
    __forceinline Entry *Find(const K &key) const throw() {
        unsigned int hash = Hash(key);
        Entry *found = 0;
        if (entries) {
            Entry *entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool GetAt(const K &key, V &value) const throw() {
        Entry *found = Find(key);
        if (found) {
            value = found->value;
            return true;
        }
        return false;
    }
};
template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    void Rehash() throw();

public:
    __forceinline void SetAt(const typename Traits::Key &key, const typename Traits::Value &value) throw() {
        unsigned int hash = Kernel::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previous;
        while (!Kernel::SetAt(this->entries, hash, key, value, previous))
            Rehash();
    }
};

typedef BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> MenuEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage,
                                                  BSTScatterTableDefaultHashPolicy<BSFixedString>,
                                                  BSTScatterTableHeapAllocator<MenuEntry>, 8> > MenuTable;

class UI {
public:
    void RemoveMenuEntry(const BSFixedString &arMenuName);

    char bases[0x178];
    char ReleasedMoviesA[0x18];
    char MenuStack[0x18];
    unsigned __int64 MenuMapPad;
    MenuTable MenuMap;
};

// src: PC_PDB_2019 0x142044af0
void UI::RemoveMenuEntry(const BSFixedString &arMenuName) {
    UIMenuEntry menuEntry;
    {
        BSAutoReadLock lock(MenuMapRWLock);
        MenuMap.GetAt(arMenuName, menuEntry);
    }
    if (menuEntry.spMenu)
        menuEntry.spMenu->ReleaseMenu();
    menuEntry.spMenu = 0;
    BSAutoWriteLock lock(MenuMapRWLock);
    MenuMap.SetAt(arMenuName, menuEntry);
}
}   // namespace ns_UI_RemoveMenuEntry

// @f4 0x1420450e0  bsmenu/UI.cpp:108
namespace ns_UI_lambda_9442a515_operator_call {
struct Arg1;
class IMenu;
struct Arg2;

struct Arg1
{
	IMenu* p0;
};

class IMenu
{

public:
	virtual void V0();
	virtual void Call();
	virtual void MapCodeObjectFunctions();
	virtual void ProcessMessage();
	virtual void AdvanceMovie();
	virtual void PreDisplay();
	virtual void PostDisplay();
	virtual void PassesRenderConditionText();
	virtual void SetIsTopButtonBar();
	virtual void OnMenuStackChanged();
	virtual void OnMenuDisplayStateChanged();
	virtual void OnAddedToMenuStack();
	virtual void OnRemovedFromMenuStack();
};

struct Arg2
{
	unsigned char u0;
};

unsigned int UI_lambda_9442a515_operator_call(void*, Arg1* aspMenu, Arg2* abRemove)
{
	aspMenu->p0->OnRemovedFromMenuStack();
	abRemove->u0 = 1;
	return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_9442a515_operator_call

// @f4 0x142045110  bsmenu/UI.cpp:112
struct VirtualObject {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
};

struct ObjectHandle {
    VirtualObject* object;
};

int UI_lambda_9442a515_helper_func_cdecl(ObjectHandle* handle, bool* result) {
    VirtualObject* object = handle->object;
    object->Slot12();
    *result = true;
    return 1;
}

// @f4 0x142045150  bsmenu/UI.cpp:169
namespace ns_MenuStackCompare {
struct ValueData
{
    uint8_t unknown000[0x64];
    uint8_t unknown064;
};

int MenuStackCompare_Scaleform_Ptr(ValueData** aLhs, ValueData** aRhs)
{
    int result = 0;
    uint8_t firstValue = (*aLhs)->unknown064;
    uint8_t secondValue = (*aRhs)->unknown064;
    if (firstValue > secondValue)
        return 1;
    if (secondValue > firstValue)
        result = -1;
    return result;
}
}   // namespace ns_MenuStackCompare

// @f4 0x142045180  bsmenu/UI.cpp:185
namespace ns_BubbleSortMenus {
namespace Scaleform
{
    // src: PC_PDB_2019, menu array element type
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace GFx
    {
        class Movie;

        // src: modding community, Scaleform value layout
        class Value
        {
            class ObjectInterface;
            ObjectInterface* objectInterface;
            uint32_t type;
            union
            {
                bool boolean;
                int32_t integer;
                uint32_t unsignedInteger;
                double number;
                const char* string;
                void* object;
            } value;
            uintptr_t dataAux;
        };
    }
}



// src: modding community, menu layout and depth priority
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    uint32_t menuFlags;
    uint32_t menuAdvanceCount;
    uint32_t inputContext;
    uint8_t depthPriority;
};

namespace
{
    typedef Scaleform::Ptr<IMenu> MenuPtr;

    // src: PC_PDB_2019 0x142045150
    inline int MenuStackCompare(const MenuPtr& lhs, const MenuPtr& rhs)
    {
        if (lhs->depthPriority > rhs->depthPriority)
            return 1;
        if (lhs->depthPriority < rhs->depthPriority)
            return -1;
        return 0;
    }

    // src: PC_PDB_2019 0x142045180
    void BubbleSortMenus(BSTArray<MenuPtr, BSTArrayHeapAllocator>& arArray)
    {
        uint32_t count = arArray.size;
        if (count > 1)
        {
            for (uint32_t first = 0; first < count - 1; ++first)
            {
                for (uint32_t index = first; index < count - 1; ++index)
                {
                    if (MenuStackCompare(static_cast<MenuPtr*>(arArray.data)[index],
                                         static_cast<MenuPtr*>(arArray.data)[index + 1]) > 0)
                    {
                        // Q14: Exchange the pointer slots through their first members.
                        IMenu** current = reinterpret_cast<IMenu**>(&static_cast<MenuPtr*>(arArray.data)[index]);
                        IMenu** next = reinterpret_cast<IMenu**>(&static_cast<MenuPtr*>(arArray.data)[index + 1]);
                        IMenu* previous = *current;
                        *current = *next;
                        *next = previous;
                    }
                }
            }
        }
    }
}
}   // namespace ns_BubbleSortMenus

// @f4 0x142045240  bsmenu/UI.cpp:276
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);

uint64_t UI_lambda_714bde53_operator_call(uint64_t *self,int64_t *arMenu)

{

  if (arMenu[10] == *(int64_t *)*self) {

    *(uint8_t *)self[1] = 1;

  }

  (*reinterpret_cast<const StoredCallback1*>((*arMenu + 0x48)))((uint64_t)(arMenu), (uint64_t)(*self), (uint64_t)(*(uint8_t *)self[1]));

  return 1;

}

// @f4 0x142045280  bsmenu/UI.cpp:311
namespace ns_UI_lambda_9d0c2f59_operator_call {
extern "C" {
    typedef void (*VFn)();
}

struct TargetObject {
    uint8_t unk00[0x10];
    VFn callback;
};

int32_t UI_lambda_9d0c2f59_operator_call(void* param_rcx, void* parameter0, TargetObject* arEntry) {
    if (arEntry->callback != nullptr) {
        arEntry->callback();
    }

    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_9d0c2f59_operator_call

// @f4 0x1420452a0  bsmenu/UI.cpp:315
namespace ns_UI_lambda_9d0c2f59_helper_func_cdecl {
extern "C" {
    typedef void (*VFn)();
}

struct UIMenuEntry {
    uint8_t unk00[0x10];
    VFn func;
};

int32_t UI_lambda_9d0c2f59_helper_func_cdecl(void* parameter0, UIMenuEntry* arEntry) {
    if (arEntry->func != nullptr) {
        arEntry->func();
    }

    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_9d0c2f59_helper_func_cdecl

// @f4 0x1420452d0  bsmenu/UI.cpp:859
namespace ns_UI_lambda_5be6560c_operator_call {
struct IMenu;
struct Object2;

struct IMenu
{
    virtual void vf0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual unsigned char PassesRenderConditionText(int, void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern Object2* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* BSScaleformRenderer_BeginScene(void*);
void* BSScaleformRenderer_EndScene(void*);
void* IMenu_DisplayMenu(void*, int);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

int UI_lambda_5be6560c_operator_call(void* apArg1, IMenu* arMenu)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    unsigned char result3 = arMenu->PassesRenderConditionText(2, BSFixedString_QEmptyString_empty);
    if (result3 != 0)
    {
        BSScaleformRenderer_BeginScene(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->m18);
        unsigned char result5 = IMenu_IsMenuDisplayEnabled(arMenu);
        IMenu_DisplayMenu(arMenu, result5);
        BSScaleformRenderer_EndScene(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->m18);
    }
    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_5be6560c_operator_call

// @f4 0x1420453b0  bsmenu/UI.cpp:908
namespace ns_UI_lambda_b9571ee6_operator_call {
struct IMenu
{
    virtual void unk00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool Matches(int kind, void* key); // slot 7
};

// A search functor: sets *found when an item matches the key; returns true to keep searching.
struct Finder
{
    bool UI_lambda_b9571ee6_operator_call(IMenu* item);

    bool* found; // 0x00
    void* key;   // 0x08
};

bool Finder::UI_lambda_b9571ee6_operator_call(IMenu* arMenu)
{
    if (arMenu->Matches(3, key))
    {
        *found = true;
    }
    return *found == false;
}
}   // namespace ns_UI_lambda_b9571ee6_operator_call

// @f4 0x142045410  bsmenu/UI.cpp:928
namespace ns_UI_lambda_b5de1dde_operator_call {
class IMenu {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t PassesRenderConditionText(uint32_t, uint64_t) = 0;
};
uint64_t IMenu_IsMenuDisplayEnabled(uint64_t);

bool UI_lambda_b5de1dde_operator_call(uint64_t self, uint64_t arMenu)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t callResult311 = reinterpret_cast<IMenu*>(arMenu)->PassesRenderConditionText(4, value131);
    if (!(static_cast<uint8_t>(callResult311) == 0)) {
        const uint64_t callResult411 = IMenu_IsMenuDisplayEnabled(arMenu);
        if (!(static_cast<uint8_t>(callResult411) == 0)) {
            const uint64_t value501 = *reinterpret_cast<const uint64_t*>(self);
            *reinterpret_cast<uint8_t*>(value501) = 1;
        }
    }
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value661 = *reinterpret_cast<const uint8_t*>(value561);
    return value661 == static_cast<uint8_t>(0);
}
}   // namespace ns_UI_lambda_b5de1dde_operator_call

// @f4 0x142045490  bsmenu/UI.cpp:950
namespace ns_UI_lambda_cac9fe86_operator_call {
struct Cls {
    uint8_t* unk00;
    void* unk08;
};

extern "C" int UI_lambda_cac9fe86_operator_call(Cls* self, void* arMenu)
{
    void** vtable = *reinterpret_cast<void***>(arMenu);
    void* r8 = self->unk08;
    typedef bool (*Fn38)(void*, int, void*);
    bool ok = reinterpret_cast<Fn38>(vtable[7])(arMenu, 3, r8);
    if (ok) {
        *self->unk00 = 1;
        void** vt2 = *reinterpret_cast<void***>(arMenu);
        typedef void (*Fn88)(void*, void*);
        reinterpret_cast<Fn88>(vt2[17])(arMenu, self->unk08);
    }
    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_cac9fe86_operator_call

// @f4 0x142045510  bsmenu/UI.cpp:979
namespace ns_UI_lambda_98c18928_operator_call {
class IMenu
{
public:
    virtual ~IMenu();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool Matches(uint32_t type, void* context);
};

struct NodeLock
{
    uint8_t unk00[0x18];
    void* lock;
};

extern NodeLock* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

bool IMenu_IsMenuDisplayEnabled(IMenu* node);
void IMenu_DisplayMenu(IMenu* node, bool enable);
void BSScaleformRenderer_BeginScene(void* lock);
void BSScaleformRenderer_EndScene(void* lock);

struct NodeStateVisitor
{
    bool* anyActive;
    bool* enable;
    void* context;

    int UI_lambda_98c18928_operator_call(IMenu* node);
};

int NodeStateVisitor::UI_lambda_98c18928_operator_call(IMenu* arMenu)
{
    if (arMenu->Matches(4, context))
    {
        bool active = IMenu_IsMenuDisplayEnabled(arMenu);
        if (active)
            *anyActive = true;
        BSScaleformRenderer_BeginScene(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->lock);
        IMenu_DisplayMenu(arMenu, *enable && active);
        BSScaleformRenderer_EndScene(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->lock);
    }
    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_98c18928_operator_call

// @f4 0x1420455b0  bsmenu/UI.cpp:1009
namespace ns_UI_lambda_608bdc14_operator_call {
struct IMenu;

struct IMenu
{
    virtual void vf0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void* PreDisplay();
    virtual void PostDisplay();
    virtual unsigned char PassesRenderConditionText(int, void*);
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

int UI_lambda_608bdc14_operator_call(void* apArg1, IMenu* arMenu)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    unsigned char result3 = arMenu->PassesRenderConditionText(1, BSFixedString_QEmptyString_empty);
    if (result3 != 0)
    {
        unsigned char result4 = IMenu_IsMenuDisplayEnabled(arMenu);
        if (result4 != 0)
        {
            arMenu->PreDisplay();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_608bdc14_operator_call

// @f4 0x142045650  bsmenu/UI.cpp:1053
namespace ns_UI_lambda_ea11dcdf_operator_call {
struct IMenu;
struct Object2;

struct IMenu
{
    virtual void vf0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual unsigned char PassesRenderConditionText(int, void*);
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

extern Object2* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
void* BSScaleformRenderer_BeginScene(void*);
void* BSScaleformRenderer_EndScene(void*);
void* IMenu_DisplayMenu(void*, int);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

int UI_lambda_ea11dcdf_operator_call(void* apArg1, IMenu* arMenu)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    unsigned char result3 = arMenu->PassesRenderConditionText(5, BSFixedString_QEmptyString_empty);
    if (result3 != 0)
    {
        BSScaleformRenderer_BeginScene(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->m18);
        IMenu_DisplayMenu(arMenu, 0);
        BSScaleformRenderer_EndScene(BSTSingletonSDMBase_pinstanceS_BSScaleformManager->m18);
    }
    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_ea11dcdf_operator_call

// @f4 0x142045700  bsmenu/UI.cpp:1065
namespace ns_UI_lambda_fbafdd68_operator_call {
struct IMenu;

struct IMenu
{
    virtual void vf0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void* PostDisplay();
    virtual unsigned char PassesRenderConditionText(int, void*);
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

int UI_lambda_fbafdd68_operator_call(void* apArg1, IMenu* arMenu)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    unsigned char result3 = arMenu->PassesRenderConditionText(6, BSFixedString_QEmptyString_empty);
    if (result3 != 0)
    {
        unsigned char result4 = IMenu_IsMenuDisplayEnabled(arMenu);
        if (result4 != 0)
        {
            arMenu->PostDisplay();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_fbafdd68_operator_call

// @f4 0x142045780  bsmenu/UI.cpp:1074
namespace ns_UI_lambda_fbafdd68_helper_func_cdecl {
struct IMenu;

struct IMenu
{
    virtual void vf0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void* PostDisplay();
    virtual unsigned char PassesRenderConditionText(int, void*);
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* BSFixedString_ctor_char(void*, void*);
unsigned char IMenu_IsMenuDisplayEnabled(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

int UI_lambda_fbafdd68_helper_func_cdecl(IMenu* arMenu)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    unsigned char result3 = arMenu->PassesRenderConditionText(6, BSFixedString_QEmptyString_empty);
    if (result3 != 0)
    {
        unsigned char result4 = IMenu_IsMenuDisplayEnabled(arMenu);
        if (result4 != 0)
        {
            arMenu->PostDisplay();
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_UI_lambda_fbafdd68_helper_func_cdecl

// @f4 0x142045830  bsmenu/UI.cpp:1160
namespace ns_UI_lambda_6c28e7ae_operator_call {
// src: reasoned name. A UI.cpp functor: sets the captured flag when the item's key is in the captured list and asks the
// visit to go on only while nothing was found.

struct UIEntry
{
    char header[0x50];
    void* key;  // 50
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    int Find(const T& item) const
    {
        int index = -1;
        for (uint32_t i = 0; i < size; ++i) {
            if (index != -1) {
                break;
            }
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

enum ForEachResult
{
    kStop,
    kContinue
};

struct FindEntryKeyFunctor
{
    bool* found;
    BSTArray<void*>* keys;

    ForEachResult operator()(UIEntry* const& entry) const;
};

ForEachResult FindEntryKeyFunctor::operator()(UIEntry* const& entry) const
{
    void* const& key = entry->key;
    *found = keys->Find(key) != -1;
    return *found ? kStop : kContinue;
}
}   // namespace ns_UI_lambda_6c28e7ae_operator_call

// @f4 0x1420458b0  bscore/BSScrapArray.inl:84
void BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_Scaleform_Ptr_IMenu_ctor(void* apThis)
{
	BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}

// @f4 0x1420459d0  Scaleform/src/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_IMenu_ctor_UI {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_IMenu_ctor_UI(ObjectSlot* destination, ObjectSlot* src)
{
    void* object = src->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_IMenu_ctor_UI

// @f4 0x142045b40  bscore/BSTArray.inl:1352
void Scaleform_RefCountImpl_AddRef(void *value);

void BSTArray_ConstructItems_Ptr(void *object, uint32_t index, uint32_t count,
                   void **source) {
  void **destination =
      *reinterpret_cast<void ***>(static_cast<char *>(object) + 8) + index;
  if (count == 0) {
    return;
  }
  uint64_t remaining = count;
  do {
    if (destination) {
      void *value = *source;
      if (value) {
        Scaleform_RefCountImpl_AddRef(value);
      }
      *destination = *source;
    }
    ++destination;
    --remaining;
  } while (remaining);
}

// @f4 0x142045c00  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_5be6560c {
extern char MenuStackRWLock;      // lock
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

void Scaleform_RefCountImpl_AddRef(void* object) throw();
void Scaleform_RefCountImpl_Release(void* object) throw();

struct Listener;
int UI_lambda_5be6560c_operator_call(void* context, Listener* listener);

struct Listener
{
    char unknown[1];
};

class UI
{
public:
    void UI_EnumerateMenuStack_lambda_5be6560c(void* context);

    char pad00[0x190];
    Listener** MenuStack_pBuffer;     // 0x190
    char pad198[0x8];
    uint32_t MenuStack_iSize;                     // 0x1A0

    Listener** begin() { return MenuStack_iSize == 0 ? 0 : MenuStack_pBuffer; }
    Listener** end() { return MenuStack_iSize == 0 ? 0 : MenuStack_pBuffer + MenuStack_iSize; }
};

void UI::UI_EnumerateMenuStack_lambda_5be6560c(void* apfRenderFunc)
{
    BSReadWriteLock_LockForRead(&MenuStackRWLock);
    Listener** it = begin();
    Listener** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            Scaleform_RefCountImpl_AddRef(*it);
        Listener* listener = *it;
        int result = UI_lambda_5be6560c_operator_call(apfRenderFunc, listener);
        if (result != 1)
        {
            if (listener)
                Scaleform_RefCountImpl_Release(listener);
            break;
        }
        if (listener)
            Scaleform_RefCountImpl_Release(listener);
    }
    BSReadWriteLock_UnlockRead(&MenuStackRWLock);
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_5be6560c

// @f4 0x142045e70  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_98c18928 {
// src: reasoned name (UI::EnumerateMenuStack<lambda> from the PC PDB; the lambda type cannot be spelled, so the placeholder is kept)

extern "C" {
    extern unsigned char Scaleform_System_HasMemoryLeaks[];
}

struct BSScaleformManager {
    char pad[0x18];
    BSScaleformRenderer* renderer;
};
extern "C" {
    extern unsigned char vBS2HkScaleSC_LocalMap[];
}

namespace Scaleform {
struct RefCountVImpl {
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

struct IMenu : Scaleform::RefCountVImpl {
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(unsigned int, void*);
    void DisplayMenu(bool);
    bool IsMenuDisplayEnabled() const;
};

struct MenuEntry {
    IMenu* menu;
};
struct MenuArray {
    MenuEntry* data;
    char pad[8];
    unsigned int size;
    MenuEntry* begin() const { return size == 0 ? 0 : data; }
    MenuEntry* end() const { return size == 0 ? 0 : data + size; }
};
struct UI {
    char pad0[0x190];
    MenuArray MenuStack;
};
struct RenderLambda {
    unsigned char* first;
    unsigned char* second;
    void* callback;
};

extern "C" void UI_EnumerateMenuStack_lambda_98c18928(UI* self, RenderLambda const& apfRenderFunc)
{
    ((BSReadWriteLock *) & Scaleform_System_HasMemoryLeaks[0x10])->LockForRead();
    for (MenuEntry& entry : self->MenuStack)
    {
        if ((entry.menu))
        {
            entry.menu->AddRef();
        }
        IMenu * menu = entry.menu;
        if (menu->PassesRenderConditionText(4, apfRenderFunc.callback))
        {
            uint8_t displayEnabled;
            displayEnabled =(menu->IsMenuDisplayEnabled());
            if (!((displayEnabled) == 0))
            {
                * apfRenderFunc.first = 1;
            }
            (*(BSScaleformManager * *) & vBS2HkScaleSC_LocalMap[0x10])->renderer->BeginScene();
            menu->DisplayMenu(* apfRenderFunc.second && displayEnabled);
            (*(BSScaleformManager * *) & vBS2HkScaleSC_LocalMap[0x10])->renderer->EndScene();
        }
        menu->Release();
    }
    ((BSReadWriteLock *) & *((((Scaleform_System_HasMemoryLeaks))) +((0x10))))->UnlockRead();
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_98c18928

// @f4 0x142046050  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_b9571ee6 {
void BSReadWriteLock_LockForRead(BSSpinLock* a_lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* a_lock);

extern BSSpinLock MenuStackRWLock;

// A reference-counted object that can be asked a question by kind.
struct IMenu
{
	virtual void Vfunc00();
	virtual void Call();
	virtual void MapCodeObjectFunctions();
	virtual void ProcessMessage();
	virtual void AdvanceMovie();
	virtual void PreDisplay();
	virtual void PostDisplay();
	virtual bool Query(uint32_t a_kind, void* a_argument);

	void Scaleform_RefCountImpl_AddRef();
	void Scaleform_RefCountImpl_Release();
};

// What the visit is asked and where the answer goes.
struct QueryContext
{
	bool* m_found;
	void* m_argument;
};

// The array of listeners: a BSTArray of Listener pointers.
struct ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	bool empty() const { return size == 0; }
	IMenu** begin() const { return empty() ? 0 : (IMenu**)data; }
	IMenu** end() const { return empty() ? 0 : (IMenu**)data + size; }
};

// The holder of the listener list.
struct UI
{
	void* m_unk000;
	uint64_t m_unk008;
	uint64_t m_unk010;
	uint64_t m_unk018;
	uint64_t m_unk020;
	uint64_t m_unk028;
	uint64_t m_unk030;
	uint64_t m_unk038;
	uint64_t m_unk040;
	uint64_t m_unk048;
	uint64_t m_unk050;
	uint64_t m_unk058;
	uint64_t m_unk060;
	uint64_t m_unk068;
	uint64_t m_unk070;
	uint64_t m_unk078;
	uint64_t m_unk080;
	uint64_t m_unk088;
	uint64_t m_unk090;
	uint64_t m_unk098;
	uint64_t m_unk0a0;
	uint64_t m_unk0a8;
	uint64_t m_unk0b0;
	uint64_t m_unk0b8;
	uint64_t m_unk0c0;
	uint64_t m_unk0c8;
	uint64_t m_unk0d0;
	uint64_t m_unk0d8;
	uint64_t m_unk0e0;
	uint64_t m_unk0e8;
	uint64_t m_unk0f0;
	uint64_t m_unk0f8;
	uint64_t m_unk100;
	uint64_t m_unk108;
	uint64_t m_unk110;
	uint64_t m_unk118;
	uint64_t mLock;
	uint64_t pSinksA_pBuffer;
	uint64_t m_unk130;
	uint64_t m_unk138;
	uint64_t pPendingRegistersA_pBuffer;
	uint64_t m_unk148;
	uint64_t m_unk150;
	uint64_t pPendingUnregistersA_pBuffer;
	uint64_t m_unk160;
	uint64_t m_unk168;
	uint64_t m_unk170;
	uint64_t ReleasedMoviesA_pBuffer;
	uint64_t m_unk180;
	uint64_t m_unk188;
	ListenerArray m_listeners;

	void UI_EnumerateMenuStack_lambda_b9571ee6(QueryContext* a_context);
};

// Asks each listener, under the global lock, until one answers yes.
void UI::UI_EnumerateMenuStack_lambda_b9571ee6(QueryContext* apfRenderFunc)
{
	BSReadWriteLock_LockForRead(&MenuStackRWLock);
	IMenu** it = m_listeners.begin();
	IMenu** end = m_listeners.end();
	for (; it != end; ++it)
	{
		if (*it)
			(*it)->Scaleform_RefCountImpl_AddRef();
		IMenu* listener = *it;
		if (listener->Query(3, apfRenderFunc->m_argument))
			*apfRenderFunc->m_found = true;
		if (*apfRenderFunc->m_found)
		{
			listener->Scaleform_RefCountImpl_Release();
			break;
		}
		listener->Scaleform_RefCountImpl_Release();
	}
	BSReadWriteLock_UnlockRead(&MenuStackRWLock);
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_b9571ee6

// @f4 0x142046110  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_cac9fe86 {
extern char MenuStackRWLock;      // lock
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

void Scaleform_RefCountImpl_AddRef(void* object) throw();
void Scaleform_RefCountImpl_Release(void* object) throw();

class IMenu
{
public:
    virtual void Unk00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool Accepts(uint32_t type, void* data);        // 0x38
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void Notify(void* data);                        // 0x88
};

struct HeldListener
{
    HeldListener(IMenu* listener) : listener(listener)
    {
        if (listener)
            Scaleform_RefCountImpl_AddRef(listener);
    }
    ~HeldListener() { Scaleform_RefCountImpl_Release(listener); }

    IMenu* listener;
};

struct Event
{
    bool* handled;      // 0x00
    void* data;         // 0x08
};

class UI
{
public:
    void UI_EnumerateMenuStack_lambda_cac9fe86(Event* event);

    char pad00[0x190];
    IMenu** MenuStack_pBuffer;     // 0x190
    char pad198[0x8];
    uint32_t MenuStack_iSize;                     // 0x1A0

    IMenu** begin() { return MenuStack_iSize == 0 ? 0 : MenuStack_pBuffer; }
    IMenu** end() { return MenuStack_iSize == 0 ? 0 : MenuStack_pBuffer + MenuStack_iSize; }
};

void UI::UI_EnumerateMenuStack_lambda_cac9fe86(Event* apfRenderFunc)
{
    BSReadWriteLock_LockForRead(&MenuStackRWLock);
    IMenu** it = begin();
    IMenu** last = end();
    for (; it != last; ++it)
    {
        if (*it)
            Scaleform_RefCountImpl_AddRef(*it);
        IMenu* listener = *it;
        if (listener->Accepts(3, apfRenderFunc->data))
        {
            *apfRenderFunc->handled = true;
            listener->Notify(apfRenderFunc->data);
        }
        Scaleform_RefCountImpl_Release(listener);
    }
    BSReadWriteLock_UnlockRead(&MenuStackRWLock);
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_cac9fe86

// @f4 0x1420461d0  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_ea11dcdf {


namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual ~IMenu();
    virtual void MenuSlot1();
    virtual void MenuSlot2();
    virtual void MenuSlot3();
    virtual void MenuSlot4();
    virtual void MenuSlot5();
    virtual void Render();
    virtual bool ShouldRender(int stage, const BSFixedString& name);
    void DisplayMenu(bool);
};

struct MenuStack {
    IMenu** entries;
    uint64_t allocation;
    uint32_t count;

    bool empty() const { return count == 0; }
    IMenu** begin() const { return empty() ? 0 : entries; }
    IMenu** end() const { return empty() ? 0 : entries + count; }
};

class UI {
public:
    unsigned char state[0x190];
    MenuStack menus;
};

class BSScaleformRenderer {
public:
    void BeginScene();
    void EndScene();
};

struct ScaleformManager {
    unsigned char state[0x18];
    BSScaleformRenderer* renderer;
};

extern ScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern BSReadWriteLock MenuStackRWLock;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

void UI_EnumerateMenuStack_lambda_ea11dcdf(UI* ui)
{
    MenuStackRWLock.LockForRead();
    for (IMenu** menu = ui->menus.begin(), **end = ui->menus.end(); menu != end; ++menu) {
        if (*menu)
            (*menu)->AddRef();
        IMenu* item = *menu;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        if (item->ShouldRender(5, BSFixedString_QEmptyString_empty)) {
            BSTSingletonSDMBase_pinstanceS_BSScaleformManager->renderer->BeginScene();
            item->DisplayMenu(false);
            BSTSingletonSDMBase_pinstanceS_BSScaleformManager->renderer->EndScene();
        }
        item->Release();
    }
    MenuStackRWLock.UnlockRead();
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_ea11dcdf

// @f4 0x1420462d0  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_fbafdd68 {


namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual ~IMenu();
    virtual void MenuSlot1();
    virtual void MenuSlot2();
    virtual void MenuSlot3();
    virtual void MenuSlot4();
    virtual void MenuSlot5();
    virtual void Render();
    virtual bool ShouldRender(int stage, const BSFixedString& name);
    bool IsMenuDisplayEnabled() const;
};

struct MenuStack {
    IMenu** entries;
    uint64_t allocation;
    uint32_t count;

    bool empty() const { return count == 0; }
    IMenu** begin() const { return empty() ? 0 : entries; }
    IMenu** end() const { return empty() ? 0 : entries + count; }
};

class UI {
public:
    unsigned char state[0x190];
    MenuStack menus;
};

extern BSReadWriteLock MenuStackRWLock;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
extern void BSFixedString_ctor_char(BSFixedString*, const char*);
extern "C" int atexit(void (*callback)());

void UI_EnumerateMenuStack_lambda_fbafdd68(UI* ui)
{
    MenuStackRWLock.LockForRead();
    for (IMenu** menu = ui->menus.begin(), **end = ui->menus.end(); menu != end; ++menu) {
        if (*menu)
            (*menu)->AddRef();
        IMenu* item = *menu;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        if (item->ShouldRender(6, BSFixedString_QEmptyString_empty) && item->IsMenuDisplayEnabled())
            item->Render();
        item->Release();
    }
    MenuStackRWLock.UnlockRead();
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_fbafdd68

// @f4 0x1420463c0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Scaleform(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x142046410  bscore/bstarrayalg.inl:286
namespace ns_FindFirstGreaterThanSorted_Scaleform {
// src: PC_PDB_2019 0x142046410
// FindFirstGreaterThanSorted<Scaleform::Ptr<IMenu>,int (Scaleform::Ptr<IMenu> const&,Scaleform::Ptr<IMenu> const&),BSTArrayHeapAllocator,Scaleform::Ptr<IMenu> >


namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* QBuffer() const { return static_cast<const T*>(Allocator::data); }
    unsigned int QSize() const { return BSTArrayBase::size; }
    const T& operator[](uint32_t aiIndex) const { return *(QBuffer() + aiIndex); }
};

typedef int IMenuCompare(const Scaleform::Ptr<IMenu>&, const Scaleform::Ptr<IMenu>&);

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterThanSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, Functor& arFunctor);

template <>
unsigned int FindFirstGreaterThanSorted<Scaleform::Ptr<IMenu>, IMenuCompare, BSTArrayHeapAllocator, Scaleform::Ptr<IMenu> >(
    const BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>& arArray, const Scaleform::Ptr<IMenu>& arValue, IMenuCompare& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    unsigned int uiSize = arArray.QSize();
    if (uiSize != 0) {
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiSize - 1;
        while (uiLow != uiHigh) {
            unsigned int uiMid = uiLow + ((uiHigh - uiLow) >> 1);
            if (arFunctor(arValue, arArray[uiMid]) < 0) {
                if (uiMid <= uiLow)
                    break;
                uiHigh = uiMid - 1;
            } else {
                uiLow = uiMid + 1;
            }
        }
        if (arFunctor(arValue, arArray[uiLow]) < 0) {
            uiResult = uiLow;
        } else if (uiLow == arArray.QSize() - 1) {
            uiResult = 0xFFFFFFFF;
        } else {
            uiResult = uiLow + 1;
        }
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterThanSorted_Scaleform

// @f4 0x1420464d0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_Scaleform {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    // The index of the first element equal to arItem, or -1.
    unsigned int GetItemIndex(const T& arItem) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < GetSize() && uiIndex == (unsigned int)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs)
{
    return arLhs.pData == arRhs.pData;
}

// src: modding community (IMenu: the menu name at 0x50)
class IMenu
{
public:
    virtual ~IMenu();

    char cData[0x48];
    BSFixedString strMenuName;
};

namespace Scaleform
{
    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// The lambda in UI::GetMenuOpen that tests the open menus against a list of names.
class lambda_6c28e7ae4a850ec095e8f337ba7df0a8
{
public:
    BSContainer::ForEachResult operator()(const Scaleform::Ptr<IMenu>& arspMenu) const
    {
        const BSFixedString& rName = arspMenu->strMenuName;
        const BSTArray<BSFixedString>& rNames = rMenuNames;
        rbOpen = rNames.GetItemIndex(rName) != (unsigned int)-1;
        return rbOpen ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbOpen;
    const BSTArray<BSFixedString>& rMenuNames;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1420464d0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<Scaleform::Ptr<IMenu> >::ForEach<lambda_6c28e7ae4a850ec095e8f337ba7df0a8>(
    lambda_6c28e7ae4a850ec095e8f337ba7df0a8& functor);
}   // namespace ns_BSTArray_ForEach_Scaleform

// @f4 0x1420465c0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_SetCaptureThreadIDFunc {
extern "C" void IMenu_SetCaptureThreadID(void* obj);
struct Entry {
    uint64_t key;
    void* val;
    uint64_t pad10[2];
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x1420465c0
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->val) {
            IMenu_SetCaptureThreadID(it.cur->val);
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SetCaptureThreadIDFunc

// @f4 0x142046650  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9d0c2f59 {
struct Entry {
    uint64_t key;
    uint64_t pad08[2];
    void (*cb)();
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry visitor.
// src: PC_PDB_2019 0x142046650
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        if (it.cur->cb) {
            it.cur->cb();
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9d0c2f59

// @f4 0x1420466e0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_CloseAllMenusFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}



// A hash table: menu names to menu entries.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MenuTable {
public:
    struct Entry {
        BSFixedString key;
        UIMenuEntry value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::CloseAllMenusFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_UIMenuEntry(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Closes each menu.  src: modding community (Buffout 4 PDB, name)
struct CloseAllMenusFunctor {
    // CloseAllMenusFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult CloseAllMenusFunctor_operator_call(BSFixedString& key, UIMenuEntry& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, UIMenuEntry& value) { return CloseAllMenusFunctor_operator_call(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void MenuTable::BSTScatterTableBase_ForEachImpl_UIMenuEntry<CloseAllMenusFunctor>(CloseAllMenusFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_CloseAllMenusFunctor

// @f4 0x142046780  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_UIMenuEntry_UI {
// src: PC_PDB_2019 0x142046780
namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        void Scaleform_RefCountImpl_AddRef(); // RefCountVImpl::AddRef
        void Scaleform_RefCountImpl_Release(); // RefCountVImpl::Release
    };
}

class BSFixedString
{
public:
    void* pData;
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
};

struct UIMenuEntry
{
    Scaleform::RefCountVImpl* pMenu;
    void* pCreate;
    unsigned __int64 uiFlags;
    UIMenuEntry& operator=(const UIMenuEntry& o)
    {
        if (o.pMenu)
            o.pMenu->Scaleform_RefCountImpl_AddRef();
        if (pMenu)
            pMenu->Scaleform_RefCountImpl_Release();
        pMenu = o.pMenu;
        pCreate = o.pCreate;
        uiFlags = o.uiFlags;
        return *this;
    }
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;

template <class K, class V, class S, class H, class A, int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N> >
{
public:
    typedef BSTScatterTableEntry<K, V, S> Entry;
    unsigned int pad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel;          // +0x10
    template <class T> bool GetAt(const Entry* apTable, unsigned int auiHashValue, const K& aKey, T& aValue) const;
};

template <class K, class V, class S, class H, class A, int N>
template <class T>
bool BSTScatterTableKernel<BSTScatterTableTraits<K, V, S, H, A, N> >::GetAt(const Entry* apTable, unsigned int auiHashValue, const K& aKey, T& aValue) const
{
    const Entry* pFound = 0;
    if (apTable)
    {
        const Entry* p = &apTable[auiHashValue & (uiCapacity - 1)];
        if (p && p->pNext)
        {
            do
            {
                if (p->key == aKey)
                {
                    pFound = p;
                    break;
                }
                p = p->pNext;
            } while (p && p != pSentinel);
        }
    }
    bool bFound = pFound != 0;
    if (bFound)
        aValue = pFound->value;
    return bFound;
}

typedef BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> >, 8> LocalTraits;
template bool BSTScatterTableKernel<LocalTraits>::GetAt<UIMenuEntry>(const BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage>*, unsigned int, const BSFixedString&, UIMenuEntry&) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_UIMenuEntry_UI

// @f4 0x142046830  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Scaleform {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Scaleform(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Scaleform

// @f4 0x142046890  bscore/bstarrayalg.h:310
namespace ns_IsInArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Scaleform_Ptr_IMenu {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Scaleform_Ptr_IMenu(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& arArray, BSTEventSinkMovementMessageUpdateRequestImmediate*& arValue, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Scaleform_Ptr_IMenu

// @f4 0x1420468f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_UIMenuEntry {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSFixedString_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void BSTScatterTableBase_KillTable_UIMenuEntry(Object* apArg1, void* aFunctor, unsigned char abFreeMemory)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m20 != zero)
                {
                    ((void (*)(void*, void*))aFunctor)(pTable, (uint8_t*)pTable + 8);
                    (&pTable->m20)[0] = zero;
                    if (pTable->m8 != nullptr)
                    {
                        Scaleform_RefCountImpl_Release(pTable->m8);
                    }
                    BSFixedString_dtor(pTable);
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x28);
            } while (count != 0);
        }
        if (abFreeMemory != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
            apArg1->m4 = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        apArg1->m4 = 0;
    }
    int value = apArg1->m4;
    apArg1->m8 = value;
    apArg1->mc = value;
}
}   // namespace ns_BSTScatterTableBase_KillTable_UIMenuEntry

// @f4 0x1420469e0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BlurEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BlurEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent;
Owner* BSTGlobalEvent_EventSource_BlurEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_BlurEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BlurEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BlurEvent)
        BSTSingletonSDMBase_pinstanceS_BlurEvent = BSTGlobalEvent_EventSource_BlurEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BlurEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BlurEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BlurEvent

// @f4 0x142046a30  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_UIAdvanceMenusFunctionCompleteEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent;
Owner* BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_UIAdvanceMenusFunctionCompleteEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent)
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_Notify(&BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x142046c10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_UIMenuEntry_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_UIMenuEntry(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_UIMenuEntry_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_UIMenuEntry(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_UIMenuEntry_BSTScatterTableKernel

// @f4 0x142046ca0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_ctor

// @f4 0x142046cc0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_MenuModeCounterChangedEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_MenuModeCounterChangedEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142046ce0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142046d00  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142046d20  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x142046d40  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_UIMessage {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* BSTArray_ctor_UIMessage(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x208);
    return self;
}
}   // namespace ns_BSTArray_ctor_UIMessage

// @f4 0x142046eb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_MenuModeChangeEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142046EB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142046EB0();
};

// Starts unlocked with empty lists.
LockedLists142046EB0::LockedLists142046EB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MenuModeChangeEvent_ctor

// @f4 0x142046f20  bscore/bstevent.h:126
namespace ns_BSTEventSource_MenuModeCounterChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142046F20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142046F20();
};

// Starts unlocked with empty lists.
LockedLists142046F20::LockedLists142046F20() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MenuModeCounterChangedEvent_ctor

// @f4 0x142046f90  bscore/bstevent.h:126
namespace ns_BSTEventSource_MenuOpenCloseEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists142046F90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142046F90();
};

// Starts unlocked with empty lists.
LockedLists142046F90::LockedLists142046F90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MenuOpenCloseEvent_ctor

// @f4 0x142047000  bscore/bstevent.h:126
namespace ns_BSTEventSource_TutorialEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_TutorialEvent_ctor

// @f4 0x1420470f0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_UIMenuEntry_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);

struct BSFixedString {
    void* pData;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" BSFixedString* BSTScatterTableDefaultKVStorage_BSFixedString_UIMenuEntry_ctor(BSFixedString* self, const void* aKey, BSFixedString* aValue)
{
    BSFixedString_ctor_2(self, aKey);
    void* p = aValue->pData;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    self->unk08 = reinterpret_cast<uint64_t>(aValue->pData);
    self->unk10 = aValue->unk08;
    self->unk18 = aValue->unk10;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_UIMenuEntry_ctor

// @f4 0x142047140  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_UIMenuEntry {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

struct RefCountedMenu;
void Scaleform_RefCountImpl_AddRef(RefCountedMenu* apObject);

struct MenuPtr
{
    MenuPtr(const MenuPtr& arRhs)
    {
        if (arRhs.pObject)
            Scaleform_RefCountImpl_AddRef(arRhs.pObject);
        pObject = arRhs.pObject;
    }
    RefCountedMenu* pObject;
};

struct UIMenuEntry
{
    MenuPtr spMenu;
    void* pCreateFunc;
    void* pData;
};


template <class K, class V, class S> class BSTScatterTableEntry
{
public:
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue);

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x142047140
template <class K, class V, class S> BSTScatterTableEntry<K, V, S>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
    : kKey(aKey), kValue(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(
    BSTScatterTableEntry*, const BSFixedString&, const UIMenuEntry&);
}   // namespace ns_BSTScatterTableEntry_ctor_UIMenuEntry

// @f4 0x142047240  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_UIMessage {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk_field_43;
    uint64_t unk_field_44;
    uint64_t unk_field_45;
    uint64_t unk_field_46;
    uint64_t unk_field_47;
    uint64_t unk_field_48;
    uint64_t unk_field_49;
    uint64_t unk_field_50;
    uint64_t unk_field_51;
    uint64_t unk_field_52;
    uint64_t unk_field_53;
    uint64_t unk_field_54;
    uint64_t unk_field_55;
    uint64_t unk_field_56;
    uint64_t unk_field_57;
    uint64_t unk_field_58;
    uint64_t unk_field_59;
    uint64_t unk_field_60;
    uint64_t unk_field_61;
    uint64_t unk_field_62;
    uint64_t unk_field_63;
    uint64_t unk_field_64;
    uint32_t unk_field_65;
};

TargetObject* BSTSmallArray_ctor_UIMessage(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x208);
    return self;
}
}   // namespace ns_BSTSmallArray_ctor_UIMessage

// @f4 0x142047270  Scaleform/src/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_IMenu_ctor_UI_2 {
struct Resource;

void Scaleform_RefCountImpl_AddRef(Resource* resource);

struct ResourcePtr
{
    Resource* resource;

    ResourcePtr* Scaleform_Ptr_IMenu_ctor_UI_2(const ResourcePtr& source);
};

ResourcePtr* ResourcePtr::Scaleform_Ptr_IMenu_ctor_UI_2(const ResourcePtr& src)
{
    if (src.resource)
    {
        Scaleform_RefCountImpl_AddRef(src.resource);
    }
    resource = src.resource;
    return this;
}
}   // namespace ns_Scaleform_Ptr_IMenu_ctor_UI_2

// @f4 0x1420472b0  Scaleform/src/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_IMenu_ctor_UI_3 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_IMenu_ctor_UI_3(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_IMenu_ctor_UI_3(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_IMenu_ctor_UI_3

// @f4 0x142047340  bsmenu/UI.h:115
namespace ns_MenuModeChangeEvent_ctor {
extern "C" {
    void BSFixedString_ctor_2(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* MenuModeChangeEvent_ctor(BSFixedString* self, void* arName, bool abEnteringMenuMode) {
    BSFixedString_ctor_2(self);
    self->unk_field_8 = abEnteringMenuMode;
    return self;
}
}   // namespace ns_MenuModeChangeEvent_ctor

// @f4 0x142047370  bsmenu/UI.h:81
namespace ns_MenuOpenCloseEvent_ctor {
extern "C" {
    void BSFixedString_ctor_2(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* MenuOpenCloseEvent_ctor(BSFixedString* self, void* arName, bool abOpening) {
    BSFixedString_ctor_2(self);
    self->unk_field_8 = abOpening;
    return self;
}
}   // namespace ns_MenuOpenCloseEvent_ctor

// @f4 0x1420473a0  bsmenu/UI.cpp:59
namespace ns_UIMenuEntry_ctor {
void Scaleform_RefCountImpl_AddRef(Counted* object);

struct UIMenuEntry
{
    Counted* spMenu;  // 0x00
    uint64_t pfCreate;            // 0x08
    uint64_t pfStaticUpdate;             // 0x10
};

UIMenuEntry* UIMenuEntry_ctor(UIMenuEntry* self, const UIMenuEntry& aMenuEntry)
{
    if (aMenuEntry.spMenu)
        Scaleform_RefCountImpl_AddRef(aMenuEntry.spMenu);
    self->spMenu = aMenuEntry.spMenu;
    self->pfCreate = aMenuEntry.pfCreate;
    self->pfStaticUpdate = aMenuEntry.pfStaticUpdate;
    return self;
}
}   // namespace ns_UIMenuEntry_ctor

// @f4 0x142047410
namespace ns_BSScrapArray_Scaleform_Ptr_IMenu_dtor {
struct Entry
{
    void* pointer;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void Scaleform_RefCountImpl_Release(void* value);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_Scaleform_Ptr_IMenu_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* value = entry->pointer;
                if (value != NULL)
                {
                    Scaleform_RefCountImpl_Release(value);
                }
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_Scaleform_Ptr_IMenu_dtor

// @f4 0x142047480  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMenuModeChangeEventPtrArray::BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1420474c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MenuModeCounterChangedEvent {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_MenuModeCounterChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::BSTArray_dtor_MenuModeCounterChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MenuModeCounterChangedEvent

// @f4 0x142047500  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMenuOpenCloseEventPtrArray::BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_dtor

// @f4 0x142047540  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTutorialEvent;  // BSTEventSink<TutorialEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<TutorialEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTutorialEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTutorialEventPtrArray::BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_dtor

// @f4 0x142047580  bscore/BSTArray.inl:155
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_dtor {
struct Entry
{
    void* pointer;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void Scaleform_RefCountImpl_Release(void* value);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                void* value = entry->pointer;
                if (value != NULL)
                {
                    Scaleform_RefCountImpl_Release(value);
                }
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_dtor

// @f4 0x1420475f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_dtor {
void Scaleform_RefCountImpl_Release(void* object) throw();

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct Elem
{
    void* object;
    ~Elem() throw()
    {
        if (object)
            Scaleform_RefCountImpl_Release(object);
    }
};

class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_dtor();
};

void LocalBSTArray::BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_dtor()
{
    if (data)
    {
        if (size)
        {
            Elem* e = (Elem*)data;
            for (uint64_t i = size; i != 0; --i, ++e)
                e->~Elem();
        }
        Deallocate();
        size = 0;
    }
    this->BSTArrayBase_dtor_::~BSTArrayBase_dtor_();
    this->BSTArrayHeapAllocator_dtor_::~BSTArrayHeapAllocator_dtor_();
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_dtor

// @f4 0x142047660  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_UIMessage {
// src: PC_PDB_2019 0x142047660
// BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512> >::~BSTArray() (BSMenu/UI.cpp): deletes the
// queued messages, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512> >;
}   // namespace ns_BSTArray_dtor_UIMessage

// @f4 0x1420477e0
namespace ns_BSTEventSource_MenuModeChangeEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MenuModeChangeEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MenuModeChangeEvent_dtor

// @f4 0x142047880
namespace ns_BSTEventSource_MenuModeCounterChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MenuModeCounterChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MenuModeCounterChangedEvent_dtor

// @f4 0x142047920
namespace ns_BSTEventSource_MenuOpenCloseEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MenuOpenCloseEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MenuOpenCloseEvent_dtor

// @f4 0x1420479c0
namespace ns_BSTEventSource_TutorialEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_TutorialEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_TutorialEvent_dtor

// @f4 0x142047ac0
uint64_t BSFixedString_dtor(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t BSTScatterTableDefaultKVStorage_BSFixedString_UIMenuEntry_dtor(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return BSFixedString_dtor(self);
    }
    Scaleform_RefCountImpl_Release(value1);
    return BSFixedString_dtor(self);
}

// @f4 0x142047af0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_UIMenuEntry {
void Scaleform_RefCountImpl_Release(void* object);
void BSFixedString_dtor(void* object);

struct Object
{
    uint8_t unknown000[0x08];
    void* unknown008;
    uint8_t unknown010[0x10];
    void* unknown020;
};

void BSTScatterTableEntry_dtor_UIMenuEntry(Object* object)
{
    object->unknown020 = 0;
    void* value = object->unknown008;
    if (value)
        Scaleform_RefCountImpl_Release(value);
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTScatterTableEntry_dtor_UIMenuEntry

// @f4 0x142047bf0  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_IMenu_operator_assign_UI {
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_IMenu_operator_assign_UI(ObjectSlot* slot, void* src)
{
    void* previous = slot->object;
    if (previous)
        Scaleform_RefCountImpl_Release(previous);
    slot->object = src;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_IMenu_operator_assign_UI

// @f4 0x142047c30  Scaleform/src/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_IMenu_operator_assign_UI_2(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}

// @f4 0x142047c70  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_IMenu_operator_assign_UI_3 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_IMenu_operator_assign_UI_3(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_IMenu_operator_assign_UI_3(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_IMenu_operator_assign_UI_3

// @f4 0x142047cc0  bsmenu/UI.cpp:61
namespace ns_UIMenuEntry_operator_assign {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Cls {
    void* ptr00;
    void* ptr08;
    void* ptr10;
};

extern "C" Cls* UIMenuEntry_operator_assign(Cls* self, Cls* aMenuEntry)
{
    if (aMenuEntry->ptr00 != nullptr) {
        Scaleform_RefCountImpl_AddRef(aMenuEntry->ptr00);
    }
    if (self->ptr00 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr00);
    }
    self->ptr00 = aMenuEntry->ptr00;
    self->ptr08 = aMenuEntry->ptr08;
    self->ptr10 = aMenuEntry->ptr10;
    return self;
}
}   // namespace ns_UIMenuEntry_operator_assign

// @f4 0x142047f80  bsmenu/UI.cpp:1274
namespace ns_CloseAllMenusFunctor_operator_call {
extern uint64_t BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern uint64_t IsInArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Scaleform_Ptr_IMenu(uint64_t, uint64_t);
extern uint64_t InterfaceStrings_QButtonBarMenu(void);
extern uint64_t InterfaceStrings_QClosingAllMenus(void);
extern uint64_t InterfaceStrings_QCursorMenu(void);
extern uint64_t InterfaceStrings_QDebugTextMenu(void);
extern uint64_t InterfaceStrings_QHUDMenu(void);
extern uint64_t InterfaceStrings_QPowerArmorHUDMenu(void);
extern uint64_t UIMessageQueue_HasMessage(uint64_t, uint64_t, uint64_t);
extern void BSUIMessageData_SendUIStringMessage(uint64_t, uint64_t, uint64_t);

uint64_t CloseAllMenusFunctor_operator_call(uint64_t *argument1,int64_t *arMenuName,uint64_t arEntry)
{
  char value1;
  int64_t *value2;
  uint64_t closingAllMenus;

  value2 = (int64_t *)InterfaceStrings_QHUDMenu();
  if ((((*arMenuName != *value2) && (value2 = (int64_t *)InterfaceStrings_QPowerArmorHUDMenu(), *arMenuName != *value2)) &&
      (value2 = (int64_t *)InterfaceStrings_QDebugTextMenu(), *arMenuName != *value2)) &&
     ((value2 = (int64_t *)InterfaceStrings_QCursorMenu(), *arMenuName != *value2 &&
      (value2 = (int64_t *)InterfaceStrings_QButtonBarMenu(), *arMenuName != *value2)))) {
    value1 = (char)(IsInArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Scaleform_Ptr_IMenu((uint64_t)(*argument1), (uint64_t)(arEntry)));
    if ((value1 == '\0') && (value1 = (char)(UIMessageQueue_HasMessage((uint64_t)(BSTSingletonSDMBase_pinstanceS_UIMessageQueue), (uint64_t)(arMenuName), (uint64_t)(1))), value1 == '\0')) {
      return BSContainer::Continue;
    }
    closingAllMenus = InterfaceStrings_QClosingAllMenus();
    BSUIMessageData_SendUIStringMessage((uint64_t)(arMenuName), (uint64_t)(3), (uint64_t)(closingAllMenus));
  }
  return BSContainer::Continue;
}
}   // namespace ns_CloseAllMenusFunctor_operator_call

// @f4 0x142048030  bsmenu/UI.cpp:676
extern "C" {
    void IMenu_SetCaptureThreadID(void* param_rcx);
}

int32_t SetCaptureThreadIDFunc_operator_call(void* param_rcx, void* param_rdx, void* param_r8) {
    void* ptr = *(void**)param_r8;

    if (ptr != nullptr) {
        IMenu_SetCaptureThreadID(ptr);
    }

    return 1;
}

// @f4 0x142048050
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_UIMenuEntry {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_UIMenuEntry(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_UIMenuEntry

// @f4 0x1420480c0
namespace ns_Scaleform_Ptr_IMenu_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* ptr;
};

extern "C" Cls* Scaleform_Ptr_IMenu_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    void* p = self->ptr;
    if (p != nullptr) {
        Scaleform_RefCountImpl_Release(p);
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_Scaleform_Ptr_IMenu_scalar_deleting_dtor

// @f4 0x142048120
namespace ns_std_unique_ptr_scalar_deleting_dtor_UIMessage {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* threadId);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object {
    void** vtable;
};

extern "C" void* std_unique_ptr_scalar_deleting_dtor_UIMessage(std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object* self, int flags)
{
    std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object* obj = *reinterpret_cast<std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_UIMessage

// @f4 0x142048190
namespace ns_UI_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void UI_dtor(void*, int);

void* UI_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    UI_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_UI_scalar_deleting_dtor

// @f4 0x1420481f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);

unsigned int BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_Add(Object* apThis, Arg1* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 8);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	unsigned __int64 v3 = aValue->u0;
	if (v3)
	{
	Scaleform_RefCountImpl_AddRef(v3);
	}
	v2->u0 = aValue->u0;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_Add

// @f4 0x142048270  bscore/BSTArray.inl:584
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_0
{
	unsigned __int64 u0;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);

unsigned int BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Add(Object* apThis, Arg1* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 8);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	unsigned __int64 v3 = aValue->u0;
	if (v3)
	{
	Scaleform_RefCountImpl_AddRef(v3);
	}
	v2->u0 = aValue->u0;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Add

// @f4 0x1420482f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_AddUninitialized {
struct Scaleform_PtrIMenu;  // Scaleform::Ptr<IMenu>
class ScrapHeap;

// BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>
struct Scaleform_PtrIMenuArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Scaleform_PtrIMenuArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Scaleform::Ptr<IMenu>) */);
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_AddUninitialized

// @f4 0x142048330  bscore/BSTArray.inl:731
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_AddUninitialized {
struct Scaleform_PtrIMenu;  // Scaleform::Ptr<IMenu>

// BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>
struct Scaleform_PtrIMenuArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Scaleform_PtrIMenuArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(Scaleform::Ptr<IMenu>) */);
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142048370  bscore/BSTScatterTable.h:1665
struct EntryAllocator;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_UIMenuEntry(EntryAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, static_cast<size_t>(count) * 40, 0, false);
}

// @f4 0x142048480  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMenuModeChangeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1420484b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MenuModeCounterChangedEvent {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMenuModeCounterChangedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MenuModeCounterChangedEvent

// @f4 0x1420484e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMenuOpenCloseEvent;  // BSTEventSink<MenuOpenCloseEvent>

// BSTArray<BSTEventSink<MenuOpenCloseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuOpenCloseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMenuOpenCloseEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MenuOpenCloseEvent_BSTArrayHeapAllocator_Clear

// @f4 0x142048510  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_Clear {
extern "C" void Scaleform_RefCountImpl_Release(void* obj);
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);

struct Container {
    uint64_t unk00;
    void** data;
    uint64_t unk10;
    uint32_t size;
    uint32_t pad1c;
};

extern "C" void BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_Clear(Container* self, uint8_t abFreeMemory)
{
    void** data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            void** p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = *p;
                if (obj != nullptr) {
                    Scaleform_RefCountImpl_Release(obj);
                }
                ++p;
            }
        }
        if (abFreeMemory != 0) {
            BSScrapArrayAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_Clear

// @f4 0x142048580  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Clear {
class ScaleformObject;
void Scaleform_RefCountImpl_Release(ScaleformObject* object);

// A counted Scaleform pointer.  src: modding community (Scaleform Ptr)
struct ObjectPtr {
    ~ObjectPtr() {
        if (object) {
            Scaleform_RefCountImpl_Release(object);
        }
    }

    ScaleformObject* object;
};

struct ObjectPtrArray {
    void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Clear(bool freeMemory);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Releases every pointer, optionally frees the block, and empties the array.
void ObjectPtrArray::BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    ObjectPtr* entry = static_cast<ObjectPtr*>(allocator.data);
    if (entry) {
        uint32_t count = base.size;
        if (count) {
            size_t remaining = count;
            do {
                entry->~ObjectPtr();
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory) {
            allocator.Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Clear

// @f4 0x1420485f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_UIMessage {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x1f8];
    uint32_t unk208;
};

extern "C" void BSTArray_Clear_UIMessage(Cls* self, uint8_t abFreeMemory)
{
    uint32_t eax = self->flags >> 0x1f;
    void** rbx = &self->data;
    void* rcx;
    if (eax != 0) {
        rcx = rbx;
    } else {
        rcx = *rbx;
    }
    if (rcx == nullptr) {
        return;
    }
    uint32_t count = self->unk208;
    if (eax == 0) {
        rbx = static_cast<void**>(*rbx);
    }
    if (count != 0) {
        uint64_t n = count;
        do {
            void* p = *rbx;
            if (p != nullptr) {
                delete reinterpret_cast<UIMessage*>(p);
            }
            ++rbx;
        } while (--n);
    }
    if (abFreeMemory != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    }
    self->unk208 = 0;
}
}   // namespace ns_BSTArray_Clear_UIMessage

// @f4 0x142048720  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_UIMenuEntry {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_UIMenuEntry(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_UIMenuEntry

// @f4 0x142048760  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_UIMenuEntry {
void Scaleform_RefCountImpl_Release(void* object);
void BSFixedString_dtor(void* object);

struct Object
{
    uint8_t unknown000[0x08];
    void* unknown008;
    uint8_t unknown010[0x10];
    void* unknown020;
};

void BSTScatterTableKernel_DestructEntry_UIMenuEntry(Object* apEntry)
{
    apEntry->unknown020 = 0;
    void* value = apEntry->unknown008;
    if (value)
        Scaleform_RefCountImpl_Release(value);
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_UIMenuEntry

// @f4 0x142048790  bscore/BSTArray.inl:1452
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_DestructItems {
void Scaleform_RefCountImpl_Release(void* object);

struct PointerList
{
    void* unk00;
    void** items;
};

void BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_DestructItems(PointerList* list, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** item = &list->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (*item != 0)
            Scaleform_RefCountImpl_Release(*item);
        ++item;
    }
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_DestructItems

// @f4 0x1420487e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_DestructItems {
void Scaleform_RefCountImpl_Release(void* object);

struct PointerArrayOwner
{
    void** items;
};

void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_DestructItems(PointerArrayOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** item = &owner->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (*item)
            Scaleform_RefCountImpl_Release(*item);
        ++item;
    }
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_DestructItems

// @f4 0x142048830  bscore/BSTArray.inl:1452
struct Element
{
    virtual void unknown000(int value);
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    Element* elements;
};

void BSTArray_DestructItems_UIMessage(ElementArray* object, uint32_t index, uint32_t count)
{
    Element** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (Element**)object->elements;
    Element** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        Element* element = *current;
        if (element != NULL)
            element->unknown000(1);
        ++current;
    }
}

// @f4 0x142048920  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_UIMenuEntry {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_UIMenuEntry_UI(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_UIMenuEntry_UI(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_UIMenuEntry(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_UIMenuEntry

// @f4 0x142048980  bscore/BSTScatterTable.h:301
// A bucket of the chained hash table. Buckets are stored contiguously with a
// 40-byte stride; the key lives at offset 0 and the chain link at offset 0x20.
struct LookupNode
{
    uint64_t key;        // +0x00
    uint64_t unk08;      // +0x08
    uint64_t unk10;      // +0x10
    uint64_t unk18;      // +0x18
    LookupNode* next;    // +0x20
};

// Header of the hash table: the bucket count and the end sentinel.
struct LookupTable
{
    uint32_t unk00;          // +0x00
    uint32_t bucketCount;    // +0x04
    uint32_t unk08;          // +0x08
    uint32_t unk0c;          // +0x0c
    LookupNode* end;         // +0x10
};

// Looks up keyPtr in the table, returning the matching bucket or null.
LookupNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_UIMenuEntry_UI_2(LookupTable* table, LookupNode* buckets, uint32_t hash, uint64_t* keyPtr)
{
    LookupNode* found = nullptr;
    if (buckets)
    {
        uint32_t index = (table->bucketCount - 1) & hash;
        LookupNode* node = &buckets[index];
        if (node && node->next != found)
        {
            uint64_t key = *keyPtr;
            do
            {
                if (node->key == key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    return found;
}

// @f4 0x1420489e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_UIMenuEntry {
// BSTScatterTableBase_GetAtImpl_UIMenuEntry: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_UIMenuEntry_UI(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_UIMenuEntry(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_UIMenuEntry(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_UIMenuEntry_UI(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_UIMenuEntry

// @f4 0x142048a60  bsmenu/UI.h:248
void* UI_GetMenuOpen_BSTArrayIterator(void* a, void* b, void* scratch);

// Calls UI_GetMenuOpen_BSTArrayIterator with a scratch value in the third argument's slot.
void* UI_GetMenuOpen_IMenu(void* a, void* b)
{
    char scratch;
    return UI_GetMenuOpen_BSTArrayIterator(a, b, &scratch);
}

// @f4 0x142048a80  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_UIMenuEntry {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_UIMenuEntry(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_UIMenuEntry(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_UIMenuEntry

// @f4 0x142048b10  bscore/bsthashmap.h:394
namespace ns_BSTHashMapBase_GetValue_UIMenuEntry {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Src {
    uint8_t unk00[8];
    void* p08;
    uint64_t v10;
    uint64_t v18;
};

class IMenu;
struct UIMenuEntry {
    void* spMenu;
    uint64_t pfCreate;
    uint64_t pfStaticUpdate;
};

extern "C" void BSTHashMapBase_GetValue_UIMenuEntry(void* a, Src** aWhere, UIMenuEntry* aValue)
{
    Src* s = *aWhere;
    if (s != nullptr) {
        if (s->p08 != nullptr) {
            Scaleform_RefCountImpl_AddRef(s->p08);
        }
        if (aValue->spMenu != nullptr) {
            Scaleform_RefCountImpl_Release(aValue->spMenu);
        }
        aValue->spMenu = s->p08;
        aValue->pfCreate = s->v10;
        aValue->pfStaticUpdate = s->v18;
    }
}
}   // namespace ns_BSTHashMapBase_GetValue_UIMenuEntry

// @f4 0x142048b70  bscore/BSTScatterTable.h:1369
namespace ns_BSTScatterTableBase_GetValueImpl_UIMenuEntry {
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Src {
    uint8_t unk00[8];
    void* p08;
    uint64_t v10;
    uint64_t v18;
};

class IMenu;
struct UIMenuEntry {
    void* spMenu;
    uint64_t pfCreate;
    uint64_t pfStaticUpdate;
};

extern "C" void BSTScatterTableBase_GetValueImpl_UIMenuEntry(void* a, Src** aWhere, UIMenuEntry* aValue)
{
    Src* s = *aWhere;
    if (s != nullptr) {
        if (s->p08 != nullptr) {
            Scaleform_RefCountImpl_AddRef(s->p08);
        }
        if (aValue->spMenu != nullptr) {
            Scaleform_RefCountImpl_Release(aValue->spMenu);
        }
        aValue->spMenu = s->p08;
        aValue->pfCreate = s->v10;
        aValue->pfStaticUpdate = s->v18;
    }
}
}   // namespace ns_BSTScatterTableBase_GetValueImpl_UIMenuEntry

// @f4 0x142048c20  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_UIMessageQueue_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
void* UIMessageQueue_ctor(void*);

void BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue == 0)
    {
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue = UIMessageQueue_ctor(BSTSingletonSDMOpStaticBuffer_UIMessageQueue_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_UIMessageQueue_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x142048c50  bscore/bstsingleton.h:101
extern unsigned char BSTSingletonSDMOpStaticBuffer_UIMessageQueue_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
void* UIMessageQueue_ctor(void*);

void BSTSingletonSDMBase_InitSDM_UIMessageQueue()
{
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue == 0)
    {
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue = UIMessageQueue_ctor(BSTSingletonSDMOpStaticBuffer_UIMessageQueue_QBuffer_cBuffer);
    }
}

// @f4 0x142048c80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_InitialReserve

// @f4 0x142048ce0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Insert {
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

void Scaleform_RefCountImpl_AddRef(IMenu* p);

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        Ptr(const Ptr& other) throw()
        {
            if (other.pObject)
                Scaleform_RefCountImpl_AddRef(other.pObject);
            pObject = other.pObject;
        }
        T* pObject;
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    bool Insert(unsigned int aiIndex, const T& aValue);

    BSTArrayBase base;                    // 0x10
};

// src: PC_PDB_2019 0x142048ce0
template <>
bool BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::Insert(unsigned int aiIndex, const Scaleform::Ptr<IMenu>& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool inserted = BSTArrayBase_InsertUninitialized(&base, functor, this->data, this->capacity, aiIndex, sizeof(Scaleform::Ptr<IMenu>));
    if (inserted)
        new (static_cast<Scaleform::Ptr<IMenu>*>(this->data) + aiIndex) Scaleform::Ptr<IMenu>(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Insert

// @f4 0x142048d70  bscore/BSTArray.inl:1024
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x142048db0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_MoveItems {
struct Scaleform_PtrIMenu;  // Scaleform::Ptr<IMenu>

// BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>
struct Scaleform_PtrIMenuArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Scaleform_PtrIMenuArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(Scaleform::Ptr<IMenu>) */);
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_MoveItems

// @f4 0x142048de0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_UIMenuEntry {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_UIMenuEntry()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_UIMenuEntry

// @f4 0x142048df0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BlurEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BlurEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BlurEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BlurEvent_Notify

// @f4 0x1420490f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_Notify

// @f4 0x1420493f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_MenuModeChangeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MenuModeChangeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MenuModeChangeEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MenuModeChangeEvent_Notify

// @f4 0x1420496f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_MenuModeCounterChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MenuModeCounterChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MenuModeCounterChangedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MenuModeCounterChangedEvent_Notify

// @f4 0x1420499f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_MenuOpenCloseEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MenuOpenCloseEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MenuOpenCloseEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MenuOpenCloseEvent_Notify

// @f4 0x142049dd0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_UIMenuEntry {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_UIMenuEntry
{
    unsigned __int64 key;
    void* value[3];
    Entry_BSTScatterTableBase_Rehash_UIMenuEntry* next;
};

struct Table_BSTScatterTableBase_Rehash_UIMenuEntry
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_UIMenuEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_UIMenuEntry* table, Entry_BSTScatterTableBase_Rehash_UIMenuEntry* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_UIMenuEntry* source);

void BSTScatterTableBase_Rehash_UIMenuEntry(Table_BSTScatterTableBase_Rehash_UIMenuEntry* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_UIMenuEntry* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_UIMenuEntry* entries = (Entry_BSTScatterTableBase_Rehash_UIMenuEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_UIMenuEntry), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_UIMenuEntry* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_UIMenuEntry

// @f4 0x142049ee0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Remove {
extern "C" void Scaleform_RefCountImpl_Release(void* self);

struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

extern "C" void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Remove(Cls* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t n = self->size;
    if (aiHowMany == n) {
        void** p = self->data;
        if (p != nullptr) {
            if (n != 0) {
                uint64_t i = n;
                do {
                    void* e = *p;
                    if (e != nullptr) {
                        Scaleform_RefCountImpl_Release(e);
                    }
                    ++p;
                    --i;
                } while (i != 0);
            }
            self->size = 0;
        }
        return;
    }

    void** p = self->data + aiIndex;
    if (aiHowMany != 0) {
        uint64_t i = aiHowMany;
        do {
            void* e = *p;
            if (e != nullptr) {
                Scaleform_RefCountImpl_Release(e);
            }
            ++p;
            --i;
        } while (i != 0);
    }

    uint32_t tail = self->size - aiIndex - aiHowMany;
    uint32_t dest = aiIndex + aiHowMany;
    reinterpret_cast<BSTArrayBase*>(&self->size)->MoveItems(self->data, aiIndex, dest, tail, 8);
    self->size -= aiHowMany;
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_Remove

// @f4 0x142049fb0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveAt {

// A counted reference to an object.  src: PC_PDB_2019 (class name)
namespace Scaleform {
template <class T>
class Ptr
{
public:
    T* object;
};
}

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x142049fb0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<Scaleform::Ptr<IMenu> > BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<Scaleform::Ptr<IMenu> >);
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14204a020  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_RemoveAt {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)


class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(BSFixedString* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    BSFixedString* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_BSFixedString_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere);

    BSFixedString* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_BSFixedString_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_BSFixedString_BSTArrayHeapAllocator_Remove(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14204a090  bscore/BSTArray.inl:1121
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_uint(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_uint(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x14204a100  bscore/BSTArray.inl:1146
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_uint {
struct PtrArray
{
    void** data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

void Scaleform_RefCountImpl_Release(void* object);

void BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_uint(PtrArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t tail = array->size - aiIndex - aiHowMany;
    uint32_t moved = tail < aiHowMany ? tail : aiHowMany;
    void** item = array->data + aiIndex;
    for (uint32_t i = 0; i < aiHowMany; ++i)
    {
        void* object = *item;
        if (object != 0)
            Scaleform_RefCountImpl_Release(object);
        ++item;
    }
    uint32_t source = array->size - moved;
    ((BSTArrayBase*)&array->size)->MoveItems(array->data, aiIndex, source, moved, sizeof(void*));
    array->size -= aiHowMany;
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x14204a1b0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_RemoveFast {
class BSFixedString {
public:
    ~BSFixedString();
    uint64_t data;
};

struct Arr {
    BSFixedString* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_BSFixedString_BSTArrayHeapAllocator_RemoveFast(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t moveCount = aiHowMany;
    uint32_t tail = arr->base.size - aiIndex - aiHowMany;
    if (tail < moveCount) {
        moveCount = tail;
    }
    BSFixedString* it = arr->data + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            it->~BSFixedString();
            ++it;
            --i;
        } while (i);
    }
    uint32_t src = arr->base.size - moveCount;
    arr->base.MoveItems(arr->data, aiIndex, src, moveCount, sizeof(BSFixedString));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14204a270  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_UIMenuEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_UIMenuEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_BSTScatterTableHeapAllocator

// @f4 0x14204a3c0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_UIMenuEntry(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_UIMenuEntry_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_UIMenuEntry(map);
}

// @f4 0x14204a470  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_UIMenuEntry_SetValue {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls {
    uint64_t unk00;
    void* ptr08;
    uint64_t unk10;
    uint64_t unk18;
};

class IMenu;
struct UIMenuEntry {
    IMenu* spMenu;
    uint64_t pfCreate;
    uint64_t pfStaticUpdate;
};

extern "C" void BSTScatterTableDefaultKVStorage_BSFixedString_UIMenuEntry_SetValue(Cls* self, UIMenuEntry* aValue)
{
    void* p = aValue->spMenu;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = aValue->spMenu;
    self->unk10 = aValue->pfCreate;
    self->unk18 = aValue->pfStaticUpdate;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_UIMenuEntry_SetValue

// @f4 0x14204a4c0  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_UIMenuEntry {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls {
    uint64_t unk00;
    void* ptr08;
    uint64_t unk10;
    uint64_t unk18;
};

class IMenu;
struct UIMenuEntry {
    IMenu* spMenu;
    uint64_t pfCreate;
    uint64_t pfStaticUpdate;
};

extern "C" void BSTScatterTableEntry_SetValue_UIMenuEntry(Cls* self, UIMenuEntry* aValue)
{
    void* p = aValue->spMenu;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = aValue->spMenu;
    self->unk10 = aValue->pfCreate;
    self->unk18 = aValue->pfStaticUpdate;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_UIMenuEntry

// @f4 0x142b14e90  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142b14ee0  bsmenu/UI.cpp:45
extern int GFxStateChangeLock_uiLockCount;

void init_GFxStateChangeLock()
{
    GFxStateChangeLock_uiLockCount = 0;
}

// @f4 0x142b14f40  bsmenu/UI.cpp:44
namespace ns_init_MenuMapRWLock {
extern unsigned char MenuMapRWLock[];
void BSReadWriteLock_ctor(void*);

void init_MenuMapRWLock()
{
    BSReadWriteLock_ctor(MenuMapRWLock);
}
}   // namespace ns_init_MenuMapRWLock

// @f4 0x142b14f50  bsmenu/UI.cpp:43
extern unsigned char MenuStackRWLock[];
void BSReadWriteLock_ctor(void*);

void init_MenuStackRWLock()
{
    BSReadWriteLock_ctor(MenuStackRWLock);
}
