// Functions of game/interface/menus/GameMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "shared/AllocatorStub.h"
#include "shared/ItemList.h"
#include "types/IMenu.h"
#include "types/ButtonHintBar.h"
#include "enums/HUDColorTypes.h"

// @f4 0x140b325a0  game/interface/menus/GameMenuBase.cpp:28
namespace ns_GameMenuBase_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t GameMenuBase_vftable_SWFToCodeFunctionHandler[];
extern uint8_t GameMenuBase_vftable_BSInputEventUser[];
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);
extern void BSTAlignedHeapArrayAllocatorBase_dtor(uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern void IMenu_dtor(uint64_t);

void GameMenuBase_dtor(uint64_t *self)
{
  uint64_t *value1;

  *self = reinterpret_cast<uint64_t>(GameMenuBase_vftable_SWFToCodeFunctionHandler);
  self[2] = reinterpret_cast<uint64_t>(GameMenuBase_vftable_BSInputEventUser);
  if (*(char *)(self + 0x1b) != '\0') {
    BSFixedString_dtor((uint64_t)(self + 0x1a));
    *(uint8_t *)(self + 0x1b) = 0;
  }
  if (self[0x16] != 0) {
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(self + 0x16));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(self + 0x16));
  if (self[0x13] != 0) {
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(self + 0x13));
    *(uint32_t *)(self + 0x15) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x15));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(self + 0x13));
  value1 = (uint64_t *)self[0x12];
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  value1 = (uint64_t *)self[0x11];
  if (value1 != (uint64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(1));
  }
  if (self[0xe] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0xe));
    *(uint32_t *)(self + 0x10) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x10));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0xe));
  IMenu_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_GameMenuBase_dtor

// @f4 0x140b326d0  game/interface/menus/GameMenuBase.cpp:175
namespace ns_GameMenuBase_SetUpButtonBar {
// addr: 0x140b326d0
// src: reasoned from disassembly; PC_PDB_2019 0x140b326d0 (GameMenuBase::SetUpButtonBar)

class BSGFxShaderFXTarget;
class ButtonHintBar;

// BSGFxObject::make_unique_ptr<ButtonHintBar, BSGFxShaderFXTarget, char const*>
void BSGFxObject_make_unique_ptr_ButtonHintBar_BSGFxShaderFXTarget_char(ButtonHintBar*& arResult, BSGFxShaderFXTarget& arParent, const char*& arPath);
// BSGFxShaderFXTarget::CreateAndSetFiltersToHUD
void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(ButtonHintBar* apTarget, int aeColorType, float afScale);
// ButtonHintBar::SetIsTopButtonBar
void ButtonHintBar_SetIsTopButtonBar(ButtonHintBar* apBar, bool abTop);

extern float real_3f800000;

struct ShaderFXArray {
    BSGFxShaderFXTarget** data;
    uint32_t capacity;
    uint32_t pad0C;
    BSTArrayBase base;
};

struct GameMenuBase {
    char pad00[0x58];
    uint32_t uiMenuFlags;
    char pad5C[0x14];
    ShaderFXArray ShaderFXObjectsA;
    BSGFxShaderFXTarget* pFilterHolder;
    ButtonHintBar* pButtonHintBar_mc;
    void SetUpButtonBar(BSGFxShaderFXTarget& arParentObject, const char* apButtonBarPath, int aeColorType);
};

// IMenu::IsMenuDisplayEnabled
bool IMenu_IsMenuDisplayEnabled(const GameMenuBase* apMenu);

void GameMenuBase::SetUpButtonBar(BSGFxShaderFXTarget& arParentObject, const char* apButtonBarPath, int aeColorType)
{
    uiMenuFlags |= 0x40000;
    BSGFxObject_make_unique_ptr_ButtonHintBar_BSGFxShaderFXTarget_char(pButtonHintBar_mc, arParentObject, apButtonBarPath);
    if (aeColorType != NO_COLOR_MULTIPLIER) {
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(pButtonHintBar_mc, aeColorType, real_3f800000);
    }
    BSGFxShaderFXTarget* target = reinterpret_cast<BSGFxShaderFXTarget*>(pButtonHintBar_mc);
    ShaderFXArray* arr = &ShaderFXObjectsA;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, arr->capacity, 8);
    if (index != 0xffffffff) {
        BSGFxShaderFXTarget** slot = &arr->data[index];
        if (slot != NULL) {
            *slot = target;
        }
    }
    if (pButtonHintBar_mc != NULL) {
        ButtonHintBar_SetIsTopButtonBar(pButtonHintBar_mc, (uiMenuFlags & 0x80000) > 0 && (uiMenuFlags & 0x40) > 0 && IMenu_IsMenuDisplayEnabled(this));
    }
}
}   // namespace ns_GameMenuBase_SetUpButtonBar

