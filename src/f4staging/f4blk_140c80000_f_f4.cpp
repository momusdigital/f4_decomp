// src/f4staging/f4blk_140c80000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140c8f5b0
namespace f4m_140c8f5b0 {
// src: PC_PDB_2019 0x140c8f5b0 (function name, parameters aEvt and __formal)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and template argument names, the layouts of
// the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_SOUND = 0x2f
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (enumeration BSEventNotifyControl)
enum BSEventNotifyControl
{
    Continue = 0,
    Stop = 1
};

class BGSSoundCategory;
class BSISoundCategory;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing; no map name)
    static void FUN_14054f730(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of ProcessEvent)
struct PauseUICatsVisit
{
    bool bIsRadioPaused;

    BSContainer::ForEachResult operator()(BGSSoundCategory* apCategory) const;
};

// src: PDB 1.10.155 (the set's shim functor: the functor it carries)
template <class TFunctor>
struct SetForEachConstShimFunctor
{
    const TFunctor& rFunctor;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    // BSTScatterTableBase<...>::ForEachImpl over the set's shim functor for PauseUICatsVisit (src: PDB 1.10.155): the one
    // instance this unit calls; the shared map has no name for it.
    void FUN_140c94510(const SetForEachConstShimFunctor<PauseUICatsVisit>& arFunctor) const;

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases, GetIsElement and ForEach)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    // src: PC_PDB_2019 0x140bc0830 (the instance for BSFixedString)
    bool GetIsElement(const LookupType& arElem) const;

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor)
    {
        SetForEachConstShimFunctor<TFunctor> shim = { arFunctor };
        this->FUN_140c94510(shim);
    }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// src: PC_PDB_2019 0x141aee0e0 (the constructor), 0x141aee0f0 (Pause), 0x141aee160 (Unpause); src: PDB 1.10.155 (its member)
class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, unsigned short ausFadeTime);
    void Unpause(bool abPause, unsigned short ausFadeTime);

    BSISoundCategory* pCategory;
};

// src: PDB 1.10.155 (the sound category interface: the virtual destructor)
class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
};

// src: PDB 1.10.155 (class BGSLocalizedString: its string member)
class BSFixedStringCS
{
public:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (class BGSLocalizedString: its string member)
class BGSLocalizedString
{
public:
    BSFixedStringCS StringData;
};

// src: PDB 1.10.155 (the full-name component: its base and its member)
class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString strFullName;
};

// src: PDB 1.10.155 (bases; the size, 0x78)
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory
{
public:
    uint8_t unknown038[0x40];
};

namespace BGSAudio
{
    // BGSAudio::QPauseDuringLoadingMenuCategory (src: PDB 1.10.155): the shared map has no name at this address.
    BGSSoundCategory* FUN_14082fc70();
    // src: PC_PDB_2019 0x14082fb70
    BGSSoundCategory* QPlayerVoiceSoundCategory();
}

// src: PC_PDB_2019 0x14204b6d0
namespace InterfaceStrings
{
    const BSFixedString& QLoadingMenu();
}

// src: PC_PDB_2019 0x141aca390 (SetAudioThreadSleepTime)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& FUN_141ac9a70();

    void SetAudioThreadSleepTime(unsigned int auiSleepTime);
};

// Globals with no shared-map names, each read through its placeholder (src: PDB 1.10.155 for their names and types).
extern unsigned short DAT_145a6b078;                                     // MenuModeHandler::MenuFadeInMS
extern unsigned short DAT_145a6b074;                                     // MenuModeHandler::MenuFadeOutMS
extern unsigned int DAT_145a6b070;                                       // MenuModeHandler::RadioPauseCounter
extern unsigned int DAT_145a6b06c;                                       // MenuModeHandler::PlayerPauseCounter
extern unsigned int DAT_145a6b068;                                       // MenuModeHandler::SFXPauseCounter
extern int DAT_145a6b0d4;                                                // TESAudio::RegionSoundUpdateDisabler::iDisablerCount
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787eb0;  // MenuModeHandler::PausesRadio
extern BSTSet<BGSSoundCategory*, BSTScatterTableDefaultHashPolicy> DAT_143787f40;  // MenuModeHandler::PausableUICats
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787f10;  // MenuModeHandler::AudioIgnoresMenu
extern BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> DAT_143787ee0;  // MenuModeHandler::PlayerIgnoresMenu
extern unsigned int DAT_143787e48;                                       // uAudioThreadSleepTimeGameMode's value
extern unsigned int DAT_143787e30;                                       // uAudioThreadSleepTimeMenuMode's value

