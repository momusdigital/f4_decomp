// Functions of game/interface/menus/BookMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <memory>
#include "BSHandleRefObject.h"
#include "NiObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include <float.h>
#include <new>
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "BSTEventSink.h"
#include "BSScaleformExternalTexture.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraTextDisplayData.h"
#include "types/BSAnimationGraphManager.h"
#include "types/NiNode.h"
#include "types/BSGeometry.h"
#include "types/NiCamera.h"
#include "types/HUDModeType.h"
#include "types/UIMessageQueue.h"
#include "types/SimpleAnimationGraphManagerHolder.h"
#include "enums/INTERFACE_LIGHT_SCHEME.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "enums/Interface3D.h"
#include "enums/UI_DEPTH_PRIORITY.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x141257720  game/interface/menus/BookMenu.cpp:201
namespace ns_BookMenu_ctor {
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

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QBookMenu();
    const BSFixedString& QVignetteMenu();
}

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};


// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
};

class UIMessage;
class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// The light setups of the menus' 3D scenes.  src: PC_PDB_2019 (enum name); value src: reasoned
enum INTERFACE_LIGHT_SCHEME {
    kLightScheme_Book = 3,
};
// The 3D scenes of the menus.  src: PC_PDB_2019 (class name)
class UI3DSceneManager {
public:
    // src: PC_PDB_2019 (bound name)
    void PushLightScheme(INTERFACE_LIGHT_SCHEME scheme);
};
// The 3D scene manager singleton.  src: PC_PDB_2019 (UI3DSceneManager* pinstanceS)
extern UI3DSceneManager* BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;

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
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QBookMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

// Whether the HUD's book prompt shows.  src: reasoned
extern bool ImageSpaceEffectFullScreenBlur_bDisable;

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
// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
struct ShaderFXArray : BSTArrayHeapAllocator, BSTArrayBase {
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);

public:
    ShaderFXArray shaderFXObjects;                         // +70
    std::unique_ptr<BSGFxShaderFXTarget> buttonHintBar;    // +88
    uint8_t pad90[0x50];
};

// An object that holds an animation graph.  src: PC_PDB_2019 (class name)
class SimpleAnimationGraphManagerHolder {
protected:
    // src: PC_PDB_2019 (bound name)
    SimpleAnimationGraphManagerHolder();
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    uint8_t pad08[0x10];
};


// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// The book's page textures.  src: PC_PDB_2019 (field type BSTArray<BSScaleformExternalTexture>)
struct BookTextureArray {
    BookTextureArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A counted pointer of the engine's scene objects.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object) {}
    T* object;
};
class NiNode;

class BookMenu;
// The open book menu.  src: PC_PDB_2019 (BookMenu* pBookMenu)
extern BookMenu* pBookMenu;

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name, bases and field names)
class BookMenu : public GameMenuBase, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    BookMenu(const UIMessage& arMessage);
    virtual ~BookMenu();

    BookTextureArray BookTextures;          // +100
    NiPointer<NiNode> spBookModel;          // +118
    NiPointer<BSGeometry> spTextSpecifierGeom;  // +120
    unsigned short uiStartAnimating;        // +128
    bool bCloseMenu;                        // +12A
    bool bNote;                             // +12B
    bool bBookInitialized;                  // +12C
    unsigned int uiOffsetX;                 // +130
    unsigned int uiOffsetY;                 // +134
};

// Builds the book menu: loads its movie and the book's light, sets up the button bar, switches the HUD to book mode,
// and asks for the vignette.
// src: PC_PDB_2019 0x141257720
BookMenu::BookMenu(const UIMessage&)
    : uiStartAnimating(0), bCloseMenu(false), bNote(true), bBookInitialized(false)
{
    pBookMenu = this;
    menuName = InterfaceStrings::QBookMenu();
    menuFlags |= 0x8608129;
    depthPriority = 9;
    inputContext = 8;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "Book", "root1", Scaleform::GFx::Movie::kExactFit, 0.0f);
    BSTSingletonSDMBase_pinstanceS_UI3DSceneManager->PushLightScheme(kLightScheme_Book);
    BSGFxObject::make_unique_ptr(buttonHintBar, menuObj);
    SetUpButtonBar(*buttonHintBar, "ButtonHintBar_mc", kGameplayHUDColor);
    SendHUDMessage_PushHudMode(HUDMode::QBookMode());
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    ImageSpaceEffectFullScreenBlur_bDisable = false;
    queue->AddMessage(InterfaceStrings::QVignetteMenu(), kMessage_Show);
}
}   // namespace ns_BookMenu_ctor

// @f4 0x1412585a0  game/interface/menus/BookMenu.cpp:794
#pragma push_macro("SF_INLINE")
namespace ns_BookMenu_SetButtonVisibility {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name)
class BookMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    void SetButtonVisibility(int aiPrev, int aiTake, int aiNext);
};

