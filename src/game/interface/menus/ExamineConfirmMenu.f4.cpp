// Functions of game/interface/menus/ExamineConfirmMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <memory>
#include "shared/IMenu.h"
#include "shared/BSInputEventUser.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "types/TESFullName.h"
#include "types/BSFixedStringCS.h"

// @f4 0x140b14dc0  game/interface/menus/ExamineConfirmMenu.cpp:69
#pragma push_macro("LocalBSInputEventUser")
#pragma push_macro("LocalBSScaleformManager")
#pragma push_macro("LocalExamineConfirmMenu")
#pragma push_macro("ExamineConfirmMenu_ctor")
#pragma push_macro("LocalGameMenuBase")
#pragma push_macro("LocalIMenu")
#pragma push_macro("LocalMovie")
#pragma push_macro("LocalPtr")
#pragma push_macro("LocalSWFToCodeFunctionHandler")
#pragma push_macro("LocalScaleModeType")
#pragma push_macro("LocalValue")
namespace ns_ExamineConfirmMenu_ctor {
// addr: 0x140b14dc0
// src: RTTI, PC_PDB_2019 0x140b14dc0

#define LocalValue Value
#define LocalPtr Ptr
#define LocalScaleModeType ScaleModeType
#define LocalMovie Movie
#define LocalGameMenuBase GameMenuBase
#define LocalIMenu IMenu
#define LocalBSScaleformManager BSScaleformManager
#define LocalSWFToCodeFunctionHandler SWFToCodeFunctionHandler
#define LocalBSInputEventUser BSInputEventUser
#define LocalExamineConfirmMenu ExamineConfirmMenu
#define ExamineConfirmMenu_ctor ExamineConfirmMenu

// ExamineConfirmMenu constructor: runs the base constructor, clears the confirm value,
// sets the menu flags, loads the movie and plays the popup sound.

namespace Scaleform {
template <class T> class LocalPtr { public: T* pObject; };
namespace GFx {
class LocalMovie {
public:
    enum LocalScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder };
};
class LocalValue {
public:
    LocalValue() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    uint32_t pad;
    void* mValue;
};
} }

class LocalSWFToCodeFunctionHandler {
public:
    virtual ~LocalSWFToCodeFunctionHandler();
    uint64_t refCount;
};

class LocalBSInputEventUser {
public:
    virtual ~LocalBSInputEventUser();
    uint64_t inputEventHandlingEnabled;
};

class LocalIMenu : public LocalSWFToCodeFunctionHandler, public LocalBSInputEventUser {
public:
    uint8_t unk20[0x40 - 0x20];
    Scaleform::LocalPtr<Scaleform::GFx::LocalMovie> uiMovie;
    uint8_t unk48[0x58 - 0x48];
    uint32_t menuFlags;
    uint8_t unk5c[0x64 - 0x5c];
    uint8_t depthPriority;
    uint8_t unk65[0x70 - 0x65];
};

class LocalGameMenuBase : public LocalIMenu {
public:
    uint8_t unk70[0xe0 - 0x70];
protected:
    LocalGameMenuBase();
};

class LocalBSScaleformManager {
public:
    bool LoadMovie(LocalIMenu& arMenu, Scaleform::LocalPtr<Scaleform::GFx::LocalMovie>& arMovie, const char* apFileName, const char* apPathToMenu, Scaleform::GFx::LocalMovie::LocalScaleModeType aScaleMode, float afBackgroundAlpha);
};

namespace UIUtils { void PlayMenuSound(const char* apSoundName); }

extern LocalBSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern uint8_t nsExamineConfirmMenu_LastResult;

class LocalExamineConfirmMenu : public LocalGameMenuBase {
public:
    Scaleform::GFx::LocalValue ConfirmObj;
    uint8_t unk100[0x20];
    ExamineConfirmMenu_ctor();
    virtual ~LocalExamineConfirmMenu();
};