// @f4 0x140b327c0  game/interface/menus/GameMenuBase.cpp:187
namespace ns_GameMenuBase_SetMenuHUDMode {
extern "C" void BSFixedString_operator_assign(void* self, void* other);
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" void SendHUDMessage_PushHudMode(void* self);

struct GameMenuBase {
    uint8_t unk00[0x58];
    uint8_t flags58;
    uint8_t unk59[0x77];
    uint8_t unkD0[8];
    uint8_t MenuHUDMode_hasValue;
};

extern "C" void GameMenuBase_SetMenuHUDMode(GameMenuBase* self, void* arHUDModeType)
{
    uint8_t* sub = self->unkD0;
    if (sub[8] != 0) {
        if (sub != arHUDModeType) {
            BSFixedString_operator_assign(sub, arHUDModeType);
        }
    } else {
        BSFixedString_ctor_2(sub);
        sub[8] = 1;
    }
    if ((self->flags58 & 0x40) <= 0) {
        return;
    }
    SendHUDMessage_PushHudMode(sub);
}
}   // namespace ns_GameMenuBase_SetMenuHUDMode

// @f4 0x140b32820  game/interface/menus/GameMenuBase.cpp:197
uint64_t BSFixedString_dtor(uint64_t);
uint64_t SendHUDMessage_PopHudMode(uint64_t);

void GameMenuBase_ClearMenuHUDMode(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0xd8);
    if (!(value61 == 0)) {
        const uint8_t value181 = *reinterpret_cast<const uint8_t*>(self + 0x58);
        if (!((value181 & 0x40) <= 0)) {
            SendHUDMessage_PopHudMode((self + 0xd0));
        }
    }
    const uint8_t value361 = *reinterpret_cast<const uint8_t*>(self + 0xd8);
    if (!(value361 == 0)) {
        BSFixedString_dtor(self + 0xd0);
        *reinterpret_cast<uint8_t*>(self + 0xd8) = 0;
    }
}

// @f4 0x140b32900  game/interface/menus/GameMenuBase.cpp:33
// A lock taken and released through the two routines.
struct ItemLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for the length of a scope.
struct ItemLockGuard {
    ItemLockGuard(ItemLock& target) throw() : lock(&target) { lock->BSReadWriteLock_LockForRead(); }
    ~ItemLockGuard() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    ItemLock* lock;
};

struct ItemFilter;

struct Container {
    void Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(ItemList* items, ItemFilter* filter) throw();
};

struct ContainerSource {
    Container* Interface3D_Renderer_GetByName() throw();
};

// The barter menu.  src: RTTI (the class owning this virtual function)
class BarterMenu {
public:
    void GameMenuBase_TransferCachedShaderFXQuadsForRenderer();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie_pObject;
    ContainerSource source;
    uint8_t unk49;
    uint16_t unk4A;
    uint32_t unk4C;
    uint64_t MenuName_pData;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t items;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t filter;
    uint64_t unkB8;
    uint64_t unkC0;
    ItemLock itemLock;
};

// Refreshes the menu's item list from its container, when there is one, while holding the item lock.
void BarterMenu::GameMenuBase_TransferCachedShaderFXQuadsForRenderer()
{
    Container* container = source.Interface3D_Renderer_GetByName();
    if (container) {
        ItemLockGuard guard(itemLock);
        container->Interface3D_Renderer_TransferCachedShaderFXQuadsForRenderer(reinterpret_cast<ItemList*>(&items), reinterpret_cast<ItemFilter*>(&filter));
    }
}

