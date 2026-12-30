#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "Scaleform_GFx_Value.h"
#include "types/MenuModeChangeEvent.h"

// src: PC_PDB_2019 MessageBoxMenu::ShowMessage 0x1412adfd0 (MessageBoxMenu.obj)

// src: PC_PDB_2019 (thread memory context, TLS offset 0x9c0)
extern __declspec(thread) uint32_t etMemContextS;

struct AutoMemContext
{
    uint32_t iOldMemContext;
    AutoMemContext(uint32_t aeContext) : iOldMemContext(etMemContextS) { etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }
};

template <class T, int N>
class DynamicMemoryManagementPol
{
protected:
    // src: PC_PDB_2019 0x140043110 DynamicMemoryManagementPol<char,-1>::Allocate
    // @f4-second-body
    size_t Allocate(size_t auiSize, T*& arpString)
    {
        size_t uiMax = static_cast<size_t>(N);
        if (auiSize > uiMax)
            auiSize = uiMax;
        arpString = static_cast<T*>(MemoryManager::Instance().Allocate(auiSize * sizeof(T), 0, false));
        return arpString ? auiSize : 0;
    }

    void Free(T* apString)
    {
        if (apString)
            MemoryManager::Instance().Deallocate(apString, false);
    }
};

template <class T, int N, template <class, int> class AllocPol>
class BSStringT : private AllocPol<T, N>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { this->Free(pString); }

    // src: PC_PDB_2019 0x140044040 BSStringT<char,-1,DynamicMemoryManagementPol>::Set
    // @f4-second-body
    bool Set(const T* apString, size_t auiMaxSize = 0)
    {
        size_t uiLen = apString ? strlen(apString) : 0;
        size_t uiAllocSize = auiMaxSize ? (auiMaxSize + 1) : (uiLen + 1);
        T* pOldString = pString;
        if (uiAllocSize > sMaxLen)
        {
            size_t uiActual = this->Allocate(uiAllocSize, pString);
            sMaxLen = (uiActual <= 0xFFFF) ? static_cast<unsigned short>(uiActual) : 0xFFFF;
            if (sMaxLen < uiAllocSize)
                uiAllocSize = sMaxLen;
        }
        if (uiAllocSize <= uiLen)
            uiLen = uiAllocSize - 1;
        if (pString)
        {
            if (apString)
            {
                if (sMaxLen >= 1)
                {
                    size_t uiDestSize = (sMaxLen < uiLen) ? sMaxLen : uiLen;
                    if (apString + uiLen > pString && pString + uiDestSize > apString)
                        memmove_s(pString, uiDestSize, apString, uiLen);
                    else
                        memcpy_s(pString, uiDestSize, apString, uiLen);
                    pString[uiLen] = 0;
                    sLen = (uiLen <= 0xFFFF) ? static_cast<unsigned short>(uiLen) : 0xFFFF;
                }
                else
                {
                    sLen = 0;
                }
            }
            else if (uiAllocSize)
            {
                pString[0] = 0;
                sLen = 0;
            }
            else
            {
                pString = 0;
                sLen = 0;
                sMaxLen = 0;
            }
            if (pOldString != pString && pOldString)
                this->Free(pOldString);
        }
        return uiLen != 0;
    }

    const T* QString() const { return pString ? pString : ""; }

    size_t QLength() const
    {
        return (sLen == 0xFFFF) ? static_cast<unsigned int>(strlen(pString)) : sLen;
    }

    bool IsEmpty() const { return !pString || *pString == '\0'; }

    bool operator==(const BSStringT& arOther) const
    {
        const T* pOther = arOther.QString();
        const T* pThis = QString();
        return (!pOther || _stricmp(pThis, pOther) == 0) && (pOther || !pString);
    }

    BSStringT& operator=(const BSStringT& arOther)
    {
        Set(arOther.QString(), 0);
        return *this;
    }

protected:
    T* pString;             // 0x00
    unsigned short sLen;    // 0x08
    unsigned short sMaxLen; // 0x0a
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return this->size; }
    bool QEmpty() const { return this->size == 0; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->data[auiIndex]; }
};

namespace BSStringUtilities
{
    bool IsWhitespaceString(const char* apString);
}

namespace InterfaceStrings
{
    const BSFixedString& QMessageBoxMenu();
}

namespace
{
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>& GetMenuModeMenuNames();
}

