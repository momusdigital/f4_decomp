// src/f4staging/f4blk_140b10000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiExtraData.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x140b1c160
namespace f4m_140b1c160 {
struct GFxValue;

struct GFxObjectInterface {
    void* unk00;
    void* movieRoot;
};

void FUN_1420b9c80(GFxObjectInterface* objectInterface, GFxValue* value, void* data);
bool FUN_1420d05e0(GFxObjectInterface* objectInterface, void* data, const char* name, const GFxValue* value, bool isDisplayObject);

struct GFxValue {
    GFxValue(int number) : objectInterface(0), type(3) { data.number = number; }
    ~GFxValue()
    {
        if (IsManagedValue()) {
            FUN_1420b9c80(objectInterface, this, data.object);
        }
    }

    bool IsManagedValue() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
    bool SetMember(const char* name, const GFxValue& value)
    {
        return FUN_1420d05e0(objectInterface, data.object, name, &value, IsDisplayObject());
    }

    GFxObjectInterface* objectInterface;
    uint32_t type;
    union {
        int number;
        void* object;
    } data;
};

struct ListEntry {
    void* item;
    uint8_t type;
};

struct EntryArray {
    ListEntry& operator[](uint32_t index) { return data[index]; }

    ListEntry* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

class ListMenu {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void UpdateSelection();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual bool CanNavigate();

    uint8_t unk08[0x110 - 0x8];
    uint8_t sounds[0x340 - 0x110];
    EntryArray entries;
    uint8_t unk358[8];
    uint32_t entryIndex;
    uint8_t unk364[4];
    uint32_t locked;
    uint8_t unk36C[0x450 - 0x36c];
    uint32_t itemCount;
    uint8_t unk454[0xc];
    uint32_t itemIndex;
    uint8_t unk464[0x508 - 0x464];
    GFxValue list;
};

void FUN_14128bc00(void* sounds, uint32_t type);
void FUN_1412be320(const char* sound);

void FUN_140b1c160(ListMenu* menu)
{
    if (menu->locked == 0 && menu->CanNavigate()) {
        if (menu->entries.size) {
            if (--menu->entryIndex == 0) {
                menu->entryIndex = menu->entries.size;
            }
            FUN_14128bc00(menu->sounds, menu->entries[menu->entryIndex - 1].type);
            GFxValue index(menu->entryIndex - 1);
            menu->list.SetMember("selectedIndex", index);
        } else {
            if (!menu->itemCount) {
                return;
            }
            uint32_t selected = menu->itemIndex ? menu->itemIndex - 1 : menu->itemCount - 1;
            menu->itemIndex = selected;
            {
                GFxValue index(selected);
                menu->list.SetMember("selectedIndex", index);
            }
            menu->UpdateSelection();
        }
        FUN_1412be320("UIMenuFocus");
    }
}
}   // namespace f4m_140b1c160

// @f4 0x140b1c300
namespace f4m_140b1c300 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };
    union ValueUnion {
        int IValue;
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// Helpers of the menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* apSoundName);
}

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void HighlightPart(unsigned int auiPart);
    uint8_t pad00[0x140];
};

class NiAVObject;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    // src: PC_PDB_2019 (slot name)
    virtual void HighlightWeaponPart();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    // src: PC_PDB_2019 (slot name)
    virtual bool GetCurrent3DLoaded();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    uint8_t pad08[0x108];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    Inventory3DManager _3DModelManager;              // +110
    uint8_t pad250[0xf0];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // The parts of the item that can be highlighted, and the one highlighted.  src: PC_PDB_2019 (class name); layout
    // src: reasoned (the parts +0, their count +10, the index +20)
    struct ComponentBuilderFunctor {
        struct Part {
            NiAVObject* object;
            unsigned char partIndex;              // +08
        };
        Part* parts;                              // +00
        uint32_t partCapacity;
        uint32_t pad0C;
        uint32_t partCount;                       // +10
        uint8_t pad14[0xc];
        unsigned int uiCurrentPart;               // +20
        uint32_t pad24;
    };
    // The state of the inspect mode.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INSPECT_MODE_STATE {
        kInspectNone = 0,
    };

    // src: PC_PDB_2019 (bound name)
    virtual void PreviousItemPart();

    ComponentBuilderFunctor ComponentFunctor;        // +340
    INSPECT_MODE_STATE eInspectModeState;            // +368
    uint8_t pad36c[0xd4];
    struct SlotObjectArray {
        void* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
        uint32_t pad14;
    } SlotObjects;                                   // +440
    uint8_t pad458[8];
    unsigned int uiSlotObjectIndex;                  // +460
    uint8_t pad464[0xa4];
    Scaleform::GFx::Value ModSlotList;               // +508
};

