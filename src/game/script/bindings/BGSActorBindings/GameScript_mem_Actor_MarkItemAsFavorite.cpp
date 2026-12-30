#include "f4_common.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

class BGSInventoryInterface;
class FavoritesManager;

// src: PDB 1.10.155  BGSInventoryInterface singleton
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
// src: PDB 1.10.155  FavoritesManager singleton
extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
// src: PDB 1.10.155  TESObjectREFR::pPlayerRefr - the player reference
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
// src: PDB 1.10.155  pPlayer - the player actor
extern Actor* pPlayer_2;
// src: RTTI  vftable of BSScript::Internal::CachedErrorMessageImpl<char const *>
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
// the shared empty C string the engine substitutes for a null message
extern const char str_empty[];

class BGSInventoryItem;
class BSStringT;
class CachedErrorMessageImpl;
class TESContainer;

// src: PDB 1.10.155  BGSInventoryList: the owner's items, guarded by RWLock; DataA holds the BGSInventoryItem array
class BGSInventoryList
{
public:
    unsigned char pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // 0x58
    unsigned char pad70[0x8];
    BSReadWriteLock RWLock;   // 0x78
};

namespace InventoryInterface
{
    // src: PDB 1.10.155  InventoryInterface::Handle: the ID of one item's inventory entry
    struct Handle
    {
        unsigned int uiID;   // 0x0
    };
}

// src: PDB 1.10.155  BSScript::ErrorLogger::Severity
namespace BSScript
{
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };

    // src: PDB 1.10.155  BSScript::IVirtualMachine: a vftable, then the reference count
    class IVirtualMachine
    {
    public:
        virtual void Unknown00() = 0;
        virtual void Unknown01() = 0;
        virtual void Unknown02() = 0;
        virtual void Unknown03() = 0;
        virtual void Unknown04() = 0;
        virtual void Unknown05() = 0;
        virtual void Unknown06() = 0;
        virtual void Unknown07() = 0;
        virtual void Unknown08() = 0;
        virtual void Unknown09() = 0;
        virtual void Unknown0A() = 0;
        virtual void Unknown0B() = 0;
        virtual void Unknown0C() = 0;
        virtual void Unknown0D() = 0;
        virtual void Unknown0E() = 0;
        virtual void Unknown0F() = 0;
        virtual void Unknown10() = 0;
        virtual void Unknown11() = 0;
        virtual void Unknown12() = 0;
        virtual void Unknown13() = 0;
        virtual void Unknown14() = 0;
        virtual void Unknown15() = 0;
        virtual void Unknown16() = 0;
        virtual void Unknown17() = 0;
        virtual void Unknown18() = 0;
        virtual void Unknown19() = 0;
        virtual void Unknown1A() = 0;
        virtual void Unknown1B() = 0;
        virtual void Unknown1C() = 0;
        virtual void Unknown1D() = 0;
        virtual void Unknown1E() = 0;
        virtual void Unknown1F() = 0;
        virtual void Unknown20() = 0;
        virtual void Unknown21() = 0;
        virtual void Unknown22() = 0;
        virtual void Unknown23() = 0;
        virtual void Unknown24() = 0;
        virtual void Unknown25() = 0;
        virtual void Unknown26() = 0;
        virtual void Unknown27() = 0;
        virtual void Unknown28() = 0;
        virtual void Unknown29() = 0;
        virtual void Unknown2A() = 0;
        virtual void Unknown2B() = 0;
        virtual void Unknown2C() = 0;
        virtual void Unknown2D() = 0;
        virtual void Unknown2E() = 0;
        virtual void Unknown2F() = 0;
        virtual void Unknown30() = 0;
        virtual void Unknown31() = 0;
        virtual void Unknown32() = 0;
        virtual void Unknown33() = 0;
        virtual void Unknown34() = 0;
        virtual void Unknown35() = 0;
        virtual void Unknown36() = 0;
        virtual void Unknown37() = 0;
        virtual void Unknown38() = 0;
        virtual void Unknown39() = 0;
        virtual void Unknown3A() = 0;
        virtual void Unknown3B() = 0;
        // src: CommonLibF4  slot 0x3c takes the message, the stack ID and the severity
        virtual void PostCachedErrorToLogger(const ::CachedErrorMessageImpl* apError, unsigned int auiStackID, Severity aeSeverity) const = 0;
    };
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// src: PDB 1.10.155  BSScript::ICachedErrorMessage::ICachedErrorMessage
extern void BSScript_ICachedErrorMessage_ctor(void* apThis);
// src: PDB 1.10.155  BSScript::ICachedErrorMessage::~ICachedErrorMessage
extern void BSScript_ICachedErrorMessage_dtor(void* apThis);
// src: PDB 1.10.155  BSFixedString::BSFixedString
extern void BSFixedString_ctor(BSFixedString* apThis);
// src: PDB 1.10.155  BSFixedString::~BSFixedString
extern void BSFixedString_dtor(BSFixedString* apThis);
// src: PDB 1.10.155  BSStringT<char,-1,DynamicMemoryManagementPol>::SPrintF
extern int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSStringT* apThis, const char* apFormat, ...);
// src: PDB 1.10.155  BSScript::IVirtualMachine::PostErrorToLogger
extern void BSScript_IVirtualMachine_PostErrorToLogger_char_24_uint(BSScript::IVirtualMachine* apVM, const char* apMessage, unsigned int auiStackID, int aeSeverity);
// src: PDB 1.10.155  TESObjectREFR::GetHandle
extern RefrHandle* TESObjectREFR_GetHandle(TESObjectREFR* apThis, RefrHandle* apResult);
// src: PDB 1.10.155  InventoryInterface::Handle::Handle
extern void InventoryInterface_Handle_ctor_TESBoundObject(InventoryInterface::Handle* apThis, const RefrHandle* apHandle, TESForm* apItem);
// src: PDB 1.10.155  InventoryInterface::Handle::~Handle
extern void InventoryInterface_Handle_dtor(InventoryInterface::Handle* apThis);
// src: PDB 1.10.155  FavoritesManager::CanFavorite
extern bool FavoritesManager_CanFavorite(FavoritesManager* apThis, TESForm* apItem);
// src: PDB 1.10.155  FavoritesManager::SetQuickkeyItem
extern void FavoritesManager_SetQuickkeyItem_FavoritesMenu(FavoritesManager* apThis, InventoryInterface::Handle* apHandle, int aiUnk, int aiHotkey);
// src: PDB 1.10.155  BGSInventoryInterface::IsFavorite
extern bool BGSInventoryInterface_IsFavorite(BGSInventoryInterface* apThis, unsigned int* apuiID, int aiUnk);
// src: PDB 1.10.155  TESObjectREFR::HasContainer
extern TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apThis);
// src: PDB 1.10.155  BGSInventoryItem::GetScratchItem
extern BGSInventoryItem* BGSInventoryItem_GetScratchItem();
// src: PDB 1.10.155  BSReadWriteLock::LockForRead
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* apThis);
// src: PDB 1.10.155  BSReadWriteLock::UnlockRead
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* apThis);

