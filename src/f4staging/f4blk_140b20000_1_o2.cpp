// src/f4staging/f4blk_140b20000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x140b215a0
namespace f4m_140b215a0 {
struct MovieValue_140b24d80;

struct MovieValue_140b215a0 {
    void* objectInterface; 
    uint32_t type;         
    union {
        bool boolean;
        const char* string;
    } data;                
};

struct Menu_140b215a0 {
    uint8_t unk00[0x20];
    void* movie;           
    uint32_t flags;        
    uint32_t unk2c;
    void* root;            
    uint8_t unk38[0x5eb - 0x38];
    uint8_t enteringText;  
};

extern void* DAT_1459da210;
void FUN_1420d05e0(void*,void*,const char*,MovieValue_140b24d80*,bool);
void FUN_1420b9c80(void*,MovieValue_140b24d80*,const char*);
void FUN_141b28970(void* manager, int mode);
void* FUN_14204b0d0();
void FUN_14204fc80(void* target, int mode, void* arg);
void FUN_140b14ee0(void* arg);

void FUN_140b215a0(Menu_140b215a0* menu, void* arg1, void* arg2)
{
    if (menu->enteringText)
    {
        MovieValue_140b215a0 value;
        value.objectInterface = 0;
        value.type = 2;
        value.data.boolean = false;
        FUN_1420d05e0(menu->movie, menu->root, "enteringText", (MovieValue_140b24d80*)&value, (menu->flags & 0x8F) == 0xA);
        if ((uint8_t)(value.type >> 6) & 1)
            FUN_1420b9c80(value.objectInterface, (MovieValue_140b24d80*)&value, value.data.string);
        FUN_141b28970(DAT_1459da210, 0);
    }

    void* target = FUN_14204b0d0();
    FUN_14204fc80(target, 1, arg1);
    FUN_140b14ee0(arg2);
}
}   // namespace f4m_140b215a0

// @f4 0x140b21a10
namespace f4m_140b21a10 {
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

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QExamineMenu();
}

