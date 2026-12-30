// Functions of game/interface/menus/Workshop_CaravanMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSScript_IVirtualMachine.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include <memory>
#include "TESForm.h"
#include "shared/IMenu.h"
#include "shared/BSInputEventUser.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "BSTEventSink.h"
#include "types/BGSKeyword.h"
#include "types/BGSListForm.h"
#include "types/BGSLocation.h"
#include "types/IUIMessageData.h"
#include "types/HUDModeType.h"
#include "BSTArray_inst.h"
#include "enums/BackgroundColorTypes.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140c00ab0  game/interface/menus/Workshop_CaravanMenu.cpp:305
namespace ns_Workshop_CaravanMenu_ctor {

namespace Scaleform {
template<class T> class Ptr { T* pObject; };
namespace GFx {
class Movie {
public:
    enum ScaleModeType : int;
};
class Value {
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    enum ValueType : int;
    ValueType Type;
    union ValueUnion { void* pData; } mValue;
    uint64_t DataAux;
};
}
}
class Value : public Scaleform::GFx::Value {};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
private:
    long RefCount;
};
// Menu member names are inferred from their use.
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    Value menuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;
    BSFixedString customRendererName;
    BSFixedString menuName;
    unsigned menuFlags;
    unsigned uiUnknown5C; // meaning unknown
    unsigned uiUnknown60; // meaning unknown
    unsigned char uiUnknown64; // meaning unknown
    unsigned uiUnknown68; // meaning unknown
};

enum HUDColorTypes { kMenuColor = 2 };
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    void CreateAndSetFiltersToHUD(HUDColorTypes color, float brightness);
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Push(T item) {
        BSTArrayAllocatorFunctor<Allocator> alloc(this);
        unsigned index = AddUninitialized(alloc, this->capacity, sizeof(T));
        new (static_cast<T*>(this->data) + index) T(item);
    }
};

class BSScaleformManager;
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
class BSScaleformManager {
public:
    static BSScaleformManager* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BSScaleformManager; }
    bool LoadMovie(IMenu&, Scaleform::Ptr<Scaleform::GFx::Movie>&, const char*, const char*,
                   Scaleform::GFx::Movie::ScaleModeType, float);
};
namespace InterfaceStrings { const BSFixedString& QWorkshop_CaravanMenu(); }
namespace HUDMode { const HUDModeType& QWorkshopCaravanMode(); }
extern void SendHUDMessage_PushHudMode(const HUDModeType& mode); // SendHUDMessage::PopHudMode

template<unsigned Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};
template<unsigned Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
public:
    void* data;
    unsigned capacity;
};

class GameMenuBase : public IMenu {
protected:
    GameMenuBase();
    virtual ~GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget&, const char*, HUDColorTypes);
    BSTArray<BSGFxShaderFXTarget*> shaderFXObjects;
    BSGFxShaderFXTarget* filterHolder;
    class ButtonHintBar* buttonHintBar;
    BSTArray<struct UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> shaderFXInfos;
    BSTArray<struct UIShaderFXInfo, BSTAlignedHeapArrayAllocator<16>::Allocator> backgroundFXInfos;
    BSReadWriteLock shaderFXLock;
    BSFixedString hudMode;
    bool hasHUDMode;
};

enum UI_MESSAGE_TYPE : int;
class UIMessage {
protected:
    UIMessage();
    virtual ~UIMessage();
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};
namespace BSScript { class IVirtualMachine; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
private:
    T* pPtr;
};
template<class Char, int Max, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

template<unsigned Bits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
private:
    unsigned uiHandle;
};
class TESObjectREFR;
template<class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle { Handle handle; };

namespace nsWS_Caravan {
// Payload member names are inferred from ShowMenu.
class MessageData : public UIMessage {
public:
    MessageData() { Clear(); }
    virtual ~MessageData();
    void Clear();
private:
    BSPointerHandle<TESObjectREFR> refHandle;
    const BGSKeyword* keyword;
    const BGSListForm* firstList;
    const BGSListForm* secondList;
    const BGSLocation* location;
    BSTSmartPointer<BSScript::IVirtualMachine> vm;
    unsigned stackID;
    BSStringT<char, -1, DynamicMemoryManagementPol> text;
    bool uiUnknown60; // meaning unknown
    bool uiUnknown61; // meaning unknown
    bool uiUnknown62; // meaning unknown
    bool uiUnknown63; // meaning unknown
    bool uiUnknown64; // meaning unknown
};
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t, unsigned, bool);
protected:
    static void UpdateInitState(char*, unsigned*);
};