// Highlights the next part of the item in inspect mode, or else selects the next mod slot, wrapping around at the
// end.  src: PC_PDB_2019 0x140b1c300
void ExamineMenu::PreviousItemPart()
{
    if (eInspectModeState == kInspectNone && GetCurrent3DLoaded()) {
        if (ComponentFunctor.partCount) {
            ++ComponentFunctor.uiCurrentPart;
            if (ComponentFunctor.uiCurrentPart > ComponentFunctor.partCount) {
                ComponentFunctor.uiCurrentPart = 1;
            }
            _3DModelManager.HighlightPart(ComponentFunctor.parts[ComponentFunctor.uiCurrentPart - 1].partIndex);
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(int(ComponentFunctor.uiCurrentPart - 1)));
            UIUtils::PlayMenuSound("UIMenuFocus");
        } else if (SlotObjects.size) {
            uiSlotObjectIndex = uiSlotObjectIndex >= SlotObjects.size - 1 ? 0 : uiSlotObjectIndex + 1;
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(int(uiSlotObjectIndex)));
            HighlightWeaponPart();
            UIUtils::PlayMenuSound("UIMenuFocus");
        }
    }
}
}   // namespace f4m_140b1c300

// @f4 0x140b1c4b0
#pragma push_macro("V")
namespace f4m_140b1c4b0 {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool FUN_1420a8060(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
bool FUN_1420a5b50(ObjectInterface *self, void *data, unsigned int idx,
                   Value *value);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Int = 3,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  int32_t GetInt() const { return mValue.IValue; }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool GetElement(uint32_t index, Value *value) const {
    return FUN_1420a5b50(pObjectInterface, mValue.pData, index, value);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESBoundObject;
class BGSKeyword;
class NiAVObject;
class ExtraDataList;
class BSExtraData;
class Inventory3DManager;
class TESObjectREFR;

class BGSObjectInstanceExtra;
extern BGSObjectInstanceExtra *FUN_14003c970(const BSExtraData &arCopy);
extern void FUN_1401e8650();
extern void FUN_1401e82a0(bool abClearTargets);
extern void FUN_14128be30(Inventory3DManager *self);

class BSPointerHandle {
public:
  BSPointerHandle(const BSPointerHandle &other) : iHandleID(other.iHandleID) {}
  uint32_t iHandleID;
};
extern BSPointerHandle DAT_1438cce04;

class BGSInventoryItem {
public:
  struct Stack;

  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(uint32_t auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }

    uint32_t uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  TESBoundObject *pObject;
  void *pStackData;
};

extern bool FUN_1401a84b0(BGSInventoryItem *self,
                          BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc,
                          bool abManualMerge, BSPointerHandle ahListOwner);

// The write functor of this menu, its vtable set by hand.
extern const void *DAT_142d1c5f0[];
struct ApplyChangesFunctor {
  const void *const *vtable;
  bool bShouldSplitStacks;
  bool bTransferEquippedToSplitStack;
  BGSObjectInstanceExtra *pExtra;
  TESBoundObject *pObj;
  BGSInventoryItem *pItem;
  int8_t iRank;
  bool bA;
  bool bB;
  int8_t iSlot;
};

struct SlotObject {
  NiAVObject *pObject;
  const BGSKeyword *pKeyword;
};

struct ModEntry {
  BGSInventoryItem *pItem;
  uint8_t pad[0x30];
};

#define V(n) virtual void Unk_##n();
class ExamineMenu {
public:
  V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(0A) V(0B)
  V(0C) V(0D) V(0E) V(0F) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17)
  V(18) V(19) V(1A) V(1B) V(1C)
  virtual void RefreshAttachments();                       // 0xe8
  V(1E) V(1F) V(20) V(21) V(22) V(23) V(24)
  virtual const BSExtraData *GetModExtra();                // 0x128
  V(26) V(27) V(28) V(29)
  virtual void Unk_2A();                                   // 0x150
  virtual void Unk_2B();                                   // 0x158

protected:
  virtual void AttachModToPreview(bool abStoreModelPosition);
  bool GetCurrentModSelected();

public:
  uint8_t pad08[0x108];
  uint8_t Inventory3D[0x1c0];
  ModEntry *pEntries;     // 0x2d0
  uint32_t uiEntriesCap;
  uint32_t uiCapPad;
  uint32_t uiEntriesSize; // 0x2e0
  uint32_t uiPad;
  uint32_t uiSelectedIndex; // 0x2e8
  uint8_t pad2ec[0x440 - 0x2ec];
  SlotObject *pSlotObjects; // 0x440
  uint32_t uiSlotCap;
  uint32_t uiSlotPad;
  uint32_t uiSlotCount;     // 0x450
  uint8_t pad454[0x460 - 0x454];
  uint32_t uiSlotObjectIndex; // 0x460
  uint8_t pad464[0x4e8 - 0x464];
  Value ModChoiceList;      // 0x4e8
  uint8_t pad508[0x548 - 0x508];
  BGSInventoryItem ModdedInventoryItem; // 0x548
  bool bQueueItemHighlight; // 0x558
  uint8_t pad559[0x598 - 0x559];
  const void *pNullMod;     // 0x598
  uint8_t pad5a0[0x5e0 - 0x5a0];
  const BGSKeyword *pKeyword; // 0x5e0
  uint8_t pad5e8[2];
  bool bHighlightStoredItem;  // 0x5ea
};

// src: PC_PDB_2019 0x140b1c4b0
void ExamineMenu::AttachModToPreview(bool abStoreModelPosition) {
  FUN_1401e8650();
  FUN_1401e82a0(true);
  if (uiSlotObjectIndex < uiSlotCount) {
    pKeyword = pSlotObjects[uiSlotObjectIndex].pKeyword;
    bHighlightStoredItem = true;
  }
  if (abStoreModelPosition)
    FUN_14128be30(reinterpret_cast<Inventory3DManager *>(Inventory3D));
  uint32_t count = uiEntriesSize;
  if (uiSelectedIndex >= count)
    uiSelectedIndex = 0;
  if (count != 0) {
    if (pNullMod == 0 && GetCurrentModSelected()) {
      Unk_2B();
    } else {
      BGSInventoryItem *element = pEntries[uiSelectedIndex].pItem;
      Unk_2A();
      BGSObjectInstanceExtra *addMod =
          GetModExtra() ? FUN_14003c970(*GetModExtra()) : 0;
      BGSInventoryItem::CheckStackIDFunctor comparefunc(0);
      Value entryList;
      Value selectedIndex;
      Value elementValue;
      Value rank;
      if (ModChoiceList.GetMember("entryList", &entryList) &&
          ModChoiceList.GetMember("selectedIndex", &selectedIndex) &&
          selectedIndex.GetInt() >= 0 &&
          entryList.GetElement(selectedIndex.GetInt(), &elementValue) &&
          elementValue.GetMember("rank", &rank)) {
        ApplyChangesFunctor functor;
        functor.vtable = DAT_142d1c5f0;
        functor.bShouldSplitStacks = true;
        functor.bTransferEquippedToSplitStack = false;
        functor.pExtra = addMod;
        functor.pObj = ModdedInventoryItem.pObject;
        functor.pItem = element;
        functor.iRank = static_cast<int8_t>(rank.GetInt());
        functor.bA = false;
        functor.bB = false;
        functor.iSlot = -2;
        FUN_1401a84b0(&ModdedInventoryItem, comparefunc,
                      reinterpret_cast<BGSInventoryItem::StackDataWriteFunctor &>(functor),
                      false, DAT_1438cce04);
      }
    }
    RefreshAttachments();
    bQueueItemHighlight = true;
  }
}
}   // namespace f4m_140b1c4b0
#pragma pop_macro("V")

// @f4 0x140b1c8c0
namespace f4m_140b1c8c0 {
struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockCount;
};

extern void FUN_141b10930(BSReadWriteLock* lock);
extern void FUN_141b10bf0(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        FUN_141b10930(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            FUN_141b10bf0(m_lock);
        }
    }
};

