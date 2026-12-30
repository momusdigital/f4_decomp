// Functions of game/interface/menus/GameMenuBase in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/ApplyColorUpdateEvent.h"

// @f4 0x140b324e0  game/interface/menus/GameMenuBase.cpp:23
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameMenuBase_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);
    void* pData;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();   // Q14: nothrow, as for IMenu()
    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase() throw();   // Q14: nothrow, as for IMenu()
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTOptional
{
public:
    BSTOptional() : bInitialized(false) {}
    T Value;
    bool bInitialized;
};

struct HUDModeType { BSFixedString Name; };

class SWFToCodeFunctionHandler
{
public:
    virtual void Func_SWFToCodeFunctionHandler();
    uint64_t unk08;
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    IMenu() throw();   // Q14: nothrow keeps the frame without unwind states
    virtual void Func_IMenu();
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie_pObject;
    BSFixedString MenuName;     // 48
    uint64_t MenuName_pData;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

class ButtonHintBar { public: virtual void Func_ButtonHintBar(); };
struct UIShaderFXInfo { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; };

struct UIStrings
{
    uint64_t unk00;
    uint64_t unk08;
    BSFixedString GameMenuBaseName;   // 10
};
extern UIStrings* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;

class GameMenuBase : public IMenu
{
protected:
    GameMenuBase();
public:
    virtual void Func_GameMenuBase();

    BSTArray<BSGFxShaderFXTarget*, BSTArrayHeapAllocator> ShaderFXObjectsA;                                   // 70
    BSGFxShaderFXTarget* pFilterHolder;                                                        // 88
    ButtonHintBar* pButtonHintBar_mc;                                                          // 90
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> CachedColorFXInfosA;                 // 98
    BSTArray<UIShaderFXInfo, BSTAlignedHeapArrayAllocatorBase> CachedBackgroundFXInfosA;            // b0
    BSReadWriteLock CachedQuadsLock;                                                                           // c8
    BSTOptional<HUDModeType> MenuHUDMode;                                                                      // d0
};

// src: PC_PDB_2019 0x140b324e0
GameMenuBase::GameMenuBase() : pFilterHolder(0), pButtonHintBar_mc(0)
{
    MenuName = BSTSingletonSDMBase_pinstanceS_FlatScreenModel->GameMenuBaseName;
}
}   // namespace ns_GameMenuBase_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b32870  game/interface/menus/GameMenuBase.cpp:43
namespace ns_GameMenuBase_CacheShaderFXQuadsForRenderer_Impl {

// Holds a write lock for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Empties the array, keeping its buffer.
    void clear()
    {
        if (Allocator::data)
            size = 0;
    }
};

struct UIShaderFXInfo;

// The game's arrays use a 16-byte aligned heap allocator with the same layout as the shared heap allocator.
typedef BSTArray<UIShaderFXInfo, BSTArrayHeapAllocator> UIShaderFXInfoArray;

// src: PC_PDB_2019 (GameMenuBase: its shader effect quads at 0x98 and 0xb0, their lock at 0xc8)
class GameMenuBase
{
public:
    virtual ~GameMenuBase();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();

private:
    virtual void AppendShaderFXInfos(UIShaderFXInfoArray& arQuads, UIShaderFXInfoArray& arBackgroundQuads) const;   // slot 19 (+0x98)

protected:
    virtual bool CacheShaderFXQuadsForRenderer_Impl();

    char cData08[0x98 - 8];
    UIShaderFXInfoArray kShaderFXQuads;             // 0x98
    UIShaderFXInfoArray kShaderFXBackgroundQuads;   // 0xb0
    BSReadWriteLock kShaderFXLock;                  // 0xc8
};

// Gathers the menu's shader effect quads for the renderer; true when there are any.
// src: PC_PDB_2019 0x140b32870
bool GameMenuBase::CacheShaderFXQuadsForRenderer_Impl()
{
    BSAutoWriteLock kLock(&kShaderFXLock);
    kShaderFXQuads.clear();
    kShaderFXBackgroundQuads.clear();
    AppendShaderFXInfos(kShaderFXQuads, kShaderFXBackgroundQuads);
    return kShaderFXQuads.size != 0 || kShaderFXBackgroundQuads.size != 0;
}
}   // namespace ns_GameMenuBase_CacheShaderFXQuadsForRenderer_Impl

// @f4 0x140b32c00  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_ButtonHintBar_BSGFxShaderFXTarget_char {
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

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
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

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // The game's heap for its movie objects.  src: reasoned (the allocation in make_unique_ptr)
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

    // Makes a T from the argument and gives it to the pointer.  src: PC_PDB_2019 (bound name)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& first, B& second);

    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

enum BSEventNotifyControl {
    kContinue = 0,
};


// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&data[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&data[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD's button hints.  src: PC_PDB_2019 (class name); size src: reasoned (the allocation)
class ButtonHintBar : public BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    ButtonHintBar(const Scaleform::GFx::Value& value, const char* name);

    uint8_t padB0[0x28];
};

// src: PC_PDB_2019 0x140b32c00
template <>
void BSGFxObject::make_unique_ptr<ButtonHintBar, BSGFxShaderFXTarget, char*>(std::unique_ptr<ButtonHintBar>& pointer,
                                                                           BSGFxShaderFXTarget& first, char*& second)
{
    pointer = std::unique_ptr<ButtonHintBar>(new ButtonHintBar(first, second));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_ButtonHintBar_BSGFxShaderFXTarget_char

// @f4 0x142a83e40  game/interface/menus/GameMenuBase.cpp:14
namespace ns_init_bShowShaderQuads {
// src: PC_PDB_2019 0x142a83e40: bShowShaderQuads. One definition, two functions: its dynamic initializer 0x142a83e40 and its atexit
// destructor 0x142bcc340.
SettingT<INISettingCollection> bShowShaderQuads("bShowShaderQuads:Interface", false);
}   // namespace ns_init_bShowShaderQuads

// @f4 0x142bcc340
// src: PC_PDB_2019 0x142a83e40: bShowShaderQuads. One definition, two functions: its dynamic initializer 0x142a83e40 and its atexit
// destructor 0x142bcc340.
SettingT<INISettingCollection> bShowShaderQuads("bShowShaderQuads:Interface", false);