class Workshop_CaravanMenu : public GameMenuBase {
public:
    Workshop_CaravanMenu(const UIMessage&);
    virtual ~Workshop_CaravanMenu();
    class FXWorkshopCaravanMenu : public BSGFxShaderFXTarget {
    public:
        FXWorkshopCaravanMenu(const Value&);
    };
private:
    nsWS_Caravan::MessageData CurrData;
};

// src: PC_PDB_2019 0x140c00ab0
Workshop_CaravanMenu::Workshop_CaravanMenu(const UIMessage&)
{
    menuFlags |= 0x8848409;
    const char* movieName = InterfaceStrings::QWorkshop_CaravanMenu().QString();
    BSScaleformManager::GetSingleton()->LoadMovie(*this, uiMovie, movieName,
                             "root1", static_cast<Scaleform::GFx::Movie::ScaleModeType>(2), 0.0f);
    SendHUDMessage_PushHudMode(HUDMode::QWorkshopCaravanMode());
    // Size of the complete FX object, including its four embedded shader targets.
    void* storage = MemoryManager::GetSingleton().Allocate(0x370, 0, false);
    BSGFxShaderFXTarget* replacement = new (storage) FXWorkshopCaravanMenu(menuObj);
    if (replacement != filterHolder) {
        delete filterHolder;
        filterHolder = replacement;
    }
    BSGFxShaderFXTarget* target = filterHolder;
    target->CreateAndSetFiltersToHUD(kMenuColor, 1.0f);
    shaderFXObjects.Push(target);
    SetUpButtonBar(*target, "ButtonHintBar_mc", kMenuColor);
}
}   // namespace ns_Workshop_CaravanMenu_ctor

// @f4 0x140c00cb0  game/interface/menus/Workshop_CaravanMenu.cpp:332
namespace ns_Workshop_CaravanMenu_ProcessMessage {
enum UI_MESSAGE_RESULTS
{
    UI_MESSAGE_RESULTS_0 = 0
};

namespace nsWS_Caravan
{
    class MessageData
    {
    public:
        uint8_t pad[0x18];
        void CopyData(MessageData* apOther);
    };
}

class UIMessage
{
public:
    virtual void v0();
    virtual void v1();
    virtual nsWS_Caravan::MessageData* GetData();
    uint64_t Menu;
    uint32_t eType;
};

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
                void ObjectRelease(Value* pval, void* pdata);
                bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj);
                bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, uint64_t nargs, bool isdobj);
            };

            ObjectInterface* pObjectInterface;
            uint32_t Type;
            void* pData;
            uint64_t DataAux;

            Value(const char* ps)
                : pObjectInterface(0)
                , Type(6)
                , pData(const_cast<char*>(ps))
            {}

            bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }

            ~Value()
            {
                if (IsManagedValue())
                {
                    pObjectInterface->ObjectRelease(this, pData);
                    pObjectInterface = 0;
                }
                Type = 0;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0xa; }

            bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, uint64_t nargs = 0)
            {
                return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
            }

            bool SetMember(const char* name, const Value& val)
            {
                return pObjectInterface->SetMember(pData, name, val, IsDisplayObject());
            }
        };
    }
}


template <class CharT, int Size, class Policy>
class BSStringT
{
public:
    const CharT* pData;
    uint32_t uiLen;
    bool Set(const CharT* apStr, uint64_t auiLen = 0);
    const CharT* c_str() const { return pData ? pData : ""; }
};




template <class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = 0; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle
{
public:
    Handle handle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arOut);
};

int FormatTextBuffer(char* apBuf, uint64_t auiSize, const char* apFmt, ...);

extern "C" const char* sWNPCConfirmDefault_uValue_str;
extern "C" const char* sWNPCSendTo_uValue_str;

class IMenu
{
public:
    virtual ~IMenu();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad8[0x18];
    Scaleform::GFx::Value menuObj;
};

class Workshop_CaravanMenu : public IMenu
{
public:
    uint8_t pad40[0xa0];
    nsWS_Caravan::MessageData CurrData;
    BSPointerHandle<TESObjectREFR> refHandle;
    uint8_t padFC[0x34];
    BSStringT<char, -1, DynamicMemoryManagementPol> confirmStr;
    uint8_t pad140[2];
    bool bSkipHeader;