struct InnerB1c8c0 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

extern InnerB1c8c0* FUN_1401a6e50(void** pp, int idx);
extern void* FUN_140080680(void* sub, uint8_t key);

struct ObjB1c8c0 {
    virtual void vfn00();
    // 0x150 / 8 = 42
    uint8_t unk08[0x540];
    void* ptr548;
};

struct ObjB1c8c0VT {
    void* v[42];
    void (*vfn150)(ObjB1c8c0VT* self);
    void* ptr548;
};

// Wait: use proper virtual functions!
struct BaseB1c8c0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41();
    virtual void vfn150();
    uint8_t unk08[0x540];
    void* ptr548;
};

// src: PC_PDB_2019 0x140b1c8c0
void* fn_140b1c8c0(BaseB1c8c0* self) {
    if (!self->ptr548) {
        self->vfn150();
    }
    void** pp = self->ptr548 ? &self->ptr548 : 0;
    if (pp) {
        InnerB1c8c0* inner = FUN_1401a6e50(pp, 0);
        if (inner) {
            ScopedReadLock guard(&inner->lock20);
            return FUN_140080680(inner->sub8, 0x35);
        }
    }
    return 0;
}
}   // namespace f4m_140b1c8c0

// @f4 0x140b1c9f0
namespace f4m_140b1c9f0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b1c9f0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, and the data.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    };

    enum ValueType {
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    bool GetBool() const { return BValue; }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    };
    uint64_t DataAux;
};

}
}