namespace TESAudio
{
    // src: PDB 1.10.155 (struct, the count, LockRegionUpdates and ReleaseRegionUpdates): the count is read at its use
    // through its placeholder, because the checker binds only placeholders.
    struct RegionSoundUpdateDisabler
    {
        static void LockRegionUpdates() { _InterlockedIncrement(reinterpret_cast<long*>(&DAT_145a6b0d4)); }
        static void ReleaseRegionUpdates() { _InterlockedDecrement(reinterpret_cast<long*>(&DAT_145a6b0d4)); }

        static int iDisablerCount;
    };
}

template <class TEvent> class BSTEventSource;

// src: PDB 1.10.155 (members, the constructor)
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& arMenuName, bool abIncrementing) : MenuName(arMenuName), Incrementing(abIncrementing) {}

    BSFixedString MenuName;
    bool Incrementing;
};

namespace
{
    // src: PC_PDB_2019 0x140c8f540
    void PauseUnpauseCategory(bool abPause, BSISoundCategory* apCategory, bool abFade, unsigned short ausFadeTime);

    namespace MenuModeHandler
    {
        // src: PC_PDB_2019 0x140c900d0
        void PauseUnpauseSFXCategories(bool abPause, unsigned short ausFadeTime);

        // src: PDB 1.10.155 (base; the size, 0x8)
        class MenuModeCounterListener : public BSTEventSink<MenuModeCounterChangedEvent>
        {
        public:
            virtual BSEventNotifyControl ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                      BSTEventSource<MenuModeCounterChangedEvent>* __formal);
        };
    }

    // src: PC_PDB_2019 0x140c8f5b0
    BSEventNotifyControl MenuModeHandler::MenuModeCounterListener::ProcessEvent(const MenuModeCounterChangedEvent& aEvt,
                                                                                BSTEventSource<MenuModeCounterChangedEvent>* __formal)
    {
        AutoMemContext memContext(MC_AUDIO_SOUND, false, __FILE__, __LINE__);

        if (aEvt.MenuName.pData == InterfaceStrings::QLoadingMenu().pData)
        {
            unsigned short ausFadeTime = aEvt.Incrementing ? DAT_145a6b074 : DAT_145a6b078;
            BGSSoundCategory* pCategory = BGSAudio::FUN_14082fc70();
            BSISoundCategory* pSoundCategory = pCategory ? static_cast<BSISoundCategory*>(pCategory) : 0;
            // Q14: the event's incrementing flag, read before the category's null test, kept for the bytes (the PDB lists no such local)
            bool bIncrementing = aEvt.Incrementing;
            if (pSoundCategory)
            {
                BSSoundCategoryHandle categoryHandle(pSoundCategory);
                if (bIncrementing)
                    categoryHandle.Pause(false, ausFadeTime);
                else
                    categoryHandle.Unpause(false, ausFadeTime);
            }
            return Continue;
        }

        int iIncrement = aEvt.Incrementing ? 1 : -1;

        if (DAT_143787eb0.GetIsElement(aEvt.MenuName))
        {
            bool bWasRadioPaused = DAT_145a6b070 != 0;
            DAT_145a6b070 += iIncrement;
            bool bIsRadioPaused = DAT_145a6b070 != 0;
            if (bWasRadioPaused != bIsRadioPaused)
            {
                const PauseUICatsVisit itemVisit = { bIsRadioPaused };
                DAT_143787f40.ForEach(itemVisit);
            }
        }

        if (DAT_143787f10.GetIsElement(aEvt.MenuName))
        {
            return Continue;
        }

        if (!DAT_143787ee0.GetIsElement(aEvt.MenuName))
        {
            bool bWasPlayerPaused = DAT_145a6b06c != 0;
            DAT_145a6b06c += iIncrement;
            bool bIsPlayerPaused = DAT_145a6b06c != 0;
            if (bWasPlayerPaused != bIsPlayerPaused)
            {
                BGSSoundCategory* pCategory = BGSAudio::QPlayerVoiceSoundCategory();
                PauseUnpauseCategory(bIsPlayerPaused, pCategory ? static_cast<BSISoundCategory*>(pCategory) : 0, true, 0);
            }
        }

        bool bWasSFXPaused = DAT_145a6b068 != 0;
        DAT_145a6b068 += iIncrement;
        bool bIsSFXPaused = DAT_145a6b068 != 0;
        if (bWasSFXPaused != bIsSFXPaused)
        {
            PauseUnpauseSFXCategories(bIsSFXPaused, aEvt.Incrementing ? DAT_145a6b074 : DAT_145a6b078);
            BSAudioManager::FUN_141ac9a70().SetAudioThreadSleepTime(bIsSFXPaused ? DAT_143787e30 : DAT_143787e48);
            if (bIsSFXPaused)
                TESAudio::RegionSoundUpdateDisabler::LockRegionUpdates();
            else
                TESAudio::RegionSoundUpdateDisabler::ReleaseRegionUpdates();
        }

        return Continue;
    }
}
}   // namespace f4m_140c8f5b0