LocalExamineConfirmMenu::ExamineConfirmMenu_ctor()
{
    menuFlags |= 0x8419;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "ExamineConfirmMenu", "root1.Menu_mc", Scaleform::GFx::Movie::SM_NoBorder, 0.0f);
    depthPriority = 0x11;
    nsExamineConfirmMenu_LastResult = 0;
    UIUtils::PlayMenuSound("UIMenuPopUpGeneric");
}
}   // namespace ns_ExamineConfirmMenu_ctor
#pragma pop_macro("LocalBSInputEventUser")
#pragma pop_macro("LocalBSScaleformManager")
#pragma pop_macro("LocalExamineConfirmMenu")
#pragma pop_macro("ExamineConfirmMenu_ctor")
#pragma pop_macro("LocalGameMenuBase")
#pragma pop_macro("LocalIMenu")
#pragma pop_macro("LocalMovie")
#pragma pop_macro("LocalPtr")
#pragma pop_macro("LocalSWFToCodeFunctionHandler")
#pragma pop_macro("LocalScaleModeType")
#pragma pop_macro("LocalValue")

// @f4 0x140b15730  game/interface/menus/ExamineConfirmMenu.cpp:138



namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pthis, Value* presult, const char* pmethodName, const Value* pargs, size_t argCount,
                    bool isDObj) throw();
        void ObjectAddRef(Value* pval, void* pobj) throw();
        void ObjectRelease(Value* pval, void* pobj) throw();
    };

    Value() : pOI(0), Type(0) {}
    Value(const char* s) : pOI(0), Type(6) { String = s; }
    Value(uint32_t u) : pOI(0), Type(4) { UInt = u; }
    ~Value() {
        if (IsRefCounted()) {
            pOI->ObjectRelease(this, pObj);
            pOI = 0;
        }
        Type = 0;
    }

    Value& operator=(const Value& o) {
        if (IsRefCounted()) {
            pOI->ObjectRelease(this, pObj);
            pOI = 0;
        }
        Type = o.Type;
        pObj = o.pObj;
        extra = o.extra;
        if (o.IsRefCounted()) {
            pOI = o.pOI;
            pOI->ObjectAddRef(this, pObj);
        }
        return *this;
    }

    bool IsRefCounted() const { return ((Type >> 6) & 1) != 0; }

    ObjectInterface* pOI;
    uint32_t Type;
    union {
        const char* String;
        uint32_t UInt;
        void* pObj;
    };
    void* extra;
};

}  // namespace GFx
}  // namespace Scaleform

typedef Scaleform::GFx::Value GFxValue;

struct ExamineComponent {
    TESForm* form;
    uint32_t count;
};

// Lambda closure: outer is the captured pointer chain, owner holds the movie value at +0xe0.
struct ExamineConfirmClosure {
    char** outer;
    char* owner;

    int operator()(const ExamineComponent& aComponent) const;
};

// src: reasoned name; PC_PDB_2019 0x140b15730 names this the operator() of a lambda that adds a component source
int ExamineConfirmClosure::operator()(const ExamineComponent& aComponent) const {
    GFxValue args[4];
    args[0] = GFxValue(reinterpret_cast<const BSFixedStringCS*>(*outer + 0x20)->QString());
    args[1] = 1u;
    args[2] = GFxValue(TESFullName::GetFullName(aComponent.form));
    args[3] = aComponent.count;

    GFxValue& host = *reinterpret_cast<GFxValue*>(owner + 0xe0);
    const bool isObject = (host.Type & 0x8f) == 0x0a;
    host.pOI->Invoke(host.pObj, 0, "AddComponentSource", args, 4, isObject);
    return 1;
}

// @f4 0x140b15a70  game/interface/menus/ExamineConfirmMenu.cpp:155
namespace ns_ExamineConfirmMenu_lambda_fb438109_operator_call {
extern const char str_empty[];

class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiStart);
}

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectAddRef(Value* apValue, void* apData);
        void ObjectRelease(Value* apValue, void* apData);
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs,
                    bool abIsDisplayObject);
    };

    enum ValueType
    {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion
    {
        unsigned int UInt;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int auiValue) : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = auiValue; }
    Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }
    Value(const Value& arSource)
        : pObjectInterface(0), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
    {
        if (arSource.IsManagedValue())
        {
            pObjectInterface = arSource.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }
    const Value& operator=(const Value& arSource)
    {
        if (this != &arSource)
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = arSource.Type;
            mValue = arSource.mValue;
            DataAux = arSource.DataAux;
            if (arSource.IsManagedValue())
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }
        }
        return *this;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiNumArgs)
    {
        return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiNumArgs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

// Hash map with the members this lookup reads; fields named uiUnknown are guesses.
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned int uiUnknown08;       // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    unsigned __int64 uiAllocator;   // meaning unknown (allocator state)
    Entry* pTable;
};