namespace Scaleform
{
    namespace GFx
    {
        class Value::ObjectInterface
        {
        public:
            bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
            bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj);
            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
            bool PushBack(void* pdata, const Value& val);
            bool RemoveElements(void* pdata, unsigned int index, int count);
            void ObjectRelease(Value* pval, void* pdata);
        };
    }
}

void Scaleform_GFx_Movie_CreateObject(
    Scaleform::GFx::Movie* apMovie,
    Scaleform::GFx::Value* apValue,
    const char* apClassName,
    const Scaleform::GFx::Value* apArgs,
    unsigned int auiNumArgs);

static inline bool GFxIsManaged(const Scaleform::GFx::Value& arVal)
{
    return (arVal.Type & Scaleform::GFx::Value::VTC_ManagedBit) != 0;
}

static inline bool GFxIsDisplayObject(const Scaleform::GFx::Value& arVal)
{
    return (arVal.Type & Scaleform::GFx::Value::VTC_TypeMask) == Scaleform::GFx::Value::VT_DisplayObject;
}

static inline bool GFxIsUndefined(const Scaleform::GFx::Value& arVal)
{
    return (arVal.Type & Scaleform::GFx::Value::VTC_TypeMask) == Scaleform::GFx::Value::VT_Undefined;
}

static inline bool GFxIsArray(const Scaleform::GFx::Value& arVal)
{
    return (arVal.Type & Scaleform::GFx::Value::VTC_TypeMask) == Scaleform::GFx::Value::VT_Array;
}

static inline bool GFxSetMember(Scaleform::GFx::Value& arObj, const char* apName, const Scaleform::GFx::Value& arVal)
{
    return arObj.pObjectInterface->SetMember(arObj.mValue.pData, apName, arVal, GFxIsDisplayObject(arObj));
}

static inline bool GFxGetMember(const Scaleform::GFx::Value& arObj, const char* apName, Scaleform::GFx::Value* apVal)
{
    return arObj.pObjectInterface->GetMember(arObj.mValue.pData, apName, apVal, GFxIsDisplayObject(arObj));
}

static inline bool GFxInvoke(Scaleform::GFx::Value& arObj, const char* apName)
{
    return arObj.pObjectInterface->Invoke(arObj.mValue.pData, 0, apName, 0, 0, GFxIsDisplayObject(arObj));
}

static inline bool GFxRemoveElements(Scaleform::GFx::Value& arArr, unsigned int auiIndex, int aiCount = -1)
{
    return arArr.pObjectInterface->RemoveElements(arArr.mValue.pData, auiIndex, aiCount);
}

static inline bool GFxPushBack(Scaleform::GFx::Value& arArr, const Scaleform::GFx::Value& arVal)
{
    return arArr.pObjectInterface->PushBack(arArr.mValue.pData, arVal);
}

struct GFxValue : public Scaleform::GFx::Value
{
    GFxValue()
    {
        pObjectInterface = 0;
        Type = VT_Undefined;
    }

    GFxValue(ValueType aeType)
    {
        pObjectInterface = 0;
        Type = aeType;
    }

    GFxValue(const char* apStr)
    {
        pObjectInterface = 0;
        Type = VT_String;
        mValue.pString = apStr;
    }

    GFxValue(unsigned int auiVal)
    {
        pObjectInterface = 0;
        Type = VT_UInt;
        mValue.UIValue = auiVal;
    }

    GFxValue(bool abVal)
    {
        pObjectInterface = 0;
        Type = VT_Boolean;
        mValue.BValue = abVal;
    }

    void SetBoolean(bool abVal)
    {
        if (GFxIsManaged(*this))
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Boolean;
        mValue.BValue = abVal;
    }

    ~GFxValue()
    {
        if (GFxIsManaged(*this))
        {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }
};

enum UI_DEPTH_PRIORITY
{
    UDP_STANDARD = 6
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_TYPE_SHOW = 1,
    UI_MESSAGE_TYPE_HIDE = 3
};

// src: PC_PDB_2019 class MessageBoxData (size 0x68)
class IMessageBoxCallback;
class MessageBoxData
{
public:
    virtual ~MessageBoxData();

    uint8_t pad_08[0x10];                  // 0x08
    BSString strHeaderText;                // 0x18
    BSString strBodyText;                  // 0x28
    BSTArray<BSString> kButtonText;        // 0x38
    uint32_t _WarningContext;              // 0x50
    uint32_t pad_54;                       // 0x54
    IMessageBoxCallback* pCallback;                       // 0x58
    UI_DEPTH_PRIORITY eMenuDepth;          // 0x60
    bool bModal;                           // 0x64
    bool bEnsureUnique;                    // 0x65
};

// src: PC_PDB_2019 class MessageMenuManager (size 0x50)
class MessageMenuManager
{
public:
    MessageBoxData* GetNextMessage();
    bool QMessagesArrayEmpty() const { return MessagesA.QEmpty(); }

