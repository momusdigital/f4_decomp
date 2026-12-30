#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include "shared/BSGFxShaderFXTarget.h"

// src: PDB 1.10.155 (the game's global new over the memory manager, its parameter)
inline void* operator new(size_t a_size)
{
    return MemoryManager::Instance().Allocate(a_size, 0, false);
}

namespace BSStringPool
{
    class Entry;
}

// Interned string handle; its constructor and comparison are the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    bool operator==(const BSFixedString& a_other) const
    {
        return pData == a_other.pData;
    }

    BSStringPool::Entry* pData;     // 0x00
};

// A count the object keeps itself.
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted()
        : uiRefCount(0)
    {
    }

    unsigned int uiRefCount;        // 0x00
};

// What a message box calls with the button pressed.
class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char a_button) = 0;
};

enum WARNING_TYPES
{
    WARN_INGAME_MESSAGE = 0x1a
};

class MessageMenuManager
{
public:
    static MessageMenuManager& QInstance();

    void Create(const char* a_headerText, const char* a_bodyText, IMessageBoxCallback* a_callback,
        WARNING_TYPES a_warningContext, const char* a_button1, const char* a_button2, const char* a_button3,
        const char* a_button4, bool a_ensureUnique);
};

extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;      // the message menu manager's instance

enum UI_MESSAGE_TYPE
{
    UIMT_HIDE = 3
};

class UIMessageQueue
{
public:
    static UIMessageQueue& QInstance();

    void AddMessage(const BSFixedString& a_message, UI_MESSAGE_TYPE a_type);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;          // the UI message queue's instance

namespace InterfaceStrings
{
    const BSFixedString& QContainerMenu();
}

// src: PDB 1.10.155 (the two settings): how many entries a container needs before taking all asks, and the question
extern SettingT<GameSettingCollection> sConfirmContainerTakeAll;
extern SettingT<INISettingCollection> uConfirmContainerTakeAllMinimumItems;

namespace UserEvents
{
    const BSFixedString& QYButton();
    const BSFixedString& QL3();
    const BSFixedString& QR3();
}

extern unsigned int UserEvents_QCancel_local_static_guard;      // guard of the Cancel string
extern BSFixedString UserEvents_QCancel_CancelStr;     // the Cancel string
extern void atexit_UserEvents_QCancel_CancelStr();            // destructor of the Cancel string
extern unsigned int UserEvents_QXButton_local_static_guard;      // guard of the XButton string
extern BSFixedString UserEvents_QXButton_XButtonStr;     // the XButton string
extern void atexit_UserEvents_QXButton_XButtonStr();            // destructor of the XButton string

namespace Scaleform
{
    namespace GFx
    {
        // A script value; calling a method of a display object goes through its object interface.
        class Value
        {
        public:
            enum ValueType
            {
                VT_DisplayObject = 10
            };

            enum ValueTypeControl
            {
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* a_object, Value* a_result, const char* a_method, const Value* a_arguments,
                    unsigned __int64 a_count, bool a_displayObject);
            };

            union ValueUnion
            {
                void* pData;
            };

            bool IsDisplayObject() const
            {
                return (Type & VTC_TypeMask) == VT_DisplayObject;
            }

            bool Invoke(const char* a_method, Value* a_result, const Value* a_arguments, unsigned __int64 a_count)
            {
                return pObjectInterface->Invoke(mValue.pData, a_result, a_method, a_arguments, a_count, IsDisplayObject());
            }

            bool Invoke(const char* a_method, Value* a_result = 0)
            {
                return Invoke(a_method, a_result, 0, 0);
            }

            ObjectInterface* pObjectInterface;   // 0x00
            ValueType Type;                      // 0x08
            ValueUnion mValue;                   // 0x10
            unsigned __int64 DataAux;            // 0x18
        };
    }
}

// The engine's dynamic array, on the shared base types.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

struct InventoryUserUIInterfaceEntry;

class InventoryUserUIInterface
{
public:

    void* unk000;                   // 0x000
    void* pSinksA_pBuffer;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    void* pPendingRegistersA_pBuffer;                   // 0x020
    void* unk028;                   // 0x028
    void* unk030;                   // 0x030
    void* pPendingUnregistersA_pBuffer;                   // 0x038
    void* unk040;                   // 0x040
    void* unk048;                   // 0x048
    void* unk050;                   // 0x050
    void* unk058;                   // 0x058
    BSTArray<InventoryUserUIInterfaceEntry> StackedEntriesA;   // 0x060

    void* unk078;                   // 0x078
};

class IMenu
{
public:
    virtual ~IMenu();


    void* unk008;                   // 0x008
    void* unk010;                   // 0x010
    void* unk018;                   // 0x018
    Scaleform::GFx::Value MenuObj;  // 0x020

    void* pUIMovie_pObject;                   // 0x040
    void* CustomRendererName_pData;                   // 0x048
    void* MenuName_pData;                   // 0x050
    void* unk058;                   // 0x058
    void* unk060;                   // 0x060
    void* unk068;                   // 0x068
};