// @f4 0x140b32970  game/interface/menus/GameMenuBase.cpp:154
namespace ns_GameMenuBase_SetViewportRect {
class Movie;
template <class T> struct NiRect;

namespace Interface3D {
class Renderer;
}

Interface3D::Renderer* Interface3D_Renderer_GetByName(const BSFixedString* name);
void Interface3D_Renderer_SetViewport(Interface3D::Renderer* renderer, Movie* movie, const NiRect<float>& rect);

// The base of the game's menus: its movie at 0x40, its custom renderer's name at 0x48, flags at 0x58 (0x8000: custom rendering).  src: modding community (CommonLibF4 IMenu)
class GameMenuBase {
public:
    void SetViewportRect(const NiRect<float>& rect);

    char unk00[0x40];
    Movie* uiMovie;
    BSFixedString customRendererName;
    char unk50[0x8];
    uint32_t menuFlags;
};

// Passes the menu's viewport to its custom 3D renderer, for menus that render through one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::SetViewportRect(const NiRect<float>& arViewportRect)
{
    if (uiMovie && (menuFlags & 0x8000) > 0) {
        Interface3D::Renderer* renderer = Interface3D_Renderer_GetByName(&customRendererName);
        if (renderer) {
            Interface3D_Renderer_SetViewport(renderer, uiMovie, arViewportRect);
        }
    }
}
}   // namespace ns_GameMenuBase_SetViewportRect

// @f4 0x140b329c0  game/interface/menus/GameMenuBase.cpp:164
namespace ns_GameMenuBase_AppendShaderFXInfos {
// src: PC_PDB_2019 0x140b329c0
// Game/Interface/Menus/GameMenuBase.cpp
//
// Walks the menu's shader FX objects and appends each one's colour and
// background FX info to the two given arrays.

struct UIShaderFXInfo;

template <uint32_t N>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator
    {
    public:
        void* data;         // 0x00
        uint32_t capacity;  // 0x08
    };
};

class BSGFxShaderFXTarget;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T* begin() const { return empty() ? 0 : (T*)data; }
    T* end() const { return empty() ? 0 : (T*)data + size; }
};

typedef BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> ShaderFXInfoArray;

class BSGFxShaderFXTarget
{
public:
    virtual void Unk00();  // 0x00
    virtual void AppendShaderFXInfos(ShaderFXInfoArray* apColorFXInfos, ShaderFXInfoArray* apBackgroundFXInfos);  // 0x08
};


class GameMenuBase : public IMenu
{
public:
    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;  // 0x70

private:
    virtual void AppendShaderFXInfos(ShaderFXInfoArray& arColorFXInfosA, ShaderFXInfoArray& arBackgroundFXInfosA) const;
};

void GameMenuBase::AppendShaderFXInfos(ShaderFXInfoArray& arColorFXInfosA, ShaderFXInfoArray& arBackgroundFXInfosA) const
{
    if (ShaderFXObjectsA.size > 0)
    {
        BSGFxShaderFXTarget** pBegin = ShaderFXObjectsA.begin();
        BSGFxShaderFXTarget** pEnd = ShaderFXObjectsA.end();
        for (; pBegin != pEnd; ++pBegin)
            (*pBegin)->AppendShaderFXInfos(&arColorFXInfosA, &arBackgroundFXInfosA);
    }
}
}   // namespace ns_GameMenuBase_AppendShaderFXInfos

// @f4 0x140b32a50  game/interface/menus/GameMenuBase.cpp:206
namespace ns_GameMenuBase_SetIsTopButtonBar {
extern "C" void IMenu_UpdateFlag(void* self, uint32_t flags, uint8_t arg);
extern "C" bool IMenu_IsMenuDisplayEnabled(void* self);
extern "C" void ButtonHintBar_SetIsTopButtonBar(void* self, bool flag);

class ButtonHintBar;
struct GameMenuBase {
    uint8_t unk00[0x58];
    uint32_t uiMenuFlags;
    uint8_t unk5c[0x34];
    ButtonHintBar* pButtonHintBar_mc;
};

extern "C" void GameMenuBase_SetIsTopButtonBar(GameMenuBase* self, bool abIsTopButtonBar)
{
    IMenu_UpdateFlag(self, 0x80000U, abIsTopButtonBar);
    if (self->pButtonHintBar_mc == nullptr) {
        return;
    }
    uint32_t eax = self->uiMenuFlags;
    if ((eax & 0x80000U) > 0 && (eax & 0x40U) > 0 && IMenu_IsMenuDisplayEnabled(self)) {
        ButtonHintBar_SetIsTopButtonBar(self->pButtonHintBar_mc, true);
        return;
    }
    ButtonHintBar_SetIsTopButtonBar(self->pButtonHintBar_mc, false);
}
}   // namespace ns_GameMenuBase_SetIsTopButtonBar