// Tells the movie which of its buttons to show.
// src: PC_PDB_2019 0x1412585a0
void BookMenu::SetButtonVisibility(int aiPrev, int aiTake, int aiNext)
{
    Scaleform::GFx::Value gfxParams[3] = { Scaleform::GFx::Value(aiPrev), Scaleform::GFx::Value(aiTake),
        Scaleform::GFx::Value(aiNext) };
    menuObj.Invoke("SetButtonVisibility", 0, gfxParams, 3);
}
}   // namespace ns_BookMenu_SetButtonVisibility
#pragma pop_macro("SF_INLINE")

// @f4 0x141258680  game/interface/menus/BookMenu.cpp:720
namespace ns_BookMenu_OpenBookMenu {
template <class T, int N, class Pol> class BSStringT {
public:
    T *pString;
};
class TESObjectBOOK;
class PipboyManager;
template <class T> struct NiPointer;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned *, NiPointer<TESObjectREFR> &);


template <class T> struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    NiPointer(T *o) : p(o) { if (p) p->IncRefCount(); }
    NiPointer(const unsigned *ahHandle) : p(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, *this); }
    ~NiPointer() { if (p) p->DecRefCount(); }
    void Reset() {
        T *old = p;
        if (old) { p = 0; old->DecRefCount(); }
    }
    NiPointer &operator=(const NiPointer &o) {
        T *old = p;
        if (old != o.p) {
            if (o.p) o.p->IncRefCount();
            p = o.p;
            if (old) old->DecRefCount();
        }
        return *this;
    }
};

struct NiPoint4 { float x, y, z, w; };
struct NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &o) {
        for (int i = 0; i < 3; i++) {
            float w = o.row[i].w, z = o.row[i].z, y = o.row[i].y, x = o.row[i].x;
            row[i].x = x; row[i].y = y; row[i].z = z; row[i].w = w;
        }
        return *this;
    }
};

extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *self, char const *apString, unsigned __int64 auiMaxLen);
extern ExtraTextDisplayData *ExtraDataList_GetTextData(ExtraDataList const *self);
extern unsigned *TESObjectREFR_GetHandle(TESObjectREFR *self, unsigned *out);
extern bool PipboyManager_QPipboyActive(PipboyManager const *self);
extern void PipboyManager_LowerPipboy(PipboyManager *self, int aeReason);
extern BSFixedString const &InterfaceStrings_QBookMenu();
extern void UIMessageQueue_AddMessage(UIMessageQueue *self, BSFixedString const &arMenu, int aeType);
extern void ExtraDataList_GetUniqueID(ExtraDataList const *self, unsigned short &ausOutUniqueID, unsigned int &auiOutBaseID);
extern unsigned *ExtraDataList_GetOriginalReferenceHandle(ExtraDataList const *self, unsigned *out);
extern void TESObjectREFR_Events_SendBookRead(NiPointer<TESObjectREFR> const &ahRef, unsigned short ausUniqueID, unsigned int auiBaseID);
extern bool TESObjectBOOK_Read(TESObjectBOOK *self, TESObjectREFR *apActionRef);

extern __declspec(thread) unsigned etMemContextS;
extern char BookMenu_strBookText[];
extern char str_empty[];
extern ExtraTextDisplayData *BookMenu_pTextExtra;
extern const ExtraDataList *BookMenu_pBookExtraDataList;
extern TESObjectBOOK *BookMenu_pBookObject;
extern bool BookMenu_bFromInventory;
extern NiPointer<TESObjectREFR> BookMenu_spBookREFR;
extern NiPoint3 BookMenu_BookLoc;
extern NiMatrix3 BookMenu_BookRot;
extern float BookMenu_fScale;
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern float real_c1b80000;
extern float real_43fa8000;
extern float real_42700000;
extern TESObjectREFR *pPlayer_2;

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS) { etMemContextS = 0x42; }
    ~MemoryContext() { etMemContextS = previous; }
};

class BookMenu {
public:
    static void OpenBookMenu(const BSStringT<char, -1, DynamicMemoryManagementPol> &astrBookText,
                             const ExtraDataList *apExtraDataList, TESObjectREFR *apBookREFR,
                             TESObjectBOOK *apBookObject, NiPoint3 aLocation,
                             const NiMatrix3 &aRotation, float afScale, bool abInWorld);
};

