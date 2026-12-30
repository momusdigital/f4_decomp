// Functions of game/misc/TESTrackedEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/BGSKeyword.h"

// @f4 0x140d68b30  game/misc/TESTrackedEvents.cpp:382
namespace ns_ChestLootedToMiscStatHandler_ProcessEvent {
class TBO_InstanceData;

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


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void Unk05();
    virtual void Unk06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial();
    virtual void LoadEdit(); virtual void CreateDuplicateForm();
    // src: reasoned name (virtual slot 0d; called with 1 right after a flag of the form is set)
    virtual void SetFormFlagChanged(uint32_t auiValue);

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;     // src: PC_PDB_2019 0x14008a430
};

// src: PC_PDB_2019 (BGSKeywordForm)
// src: RTTI (HasKeyword in virtual slot 1)
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    TESObjectCELL* parentCell;                       // b8
    float angle[4];                         // c0
    float location[4];                      // d0
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8
    LOADED_REF_DATA* pLoadedData;                      // f0
    BGSInventoryList* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (MiscStatManager)
namespace MiscStatManager
{
    int Increment(const BSFixedString& arStatName, bool abShowNotification);    // src: PC_PDB_2019 0x1401e1320
}

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

// src: PC_PDB_2019 (ChestLooted::Event)
namespace ChestLooted
{
    struct Event
    {
        BSPointerHandle<TESObjectREFR> hChest;     // 00
    };
}



// src: reasoned name (the keyword a container needs for its looting to count)
extern BGSKeyword* LootableChestKeyword_DO_pForm;
// src: reasoned name (the name of the misc stat counted here)
extern BSFixedString TESTrackedEvents_strChestsLooted;

namespace
{
    // src: RTTI (ChestLootedToMiscStatHandler, a sink of ChestLooted events)
    struct ChestLootedToMiscStatHandler : public BSTEventSink<ChestLooted::Event>
    {
        virtual BSEventNotifyControl ProcessEvent(const ChestLooted::Event& arEvent,
                                                  BSTEventSource<ChestLooted::Event>*);
    };

    // src: PC_PDB_2019 0x140d68b30
    BSEventNotifyControl ChestLootedToMiscStatHandler::ProcessEvent(const ChestLooted::Event& arEvent,
                                                                    BSTEventSource<ChestLooted::Event>*)
    {
        // Find the chest that was looted.
        BSScopedHandleRef<TESObjectREFR> spchest(LookupRefByHandle(arEvent.hChest));

        // Q14: the flag bit is read as a byte shifted down; the plain mask (formFlags & 0x10000) tests the
        // whole flag word instead.
        // Only a chest that has not been counted yet.
        if (!((uint8_t)(spchest->formFlags >> 16) & 1))
        {
            // Its base object must be a container (form type 1f).
            TESForm* pBase = spchest->pObjectReference;
            if (pBase->formType == 0x1f)
            {
                // Q14: the keyword is read into a local first; passed directly, the keyword form and the
                // keyword trade saved registers.
                BGSKeyword* pKeyword = LootableChestKeyword_DO_pForm;
                // The container's keyword form sits at 100.
                BGSKeywordForm* pKeywords = reinterpret_cast<BGSKeywordForm*>((char*)pBase + 0x100);
                if (pKeywords->HasKeyword(pKeyword, spchest->spExtraList->GetInstanceData()))
                {
                    // Count it in the misc stats once and mark the chest as counted.
                    MiscStatManager::Increment(TESTrackedEvents_strChestsLooted, true);
                    spchest->formFlags |= 0x10000;
                    spchest->SetFormFlagChanged(1);
                }
            }
        }
        return BSEventNotifyControl_Continue;
    }
}
}   // namespace ns_ChestLootedToMiscStatHandler_ProcessEvent
