// Functions of game/interface/menus/TerminalMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "shared/IMenu.h"

// @f4 0x140bcae50  game/interface/menus/TerminalMenu.cpp:2794
// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase, called by placeholder as BSTArray.h says.
// src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

// The part of a small array's block that does not depend on its size.  src: PC_PDB_2019 (class name); layout src:
// reasoned (the capacity, with the top bit set while the items are in the object)
class BSTSmallArrayHeapAllocatorCore {
public:
    // src: PC_PDB_2019 (bound name)
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: PC_PDB_2019 (class name)
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        capacity = 0;
        local = 1;
    }
    void* GetData() { return local ? localData : heapData; }

    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// A BSTArray that keeps up to N items in the object itself.  src: PC_PDB_2019 (class name)
template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;
    BSTSmallArray() { BSTArrayBase_ctor(this); }
    ~BSTSmallArray()
    {
        if (this->GetData()) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    void push_back(const T& item)
    {
        uint32_t currentCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(this->GetData()) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// An object that has a size in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject {
};
// A note or holotape.  src: PC_PDB_2019 (class name)
class BGSNote : public TESBoundObject {
};

// Why an item leaves an inventory.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ITEM_REMOVE_REASON {
    kStoreContainer = 4,
};

// A placed object.  src: PC_PDB_2019 (class name and virtual order); slots 1-108 are not used here
class TESObjectREFR {
public:
    // What to remove from an inventory, and where it goes.  src: PC_PDB_2019 (struct name); layout src: modding
    // community (CommonLibF4)
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* object, int count, ITEM_REMOVE_REASON reason, TESObjectREFR* otherContainer)
            : object(object), count(count), reason(reason), otherContainer(otherContainer), dropLoc(0), rotate(0)
        {
        }
        BSTSmallArray<unsigned int, 4> stackData;   // +00
        TESBoundObject* object;                      // +20
        int count;                                   // +28
        ITEM_REMOVE_REASON reason;                   // +2C
        TESObjectREFR* otherContainer;               // +30
        const NiPoint3* dropLoc;                     // +38
        const NiPoint3* rotate;                      // +40
    };

    virtual ~TESObjectREFR();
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
    virtual void VirtualSlot40();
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
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void VirtualSlot95();
    virtual void VirtualSlot96();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    // src: PC_PDB_2019 (vtable entry name)
    virtual ObjectRefHandle RemoveItem(RemoveItemData& data);
};

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void StopHolotape(BGSNote* holotape);
};
// The player singleton.  src: reasoned
extern PlayerCharacter* pPlayer_2;
// The terminal's reference.  src: reasoned
extern TESObjectREFR* TerminalMenuUtils_spTerminalRef;
// The holotape playing in the terminal.  src: reasoned
extern void* TerminalMenuUtils_holotapeMenuItemHandler;
// src: PC_PDB_2019 (bound name)
unsigned char SetStoredPointerKindEight(void* stored, void* value);

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const char* string);
    ~BSFixedString();
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUserEvent = 6,
};
// The data of a UI message.  src: PC_PDB_2019 (class name)
class BSUIMessageData {
public:
    // src: PC_PDB_2019 (bound name)
    static void SendUIStringMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, const BSFixedString& string);
};

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

// The terminal menu's helpers.  src: PC_PDB_2019 (namespace name)
namespace TerminalMenuUtils {
    // src: PC_PDB_2019 (bound name)
    BGSNote* GetCurrentHolotape(ObjectRefHandle& holotapeRef, unsigned int& index, unsigned short& stack);
}


// The terminal menu.  src: PC_PDB_2019 (class name)
class TerminalMenu : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    void RemoveHolotape();
};

// Takes the holotape out of the terminal: stops it, gives it back to the player and updates the buttons.
// src: PC_PDB_2019 0x140bcae50
void TerminalMenu::RemoveHolotape()
{
    BGSNote* holotape;
    {
        ObjectRefHandle holotapeRef;
        unsigned int index;
        unsigned short stack;
        holotape = TerminalMenuUtils::GetCurrentHolotape(holotapeRef, index, stack);
    }
    if (holotape) {
        pPlayer_2->StopHolotape(holotape);
        UIUtils::PlayMenuSound("UITerminalHolotapeOut");
        TESObjectREFR::RemoveItemData data(holotape, 1, kStoreContainer, pPlayer_2);
        data.stackData.push_back(0);
        TerminalMenuUtils_spTerminalRef->RemoveItem(data);
        SetStoredPointerKindEight(&TerminalMenuUtils_holotapeMenuItemHandler, 0);
        BSUIMessageData::SendUIStringMessage(
            BSFixedString("TerminalMenuButtons"), kUserEvent, BSFixedString("SetHolotapeButtonText"));
    }
}
