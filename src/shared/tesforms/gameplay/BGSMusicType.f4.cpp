// Functions of shared/tesforms/gameplay/BGSMusicType in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <new>
#include <utility>
#include <algorithm>
#include "BSScrapArray.h"
#include <string.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"
#include "types/BSIMusicTrack.h"

// @f4 0x1404bb2b0  shared/tesforms/gameplay/BGSMusicType.cpp:93
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSMusicType_DoPrepare {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1404bb2b0 (function name)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T, TAllocator) are ours; bytes no
// member names are gaps named by their offset)

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_AUDIO_MUSIC = 0x31
};

// Thread-local memory context at TLS offset 0x9c0 with no shared-map name (src: PDB 1.10.155)
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// src: PDB 1.10.155 (class AutoMemContext: constructor, destructor, Enter, Leave, iOldMemContext)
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
        iOldMemContext = etMemContextS;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PC_PDB_2019 0x141b12c80
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMax);
}

// src: PDB 1.10.155 (class BSIMusicTrack and its nested enumeration MUSIC_STATUS)
class BSIMusicTrack
{
public:
    enum MUSIC_STATUS
    {
        MS_INACTIVE = 0,
        MS_PLAYING = 1,
        MS_PAUSED = 2,
        MS_FINISHING = 3,
        MS_FINISHED = 4
    };

    virtual ~BSIMusicTrack();
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool abImmediate, float afFadeTime) = 0;
    virtual float GetDurationImpl() const = 0;
    virtual unsigned int GetType() const = 0;
    virtual bool TestCanPlay() const;
    virtual MUSIC_STATUS GetMusicStatus() const;
    virtual void DoSetDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();

    MUSIC_STATUS eTrackStatus;  // 08
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: operator[], QBuffer, QAllocSize,
// AddUninitialized, Add and SetAllocSize with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    void* QBuffer() { return TAllocator::QBuffer(); }
    const void* QBuffer() const { return TAllocator::QBuffer(); }
    unsigned int QAllocSize() const { return TAllocator::QAllocSize(); }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    bool SetAllocSize(unsigned int auiNewAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), auiNewAllocSize, sizeof(T));
    }
};

// src: PDB 1.10.155 (the free function template Shuffle over a BSTArray, named and with its parameter arArray as the PDB's instances of it have them; the body is ours)
template <class T, class TAllocator>
void Shuffle(BSTArray<T, TAllocator>& arArray)
{
    if (arArray.size > 1)
    {
        for (unsigned int uiIndex = arArray.size - 1; uiIndex > 0; --uiIndex)
        {
            const unsigned int uiSwapIndex = BSRandom::UnsignedInt(uiIndex + 1);
            T& rItem = arArray[uiIndex];
            T& rSwapItem = arArray[uiSwapIndex];
            std::swap(rItem, rSwapItem);
        }
    }
}

// src: PDB 1.10.155 (class, the destructor, virtual slots 0 to 6, flag and status accessors with their bodies,
// members at their offsets, static members, the size, 0x50)
class BSIMusicType
{
public:
    BSIMusicType();

    virtual ~BSIMusicType();
    virtual void DoUpdate() = 0;
    virtual void DoPlay() = 0;
    virtual void DoPause() = 0;
    virtual void DoFinish(bool abImmediate) = 0;
    virtual void DoApplyDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();
    virtual void DoPrepare();