// src: PC_PDB_2019 0x141258680
void BookMenu::OpenBookMenu(const BSStringT<char, -1, DynamicMemoryManagementPol> &astrBookText,
                            const ExtraDataList *apExtraDataList, TESObjectREFR *apBookREFR,
                            TESObjectBOOK *apBookObject, NiPoint3 aLocation,
                            const NiMatrix3 &aRotation, float afScale, bool abInWorld) {
    MemoryContext context;
    BSStringT_char_1_DynamicMemoryManagementPol_Set(BookMenu_strBookText, astrBookText.pString ? astrBookText.pString : str_empty, 0);
    BookMenu_pTextExtra = apExtraDataList ? ExtraDataList_GetTextData(apExtraDataList) : 0;
    BookMenu_pBookExtraDataList = apExtraDataList;
    BookMenu_pBookObject = apBookObject;
    if (apBookREFR) {
        unsigned handle;
        NiPointer<TESObjectREFR> sp(TESObjectREFR_GetHandle(apBookREFR, &handle));
        BookMenu_spBookREFR = sp;
    } else {
        BookMenu_spBookREFR.Reset();
    }
    BookMenu_BookRot = aRotation;
    BookMenu_bFromInventory = !abInWorld;
    BookMenu_fScale = afScale;
    if (PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_PipboyManager)) {
        BookMenu_BookLoc = aLocation;
        PipboyManager_LowerPipboy(BSTSingletonSDMBase_pinstanceS_PipboyManager, 1);
    } else {
        UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        BookMenu_BookLoc.x = real_c1b80000;
        BookMenu_BookLoc.y = real_43fa8000;
        BookMenu_BookLoc.z = real_42700000;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QBookMenu(), UIMT_SHOW);
    }
    unsigned short usuniqueID = 0;
    unsigned uibaseID = 0;
    if (apExtraDataList) {
        ExtraDataList_GetUniqueID(apExtraDataList, usuniqueID, uibaseID);
        if (!apBookREFR) {
            unsigned handle;
            NiPointer<TESObjectREFR> sporiginalRef(ExtraDataList_GetOriginalReferenceHandle(apExtraDataList, &handle));
            apBookREFR = sporiginalRef.p;
        }
    }
    if (apBookREFR || usuniqueID) {
        NiPointer<TESObjectREFR> ref(apBookREFR);
        TESObjectREFR_Events_SendBookRead(ref, usuniqueID, uibaseID);
    }
    TESObjectBOOK_Read(BookMenu_pBookObject, pPlayer_2);
}
}   // namespace ns_BookMenu_OpenBookMenu

// @f4 0x141258a60  game/interface/menus/BookMenu.cpp:558
#pragma push_macro("SF_INLINE")
namespace ns_BookMenu_SetBookText {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// The empty string.  src: reasoned
extern const char str_empty[];


// The engine's string.  src: PC_PDB_2019 (class name and layout); member functions src: reasoned (the inlined code)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return pString ? pString : str_empty; }
    __forceinline unsigned int GetLength() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The text of a book with its tags (aliases, values) still in it.  src: PC_PDB_2019 (class name)
class ExtraTextDisplayData {
public:
    // src: PC_PDB_2019 (bound name)
    void ReplaceTagsInString(BSStringT<char, -1, DynamicMemoryManagementPol>& text) const;
};

// The text of the open book and its display data.  src: reasoned
extern ExtraTextDisplayData* BookMenu_pTextExtra;
extern BSStringT<char, -1, DynamicMemoryManagementPol> BookMenu_strBookText;

// The movie's function that shows the text ("SetBookText").  src: reasoned
extern const char str_SetBookText[];

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    void* uiMovie;                   // +40
};

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name and layout)
class BookMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    void SetBookText();
    void PrepareBookText(char* text, unsigned __int64 length);

public:
    uint8_t pad48[0xe3];
    bool bNote;                    // +12B
    bool bBookInitialized;               // +12C
};

// Fills in the tags of the book's text, copies it, splits it into pages and sends it to the movie.
// src: PC_PDB_2019 0x141258a60
void BookMenu::SetBookText()
{
    MemoryContextScope context(0x44);
    size_t length;
    char* text;
    if (BookMenu_pTextExtra) {
        BookMenu_pTextExtra->ReplaceTagsInString(BookMenu_strBookText);
        length = BookMenu_strBookText.GetLength();
        text = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
        strcpy_s(text, length + 1, BookMenu_strBookText.c_str());
    } else {
        length = BookMenu_strBookText.GetLength();
        text = static_cast<char*>(MemoryManager::GetSingleton().Allocate(length + 1, 0, false));
        strcpy_s(text, length + 1, BookMenu_strBookText.c_str());
    }
    text[length] = 0;
    PrepareBookText(text, length);
    if (uiMovie) {
        Scaleform::GFx::Value params[2] = { Scaleform::GFx::Value(text), Scaleform::GFx::Value(bNote) };
        menuObj.Invoke(str_SetBookText, 0, params, 2);
        bBookInitialized = true;
    }
    MemoryManager::GetSingleton().Deallocate(text, false);
}
}   // namespace ns_BookMenu_SetBookText
#pragma pop_macro("SF_INLINE")

// @f4 0x141258d00  game/interface/menus/BookMenu.cpp:500
#pragma push_macro("SF_INLINE")
namespace ns_BookMenu_AnimatePageFlip {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// One and two pages.  src: reasoned
extern const double real_3ff0000000000000;
extern const double real_4000000000000000;

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* sound);
}