// @f4 0x140b32ac0  game/interface/menus/GameMenuBase.cpp:238
namespace ns_GameMenuBase_OnMenuDisplayStateChanged {
class ButtonHintBar;
class GameMenuBase;

bool IMenu_IsMenuDisplayEnabled(GameMenuBase* menu);
void ButtonHintBar_SetIsTopButtonBar(ButtonHintBar* bar, bool visible);

// The base of the game's menus: flags at 0x58, its button hint bar at 0x90.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnMenuDisplayStateChanged();

    char unk00[0x58];
    uint32_t menuFlags;
    char unk5C[0x34];
    ButtonHintBar* buttonHintBar;
};

// Shows the button hint bar while the menu is shown with button hints, and hides it otherwise.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnMenuDisplayStateChanged()
{
    if (buttonHintBar) {
        ButtonHintBar_SetIsTopButtonBar(buttonHintBar, (menuFlags & 0x80000) > 0 && (menuFlags & 0x40) > 0 && IMenu_IsMenuDisplayEnabled(this));
    }
}
}   // namespace ns_GameMenuBase_OnMenuDisplayStateChanged

// @f4 0x140b32b20  game/interface/menus/GameMenuBase.cpp:212
struct GameMenuBase {
    uint8_t unknown000[0x58];
    uint32_t uiMenuFlags;
    uint8_t unknown05c[0x34];
    ButtonHintBar* pButtonHintBar_mc;
    void UpdateButtonBarVisibility();
};

uint8_t IMenu_IsMenuDisplayEnabled();
void ButtonHintBar_SetIsTopButtonBar(void* target, uint8_t value);

void GameMenuBase::UpdateButtonBarVisibility()
{
    if (pButtonHintBar_mc == NULL)
        return;

    uint32_t flags = uiMenuFlags;
    if ((flags & 0x80000) > 0 && (flags & 0x40) > 0 && IMenu_IsMenuDisplayEnabled())
        ButtonHintBar_SetIsTopButtonBar(pButtonHintBar_mc, 1);
    else
        ButtonHintBar_SetIsTopButtonBar(pButtonHintBar_mc, 0);
}

// @f4 0x140b32b80  game/interface/menus/GameMenuBase.cpp:220
namespace ns_GameMenuBase_OnAddedToMenuStack {
class GameMenuBase;

void IMenu_OnAddedToMenuStack(GameMenuBase* menu);
void SendHUDMessage_PushHudMode(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnAddedToMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then switches the HUD to the menu's HUD mode if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnAddedToMenuStack()
{
    IMenu_OnAddedToMenuStack(this);
    if (menuHUDMode.hasValue) {
        SendHUDMessage_PushHudMode(&menuHUDMode.value);
    }
}
}   // namespace ns_GameMenuBase_OnAddedToMenuStack

// @f4 0x140b32bc0  game/interface/menus/GameMenuBase.cpp:229
namespace ns_GameMenuBase_OnRemovedFromMenuStack {
class GameMenuBase;

void IMenu_OnRemovedFromMenuStack(GameMenuBase* menu);
void SendHUDMessage_PopHudMode(BSFixedString* hudMode);

// An optional value: the value, then whether it is set.  src: modding community (F4SE BSTOptional)
template <class T>
struct BSTOptional {
    T value;
    bool hasValue;
};

// The base of the game's menus: the HUD mode it asks for at 0xd0.  src: modding community (F4SE GameMenuBase)
class GameMenuBase {
public:
    void OnRemovedFromMenuStack();