struct ComponentSourceData   // src: reasoned
{
    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    BSTHashMap<const TESForm*, unsigned int, BSTDefaultScatterTable> Counts;   // +0x28
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};



namespace Scaleform
{
    template <class T> class Ptr { T* pObject; };
    namespace GFx { class Movie; }
}

// Menu member names are inferred from their use.
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    unsigned int menuFlags;
    unsigned int uiUnknown5C;   // meaning unknown
    unsigned int uiUnknown60;   // meaning unknown
    unsigned char uiUnknown64;  // meaning unknown
    unsigned int uiUnknown68;   // meaning unknown
};

class ButtonHintBar;
struct UIShaderFXInfo;

class GameMenuBase : public IMenu
{
public:
    BSTArray<BSGFxShaderFXTarget*> shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    ButtonHintBar* buttonHintBar;
    BSTArray<UIShaderFXInfo> shaderFXInfos;
    BSTArray<UIShaderFXInfo> backgroundFXInfos;
    unsigned __int64 uiShaderFXLock;   // a BSReadWriteLock in the original
    BSFixedString hudMode;
    bool hasHUDMode;
};

class ExamineConfirmMenu : public GameMenuBase
{
public:
    Scaleform::GFx::Value ComponentList;   // +0xE0 // src: reasoned
};

namespace BSContainer
{
    enum ForEachResult   // src: reasoned
    {
        FER_Stop = 0,
        FER_Continue = 1
    };
}

struct lambda_fb438109b76026087756d29d044119a2   // src: PC_PDB_2019 0x140b15a70
{
    ComponentSourceData** ppData;
    ExamineConfirmMenu* pMenu;

    BSContainer::ForEachResult operator()(const TESForm* apForm, unsigned int aNeeded) const;
};

// src: PC_PDB_2019 0x140b15a70
BSContainer::ForEachResult lambda_fb438109b76026087756d29d044119a2::operator()(const TESForm* apForm, unsigned int aNeeded) const
{
    if (apForm->IsBoundObject())
    {
        Scaleform::GFx::Value args[5];
        args[0] = str_empty;
        args[1] = 1u;
        args[2] = TESFullName::GetFullName(apForm);
        args[3] = aNeeded;
        unsigned int uiCount = 0;
        (*ppData)->Counts.GetAtImpl(apForm, uiCount);
        args[4] = uiCount;
        pMenu->ComponentList.Invoke("AddComponentSource", 0, args, 5);
    }
    return BSContainer::FER_Continue;
}
}   // namespace ns_ExamineConfirmMenu_lambda_fb438109_operator_call

// @f4 0x140b16ed0
namespace ns_ExamineConfirmMenu_InitDataScrap_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    void* pData;
};

class TESBoundObject;

namespace ExamineConfirmMenu {

class InitData
{
public:
    virtual ~InitData() {}

    BSFixedString sConfirmText;
    BSFixedStringCS sItemName;
    int eType;
};

class __declspec(novtable) InitDataScrap : public InitData
{
public:
    virtual ~InitDataScrap();

    BSFixedStringCS ScrapSourceName;
    BSTArray<TESBoundObject*> ScrapResultsA;
};

// src: PC_PDB_2019 0x140b16ed0
InitDataScrap::~InitDataScrap()
{
}

}
}   // namespace ns_ExamineConfirmMenu_InitDataScrap_dtor

// @f4 0x140b17220  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_CreateMenu {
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
class ExamineConfirmMenu : public IMenu {
public:
    // ExamineConfirmMenu::ExamineConfirmMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ExamineConfirmMenu* ExamineConfirmMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pExamineConfirmMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ExamineConfirmMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<ExamineConfirmMenu, &g_pExamineConfirmMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x100);  // sizeof(ExamineConfirmMenu)
    if (memory) {
        return static_cast<ExamineConfirmMenu*>(memory)->ExamineConfirmMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_ExamineConfirmMenu_g_pExamineConfirmMenuNameA_CreateMenu