// What owns an animation graph.  src: PC_PDB_2019 (class name and virtual order)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    // src: PC_PDB_2019 (vtable entry name)
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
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
    // src: modding community (CommonLibF4 name; the slot is reasoned)
    virtual bool GetGraphVariableImplBool(const BSFixedString& variable, bool& value) const;
};
// An owner of one animation graph.  src: PC_PDB_2019 (class name); layout src: reasoned
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
public:
    BSAnimationGraphManager* spAnimationGraphManager;
};

// The graph variable that is set while the page turns (strPageFlipping), and the events that turn it (strNext,
// strPrevious).  src: PC_PDB_2019 (names)
extern BSFixedString strPageFlipping;
extern BSFixedString strNext;
extern BSFixedString strPrevious;

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The menu that shows a book or a note.  src: PC_PDB_2019 (class name and layout)
class BookMenu : public IMenu, public SimpleAnimationGraphManagerHolder {
protected:
    // src: PC_PDB_2019 (bound name)
    void AnimatePageFlip(bool abNextPage);

    uint8_t padF0[0x3b];
    bool bNote;   // +12B
};

// Turns the page forward or back, when no page is turning: the movie turns it first, then the model.
// src: PC_PDB_2019 0x141258d00
void BookMenu::AnimatePageFlip(bool abNextPage)
{
    bool banimating = false;
    GetGraphVariableImplBool(strPageFlipping, banimating);
    if (!banimating) {
        Scaleform::GFx::Value bshouldAnimate;
        Scaleform::GFx::Value pageTurn[1];
        double fpages = bNote ? real_3ff0000000000000 : real_4000000000000000;
        if (!abNextPage) {
            fpages = -fpages;
        }
        pageTurn[0].SetNumber(fpages);
        menuObj.Invoke("TurnPage", &bshouldAnimate, pageTurn, 1);
        if (bshouldAnimate.GetBool()) {
            NotifyAnimationGraphImpl(abNextPage ? strNext : strPrevious);
            if (bNote) {
                UIUtils::PlayMenuSound("ITMNotePageTurn");
            }
        }
    }
}
}   // namespace ns_BookMenu_AnimatePageFlip
#pragma pop_macro("SF_INLINE")

// @f4 0x141258e90  game/interface/menus/BookMenu.cpp:608
namespace ns_BookMenu_PrepareBookText {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    unsigned int QLength() const;

    BSStringPool::Entry* pData;
};


template <class T>
class NiPointer
{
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class NiTexture : public NiObject
{
public:
    BSFixedString m_kName;
};

namespace BSResource
{
    enum ErrorCode : int;   // values unknown; 0 is success
}

namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char* apFilename, NiPointer<NiTexture>& aspTexture, bool, bool, unsigned int, bool, bool, bool);
}

class BSScaleformExternalTexture
{
public:
    bool LoadPNG(const BSFixedString& arPath);
    bool SetTexture(NiTexture* apTexture);

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add();
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

namespace Scaleform
{
    template <class T> class Ptr { T* pTarget; };   // field name is a guess

    namespace GFx
    {
        class Movie;

        class Value
        {
            uint64_t uiUnknown00;   // meaning unknown
            uint64_t uiUnknown08;   // meaning unknown
            uint64_t uiUnknown10;   // meaning unknown
            uint64_t uiUnknown18;   // meaning unknown
        };
    }
}



namespace UserEvents { enum INPUT_CONTEXT_ID : int; }

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
protected:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
    unsigned int AdvanceWithoutRenderCount;   // BSTAtomicValue<unsigned int> in the original
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    unsigned char ucDepthPriority;
    UserEvents::INPUT_CONTEXT_ID eInputContext;
};

class GameMenuBase : public IMenu
{
protected:
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
};

class SimpleAnimationGraphManagerLoadingTask;






class BookMenu : public GameMenuBase, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
protected:
    void GetIMGTagFilename(char* astrBookText, unsigned int auiStrLength, unsigned int auiTagOffset, char* astrFilename);
    void PrepareBookText(char* astrBookText, unsigned __int64 auiStrLength);

    BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator> BookTextures;
    NiNode* spBookModel;               // a NiPointer in the original
    BSGeometry* spTextSpecifierGeom;   // a NiPointer in the original
    unsigned short uiStartAnimating;
    bool bCloseMenu;
    bool bNote;
    bool bBookInitialized;
    unsigned int uiOffsetX;
    unsigned int uiOffsetY;
};