    // src: PC_PDB_2019 0x140c00cb0
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// src: PC_PDB_2019 0x140c00cb0
UI_MESSAGE_RESULTS Workshop_CaravanMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = UI_MESSAGE_RESULTS_0;
    switch (arMessage.eType)
    {
    case UIMT_SHOW:
    {
        CurrData.CopyData(arMessage.GetData());
        menuObj.Invoke("onShowMenu");

        if (strlen(confirmStr.c_str()) == 0)
            confirmStr.Set(sWNPCConfirmDefault_uValue_str, 0);

        Scaleform::GFx::Value arg(confirmStr.c_str());
        menuObj.SetMember("confirmMessage", arg);

        NiPointer<TESObjectREFR> spscriptNPCRef;
        {
            TESObjectREFR* pRaw = 0;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(refHandle, reinterpret_cast<NiPointer<TESObjectREFR>&>(pRaw));
            spscriptNPCRef.m_pObject = pRaw;
        }
        if (spscriptNPCRef.m_pObject)
        {
            char headerText[260] = { 0, 0 };
            if (!bSkipHeader)
            {
                const char* fmt = sWNPCSendTo_uValue_str;
                FormatTextBuffer(headerText, 260, fmt, spscriptNPCRef.m_pObject->GetDisplayFullName());
            }

            menuObj.SetMember("headerText", Scaleform::GFx::Value(headerText));
        }
        break;
    }
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }

    return result;
}
}   // namespace ns_Workshop_CaravanMenu_ProcessMessage

// @f4 0x140c00f70  game/interface/menus/Workshop_CaravanMenu.cpp:384
namespace ns_Workshop_CaravanMenu_Call {
// src: PC_PDB_2019 0x140c00f70

class TESForm {
public:
  static TESForm* GetFormByNumericID(uint32_t auiID);
};
class BGSLocation : public TESForm {};

namespace Scaleform {
namespace GFx {

class Value {
public:
  enum ValueType { VT_Int = 3, VTC_ManagedBit = 0x40 };

  class ObjectInterface {
  public:
    bool RemoveElements(void* apData, uint32_t auiIndex, int aiCount);
    void ObjectAddRef(Value* apValue, void* apData);
    void ObjectRelease(Value* apValue, void* apData);
  };

  union ValueUnion {
    uint32_t UIValue;
    int IValue;
    void* pData;
  };

  Value(const Value& aOther) : pObjectInterface(0), Type(aOther.Type), mValue(aOther.mValue), DataAux(aOther.DataAux) {
    if (aOther.IsManagedValue()) {
      pObjectInterface = aOther.pObjectInterface;
      pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
  }
  ~Value() {
    if (IsManagedValue())
      pObjectInterface->ObjectRelease(this, mValue.pData);
  }

  bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
  uint32_t GetUInt() const { return mValue.UIValue; }
  void ClearElements() { pObjectInterface->RemoveElements(mValue.pData, 0, -1); }
  __forceinline void SetInt(int aiValue) {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue.pData);
      pObjectInterface = 0;
    }
    Type = VT_Int;
    mValue.IValue = aiValue;
  }

  ObjectInterface* pObjectInterface;  // 0x00
  uint32_t Type;                      // 0x08
  ValueUnion mValue;                  // 0x10
  uint64_t DataAux;                   // 0x18
};

namespace FunctionHandler {
struct Params {
  Value* pRetVal;
  void* pMovie;
  Value* pThis;
  Value* pArgsWithThisRef;
  Value* pArgs;
  unsigned int ArgCount;
  void* pUserData;
};
}
}
}



template <int N, int M>
class BSUntypedPointerHandle {};



template <class T, class M>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

template <class M>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {};

namespace TESObjectREFR_Events {
void SendWNPCTransferEvent(
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arRef,
    const BGSLocation* apLocation, const BGSKeyword* apKeyword);
}

namespace BSScript {
class Variable {
public:
  ~Variable() { Cleanup(); }
  static const Variable& QNoneValue();

  uint64_t uiType;
  uint64_t uiValue;

private:
  void Cleanup();
};

class IVirtualMachine {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void ReturnLatentValue(uint32_t auiStackID, const Variable& arValue);
};
}

void BSScript_Internal_CreateVarFromValue_BGSLocation_Workshop_CaravanMenu(BSScript::Variable& arResult, BGSLocation* apLocation, BSScript::IVirtualMachine* apVM);

__forceinline BSScript::Variable ToVariable(BGSLocation* apLocation, BSScript::IVirtualMachine* apVM) {
  BSScript::Variable result;
  BSScript_Internal_CreateVarFromValue_BGSLocation_Workshop_CaravanMenu(result, apLocation, apVM);
  return result;
}

enum UI_MESSAGE_TYPE { UIMSG_HIDE = 3 };

class UIMessageQueue {
public:
  void AddMessage(const BSFixedString& arName, UI_MESSAGE_TYPE aeType);
};

namespace InterfaceStrings {
const BSFixedString& QWorkshop_CaravanMenu();
}

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

class Workshop_CaravanMenu;
struct lambda_830a8caa0c7b4d97ea59150812389743 {
  lambda_830a8caa0c7b4d97ea59150812389743(Workshop_CaravanMenu* apMenu, int& arCount, Scaleform::GFx::Value& arList)
      : pMenu(apMenu), pCount(&arCount), pList(&arList) {}