    char unk00[0xd0];
    BSTOptional<BSFixedString> menuHUDMode;
};

// Runs the menu's own handling, then takes the menu's HUD mode off the HUD if it has one.  src: modding community (F4SE 0.6.23)
void GameMenuBase::OnRemovedFromMenuStack()
{
    IMenu_OnRemovedFromMenuStack(this);
    if (menuHUDMode.hasValue) {
        SendHUDMessage_PopHudMode(&menuHUDMode.value);
    }
}
}   // namespace ns_GameMenuBase_OnRemovedFromMenuStack

// @f4 0x140b32cd0  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x140b32d60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_dtor {
struct BSGFxShaderFXTarget;  // BSGFxShaderFXTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>
struct BSGFxShaderFXTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSGFxShaderFXTargetPtrArray::BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_dtor

// @f4 0x140b32db0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_HUDModeType_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_HUDModeType_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTOptional_HUDModeType_dtor

// @f4 0x140b32df0  VC/Memory:1381
struct Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    Base* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* rhs) {
    if (this != rhs) {
        Base* np = rhs->p;
        rhs->p = 0;
        Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}

// @f4 0x140b32e40  game/interface/hud/HUDModes.h:34
void BSFixedString_operator_assign(void*, void*);

void* HUDModeType_operator_assign(void* apArg1, void* apArg2)
{
    if (apArg1 != apArg2)
    {
        BSFixedString_operator_assign(apArg1, apArg2);
    }
    return apArg1;
}

// @f4 0x140b32ec8
namespace ns_GameMenuBase_vector_deleting_dtor {
struct GameMenuBasePrimary {
    virtual ~GameMenuBasePrimary();
    char pad[0x8];
};

struct GameMenuBaseSecondary {
    virtual ~GameMenuBaseSecondary();
};

class GameMenuBase : public GameMenuBasePrimary, public GameMenuBaseSecondary {
protected:
    // src: RTTI 0x140b32ec8
    virtual ~GameMenuBase();
public:
    static void Instantiate() { GameMenuBase* p = new GameMenuBase(); (void)p; }
};

template <class T> void InstantiateVtable() { T* p = new T(); (void)p; }
template void InstantiateVtable<GameMenuBase>();
}   // namespace ns_GameMenuBase_vector_deleting_dtor

// @f4 0x140b32ee0
namespace ns_GameMenuBase_scalar_deleting_dtor {
extern "C" void GameMenuBase_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct GameMenuBase
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *GameMenuBase_scalar_deleting_dtor(unsigned int flag);
};

void *GameMenuBase::GameMenuBase_scalar_deleting_dtor(unsigned int flag)
{
    GameMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_GameMenuBase_scalar_deleting_dtor

// @f4 0x140b32f20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Clear {
struct BSGFxShaderFXTarget;  // BSGFxShaderFXTarget

// BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator>
struct BSGFxShaderFXTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGFxShaderFXTargetPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Clear

// @f4 0x140b32f50  bscore/BSTOptional.h:187
namespace ns_BSTOptional_HUDModeType_ClearValue {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_HUDModeType_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTOptional_HUDModeType_ClearValue

// @f4 0x140b32f70  bscore/BSTOptional.h:348
extern "C" {
    void BSFixedString_ctor_2(void* param);
}

void BSTOptional_HUDModeType_Create(void* param) {
    if (param != nullptr) {
        BSFixedString_ctor_2(param);
    }
    ((uint8_t*)param)[8] = 1;
}

// @f4 0x140b32fb0  bscore/BSTOptional.h:368
namespace ns_BSTOptional_HUDModeType_DestructValue {
// An object with a byte flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    uint8_t flag;

    void BSTOptional_HUDModeType_DestructValue();
};

void BSFixedString_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_HUDModeType_DestructValue()
{
    BSFixedString_dtor(this);
    flag = 0;
}
}   // namespace ns_BSTOptional_HUDModeType_DestructValue

// @f4 0x140b33060  bscore/BSTOptional.h:242
void BSFixedString_ctor_2();
void BSFixedString_operator_assign();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTOptional_HUDModeType_SetValue(char* self, char* arValue)
{
    uint8_t value1 = *((self + 0x8));
    if (value1 != 0) {
        if (self != arValue) {
            BSFixedString_operator_assign();
        }
        return;
    }
    BSFixedString_ctor_2();
    *((self + 0x8)) = 1;
}

// @f4 0x140b33130  VC/Memory:1432
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_ButtonHintBar_std_default_delete_ButtonHintBar_reset(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}

// @f4 0x142a83df0  Scaleform/src/kernel/sf_array.h:61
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