// src: PC_PDB_2019 0x141258e90
void BookMenu::PrepareBookText(char* astrBookText, unsigned __int64 auiStrLength)
{
    bool bInTag = false;
    for (unsigned int i = 0; i < auiStrLength; ++i)
    {
        if (astrBookText[i] == '<')
        {
            if (!bInTag)
                bInTag = true;

            char tagName[4] = { 0 };
            strncpy_s(tagName, 4, astrBookText + i + 1, 3);
            if (strcmp(tagName, "img") == 0)
            {
                char strTexturePath[260] = { 0 };
                NiPointer<NiTexture> sptexture;
                GetIMGTagFilename(astrBookText, (unsigned int)auiStrLength, i, strTexturePath);
                if (strTexturePath[0])
                {
                    unsigned int uiIndex = BookTextures.Add();
                    BSFixedString pathFixedString(strTexturePath);
                    if (pathFixedString.QLength() > 3 && _stricmp("PNG", &strTexturePath[pathFixedString.QLength() - 3]) == 0)
                    {
                        BookTextures[uiIndex].LoadPNG(pathFixedString);
                    }
                    else if (BSTextureDB::Demand(strTexturePath, sptexture, true, false, 0, false, false, true) == 0 && sptexture)
                    {
                        sptexture->m_kName = pathFixedString;
                        BookTextures[uiIndex].SetTexture(NiPointer<NiTexture>(sptexture));
                    }
                }
            }
        }

        if (bInTag)
        {
            if (astrBookText[i] == '>')
                bInTag = false;
            else if (astrBookText[i] == '"')
                astrBookText[i] = '\'';
        }

        if (astrBookText[i] == '\r')
            astrBookText[i] = ' ';
    }
}
}   // namespace ns_BookMenu_PrepareBookText

// @f4 0x141259250  game/interface/menus/BookMenu.cpp:228
namespace ns_BookMenu_LoadBook {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3 &operator=(const NiPoint3 &other) { x=other.x; y=other.y; z=other.z; return *this; }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float newX, float newY, float newZ, float newW) {
    x = newX;
    y = newY;
    z = newZ;
    w = newW;
  }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &o) {
        for (int i = 0; i < 3; i++) {
            row[i] = o.row[i];
        }
        return *this;
    }
};