  Workshop_CaravanMenu* pMenu;
  int* pCount;
  Scaleform::GFx::Value* pList;
};

template <class T>
class BSTSmartPointer {
public:
  T* operator->() const { return pPtr; }
  operator bool() const { return pPtr != 0; }
  T* get() const { return pPtr; }
  T* pPtr;
};

namespace nsWS_Caravan {
class MessageData {
public:
  char pad00[0x18];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActor;  // 0x18
  char pad1c[4];
  BGSKeyword* pKeyword;                                                    // 0x20
  char pad28[0x18];
  BSTSmartPointer<BSScript::IVirtualMachine> pVM;                         // 0x40
  uint32_t uiStackID;                                                      // 0x48
};

template <class F>
void ForEachValidWorkshop(MessageData& arData, F aFunctor);
}

class Workshop_CaravanMenu {
public:
  virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

  char pad08[0xe0 - 8];
  nsWS_Caravan::MessageData CurrData;  // 0xE0
};

void Workshop_CaravanMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params) {
  switch (static_cast<uint32_t>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
      if (params.ArgCount == 1) {
        Scaleform::GFx::Value entryList(params.pArgs[0]);
        entryList.ClearElements();
        int highlightIdx = 0;
        nsWS_Caravan::ForEachValidWorkshop(CurrData, lambda_830a8caa0c7b4d97ea59150812389743(this, highlightIdx, entryList));
        params.pRetVal->SetInt(highlightIdx);
      }
      break;
    case 1:
      if (params.ArgCount == 1) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spscriptRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(CurrData.hActor, spscriptRef);
        BGSLocation* pLocation = static_cast<BGSLocation*>(TESForm::GetFormByNumericID(params.pArgs[0].GetUInt()));
        TESObjectREFR_Events::SendWNPCTransferEvent(spscriptRef, pLocation, CurrData.pKeyword);
        BSScript::IVirtualMachine* pVM = CurrData.pVM.get();
        if (pVM) {
          pVM->ReturnLatentValue(CurrData.uiStackID, ToVariable(pLocation, pVM));
        }
        UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        pQueue->AddMessage(InterfaceStrings::QWorkshop_CaravanMenu(), UIMSG_HIDE);
      }
      break;
    case 2: {
      if (CurrData.pVM)
        CurrData.pVM->ReturnLatentValue(CurrData.uiStackID, BSScript::Variable::QNoneValue());
      UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        pQueue->AddMessage(InterfaceStrings::QWorkshop_CaravanMenu(), UIMSG_HIDE);
      break;
    }
  }
}
}   // namespace ns_Workshop_CaravanMenu_Call

// @f4 0x140c011c0  game/interface/menus/Workshop_CaravanMenu.cpp:292
namespace ns_Workshop_CaravanMenu_FXWorkshopCaravanMenu_ctor {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, object);
}

GFxValue* BSGFxObject_GetMember(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;


class BSGFxShaderFXTarget_ctor_Scaleform_Value_;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_ctor_Scaleform_Value_* display) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_ctor_Scaleform_Value_** data =
            static_cast<BSGFxShaderFXTarget_ctor_Scaleform_Value_**>(allocator.data);
        BSGFxShaderFXTarget_ctor_Scaleform_Value_** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_ctor_Scaleform_Value_
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_ctor_Scaleform_Value_(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};


void BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(BSGFxShaderFXTarget_ctor_Scaleform_Value_*, unsigned, float);
extern const float real_3f800000;

extern const char str_BracketContainer_mc[], str_CaravanList_mc[], str_ConfirmMessage_tf[], str_Header_tf[];

namespace Workshop_CaravanMenu {
class FXWorkshopCaravanMenu : public BSGFxShaderFXTarget_ctor_Scaleform_Value_ { // src: named vtables
public:
    FXWorkshopCaravanMenu(const GFxValue& parent);
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ firstDisplay;
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ secondDisplay;
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ thirdDisplay;
    BSGFxShaderFXTarget_ctor_Scaleform_Value_ fourthDisplay;
};

FXWorkshopCaravanMenu::FXWorkshopCaravanMenu(const GFxValue& arMenuObj)
    : BSGFxShaderFXTarget_ctor_Scaleform_Value_(arMenuObj),
      firstDisplay(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_BracketContainer_mc)),
      secondDisplay(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_CaravanList_mc)),
      thirdDisplay(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_ConfirmMessage_tf)),
      fourthDisplay(*BSGFxObject_GetMember(&value, GFxValue().Storage(), str_Header_tf)) {
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(&firstDisplay, GAMEPLAY_HUD_COLOR, real_3f800000);
    children.Add(&firstDisplay);
    children.Add(&secondDisplay);
    children.Add(&thirdDisplay);
    children.Add(&fourthDisplay);
}
}
}   // namespace ns_Workshop_CaravanMenu_FXWorkshopCaravanMenu_ctor