class BSGFxShaderFXTarget;
class ButtonHintBar;
class GameMenuBase : public IMenu
{
public:

    void* ShaderFXObjectsA_pBuffer;                   // 0x070
    void* unk078;                   // 0x078
    void* unk080;                   // 0x080
    BSGFxShaderFXTarget* pFilterHolder__Myptr;                   // 0x088
    ButtonHintBar* pButtonHintBar_mc__Myptr;                   // 0x090
    void* CachedColorFXInfosA_pBuffer;                   // 0x098
    void* unk0A0;                   // 0x0A0
    void* unk0A8;                   // 0x0A8
    void* CachedBackgroundFXInfosA_pBuffer;                   // 0x0B0
    void* unk0B8;                   // 0x0B8
    void* unk0C0;                   // 0x0C0
    void* unk0C8;                   // 0x0C8
    void* MenuHUDMode_AlignedBuffer;                   // 0x0D0
    void* unk0D8;                   // 0x0D8
};

enum ContainerMenuMode
{
    WORKBENCH = 6
};

class TESObjectREFR;
class ExtraDataList;
class TESBoundObject;
class TESForm;
class ContainerMenuBase : public GameMenuBase
{
public:
    void SetMessageBoxMode(bool a_messageBoxMode);

protected:
    void UpdatePlayerHasJunk();

public:

    void* unk0E0;                   // 0x0E0
    void* unk0E8;                   // 0x0E8
    void* unk0F0;                   // 0x0F0
    void* unk0F8;                   // 0x0F8
    void* unk100;                   // 0x100
    void* unk108;                   // 0x108
    void* unk110;                   // 0x110
    void* unk118;                   // 0x118
    void* unk120;                   // 0x120
    void* unk128;                   // 0x128
    void* unk130;                   // 0x130
    void* unk138;                   // 0x138
    void* unk140;                   // 0x140
    void* unk148;                   // 0x148
    void* unk150;                   // 0x150
    void* unk158;                   // 0x158
    void* unk160;                   // 0x160
    BSGFxShaderFXTarget* pPlayerBracketBackground_mc__Myptr;                   // 0x168
    BSGFxShaderFXTarget* pContainerBracketBackground_mc__Myptr;                   // 0x170
    BSGFxShaderFXTarget* pContainerList_mc__Myptr;                   // 0x178
    BSGFxShaderFXTarget* pPlayerInventory_mc__Myptr;                   // 0x180
    BSGFxShaderFXTarget* pContainerInventory_mc__Myptr;                   // 0x188
    BSGFxShaderFXTarget* pItemCard_mc__Myptr;                   // 0x190
    void* pQuantityMenu_mc__Myptr;                   // 0x198
    void* unk1A0;                   // 0x1A0
    void* PlayerInv_pSinksA_pBuffer;                   // 0x1A8
    void* unk1B0;                   // 0x1B0
    void* unk1B8;                   // 0x1B8
    void* PlayerInv_pPendingRegistersA_pBuffer;                   // 0x1C0
    void* unk1C8;                   // 0x1C8
    void* unk1D0;                   // 0x1D0
    void* PlayerInv_pPendingUnregistersA_pBuffer;                   // 0x1D8
    void* unk1E0;                   // 0x1E0
    void* unk1E8;                   // 0x1E8
    void* unk1F0;                   // 0x1F0
    void* unk1F8;                   // 0x1F8
    void* PlayerInv_StackedEntriesA_pBuffer;                   // 0x200
    void* unk208;                   // 0x208
    void* unk210;                   // 0x210
    void* unk218;                   // 0x218
    InventoryUserUIInterface ContainerInv;   // 0x220