struct NiColor {
    float r, g, b;
    NiColor(float vr, float vg, float vb) : r(vr), g(vg), b(vb) {}
    NiColor(const NiColor &other) : r(other.r), g(other.g), b(other.b) {}
    NiColor &operator=(const NiColor &other) { r=other.r; g=other.g; b=other.b; return *this; }
};
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    long refCount;
    void Release() { unsigned remaining = _InterlockedDecrement(&refCount); if (remaining == 0) DeleteThis(); }
};
class NiAVObject : public NiObject {
public:
    char objectNet[0x30-sizeof(NiObject)];
    NiMatrix3 rotation;
    NiPoint3 translation;
    float scale;
};
template <class T> struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    ~NiPointer() { if (p) p->Release(); }
    void Set(T *next) {
        T *old = p;
        if (old != next) {
            if (next) _InterlockedIncrement(&next->refCount);
            p = next;
            if (old) old->Release();
        }
    }
};
struct ModelArgs {
    ModelArgs() throw()
        : iLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
          bPerformProcess(true), bCreateFadeNode(true), bLoadTextures(true) {}
    int iLODFadeMult;
    unsigned uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
    unsigned char bFaceGenModel : 1;
    unsigned char bUseErrorMarker : 1;
    unsigned char bPerformProcess : 1;
    unsigned char bCreateFadeNode : 1;
    unsigned char bLoadTextures : 1;
};
struct ModelPathTable { void *slots[7]; const char *(*GetPath)(void *); };
struct InventoryArt { char form[0x68]; ModelPathTable *model; char textureData[0x28]; class BGSMaterialSwap *swap; };
struct Book { char data[0x180]; unsigned offsetX, offsetY; InventoryArt *art; };
extern Book *BookMenu_pBookObject;
extern NiPoint3 BookMenu_BookLoc;
extern NiMatrix3 BookMenu_BookRot;
extern float BookMenu_fScale;
extern bool bSetBookOffsetOverride;
extern unsigned uiBookOffsetX,uiBookOffsetY;
extern class UI3DSceneManager *BSTSingletonSDMBase_pinstanceS_UI3DSceneManager;
struct TextureManager { char state[0x1b0]; unsigned loads; };
extern TextureManager *ImageSpaceManager_pInstance;
class NiUpdateData {
public:
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class SimpleAnimationGraphManagerHolder { char graphState[0x18]; };
struct Rect { float left,top,right,bottom; };
extern float fFPBookViewportX1,fFPBookViewportX2,fFPBookViewportY1,fFPBookViewportY2;
extern float fBookMenuLightPosX_uValue_str,fBookMenuLightPosY_uValue_str,fBookMenuLightPosZ_uValue_str,fBookMenuLightDiffuseX_uValue_str,fBookMenuLightDiffuseY_uValue_str,fBookMenuLightDiffuseZ_uValue_str,fBookMenuLightSpecularX_uValue_str,fBookMenuLightDimmerVal_uValue_str;
extern void NiTexture_SetAllowDegrade(bool aAllowDegrade);
extern int BSModelDB_Demand(char const * apNameText, void * arResult, void * arArgs);
extern class NiObject * NiObject_Clone(NiObject *self);
extern bool SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject(SimpleAnimationGraphManagerHolder *self, class NiAVObject & ar3DForInfo, int aePriority);
extern void BGSModelMaterialSwap_Apply(class NiAVObject * ap3D, class BGSMaterialSwap const * apSwap, float afBaseColorRemappingIndex, float afColorRemappingIndexOverride, void * apRequestOnlyTask);
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData & arData);
extern void UI3DSceneManager_AttachChild_INTERFACE_LIGHT_SCHEME(UI3DSceneManager *self, class NiAVObject * apNewChild, int aeLightScheme);
extern void * Interface3D_Renderer_Create(class BSFixedString const & astrName, int aeDepth, float aFOV, bool aAlwaysRenderWhenEnabled);
extern void Interface3D_Renderer_Enable(void *self, bool aUnhideGeometries);
extern void Interface3D_Renderer_MainScreen_SetBackgroundMode(void *self, int aeMode);
extern void Interface3D_Renderer_MainScreen_SetScreenAttached3D(void *self, class NiAVObject * apRoot3D);
extern void Interface3D_Renderer_Offscreen_SetRenderTargetSize(void *self, int aeSize);
extern void Interface3D_Renderer_Offscreen_SetDisplayMode(void *self, int aeMode, char const * apScreenGeomName, char const * apScreenMaterialName);
extern void Interface3D_Renderer_Offscreen_SetPostEffect(void *self, int aeEffect);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *self, void * pdata, void * presult, char const * name, void * pargs, unsigned __int64 nargs, bool isdobj);
extern void Interface3D_Renderer_MainScreen_AddPointLight(void *self, NiPoint3 aTranslation, NiColor aDiffuse, float aRadius, float afDimmerVal);
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *self, void * val, void * pobj);
struct Value {
    void *iface;
    unsigned type;
    union { double number; void *object; };
    void *DataAux;
    Value(double n) : iface(0),type(5),number(n) {}
    bool Invoke(const char *method, Value *values, unsigned count) const { return Scaleform_GFx_Value_ObjectInterface_Invoke(iface,object,0,method,values,count,(type & 0x8f)==10); }
    bool IsManaged(unsigned bit) const { return ((type >> bit) & 1) != 0; }
    ~Value() {
        if (IsManaged(6)) { Scaleform_GFx_Value_ObjectInterface_ObjectRelease(iface,this,object); iface=0; }
        type=0;
    }
};
struct Renderer { char settings[0x70]; unsigned enabledTargets; };
struct MenuTable { void *slots[18]; void (*SetRenderArea)(void *,Rect &); };
class BookMenu {
    MenuTable *vt;
    char baseMenu[0x18];
    Value menuObj;
    void *movie;
    BSFixedString name;
    char gameMenu[0xe0-0x50];
    SimpleAnimationGraphManagerHolder graphHolder;
    char textureState[0x118-0xf8];
    NiPointer<NiAVObject> spBookModel;
    char bookState[0x10];
    unsigned uiOffsetX,uiOffsetY;
protected:
    void LoadBook();
};
// src: PC_PDB_2019 0x141259250
void BookMenu::LoadBook() {
    NiTexture_SetAllowDegrade(false);
    ModelArgs dbArgs;
    NiPointer<NiAVObject> spdbBook;
    InventoryArt *art = BookMenu_pBookObject ? BookMenu_pBookObject->art : 0;
    if (art)
        BSModelDB_Demand(art->model->GetPath(&art->model), &spdbBook, &dbArgs);
    else
        BSModelDB_Demand("Note01/Note01.nif", &spdbBook, &dbArgs);
    spBookModel.Set(static_cast<NiAVObject *>(NiObject_Clone(spdbBook.p)));
    if (spBookModel.p && BookMenu_pBookObject) {
        SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager_NiAVObject(&graphHolder,*spBookModel.p,IO_TASK_PRIORITY_CRITICAL);
        InventoryArt *currentArt = BookMenu_pBookObject->art;
        if (currentArt) BGSModelMaterialSwap_Apply(spBookModel.p,currentArt->swap,FLT_MAX,FLT_MAX,0);
    }
    spBookModel.p->translation = BookMenu_BookLoc;
    spBookModel.p->scale = BookMenu_fScale < 0.0f ? -BookMenu_fScale : BookMenu_fScale;
    spBookModel.p->rotation = BookMenu_BookRot;
    NiUpdateData update;
    NiAVObject_Update(spBookModel.p, update);
    UI3DSceneManager_AttachChild_INTERFACE_LIGHT_SCHEME(BSTSingletonSDMBase_pinstanceS_UI3DSceneManager,spBookModel.p,ILS_BOOK_MENU);
    Renderer *render = static_cast<Renderer *>(Interface3D_Renderer_Create(name,UIDP_BOOK,0.0f,false));
    if (render && spBookModel.p) {
        Interface3D_Renderer_Enable(render,false);
        Interface3D_Renderer_MainScreen_SetBackgroundMode(render,Interface3D::BG_LIVE);
        Interface3D_Renderer_MainScreen_SetScreenAttached3D(render,spBookModel.p);
        Interface3D_Renderer_Offscreen_SetRenderTargetSize(render,Interface3D::OM_FULL_FRAME_TEXT);
        Interface3D_Renderer_Offscreen_SetDisplayMode(render,2,"Base Page1",0);
        Interface3D_Renderer_Offscreen_SetPostEffect(render,Interface3D::PE_NONE);
        render->enabledTargets=1;
        Rect renderArea = {fFPBookViewportX1,fFPBookViewportX2,fFPBookViewportY1,fFPBookViewportY2};
        if (!bSetBookOffsetOverride && BookMenu_pBookObject) {
            uiBookOffsetX=BookMenu_pBookObject->offsetX;
            uiBookOffsetY=BookMenu_pBookObject->offsetY;
        }
        uiOffsetX=uiBookOffsetX;
        uiOffsetY=uiBookOffsetY;
        Value args[2] = {double(uiOffsetX),double(uiOffsetY)};
        menuObj.Invoke("SetTextOffset",args,2);
        vt->SetRenderArea(this,renderArea);
        NiPoint3 location(fBookMenuLightPosX_uValue_str,fBookMenuLightPosY_uValue_str,fBookMenuLightPosZ_uValue_str);
        NiColor diffuse(fBookMenuLightDiffuseX_uValue_str,fBookMenuLightDiffuseY_uValue_str,fBookMenuLightDiffuseZ_uValue_str);
        Interface3D_Renderer_MainScreen_AddPointLight(render,location,diffuse,fBookMenuLightSpecularX_uValue_str,fBookMenuLightDimmerVal_uValue_str);
    }
    ++ImageSpaceManager_pInstance->loads;
    NiTexture_SetAllowDegrade(true);
}
}   // namespace ns_BookMenu_LoadBook