// @f4 0x140c01480  game/interface/menus/Workshop_CaravanMenu.cpp:201
namespace ns_nsWS_Caravan_ShowMenu {

enum UI_MESSAGE_TYPE
{
	UI_MESSAGE_SHOW = 1,
};

template <class T, int N>
class DynamicMemoryManagementPol
{
};

extern const char str_empty[];   // the empty string

template <class T, int N, template <class, int> class P>
class BSStringT : public P<T, N>
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

	bool Set(const char* apString, uint64_t auiLength);
	const char* c_str() const { return pString ? pString : str_empty; }
	BSStringT& operator=(const BSStringT& arOther)
	{
		Set(arOther.c_str(), 0);
		return *this;
	}

	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class TRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}
	const BSTSmartPointer& operator=(T* apObject);

	T* pObject;
};

// The message every menu receives; the queue owns it once it has been added.
class UIMessage
{
public:
	virtual ~UIMessage();

	static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
	static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

	void SetMenuAndType(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);

	uint64_t uiMenuName;       // 0x08: the menu's BSFixedString, written by SetMenuAndType only
	UI_MESSAGE_TYPE eType;     // 0x10

protected:
	UIMessage();
};

class IUIMessageData : public UIMessage
{
};

namespace nsWS_Caravan
{
	class MessageData : public IUIMessageData
	{
	public:
		MessageData() { Clear(); }
		void Clear();

		BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;            // 0x18
		const BGSKeyword* pResultKeyword;                                                // 0x20
		const BGSListForm* pIncludeList;                                                 // 0x28
		const BGSListForm* pExcludeList;                                                 // 0x30
		const BGSLocation* pHighlightLoc;                                                // 0x38
		BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM; // 0x40
		unsigned int uiScriptStackID;                                                    // 0x48
		BSStringT<char, -1, DynamicMemoryManagementPol> strConfirmMessage;               // 0x50
		bool bExcludeZeroPopulation;                                                     // 0x60
		bool bOnlyOwnedWorkshops;                                                        // 0x61
		bool bTurnOffHeader;                                                             // 0x62
		bool bOnlyPotentialVassalSettlements;                                            // 0x63
		bool bDisableReservedByQuests;                                                   // 0x64
	};

	bool ShowMenu(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef, const BGSKeyword* apResultKeyword,
		const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc,
		const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation,
		bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements,
		bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID);
}

class UI
{
public:
	bool GetMenuOpen(const BSFixedString& arMenuName);
};

// Room for N bytes of items in the array itself, on the heap once they no longer fit.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
	void* QBuffer() { return uiLocal ? Buffer.cLocal : Buffer.pHeap; }

	uint32_t uiCapacity : 31;
	uint32_t uiLocal : 1;
	union
	{
		void* pHeap;
		char cLocal[N];
	} Buffer;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
	typedef BSTSmallArrayHeapAllocator<N * sizeof(T)> Allocator;

public:
	void Add(T&& arItem)
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		const uint32_t uiIndex = AddUninitialized(functor, this->uiCapacity, sizeof(T));
		::new (static_cast<T*>(this->QBuffer()) + uiIndex) T(std::move(arItem));
	}
};

class UIMessageQueue
{
public:
	// src: PC_PDB_2019 0x140c032a0
	template <class T>
	void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arpData)
	{
		BSAutoLock<BSSpinLock> lock(MessageLock);
		arpData->SetMenuAndType(arMenuName, aeType);
		MessagesA.Add(std::unique_ptr<UIMessage>(std::move(arpData)));
	}

	uint64_t uiUnknown0;                                   // 0x000
	BSTSmallArray<std::unique_ptr<UIMessage>, 64> MessagesA;  // 0x008
	BSSpinLock MessageLock;                                // 0x218
};

class UIMessageDataFactory
{
public:
	// src: PC_PDB_2019 0x140c03390
	template <class T>
	static std::unique_ptr<T> CreateT()
	{
		return std::unique_ptr<T>(new T);
	}
};

namespace InterfaceStrings
{
	const BSFixedString& QWorkshop_CaravanMenu();
}

extern NiPointer<Actor> pPlayer_2;   // the player
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern __declspec(thread) int etMemContextS;   // this thread's memory context

enum { MC_UI_MESSAGE = 0x42 };

// Switches the memory context until the end of the scope.
struct AutoMemContext
{
	explicit AutoMemContext(int aiContext) : iOldContext(etMemContextS) { etMemContextS = aiContext; }
	~AutoMemContext() { etMemContextS = iOldContext; }