    uint8_t pad_00[0x10];                  // 0x00
    BSTArray<MessageBoxData*> MessagesA;   // 0x10
};

// src: PC_PDB_2019 class UI (size 0x250)
class UI
{
public:
    bool GetMenuOpen(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& arMenuNames);
};

// src: PC_PDB_2019 class UIMessageQueue (size 0x220)
class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
};

extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;


// src: PC_PDB_2019 class IMenu (size 0x70)
class IMenu
{
public:
    virtual ~IMenu();
    void UpdateFlag(unsigned int auiFlag, bool abAdd);

    uint8_t pad_08[0x18];                  // 0x08
protected:
    Scaleform::GFx::Value MenuObj;         // 0x20
    Scaleform::GFx::Movie* pUIMovie;       // 0x40
    uint8_t pad_48[0x1c];                  // 0x48
    unsigned char ucDepthPriority;         // 0x64
    uint8_t pad_65[0x0b];                  // 0x65
};

// src: PC_PDB_2019 class GameMenuBase (size 0xe0)
class GameMenuBase : public IMenu
{
protected:
    uint8_t pad_70[0x70];                  // 0x70
};

// src: PC_PDB_2019 class MessageBoxMenu (size 0xf0)
class MessageBoxMenu : public GameMenuBase, public BSTEventSink<MenuModeChangeEvent>
{
protected:
    void ShowMessage();

private:
    MessageBoxData* pCurrMessage;          // 0xe8
};

// src: PC_PDB_2019 0x1412adfd0
void MessageBoxMenu::ShowMessage()
{
    AutoMemContext memContext(0x42);
    BSString strPrevBodyText;

    if (pCurrMessage)
    {
        strPrevBodyText = pCurrMessage->strBodyText;
        delete pCurrMessage;
        pCurrMessage = 0;
    }

    while (!BSTSingletonSDMBase_pinstanceS_MessageMenuManager->QMessagesArrayEmpty() && !pCurrMessage && !GFxIsUndefined(MenuObj))
    {
        pCurrMessage = BSTSingletonSDMBase_pinstanceS_MessageMenuManager->GetNextMessage();
        if (strPrevBodyText.QLength() > 0 && pCurrMessage && pCurrMessage->bEnsureUnique &&
            pCurrMessage->strBodyText == strPrevBodyText)
        {
            delete pCurrMessage;
            pCurrMessage = 0;
        }
        else if (pCurrMessage)
        {
            GFxSetMember(MenuObj, "bodyText", GFxValue(pCurrMessage->strBodyText.QString()));

            GFxValue buttonArray;
            GFxGetMember(MenuObj, "buttonArray", &buttonArray);
            if (GFxIsArray(buttonArray))
            {
                GFxRemoveElements(buttonArray, 0, -1);
                for (unsigned int i = 0; i < pCurrMessage->kButtonText.QSize(); ++i)
                {
                    if (!pCurrMessage->kButtonText[i].IsEmpty() &&
                        !BSStringUtilities::IsWhitespaceString(pCurrMessage->kButtonText[i].QString()))
                    {
                        GFxValue buttonObj;
                        Scaleform_GFx_Movie_CreateObject(pUIMovie, &buttonObj, 0, 0, 0);
                        GFxSetMember(buttonObj, "text", GFxValue(pCurrMessage->kButtonText[i].QString()));
                        GFxSetMember(buttonObj, "buttonIndex", GFxValue(i));
                        GFxPushBack(buttonArray, buttonObj);
                    }
                }
            }

            {
                UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
                GFxValue menuMode(Scaleform::GFx::Value::VT_Boolean);
                menuMode.mValue.BValue = pUI->GetMenuOpen(GetMenuModeMenuNames());
                GFxSetMember(MenuObj, "menuMode", menuMode);
            }
            GFxInvoke(MenuObj, "InvalidateMenu");
            ucDepthPriority = static_cast<unsigned char>(pCurrMessage->eMenuDepth);
            UpdateFlag(0x10, pCurrMessage->bModal);
        }
    }

    if (!pCurrMessage)
    {
        UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        pQueue->AddMessage(InterfaceStrings::QMessageBoxMenu(), UI_MESSAGE_TYPE_HIDE);
    }
}