class NiNode;
class NiRTTI;

// The reference count of the Ni classes.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// The base of the scene graph objects.  src: PC_PDB_2019 NiObject
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// A scene graph object.  src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObject {
};

// A smart pointer to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject) {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// A BSTArray<NiPointer<NiAVObject> > on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140b1c9f0ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const NiPointer<NiAVObject>& arItem)
    {
        Unknown140b1c9f0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPointer<NiAVObject>));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(arItem);
        }
    }
};

// The parts that were not reparented.
extern Unknown140b1c9f0ObjectArray DAT_1458df510;

class BGSKeyword;

// One slot object: the 3D and its attach point keyword.  src: PC_PDB_2019 BSTTuple<NiAVObject*,BGSKeyword const*>
struct Unknown140b1c9f0SlotObject {
    NiAVObject* first;
    const BGSKeyword* second;
};

// src: PC_PDB_2019 (BSTArray layout)
struct Unknown140b1c9f0SlotArray {
    Unknown140b1c9f0SlotObject& operator[](uint32_t index) { return static_cast<Unknown140b1c9f0SlotObject*>(allocator.data)[index]; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: f4decomp_symbols.json (BSShaderProperty::SetFlagRecurse)
class BSShaderProperty {
public:
    enum EShaderPropertyFlag {
        kVATSTargetDrawAll = 0x3b,
        kVATSTarget = 0x40
    };

    static bool SetFlagRecurse(NiAVObject* apObject, EShaderPropertyFlag aeFlag, bool abSet, bool abRecurse, EShaderPropertyFlag aeExtraFlag);
};

// The VATS highlights.  src: f4decomp_symbols.json
class VatsEffectControl {
public:
    static void ClearTargets();
    static void Disable(bool abImmediate);
};

// src: PC_PDB_2019 Inventory3DManager
class Inventory3DManager {
public:
    void CenterOnBoundCenter();

    uint64_t unk00;
};

class TESObjectREFR;

// The menu that inspects an item.  src: PC_PDB_2019 ExamineMenu
class ExamineMenu {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual NiAVObject* Unk198();

protected:
    virtual void HighlightWeaponPart();

    void RecursiveWeaponTree(NiNode* apNode);
    void RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin);

public:
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    Scaleform::GFx::Value MenuObj;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    Inventory3DManager _3DModelManager;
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
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    NiPointer<TESObjectREFR> spWorkbenchRef;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    Unknown140b1c9f0SlotArray SlotObjects;
    uint64_t spExtraDataList;
    uint32_t uiSlotObjectIndex;
};

// Highlights the selected weapon part in the inspected 3D, when the menu asks for it.
// src: PC_PDB_2019 0x140b1c9f0
void ExamineMenu::HighlightWeaponPart()
{
    if (spWorkbenchRef.m_pObject) {
        Scaleform::GFx::Value shouldHighlight;
        if (MenuObj.GetMember("shouldHighlight", &shouldHighlight) && shouldHighlight.IsBool() && shouldHighlight.GetBool()) {
            BSShaderProperty::SetFlagRecurse(Unk198(), BSShaderProperty::kVATSTargetDrawAll, true, true, BSShaderProperty::kVATSTarget);
            VatsEffectControl::ClearTargets();
            VatsEffectControl::Disable(true);
            NiNode* pSelected;
            if (SlotObjects.base.size && uiSlotObjectIndex < SlotObjects.base.size) {
                pSelected = SlotObjects[uiSlotObjectIndex].first->IsNode();
            } else {
                pSelected = nullptr;
            }
            for (uint32_t i = 0; i < SlotObjects.base.size; ++i) {
                NiNode* pNode = SlotObjects[i].first->IsNode();
                if (pNode && pNode == pSelected) {
                    RecursiveWeaponTree(pSelected);
                } else {
                    DAT_1458df510.Add(NiPointer<NiAVObject>(SlotObjects[i].first));
                    RecursiveWeaponTreeReparentedOnly(pNode, pSelected, false);
                }
            }
            RecursiveWeaponTreeReparentedOnly(Unk198()->IsNode(), pSelected, false);
        }
        _3DModelManager.CenterOnBoundCenter();
    }
}
}   // namespace f4m_140b1c9f0