	int iOldContext;
};

static inline bool IsPlayerDead()
{
	return pPlayer_2 && (pPlayer_2->nLifeState == 1 || pPlayer_2->nLifeState == 2);
}

// src: PC_PDB_2019 0x140c01480
bool nsWS_Caravan::ShowMenu(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef, const BGSKeyword* apResultKeyword,
	const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc,
	const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation,
	bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements,
	bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID)
{
	AutoMemContext context(MC_UI_MESSAGE);
	bool bShown = false;
	if (!IsPlayerDead() && BSTSingletonSDMBase_pinstanceS_UIMessageQueue)
	{
		UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
		if (pUI && !pUI->GetMenuOpen(InterfaceStrings::QWorkshop_CaravanMenu()))
		{
			std::unique_ptr<MessageData> pdata = UIMessageDataFactory::CreateT<MessageData>();
			pdata->hRef = ahRef;
			pdata->pResultKeyword = apResultKeyword;
			pdata->pIncludeList = apIncludeList;
			pdata->pExcludeList = apExcludeList;
			pdata->strConfirmMessage = astrConfirmMessage;
			pdata->spVM = apVM;
			pdata->uiScriptStackID = auiScriptStackID;
			pdata->pHighlightLoc = apHighlightLoc;
			pdata->bExcludeZeroPopulation = abExcludeZeroPopulation;
			pdata->bOnlyOwnedWorkshops = abOnlyOwnedWorkshops;
			pdata->bTurnOffHeader = abTurnOffHeader;
			pdata->bOnlyPotentialVassalSettlements = abOnlyPotentialVassalSettlements;
			pdata->bDisableReservedByQuests = abDisableReservedByQuests;

			UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
			pQueue->AddMessage(InterfaceStrings::QWorkshop_CaravanMenu(), UI_MESSAGE_SHOW, pdata);
			bShown = true;
		}
	}
	return bShown;
}
}   // namespace ns_nsWS_Caravan_ShowMenu

// @f4 0x140c01630  game/interface/menus/Workshop_CaravanMenu.cpp:232
namespace ns_nsWS_Caravan_CanShowMenu {


namespace BSScript
{
	// src: PC_PDB_2019 (IVirtualMachine : BSIntrusiveRefCounted at +8)
	class IVirtualMachine : public BSIntrusiveRefCounted
	{
	public:
		virtual ~IVirtualMachine();
	};
}

extern uint32_t BSUntypedPointerHandle_21_5_hNull;   // invalid handle

template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}
	BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { iHandle = arOther.iHandle; return *this; }

	uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
};

extern const char str_empty[];   // ""

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager buffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager init fence

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

template <class T, int N>
class DynamicMemoryManagementPol
{
};

template <class T, int N, template <class, int> class P>
class BSStringT : public P<T, N>
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
	~BSStringT()
	{
		char* p = pString;
		if (p)
		{
			GetMemoryManager().Deallocate(p, false);
			pString = 0;
		}
	}
	bool Set(const char* apString, unsigned __int64 auiLength);
	const char* c_str() const { return pString ? pString : str_empty; }
	BSStringT& operator=(const BSStringT& arOther) { Set(arOther.c_str(), 0); return *this; }
	BSStringT& operator=(const char* apString) { Set(apString, 0); return *this; }

	char* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};


struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}
	~BSTSmartPointer()
	{
		T* p = pObject;
		if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0)
			delete p;
	}
	void Release()
	{
		T* p = pObject;
		if (p)
		{
			pObject = 0;
			if (_InterlockedDecrement((long*)&p->uiRefCount) == 0)
				delete p;
		}
	}
	const BSTSmartPointer& operator=(T* apObject)
	{
		if (apObject != pObject)
		{
			T* pOld = pObject;
			if (apObject)
				_InterlockedIncrement((long*)&apObject->uiRefCount);
			pObject = apObject;
			if (pOld && _InterlockedDecrement((long*)&pOld->uiRefCount) == 0)
				delete pOld;
		}
		return *this;
	}

	T* pObject;
};

// src: PC_PDB_2019 (class UIMessage)
class UIMessage
{
public:
	virtual ~UIMessage();
protected:
	UIMessage();
public:
	char pad08[0x10];
};

// src: PC_PDB_2019 (class IUIMessageData : UIMessage)
class IUIMessageData : public UIMessage
{
public:
	virtual ~IUIMessageData() {}
};