// @f4 0x141259ec0  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct ArrayAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add();
};


// src: PC_PDB_2019 0x141259ec0
template <>
uint32_t BSTArray<BSScaleformExternalTexture, BSTArrayHeapAllocator>::Add()
{
    ArrayAllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSScaleformExternalTexture));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFF) {
        new (static_cast<BSScaleformExternalTexture*>(data) + index) BSScaleformExternalTexture();
    }
    return index;
}
}   // namespace ns_BSTArray_BSScaleformExternalTexture_BSTArrayHeapAllocator_Add

// @f4 0x14125a030  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class BookMenu : public IMenu {
public:
    // BookMenu::BookMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    BookMenu* BookMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pBookMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a BookMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<BookMenu, &g_pBookMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x138);  // sizeof(BookMenu)
    if (memory) {
        return static_cast<BookMenu*>(memory)->BookMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_BookMenu_g_pBookMenuNameA_CreateMenu

// @f4 0x142ac6840  game/interface/menus/BookMenu.cpp:79
namespace ns_init_fBookMenuLightDimmerVal {
// src: PC_PDB_2019 0x142ac6840: fBookMenuLightDimmerVal. One definition, two functions: its dynamic initializer 0x142ac6840 and its atexit
// destructor 0x142bf05f0.
SettingT<INISettingCollection> fBookMenuLightDimmerVal("fBookMenuLightDimmerVal:Interface", 1.33f);
}   // namespace ns_init_fBookMenuLightDimmerVal

// @f4 0x142ac6c30  game/interface/menus/BookMenu.cpp:64
namespace ns_init_fBookPosWidthPercentage {
// src: PC_PDB_2019 0x142ac6c30: fBookPosWidthPercentage. One definition, two functions: its dynamic initializer 0x142ac6c30 and its atexit
// destructor 0x142bf0830.
SettingT<INISettingCollection> fBookPosWidthPercentage("fBookPosWidthPercentage:Interface", 0.5f);
}   // namespace ns_init_fBookPosWidthPercentage

// @f4 0x142bf04f0
// src: PC_PDB_2019 0x142ac6680: fBookDistance. One definition, two functions: its dynamic initializer 0x142ac6680 and its atexit
// destructor 0x142bf04f0.
SettingT<INISettingCollection> fBookDistance("fBookDistance:Interface", 110.0f);

// @f4 0x142bf0530
// src: PC_PDB_2019 0x142ac66f0: fBookMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142ac66f0 and its atexit
// destructor 0x142bf0530.
SettingT<INISettingCollection> fBookMenuLightDiffuseX("fBookMenuLightDiffuseX:Interface", 1.0f);

// @f4 0x142bf0570
// src: PC_PDB_2019 0x142ac6760: fBookMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142ac6760 and its atexit
// destructor 0x142bf0570.
SettingT<INISettingCollection> fBookMenuLightDiffuseY("fBookMenuLightDiffuseY:Interface", 1.0f);

// @f4 0x142bf05b0
// src: PC_PDB_2019 0x142ac67d0: fBookMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142ac67d0 and its atexit
// destructor 0x142bf05b0.
SettingT<INISettingCollection> fBookMenuLightDiffuseZ("fBookMenuLightDiffuseZ:Interface", 1.0f);

// @f4 0x142bf05f0
namespace ns_atexit_fBookMenuLightDimmerVal {
// src: PC_PDB_2019 0x142ac6840: fBookMenuLightDimmerVal. One definition, two functions: its dynamic initializer 0x142ac6840 and its atexit
// destructor 0x142bf05f0.
SettingT<INISettingCollection> fBookMenuLightDimmerVal("fBookMenuLightDimmerVal:Interface", 1.33f);
}   // namespace ns_atexit_fBookMenuLightDimmerVal

// @f4 0x142bf0630
// src: PC_PDB_2019 0x142ac68b0: fBookMenuLightPosX. One definition, two functions: its dynamic initializer 0x142ac68b0 and its atexit
// destructor 0x142bf0630.
SettingT<INISettingCollection> fBookMenuLightPosX("fBookMenuLightPosX:Interface", 0.0f);

// @f4 0x142bf0670
// src: PC_PDB_2019 0x142ac6920: fBookMenuLightPosY. One definition, two functions: its dynamic initializer 0x142ac6920 and its atexit
// destructor 0x142bf0670.
SettingT<INISettingCollection> fBookMenuLightPosY("fBookMenuLightPosY:Interface", 0.0f);

// @f4 0x142bf06b0
// src: PC_PDB_2019 0x142ac6990: fBookMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142ac6990 and its atexit
// destructor 0x142bf06b0.
SettingT<INISettingCollection> fBookMenuLightPosZ("fBookMenuLightPosZ:Interface", 80.0f);

// @f4 0x142bf06f0
// src: PC_PDB_2019 0x142ac6a00: fBookMenuLightSpecularX. One definition, two functions: its dynamic initializer 0x142ac6a00 and its atexit
// destructor 0x142bf06f0.
SettingT<INISettingCollection> fBookMenuLightSpecularX("fBookMenuLightSpecularX:Interface", 650.0f);

// @f4 0x142bf0730
// src: PC_PDB_2019 0x142ac6a70: fBookMenuLightSpecularY. One definition, two functions: its dynamic initializer 0x142ac6a70 and its atexit
// destructor 0x142bf0730.
SettingT<INISettingCollection> fBookMenuLightSpecularY("fBookMenuLightSpecularY:Interface", 0.0f);

// @f4 0x142bf0770
// src: PC_PDB_2019 0x142ac6ae0: fBookMenuLightSpecularZ. One definition, two functions: its dynamic initializer 0x142ac6ae0 and its atexit
// destructor 0x142bf0770.
SettingT<INISettingCollection> fBookMenuLightSpecularZ("fBookMenuLightSpecularZ:Interface", 0.0f);

// @f4 0x142bf07b0
// src: PC_PDB_2019 0x142ac6b50: fBookOpenTime. One definition, two functions: its dynamic initializer 0x142ac6b50 and its atexit
// destructor 0x142bf07b0.
SettingT<INISettingCollection> fBookOpenTime("fBookOpenTime:Interface", 1000.0f);

// @f4 0x142bf07f0
// src: PC_PDB_2019 0x142ac6bc0: fBookPosHeightPercentage. One definition, two functions: its dynamic initializer 0x142ac6bc0 and its atexit
// destructor 0x142bf07f0.
SettingT<INISettingCollection> fBookPosHeightPercentage("fBookPosHeightPercentage:Interface", 0.5f);

// @f4 0x142bf0830
// src: PC_PDB_2019 0x142ac6c30: fBookPosWidthPercentage. One definition, two functions: its dynamic initializer 0x142ac6c30 and its atexit
// destructor 0x142bf0830.
SettingT<INISettingCollection> fBookPosWidthPercentage("fBookPosWidthPercentage:Interface", 0.5f);

// @f4 0x142bf0870
// src: PC_PDB_2019 0x142ac6ca0: fBookXRotation. One definition, two functions: its dynamic initializer 0x142ac6ca0 and its atexit
// destructor 0x142bf0870.
SettingT<INISettingCollection> fBookXRotation("fBookXRotation:Interface", -25.0f);

// @f4 0x142bf08b0
// src: PC_PDB_2019 0x142ac6d30: fNoteDistance. One definition, two functions: its dynamic initializer 0x142ac6d30 and its atexit
// destructor 0x142bf08b0.
SettingT<INISettingCollection> fNoteDistance("fNoteDistance:Interface", 36.0f);