// @f4 0x140b1cc90
namespace f4m_140b1cc90 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

class NiNode;

// A Gamebryo object with a name and extra data.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the name at +10)
class NiObjectNET {
public:
    virtual ~NiObjectNET();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // The object as a node, or null.  src: modding community (CommonLibF4 NiObject::IsNode)
    virtual NiNode* IsNode();

    // src: PC_PDB_2019 (bound name)
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    const BSFixedString& GetName() const { return m_kName; }

    uint8_t pad08[8];
    BSFixedString m_kName;     // +10
};
// An object of the scene graph.  src: PC_PDB_2019 (class name)
class NiAVObject : public NiObjectNET {
};
// An array of Gamebryo objects.  src: PC_PDB_2019 (class name); layout src: modding community (Gamebryo NiTArray)
template <class T>
class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }

    T* m_pBase;                // +08
    uint16_t m_usMaxSize;      // +10
    uint16_t m_usSize;         // +12
};
// A smart pointer to an object with a reference count.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
// A node of the scene graph with children.  src: PC_PDB_2019 (class name and field names)
class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.GetAt(i); }

    uint8_t pad18[0x108];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // +120
};

// The name of the extra data that keeps a part out of the VATS highlight.  src: reasoned
extern BSFixedString DAT_146542bd8;

// A part of the examined item that VATS can highlight.  src: PC_PDB_2019 (class name)
class VatsEffectTarget {
public:
    // src: PC_PDB_2019 (bound names)
    VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    long refCount;
    uint8_t pad04[0xa4];
};

// The reference count policy of an object that holds its own count.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* ptr) { _InterlockedIncrement(&ptr->refCount); }
};
// A counted pointer; the last release deletes the object.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* rhs) : ptr(rhs)
    {
        if (ptr) {
            RefManager<T>::Acquire(ptr);
        }
    }
    ~BSTSmartPointer()
    {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            delete old;
        }
    }
    T* ptr;
};

// The VATS highlight of the examined item.  src: PC_PDB_2019 (class name)
class VatsEffectControl {
public:
    // src: PC_PDB_2019 (bound name)
    static void AddTarget(const BSTSmartPointer<VatsEffectTarget>& aspTarget);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void RecursiveWeaponTree(NiNode* apNode);
};

// Walks the item's scene graph and makes a VATS highlight target of each leaf, skipping objects marked to be left
// out and nodes whose names start with "P-".  src: PC_PDB_2019 0x140b1cc90
void ExamineMenu::RecursiveWeaponTree(NiNode* apNode)
{
    for (unsigned int i = 0; i < apNode->GetArrayCount(); ++i) {
        NiAVObject* child = apNode->GetAt(i);
        if (child) {
            NiNode* node = child->IsNode();
            if (!child->GetExtraData(DAT_146542bd8)) {
                bool isPartNode = node && strlen(node->GetName().QString()) > 2 && node->GetName().QString()[0] == 'P' &&
                                  node->GetName().QString()[1] == '-';
                if (!node) {
                    BSTSmartPointer<VatsEffectTarget> sptarget(new VatsEffectTarget(child));
                    VatsEffectControl::AddTarget(sptarget);
                } else if (!isPartNode) {
                    RecursiveWeaponTree(node);
                }
            }
        }
    }
}
}   // namespace f4m_140b1cc90

// @f4 0x140b1ce50
namespace f4m_140b1ce50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b1ce50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine heap.  src: f4decomp_symbols.json (MemoryManager)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void FUN_141b0f450(MemoryManager* apManager, uint32_t* apState);

class NiNode;
class NiRTTI;