namespace nsWS_Caravan
{
	// src: PC_PDB_2019 (nsWS_Caravan::MessageData)
	class MessageData : public IUIMessageData
	{
	public:
		MessageData() : pResultKeyword(0), pIncludeList(0)
		{
			pExcludeList = 0;
			Clear();
		}
		void Clear()
		{
			strConfirmMessage = str_empty;
			spVM.Release();
			uiScriptStackID = 0;
			pHighlightLoc = 0;
			bExcludeZeroPopulation = false;
			bOnlyOwnedWorkshops = true;
			bTurnOffHeader = false;
			bOnlyPotentialVassalSettlements = false;
		}

		BSPointerHandle<TESObjectREFR> hRef;                     // 18
		const BGSKeyword* pResultKeyword;                        // 20
		const BGSListForm* pIncludeList;                         // 28
		const BGSListForm* pExcludeList;                         // 30
		const BGSLocation* pHighlightLoc;                        // 38
		BSTSmartPointer<BSScript::IVirtualMachine> spVM;         // 40
		unsigned int uiScriptStackID;                            // 48
		BSStringT<char, -1, DynamicMemoryManagementPol> strConfirmMessage; // 50
		bool bExcludeZeroPopulation;                             // 60
		bool bOnlyOwnedWorkshops;                                // 61
		bool bTurnOffHeader;                                     // 62
		bool bOnlyPotentialVassalSettlements;                    // 63
		bool bDisableReservedByQuests;                           // 64
	};

	unsigned int CanShowMenu(const BSPointerHandle<TESObjectREFR>& ahRef, const BGSKeyword* apResultKeyword, const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc, const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation, bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements, bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID);
}

// The game passes a lambda that captures count by reference (closure type
// <lambda_68481d895b0608c25fd6435dd0ff3933>, a unit-specific name), so the callee
// nsWS_Caravan::ForEachValidWorkshop<lambda> goes by its placeholder name.
struct CountWorkshops
{
	unsigned int& count;
};
void nsWS_Caravan_ForEachValidWorkshop_lambda_68481d89(const nsWS_Caravan::MessageData& arData, CountWorkshops aFunc);

// src: PC_PDB_2019 0x140c01630
unsigned int nsWS_Caravan::CanShowMenu(const BSPointerHandle<TESObjectREFR>& ahRef, const BGSKeyword* apResultKeyword, const BSStringT<char, -1, DynamicMemoryManagementPol>& astrConfirmMessage, const BGSLocation* apHighlightLoc, const BGSListForm* apIncludeList, const BGSListForm* apExcludeList, bool abExcludeZeroPopulation, bool abOnlyOwnedWorkshops, bool abTurnOffHeader, bool abOnlyPotentialVassalSettlements, bool abDisableReservedByQuests, BSScript::IVirtualMachine* apVM, unsigned int auiScriptStackID)
{
	MessageData data;
	data.hRef = ahRef;
	data.pResultKeyword = apResultKeyword;
	data.pIncludeList = apIncludeList;
	data.pExcludeList = apExcludeList;
	data.strConfirmMessage = astrConfirmMessage;
	data.spVM = apVM;
	data.uiScriptStackID = auiScriptStackID;
	data.pHighlightLoc = apHighlightLoc;
	data.bExcludeZeroPopulation = abExcludeZeroPopulation;
	data.bOnlyOwnedWorkshops = abOnlyOwnedWorkshops;
	data.bTurnOffHeader = abTurnOffHeader;
	data.bOnlyPotentialVassalSettlements = abOnlyPotentialVassalSettlements;
	data.bDisableReservedByQuests = abDisableReservedByQuests;
	unsigned int count = 0;
	CountWorkshops kCounter = { count };
	nsWS_Caravan_ForEachValidWorkshop_lambda_68481d89(data, kCounter);
	return count;
}
}   // namespace ns_nsWS_Caravan_CanShowMenu

// @f4 0x140c03860  game/interface/menus/Workshop_CaravanMenu.cpp:57
namespace ns_nsWS_Caravan_ForEachValidWorkshop_lambda_830a8caa {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};




// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (holds the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    BSScopedHandleRef() {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};


// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (namespace Workshop; only the functions used here)
namespace Workshop
{
    // src: PC_PDB_2019 0x1401f5800
    TESObjectREFR* GetWorkshop(TESObjectREFR& arRef);
    // src: PC_PDB_2019 0x1401f2ce0
    bool IsWorkshopActi(const TESObjectREFR& arRef);
    // src: PC_PDB_2019 0x1401f65e0
    const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>& QAllWorkshopsArray();
}

// src: reasoned name (the null reference handle)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;
// src: reasoned name (the keyword that marks the workshop location of a settlement)
extern BGSKeyword* Workshop_WorkshopLocationLinkKeyword_pForm;