    void* unk2A0;                   // 0x2A0
    void* unk2A8;                   // 0x2A8
    void* unk2B0;                   // 0x2B0
    void* unk2B8;                   // 0x2B8
    void* unk2C0;                   // 0x2C0
    void* unk2C8;                   // 0x2C8
    void* _3DModelManager_LoadedModelsA_pBuffer;                   // 0x2D0
    void* unk2D8;                   // 0x2D8
    void* unk2E0;                   // 0x2E0
    void* unk2E8;                   // 0x2E8
    void* unk2F0;                   // 0x2F0
    void* unk2F8;                   // 0x2F8
    void* unk300;                   // 0x300
    void* unk308;                   // 0x308
    void* unk310;                   // 0x310
    void* unk318;                   // 0x318
    void* unk320;                   // 0x320
    void* unk328;                   // 0x328
    void* unk330;                   // 0x330
    void* unk338;                   // 0x338
    void* unk340;                   // 0x340
    void* _3DModelManager_spLoadTask_m_pObject;                   // 0x348
    TESObjectREFR* _3DModelManager_pTempRef;                   // 0x350
    ExtraDataList* _3DModelManager_spOriginalExtra_pPtr;                   // 0x358
    void* _3DModelManager_str3DRendererName_pData;                   // 0x360
    TESBoundObject* _3DModelManager_QueuedDisplayItem_pObject;                   // 0x368
    void* _3DModelManager_QueuedDisplayItem_spStackData_pPtr;                   // 0x370
    void* unk378;                   // 0x378
    TESForm* _3DModelManager_pItemBase;                   // 0x380
    void* unk388;                   // 0x388
    void* unk390;                   // 0x390
    void* unk398;                   // 0x398
    void* unk3A0;                   // 0x3A0
    void* _3DModelManager_DisableRendererUsers_pTerminator;                   // 0x3A8
    void* unk3B0;                   // 0x3B0
    void* _3DModelManager_DisableRendererUsers_pTable;                   // 0x3B8
    void* unk3C0;                   // 0x3C0
    void* unk3C8;                   // 0x3C8
    void* unk3D0;                   // 0x3D0
    void* unk3D8;                   // 0x3D8
    void* PartialPlayerUpdateList_pBuffer;                   // 0x3E0
    void* unk3E8;                   // 0x3E8
    void* unk3F0;                   // 0x3F0
    void* PartialContainerUpdateList_pBuffer;                   // 0x3F8
    void* unk400;                   // 0x400
    void* unk408;                   // 0x408
    ContainerMenuMode eMode;         // 0x410

    void* unk418;                   // 0x418
    void* unk420;                   // 0x420
    void* unk428;                   // 0x428
};

namespace nsContainerMenu
{
    // Asks whether to take everything.
    class ConfirmTakeAllTheThingsCallback : public IMessageBoxCallback
    {
    public:
        ConfirmTakeAllTheThingsCallback(ContainerMenuBase* a_menu)
            : pThisMenu(a_menu)
        {
        }

        virtual void operator()(char a_button);

        ContainerMenuBase* pThisMenu;   // 0x10
    };
}


class ContainerMenu : public ContainerMenuBase
{
public:
    virtual bool OnButtonEventRelease(const BSFixedString& a_eventName);

protected:
    void TakeAllItems();
    void StoreAllMiscItems();

public:
    BSGFxShaderFXTarget* pPickpocketInfo_mc;    // 0x430
    unsigned int uiValueStolenFromContainer;    // 0x438
    bool bContainerAccessed;                    // 0x43C
    bool bAddedTempItems;                       // 0x43D
    bool bPlantedExplosiveWeapon;               // 0x43E
    bool ContainerIsAnimatingOpen;              // 0x43F
};

inline MessageMenuManager& MessageMenuManager::QInstance()
{
    return *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
}

inline UIMessageQueue& UIMessageQueue::QInstance()
{
    return *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
}

namespace
{
    // The "Cancel" user event. This accessor is inlined at its call.
    inline const BSFixedString& QCancel()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = UserEvents_QCancel_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            UserEvents_QCancel_local_static_guard = flags;
            new (&UserEvents_QCancel_CancelStr) BSFixedString("Cancel");
            atexit(atexit_UserEvents_QCancel_CancelStr);
        }
        return UserEvents_QCancel_CancelStr;
    }

    // The "XButton" user event. This accessor is inlined at its call.
    inline const BSFixedString& QXButton()
    {
        // Q14: initialisation of the function-local static, written out.
        unsigned int flags = UserEvents_QXButton_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            UserEvents_QXButton_local_static_guard = flags;
            new (&UserEvents_QXButton_XButtonStr) BSFixedString("XButton");
            atexit(atexit_UserEvents_QXButton_XButtonStr);
        }
        return UserEvents_QXButton_XButtonStr;
    }
}

// src: PC_PDB_2019 0x1412640b0
bool ContainerMenu::OnButtonEventRelease(const BSFixedString& arEventName)
{
    bool bResult = true;
    if (arEventName == QCancel())
    {
        UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QContainerMenu(), UIMT_HIDE);
    }
    else if (arEventName == QXButton())
    {
        if (ContainerInv.StackedEntriesA.size >= uConfirmContainerTakeAllMinimumItems.uValue.u)
        {
            MessageMenuManager::QInstance().Create("", sConfirmContainerTakeAll.uValue.str,
                new nsContainerMenu::ConfirmTakeAllTheThingsCallback(this), WARN_INGAME_MESSAGE, "$OK", "$Cancel", 0, 0,
                false);
            SetMessageBoxMode(true);
        }
        else
        {
            TakeAllItems();
        }
    }
    else if (arEventName == UserEvents::QYButton())
    {
        if (eMode == WORKBENCH)
        {
            StoreAllMiscItems();
            UpdatePlayerHasJunk();
        }
        else
        {
            MenuObj.Invoke("onToggleEquip");
        }
    }
    else if (arEventName == UserEvents::QL3())
    {
        MenuObj.Invoke("requestSort");
    }
    else if (arEventName == UserEvents::QR3())
    {
        MenuObj.Invoke("onInspect");
    }
    else
    {
        bResult = false;
    }
    return bResult;
}