// the hotkey slot a walk marks as taken; the closure of <lambda_8d3d776e83064d999a207615cffbdb36>
struct HotkeyCapture
{
    char* pSlot;   // 0x0
};

// the container walk's functor: the item it hands on and the capture above; <lambda_16c8da74ebde66f40ec5bf77190664d2>
struct ContainerFunctor
{
    BGSInventoryItem* pItem;   // 0x0
    HotkeyCapture* pCapture;   // 0x8
};

// src: PDB 1.10.155  BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach
extern void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* apItems, const HotkeyCapture* apCapture);
// src: PDB 1.10.155  TESContainer::ForEachContainerObject
extern void TESContainer_ForEachContainerObject_lambda_16c8da74(TESContainer* apThis, const ContainerFunctor* apFunctor);

// src: PDB 1.10.155  BSScript::Internal::CachedErrorMessageImpl<char const *>: a vftable, the message, and the
// interned copy of it that GetErrorMsg hands out
class CachedErrorMessageImpl
{
public:
    explicit CachedErrorMessageImpl(const char* apMessage)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        pVftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        pMessage = apMessage;
        BSFixedString_ctor(&cachedMessage);
    }

    // Q14: the destructor is written out as a call because the original's body holds no exception frame
    void Release()
    {
        BSFixedString_dtor(&cachedMessage);
        BSScript_ICachedErrorMessage_dtor(this);
    }

    const void* pVftable;         // 0x0
    const char* pMessage;         // 0x8
    BSFixedString cachedMessage;  // 0x10
};