namespace nsWS_Caravan
{
    // src: PC_PDB_2019 (nsWS_Caravan::MessageData; only the members used here)
    class MessageData : public IUIMessageData
    {
    public:
        BSPointerHandle<TESObjectREFR> hScriptRef;  // 18
    };

    template <class F>
    void ForEachValidWorkshop(MessageData& arData, F arFunc);
}

// src: PC_PDB_2019 (the closure handed to ForEachValidWorkshop; its captures are not used here)
// src: reasoned name (two captures: a closure of more than eight bytes is passed by address)
struct lambda_830a8caa0c7b4d97ea59150812389743
{
    void* pFirstCapture;
    void* pSecondCapture;
};

// src: PC_PDB_2019 (the closure that tests one workshop and hands a valid one on; it captures by reference)
struct lambda_48aeedab92ba05d92af2b3787a010dd6
{
    nsWS_Caravan::MessageData& arData;
    BGSLocation*& pNPCAssignedWSLoc;
    BSPointerHandle<TESObjectREFR>& arhComparisonWorkshop;
    lambda_830a8caa0c7b4d97ea59150812389743& arFunc;
    NiPointer<TESObjectREFR>& spscriptNPCRef;
};

// src: PC_PDB_2019 0x140c02750 (<lambda_48aeedab92ba05d92af2b3787a010dd6>::operator())
int Workshop_CaravanMenu_lambda_48aeedab_operator_call(const lambda_48aeedab92ba05d92af2b3787a010dd6* apLambda,
    const BSPointerHandle<TESObjectREFR>* aphWorkshop);

// Hands every workshop that is valid for the caravan message to the function, until it asks to stop.
// src: PC_PDB_2019 0x140c03860
template <>
void nsWS_Caravan::ForEachValidWorkshop<lambda_830a8caa0c7b4d97ea59150812389743>(MessageData& arData,
    lambda_830a8caa0c7b4d97ea59150812389743 arFunc)
{
    // Look up the reference the script named.
    BSPointerHandle<TESObjectREFR> arhComparisonWorkshop = BSUntypedPointerHandle_21_5_hNull;
    BSScopedHandleRef<TESObjectREFR> spscriptNPCRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arData.hScriptRef, spscriptNPCRef);

    // Find the workshop location the reference is assigned to.
    TESObjectREFR* pWorkshop = spscriptNPCRef ? Workshop::GetWorkshop(*spscriptNPCRef) : 0;
    BGSLocation* pNPCAssignedWSLoc = 0;
    if (pWorkshop && pWorkshop->GetCurrentLocation())
        pNPCAssignedWSLoc = pWorkshop->GetCurrentLocation()->FindLocationWithKeyword(Workshop_WorkshopLocationLinkKeyword_pForm);

    lambda_48aeedab92ba05d92af2b3787a010dd6 lambda = { arData, pNPCAssignedWSLoc, arhComparisonWorkshop, arFunc,
        spscriptNPCRef };

    // A workshop itself is compared against its own handle.
    if (Workshop::IsWorkshopActi(*spscriptNPCRef))
        arhComparisonWorkshop = arData.hScriptRef;

    // Test every workshop of the game until the test asks to stop.
    const BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>& rWorkshops = Workshop::QAllWorkshopsArray();
    // Q14: begin and end are each written as a conditional on the count; setting both inside one if on the count
    // keeps fewer saved registers and is 14 bytes shorter.
    const BSPointerHandle<TESObjectREFR>* it =
        rWorkshops.size == 0 ? 0 : static_cast<const BSPointerHandle<TESObjectREFR>*>(rWorkshops.data);
    const BSPointerHandle<TESObjectREFR>* itEnd = rWorkshops.size == 0 ? 0
        : static_cast<const BSPointerHandle<TESObjectREFR>*>(rWorkshops.data) + rWorkshops.size;
    while (it != itEnd) {
        if (Workshop_CaravanMenu_lambda_48aeedab_operator_call(&lambda, it) != BSContainer::kContinue)
            break;
        ++it;
    }
}
}   // namespace ns_nsWS_Caravan_ForEachValidWorkshop_lambda_830a8caa

// @f4 0x140c03f60  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_CreateMenu_Workshop_CaravanMenu {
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
class Workshop_CaravanMenu : public IMenu {
public:
    // Workshop_CaravanMenu::Workshop_CaravanMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    Workshop_CaravanMenu* Workshop_CaravanMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pWorkshop_CaravanMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a Workshop_CaravanMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<Workshop_CaravanMenu, &g_pWorkshop_CaravanMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x148);  // sizeof(Workshop_CaravanMenu)
    if (memory) {
        return static_cast<Workshop_CaravanMenu*>(memory)->Workshop_CaravanMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_CreateMenu_Workshop_CaravanMenu