// The reference count of the Ni classes.  src: PC_PDB_2019 NiRefObject
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// The base of the scene graph objects.  src: PC_PDB_2019 NiObject, RTTI (vtable order)
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

// Data attached to a scene graph object.  src: PC_PDB_2019 NiExtraData
// The extra data that names the node a part was moved to.
class Unknown140b1ce50ParentExtra : public NiExtraData {
public:
    uint64_t unk18;
    NiNode* pParent;
};

// A named scene graph object.  src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;

    BSFixedString m_kName;
    void* m_spControllers;
    void* pExtra;
};

// A scene graph object with a transform.  src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET {
};

// A smart pointer to a scene graph object.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject) {
            pObject->IncRefCount();
        }
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* m_pObject;
};

// An array of children.  src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> >
class Unknown140b1ce50ChildArray {
public:
    virtual ~Unknown140b1ce50ChildArray();

    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// A scene graph node.  src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject {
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    Unknown140b1ce50ChildArray m_kChildren;
};

// A BSTArray<NiPointer<NiAVObject> > on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown140b1ce50ObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const NiPointer<NiAVObject>& arItem)
    {
        Unknown140b1ce50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(NiPointer<NiAVObject>));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(arItem);
        }
    }
};

// The highlight of one object in VATS.  src: PC_PDB_2019 VatsEffectTarget
class VatsEffectTarget {
public:
    explicit VatsEffectTarget(NiAVObject* apObject);
    ~VatsEffectTarget();

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return DAT_1438cc980.Allocate(auiSize, 0, false);
    }
    static void operator delete(void* apBlock)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(apBlock, false);
    }

    uint32_t uiRefCount;
    uint32_t unk004;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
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
    uint64_t unk0a0;
};

// A BSTSmartPointer<VatsEffectTarget>.  src: PC_PDB_2019 BSTSmartPointer
class Unknown140b1ce50TargetPtr {
public:
    explicit Unknown140b1ce50TargetPtr(VatsEffectTarget* apObject) : pObject(apObject)
    {
        if (pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
        }
    }
    ~Unknown140b1ce50TargetPtr()
    {
        VatsEffectTarget* pTarget = pObject;
        if (pTarget && _InterlockedDecrement(reinterpret_cast<long*>(&pTarget->uiRefCount)) == 0) {
            delete pTarget;
        }
    }

    VatsEffectTarget* pObject;
};

// The VATS highlights.  src: f4decomp_symbols.json
class VatsEffectControl {
public:
    // VatsEffectControl::AddTarget.  src: f4decomp_symbols.json
    static void FUN_1401e83e0(const Unknown140b1ce50TargetPtr& arTarget);
};

// The extra data key of a reparented part, and the parts that were not reparented.
extern BSFixedString DAT_146542bd8;
extern Unknown140b1ce50ObjectArray DAT_1458df510;

// The menu that inspects an item.  src: PC_PDB_2019 ExamineMenu
class ExamineMenu {
protected:
    void RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin);
};

// src: PC_PDB_2019 0x140b1ce50
void ExamineMenu::RecursiveWeaponTreeReparentedOnly(NiNode* apNode, NiNode* apDesiredParent, bool aFoundOrigin)
{
    for (uint32_t i = 0; i < apNode->m_kChildren.m_usSize; ++i) {
        bool bFound = aFoundOrigin;
        NiAVObject* pChild = apNode->m_kChildren.m_pBase[i];
        if (pChild) {
            NiNode* pChildNode = pChild->IsNode();
            Unknown140b1ce50ParentExtra* pExtra = static_cast<Unknown140b1ce50ParentExtra*>(pChild->GetExtraData(DAT_146542bd8));
            if (pExtra && pExtra->pParent == apDesiredParent) {
                bFound = true;
            }
            bool bIsPart = pChildNode && strlen(pChildNode->m_kName.QString()) > 2 && pChildNode->m_kName.QString()[0] == 'P'
                && pChildNode->m_kName.QString()[1] == '-';
            if (bFound) {
                Unknown140b1ce50TargetPtr sptarget(new VatsEffectTarget(pChild));
                VatsEffectControl::FUN_1401e83e0(sptarget);
                return;
            }
            if (!pChildNode) {
                DAT_1458df510.Add(NiPointer<NiAVObject>(pChild));
            } else if (!bIsPart) {
                RecursiveWeaponTreeReparentedOnly(pChildNode, apDesiredParent, false);
            }
        }
    }
}
}   // namespace f4m_140b1ce50