// src: PDB 1.10.155  BSStringT<char,-1,DynamicMemoryManagementPol>: the engine's scratch string
class BSStringT
{
public:
    BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    // Q14: the destructor is written out as a call because the original's body holds no exception frame
    void Release(char* apString)
    {
        if (apString != nullptr)
            MemoryManager::Instance().Deallocate(apString, false);
    }

    const char* c_str() const { return pString != nullptr ? pString : str_empty; }

    char* pString;            // 0x0
    unsigned short sLen;      // 0x8
    unsigned short sMaxLen;   // 0xa
};

// a scoped read lock on a BSReadWriteLock: locks in the constructor, releases in Release
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }

    // Q14: the destructor is written out as a call because the original's body holds no exception frame
    void Release()
    {
        if (pLock != nullptr)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;   // 0x0
};

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x141388280
        // Puts the bound object on a quickkey slot, either the one the script asked for or the first free one.
        void mem_Actor_MarkItemAsFavorite(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1, int arg2)
        {
            if (arg1 == nullptr)
            {
                CachedErrorMessageImpl error("Cannot favorite a None item");
                apVM->PostCachedErrorToLogger(&error, auiStackID, BSScript::kError);
                error.Release();
                return;
            }

            if (!arg1->IsBoundObject())
            {
                BSScript_IVirtualMachine_PostErrorToLogger_char_24_uint(apVM, "Invalid Favorite Target", auiStackID, BSScript::kError);
                return;
            }

            // the slots run from 1 to 12; -1 asks for the first free one
            if (arg2 != -1 && (unsigned int)(arg2 - 1) > 0xb)
            {
                BSStringT errorText;
                BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&errorText, "Invalid Favorite Slot: %d.  (Valid values are %d, 1-%d.)", arg2, -1, 12);

                const char* pMessage = errorText.c_str();
                char* pString = errorText.pString;
                CachedErrorMessageImpl error(pMessage);
                apVM->PostCachedErrorToLogger(&error, auiStackID, BSScript::kError);
                error.Release();
                errorText.Release(pString);
                return;
            }

            if (apSelf != TESObjectREFR_pPlayerRefr || apSelf->pInventoryList == nullptr)
                return;

            // the handle writes a BSPointerHandle into the byte the loop below reuses for its candidate slot
            char copenHotkey;
            InventoryInterface::Handle hInvHandle;
            InventoryInterface_Handle_ctor_TESBoundObject(&hInvHandle, TESObjectREFR_GetHandle(apSelf, (RefrHandle*)&copenHotkey), arg1);

            if (FavoritesManager_CanFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, arg1) &&
                !BGSInventoryInterface_IsFavorite(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &hInvHandle.uiID, -1))
            {
                copenHotkey = (char)arg2;
                char iSlot = 0;
                for (; copenHotkey == -1; ++iSlot)
                {
                    if (iSlot > 12)
                        break;

                    copenHotkey = iSlot;

                    HotkeyCapture capture;
                    capture.pSlot = &copenHotkey;

                    BGSInventoryList* pInventoryList = pPlayer_2->pInventoryList;
                    if (pInventoryList != nullptr)
                    {
                        BSAutoReadLock lock(pInventoryList->RWLock);
                        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8d3d776e(&pInventoryList->DataA, &capture);
                        lock.Release();
                    }
                    else
                    {
                        TESContainer* pContainer = TESObjectREFR_HasContainer(pPlayer_2);
                        if (pContainer != nullptr)
                        {
                            ContainerFunctor functor;
                            functor.pItem = BGSInventoryItem_GetScratchItem();
                            functor.pCapture = &capture;
                            TESContainer_ForEachContainerObject_lambda_16c8da74(pContainer, &functor);
                        }
                    }
                }

                // -2 stands for "no slot chosen", which the manager takes as slot 0
                FavoritesManager_SetQuickkeyItem_FavoritesMenu(BSTSingletonSDMBase_pinstanceS_FavoritesManager, &hInvHandle, -1, copenHotkey != -2 ? copenHotkey : 0);
            }

            InventoryInterface_Handle_dtor(&hInvHandle);
        }
    }
}