// A rectangle.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
template <class T>
class NiRect {
public:
    T left;
    T right;
    T top;
    T bottom;
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    T* ptr;
};

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // Who asks for a change of the input.  src: PC_PDB_2019 (enum name)
    enum SENDER_ID {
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
    // Switches one kind of input on or off in a layer.  src: reasoned
    void EnableUserEvent(const BSTSmartPointer<BSInputEnableLayer>& layer, unsigned int userEvent, bool enable,
        UserEvents::SENDER_ID sender)
    {
        if (layer) {
            EnableUserEvent(layer->layerIndex, userEvent, enable, sender);
        }
    }

private:
    // src: PC_PDB_2019 (bound name)
    void EnableUserEvent(unsigned int layerIndex, unsigned int userEvent, bool enable, UserEvents::SENDER_ID sender);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* DAT_1458d0780;

class IMenu;

// The movie's root path and the input layer's name.  src: reasoned
extern const char DAT_142d1c5f8[];
extern const char DAT_142d1c610[];

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// The mouse cursor of the menus.  src: PC_PDB_2019 (class name)
class MenuCursor {
public:
    // src: PC_PDB_2019 (bound names)
    void GetCursorConstraints(float& left, float& right, float& top, float& bottom);
    void ClearConstraints();
};
// The menu cursor singleton.  src: PC_PDB_2019 (MenuCursor* pinstanceS)
extern MenuCursor* DAT_145a67210;

// The player's controls.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +251)
class PlayerControls {
public:
    uint8_t pad000[0x251];
    bool examineMenuOpen;     // +251  src: reasoned
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* DAT_1459da218;

class BGSKeyword;
class BGSConstructibleObject;

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BGSConstructibleObject** recipes;   // +DD0
    uint32_t recipeCapacity;
    uint32_t padDDC;
    uint32_t recipeCount;               // +DE0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* DAT_1458cf080;
// The keyword of scrappable items.  src: reasoned (the local it is copied to is pscrappableKeyword)
extern BGSKeyword* DAT_1459dc868;

// The do-nothing visitor of a hash map's entries.  src: PC_PDB_2019 (bound name
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,unsigned int,...>>::NoOpFunctor)
void FUN_1400362b0(const unsigned int& key, const unsigned int& value);

// A hash map of numbers.  src: PC_PDB_2019 (class name BSTHashMap); layout src: modding community (CommonLibF4)
struct ScrappableItemsHashMap {
    struct Entry {
        unsigned int key;
        unsigned int value;
        Entry* next;
    };
    __forceinline void Clear()
    {
        if (entries) {
            Entry* entry = entries;
            int i = capacity;
            while (i--) {
                if (entry->next) {
                    FUN_1400362b0(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        good = capacity;
    }

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    void* sentinel;        // +18
    uint64_t pad20;
    Entry* entries;        // +28
};

class NiAVObject;

// BSTArrayHeapAllocator::Allocate  // src: PC_PDB_2019 0x141b10ff0 (called by placeholder: BSTArray.h does not
// declare it)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: PC_PDB_2019 0x141b11070 (called by placeholder: BSTArray.h does not
// declare it)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
    uint32_t backCount, uint32_t itemSize);

// The slots of the item's 3D and their keywords.  src: PC_PDB_2019 (field type BSTArray<BSTTuple<NiAVObject *,
// BGSKeyword const *>>)
struct SlotObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Item {
        NiAVObject* object;
        const BGSKeyword* keyword;
    };
    // Sets the number of items, growing the block when it is too small.  src: reasoned
    void SetSize(uint32_t newSize)
    {
        if (size == newSize || capacity >= newSize ||
            (capacity == 0 ? FUN_141b10ff0(this, newSize, sizeof(Item))
                           : FUN_141b11070(this, newSize, size, 0, 0, sizeof(Item)))) {
            size = newSize;
        }
    }
};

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
    // src: PC_PDB_2019 (vtable entry name)
    virtual void SetViewportRect(NiRect<float>& rect);

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                      // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;      // +40
    uint8_t pad48[0x10];
    uint32_t menuFlags;                                 // +58  src: modding community (CommonLibF4)
    uint8_t pad5C[8];
    uint8_t depthPriority;                              // +64  src: modding community (CommonLibF4)
    uint8_t pad65[3];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    uint8_t pad68[0xb8];
    uint8_t menuState;                                  // +120  src: reasoned
    uint8_t pad121[7];
};

class ExamineMenu;

// The lambda that looks at one recipe, written as a class named after its type (lambda types cannot be named); it
// calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_f03d3a35773418a39be04e16a3973302_ {
    BGSKeyword*& pscrappableKeyword;
    ExamineMenu* menu;
    BSContainer::ForEachResult operator()(BGSConstructibleObject* recipe) { return FUN_140b226c0(recipe); }
    // _lambda_f03d3a35773418a39be04e16a3973302_::operator()  // src: PC_PDB_2019 0x140b226c0
    BSContainer::ForEachResult FUN_140b226c0(BGSConstructibleObject* recipe);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
private:
    // src: PC_PDB_2019 (bound name)
    void SetUpExamineMenu();

public:
    uint8_t pad128[0x2d0];
    ScrappableItemsHashMap ScrappableItemsMap;          // +3F8  src: PC_PDB_2019 (field name)
    uint8_t pad428[0x18];
    SlotObjectArray SlotObjects;                        // +440  src: PC_PDB_2019 (field name)
    uint8_t pad458[0x10c];
    float MenuCursorLeftPct;                            // +564  src: PC_PDB_2019 (field names)
    float MenuCursorRightPct;
    float MenuCursorTopPct;
    float MenuCursorBottomPct;
    uint8_t pad574[0x28c];
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;   // +800  src: PC_PDB_2019 (field name)
};

// Sets the menu up: its flags and depth, its movie, an input layer that keeps one kind of input off, a full viewport,
// room for 32 slots, the cursor's limits (kept, then cleared), and the list of scrappable items (emptied); then goes
// through the game's recipes.
// src: PC_PDB_2019 0x140b21a10
void ExamineMenu::SetUpExamineMenu()
{
    menuFlags |= 0xa500;
    depthPriority = 9;
    const char* name = InterfaceStrings::QExamineMenu().QString();
    DAT_1458de410->LoadMovie(*this, uiMovie, name, DAT_142d1c5f8, Scaleform::GFx::Movie::kExactFit, 0.0f);
    DAT_1458d0780->AllocateNewLayer(spInputLayer, DAT_142d1c610);
    DAT_1458d0780->EnableUserEvent(spInputLayer, 0x100, false, UserEvents::SENDER_ID(2));
    NiRect<float> renderArea = { 0.0f, 1.0f, 0.0f, 1.0f };
    SetViewportRect(renderArea);
    SlotObjects.SetSize(32);
    menuState |= 0x20;
    DAT_145a67210->GetCursorConstraints(MenuCursorLeftPct, MenuCursorRightPct, MenuCursorTopPct, MenuCursorBottomPct);
    DAT_145a67210->ClearConstraints();
    DAT_1459da218->examineMenuOpen = true;
    ScrappableItemsMap.Clear();
    BGSKeyword* pscrappableKeyword = DAT_1459dc868;
    _lambda_f03d3a35773418a39be04e16a3973302_ lambda = { pscrappableKeyword, this };
    BGSConstructibleObject** it = DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes;
    BGSConstructibleObject** end = DAT_1458cf080->recipeCount == 0 ? 0 : DAT_1458cf080->recipes + DAT_1458cf080->recipeCount;
    for (; it != end; ++it) {
        if (*it && lambda(*it) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace f4m_140b21a10
