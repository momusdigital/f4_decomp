// Functions of game/interface/hud/HUDNotificationEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <new>
#include <type_traits>
#include "TESForm.h"
#include "shared/XPChangeData.h"
#include "types/TESFullName.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/BGSQuestObjective.h"
#include "types/MapMarkerData.h"

// @f4 0x140a645d0  game/interface/hud/HUDNotificationEvents.cpp:107
// Builds a HUD notification for a quest: its title is the quest's name with the instance text filled in; an
// unnamed quest makes a suppressed notification.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (class name)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (class name)
template <class T, int N, template <class, int> class Policy>
class BSStringT : public Policy<T, N>
{
public:
    BSStringT() : data(0), size(0), capacity(0) {}
    ~BSStringT()
    {
        T* p = data;
        if (p) {
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    // src: PC_PDB_2019 0x140044040 (this instantiation)
    bool Set(const T* text, uint64_t maxLength);

    operator const T*() const { return data ? data : ""; }

    T* data;            // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x141b427f0
void** AssignStringHandle(void** handle, const char* string);

// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41d70
    BSFixedString(const BSFixedString& rhs);
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    void* pString;
};

// src: PC_PDB_2019 (class name)
class BSFixedStringCS
{
public:
    // src: PC_PDB_2019 0x141b426a0
    BSFixedStringCS();
    // src: PC_PDB_2019 0x141b427e0
    ~BSFixedStringCS();

    BSFixedStringCS& operator=(const char* text)
    {
        AssignStringHandle(&pString, text);
        return *this;
    }

    void* pString;
};





// src: PC_PDB_2019 (class key)
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t uiCurrentInstanceID;  // src: reasoned name
};


// src: PC_PDB_2019 (class name)
class BGSQuestInstanceText
{
public:
    // src: PC_PDB_2019 0x140575430
    static void ParseString(BSString& aInOutText, const TESQuest* apQuest, uint32_t auiInstanceID);
};


// A value that may be absent.  src: PC_PDB_2019 (class name)
template <class T>
class BSTOptional
{
public:
    BSTOptional(const T& other) : hasValue(false)
    {
        new (&storage) T(other);
        hasValue = true;
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type storage;
    bool hasValue;
};

extern BSFixedString HUDCRC32_HDT_QUEST_COMPLETED;

// src: PC_PDB_2019 (layout)
struct HUDNotificationEvent
{
    HUDNotificationEvent(TESQuest& arQuest, const XPChangeData& arXPChange);

    BSFixedString MessageType;
    BSFixedStringCS MessageTitle;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    const MapMarkerData* pMarkerData;
    BSTOptional<XPChangeData> XPChange;
    bool SuppressNotification;
};

// src: PC_PDB_2019 0x140a645d0
HUDNotificationEvent::HUDNotificationEvent(TESQuest& arQuest, const XPChangeData& arXPChange)
    : MessageType(HUDCRC32_HDT_QUEST_COMPLETED)
    , pQuest(&arQuest)
    , pObjective(0)
    , pMarkerData(0)
    , XPChange(arXPChange)
    , SuppressNotification(false)
{
    const char* questName = pQuest->GetFullName();
    BSString tempTitleString;
    tempTitleString.Set(questName, 0);
    SuppressNotification = !tempTitleString.data || !tempTitleString.data[0];
    if (!SuppressNotification) {
        BGSQuestInstanceText::ParseString(tempTitleString, pQuest, pQuest->uiCurrentInstanceID);
        MessageTitle = tempTitleString;
    }
}