    bool GetFlag(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    unsigned int GetFlags() const { return uiFlags; }
    bool QCycleTracks() const { return GetFlag(MST_CYCLE_TRACKS); }
    bool QUseTrackOrder() const { return GetFlag(MST_USE_TRACK_ORDER); }
    void SetTypeStatus(BSIMusicTrack::MUSIC_STATUS aeNewStatus) { eTypeStatus = aeNewStatus; }

    static const unsigned int MST_PLAYS_ONCE = 1;
    static const unsigned int MST_ABRUPT_TRANSITION = 2;
    static const unsigned int MST_CYCLE_TRACKS = 4;
    static const unsigned int MST_USE_TRACK_ORDER = 8;
    static const unsigned int MST_REMOVAL_QUEUED = 16;
    static const unsigned int MST_PLAYS_OVER = 32;
    static const unsigned int MST_DOESNT_QUEUE = 64;
    static const unsigned char MusicPriorityHighestC;
    static const unsigned char MusicPriorityDefaultC;
    static const unsigned char MusicPriorityLowestC;

    unsigned int uiFlags;        // 08
    unsigned char ucPriority;    // 0c
    unsigned char ucPadding;     // 0d
    unsigned short usDucksOtherMusicBy;  // 0e
    float fFadeTime;             // 10
    unsigned int uiCurrentTrackIndex;  // 14
    BSTArray<unsigned int, BSTArrayHeapAllocator> TrackHistoryA;              // 18
    BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator> TracksA;                  // 30
    BSIMusicTrack::MUSIC_STATUS eTypeStatus;                                  // 48
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, the overrides, static members, members at their
// offsets, the size, 0x78)
class BGSMusicType : public TESForm, public BSIMusicType
{
public:
    BGSMusicType();

    virtual ~BGSMusicType();
    virtual void DoUpdate();
private:
    virtual void DoPlay();
    virtual void DoPrepare();
public:
    virtual void DoPause();
private:
    virtual void DoFinish(bool abImmediate);
public:
    virtual void DoApplyDuckingAttenuation(unsigned short ausDucking);
    virtual void DoClearDucking();

    static const unsigned int uiTypeID;

    BSFixedString cFormEditorID;  // 70
};

// src: PC_PDB_2019 0x1404bb2b0
void BGSMusicType::DoPrepare()
{
    AutoMemContext memContext(MC_AUDIO_MUSIC, false, __FILE__, __LINE__);

    SetTypeStatus(BSIMusicTrack::MS_INACTIVE);

    if (!QCycleTracks()) return;
    if (TrackHistoryA.size != 0) return;

    unsigned int uiNewAllocSize = TracksA.size;
    if (TrackHistoryA.QAllocSize() > uiNewAllocSize) uiNewAllocSize = TrackHistoryA.QAllocSize();
    TrackHistoryA.SetAllocSize(uiNewAllocSize);

    for (unsigned int uiTrackIndex = 0; uiTrackIndex < TracksA.size; ++uiTrackIndex)
    {
        TrackHistoryA.Add(uiTrackIndex);
    }

    if (!QUseTrackOrder()) Shuffle(TrackHistoryA);
}
}   // namespace ns_BGSMusicType_DoPrepare
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1404bb430  shared/tesforms/gameplay/BGSMusicType.cpp:126
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSMusicType_DoPlay {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1404bb430 BGSMusicType::DoPlay

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* p) : pItem(p) {}
        ~iterator() {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& aRhs) const { return pItem != aRhs.pItem; }
        T* pItem;
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }

    T* data() { return static_cast<T*>(Allocator::QBuffer()); }
    T& operator[](uint32_t auiIndex) { return data()[auiIndex]; }

    int Find(const T& aValue)
    {
        int iIndex = -1;
        uint32_t i = 0;
        if (i < size) {
            T* pItem = data();
            do {
                if (iIndex != -1)
                    break;
                if (*pItem == aValue)
                    iIndex = i;
                ++pItem;
            } while (++i < size);
        }
        return iIndex;
    }
    iterator begin() { return !size ? 0 : data(); }
    iterator end() { return !size ? 0 : data() + size; }

    __forceinline void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1) {
            if (Allocator::QBuffer())
                size = 0;
        } else {
            MoveItems(Allocator::QBuffer(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    __forceinline iterator erase(iterator aIt)
    {
        uint32_t uiIndex = (uint32_t)(aIt.pItem - data());
        RemoveAt(uiIndex);
        return !size ? 0 : data() + uiIndex;
    }

    __forceinline void push_back(const T& aValue)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* p = data() + uiIndex;
            if (p)
                *p = aValue;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};


namespace BGSMusicUtil {
bool QualifyTracks(const BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>& arTracks, BSScrapArray<unsigned int>& arIndices, bool abFlag, unsigned int auiIndex);
bool PickRandomTrack(unsigned int& auiIndex, const BSTArray<BSIMusicTrack*, BSTArrayHeapAllocator>& arTracks, bool abAvoidRepeat, unsigned int auiLast);
}

class BSIMusicType {
public:
    virtual ~BSIMusicType();
    virtual void DoPlay();

    bool GetCycleTracks() const { return (uFlags >> 2) & 1; }

    uint32_t uFlags;
    uint8_t cPriority;
    uint8_t cPad0D;
    uint16_t sDucksOtherMusicBy;
    float fFadeTime;
    uint32_t uiCurrTrackIndex;
    BSTArray<unsigned int> TrackHistory;
    BSTArray<BSIMusicTrack*> Tracks;
    uint32_t eTypeStatus;
};


class BGSMusicType : public TESForm, public BSIMusicType {
private:
    virtual void DoPlay();
};

void BGSMusicType::DoPlay()
{
    BSScrapArray<unsigned int> candidateIndexA;
    if (eTypeStatus == 2) {
        if (uiCurrTrackIndex < Tracks.size)
            Tracks[uiCurrTrackIndex]->DoPlay();
        eTypeStatus = 1;
        return;
    }
    if (GetCycleTracks()) {
        bool bFound = false;
        if (BGSMusicUtil::QualifyTracks(Tracks, candidateIndexA, false, 0xFFFFFFFF)) {
            BSTArray<unsigned int>::iterator it = TrackHistory.begin();
            while (it != TrackHistory.end() && !bFound) {
                if (candidateIndexA.Find(*it) != -1) {
                    uiCurrTrackIndex = *it;
                    it = TrackHistory.erase(it);
                    TrackHistory.push_back(uiCurrTrackIndex);
                    bFound = true;
                } else {
                    ++it;
                }
            }
            if (bFound) {
                if (uiCurrTrackIndex < Tracks.size)
                    Tracks[uiCurrTrackIndex]->DoPlay();
                eTypeStatus = 1;
                return;
            }
        }
        eTypeStatus = 4;
        return;
    }
    if (BGSMusicUtil::PickRandomTrack(uiCurrTrackIndex, Tracks, Tracks.size > 1, uiCurrTrackIndex)
        || (uiCurrTrackIndex < Tracks.size && Tracks[uiCurrTrackIndex]->TestCanPlay())) {
        if (uiCurrTrackIndex < Tracks.size)
            Tracks[uiCurrTrackIndex]->DoPlay();
        eTypeStatus = 1;
    } else {
        eTypeStatus = 4;
    }
}
}   // namespace ns_BGSMusicType_DoPlay
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1404bc020  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 113 (0x71); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMusicType;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSMusicType, 113, 68, 8>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_ctor

// @f4 0x1404bc100
namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor {
// The destructor of ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMusicType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMusicType, 113>::ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMusicType_113_68_8_dtor

// @f4 0x142b6be50
namespace ns_atexit_sMusicTypeFactory {
// Destroys the global ConcreteFormFactory<BGSMusicType, 113>: clears the factory slot of form type 113 (0x71), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMusicType;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSMusicType (form type 113).
extern ConcreteFormFactory<BGSMusicType, 113> sMusicTypeFactory;

// Destroys the global factory at shutdown.
void atexit_sMusicTypeFactory()
{
    sMusicTypeFactory.ConcreteFormFactory<BGSMusicType, 113>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMusicTypeFactory
