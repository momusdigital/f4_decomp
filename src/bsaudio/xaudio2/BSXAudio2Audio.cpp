// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include <xaudio2.h>
#include <xaudio2fx.h>
#include "BSScrapArray.h"
#include <windows.h>
#include <math.h>
#include <xapobase.h>
#include <xapo.h>
#include "hkPlanarPrelude.h"
#include "shared/ArrayCount.h"
#include "shared/ChainTarget.h"
#include "shared/InitializedOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/BSAudio.h"
#include "BSFixedString.h"
#include "types/BSAudioListener.h"

// @f4 0x141af1270  bsaudio/xaudio2/BSXAudio2Audio.cpp:775
namespace ns_BSXAudio2Audio_GetSystemName {
extern char XAudio2Name;

class BGSProcedureRangeExecState
{
public:
    const void* BSXAudio2Audio_GetSystemName() const;
};

const void* BGSProcedureRangeExecState::BSXAudio2Audio_GetSystemName() const
{
    return &XAudio2Name;
}
}   // namespace ns_BSXAudio2Audio_GetSystemName

// @f4 0x141af1280  bsaudio/xaudio2/BSXAudio2Audio.cpp:795
namespace ns_BSXAudio2Audio_ctor {
struct BSXAudio2Audio
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};
extern void* BSXAudio2Audio_vftable[];
void BSAudio_ctor(BSXAudio2Audio* apThis);

BSXAudio2Audio* BSXAudio2Audio_ctor(BSXAudio2Audio* apThis)
{
	BSAudio_ctor(apThis);
	apThis->pVtable = BSXAudio2Audio_vftable;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_BSXAudio2Audio_ctor

// @f4 0x141af12c0  bsaudio/xaudio2/BSXAudio2Audio.cpp:801
namespace ns_BSXAudio2Audio_dtor {
extern "C" void* BSXAudio2Audio_vftable;
extern "C" void BSXAudio2GameSound_ClearDefaultOutputMatrices();
extern "C" void BSAudio_dtor(void* self);

struct BSXAudio2Audio {
    void* vtable;
    BSAudioListener* pListener;
};

extern "C" void BSXAudio2Audio_dtor(BSXAudio2Audio* self)
{
    self->vtable = &BSXAudio2Audio_vftable;
    void* p = self->pListener;
    if (p != nullptr) {
        typedef void (*Fn)(void*, int);
        delete reinterpret_cast<BSAudioListener*>(p);
    }
    self->pListener = nullptr;
    BSXAudio2GameSound_ClearDefaultOutputMatrices();
    BSAudio_dtor(self);
}
}   // namespace ns_BSXAudio2Audio_dtor

// @f4 0x141af1310  bsaudio/xaudio2/BSXAudio2Audio.cpp:812
namespace ns_BSXAudio2Audio_QMasteringVoice {
struct IXAudio2MasteringVoice;

class MasteringDevice {
public:
    IXAudio2MasteringVoice* GetVoice() const {
        return *reinterpret_cast<IXAudio2MasteringVoice* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};

extern "C" MasteringDevice* spMainGraph;
extern "C" MasteringDevice* spProtectedGraph;

class BSXAudio2Audio {
public:
    IXAudio2MasteringVoice* QMasteringVoice(bool useAlternate) const;
};

// src: PC_PDB_2019 0x141af1310
IXAudio2MasteringVoice* BSXAudio2Audio::QMasteringVoice(bool aProtected) const {
    MasteringDevice* const& selected = aProtected && spProtectedGraph ? spProtectedGraph : spMainGraph;
    return selected->GetVoice();
}
}   // namespace ns_BSXAudio2Audio_QMasteringVoice

// @f4 0x141af1340  bsaudio/xaudio2/BSXAudio2Audio.cpp:819
namespace ns_BSXAudio2Audio_QChannelMask {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio* spMainGraph;

// src: reasoned; the global audio object channel mask. Name unknown.
unsigned int BSXAudio2Audio_QChannelMask()
{
    return spMainGraph->channelMask;
}
}   // namespace ns_BSXAudio2Audio_QChannelMask

// @f4 0x141af1360  bsaudio/xaudio2/BSXAudio2Audio.cpp:909
namespace ns_BSXAudio2Audio_QXAudio2InstancePtr {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio* spMainGraph;

// src: reasoned; the global audio object device pointer, or null without one. Name unknown.
void* BSXAudio2Audio_QXAudio2InstancePtr()
{
    Audio* audio = spMainGraph;
    return audio ? audio->device : 0;
}
}   // namespace ns_BSXAudio2Audio_QXAudio2InstancePtr

// @f4 0x141af1380  bsaudio/xaudio2/BSXAudio2Audio.cpp:922
namespace ns_BSXAudio2Audio_GetCompatableSourceVoice {
struct IXAudio2VoiceCallback;
struct tWAVEFORMATEX;
struct Manager;
extern Manager* spMainGraph; // default manager
extern Manager* spProtectedGraph; // alternate manager

void BSXAudio2Graph_GetCompatableSourceVoice(Manager* manager, void* a, void* b, void* c, bool d, bool e);

struct BSXAudio2Audio
{
    void BSXAudio2Audio_GetCompatableSourceVoice(void* a, void* b, void* c, bool d, bool e, bool useAlternate);
};

// Forwards to the alternate manager when asked and present, otherwise to the default one.
void BSXAudio2Audio::BSXAudio2Audio_GetCompatableSourceVoice(void* apFormat, void* arMonitorsA, void* apCallbackInterface, bool abMusicVoice, bool aucDesiredReverb, bool aProtected)
{
    Manager** manager = aProtected && spProtectedGraph ? &spProtectedGraph : &spMainGraph;
    BSXAudio2Graph_GetCompatableSourceVoice(*manager, apFormat, arMonitorsA, apCallbackInterface, abMusicVoice, aucDesiredReverb);
}
}   // namespace ns_BSXAudio2Audio_GetCompatableSourceVoice

// @f4 0x141af1420  bsaudio/xaudio2/BSXAudio2Audio.cpp:935
namespace ns_BSXAudio2Audio_PatchVoiceToReverbIndex {
class BSXAudio2Audio;
extern void* spMainGraph;
extern void* spProtectedGraph;

void BSXAudio2Graph_PatchVoiceToReverbIndex(void* object, uint64_t source, uint64_t count, uint64_t index, uint8_t value);

void BSXAudio2Audio_PatchVoiceToReverbIndex(BSXAudio2Audio* object, uint64_t apVoice, uint64_t auiSrcChannels, uint64_t arMonitorsA, uint8_t aucDesiredReverb, uint64_t afReverbLevel, bool aProtected)
{
    void** target;
    if (aProtected != 0 && spProtectedGraph != 0)
        target = &spProtectedGraph;
    else
        target = &spMainGraph;
    BSXAudio2Graph_PatchVoiceToReverbIndex(*target, apVoice, auiSrcChannels, arMonitorsA, aucDesiredReverb);
}
}   // namespace ns_BSXAudio2Audio_PatchVoiceToReverbIndex

// @f4 0x141af1460  bsaudio/xaudio2/BSXAudio2Audio.cpp:947
namespace ns_BSXAudio2Audio_SetReverbSendOnVoice {
class BSXAudio2Audio;
struct IXAudio2SourceVoice;
extern void* spProtectedGraph;
extern void* spMainGraph;

void BSXAudio2Graph_SetReverbSendOnVoice(void* target, void* a, void* b, void* c, uint8_t flag);

void BSXAudio2Audio_SetReverbSendOnVoice(BSXAudio2Audio* unused, IXAudio2SourceVoice* apVoice, void* auiVoiceChannelsC, void* afSendLevelC, uint8_t aucDesiredReverb, bool aProtected)
{
    void** slot;
    if (aProtected && spProtectedGraph)
        slot = &spProtectedGraph;
    else
        slot = &spMainGraph;
    BSXAudio2Graph_SetReverbSendOnVoice(*slot, apVoice, auiVoiceChannelsC, afSendLevelC, aucDesiredReverb);
}
}   // namespace ns_BSXAudio2Audio_SetReverbSendOnVoice

// @f4 0x141af14a0  bsaudio/xaudio2/BSXAudio2Audio.cpp:959
namespace ns_BSXAudio2Audio_SetMonitorSendOnVoice {
class BSXAudio2Audio;
struct IXAudio2SourceVoice;
extern void* spMainGraph;
extern void* spProtectedGraph;
void* BSXAudio2Graph_SetMonitorSendOnVoice(void* a, void* b, void* c, void* d);

void* BSXAudio2Audio_SetMonitorSendOnVoice(BSXAudio2Audio* a, IXAudio2SourceVoice* apVoice, void* auiInChannels, void* auiMonitorID, void* afSendLevel, bool aProtected)
{
    void** slot;
    if (aProtected && spProtectedGraph != 0)
        slot = &spProtectedGraph;
    else
        slot = &spMainGraph;
    return BSXAudio2Graph_SetMonitorSendOnVoice(*slot, apVoice, auiInChannels, auiMonitorID);
}
}   // namespace ns_BSXAudio2Audio_SetMonitorSendOnVoice

// @f4 0x141af1820  bsaudio/xaudio2/BSXAudio2Audio.cpp:969
namespace ns_BSXAudio2Audio_ApplyReverbType {
struct EffectDispatcher;
struct TimedEffect;
struct EffectManager;

extern EffectDispatcher* spMainGraph;
extern EffectDispatcher* spProtectedGraph;

void BSXAudio2Graph_ApplyReverbType(EffectDispatcher* dispatcher, uint8_t channel, const TimedEffect* effect, uint64_t duration);

void BSXAudio2Audio_ApplyReverbType(EffectManager*, uint8_t aucReverbIndex, const TimedEffect* apReverb, uint64_t auiTransitionMS)
{
    if (spMainGraph)
        BSXAudio2Graph_ApplyReverbType(spMainGraph, aucReverbIndex, apReverb, auiTransitionMS);

    if (spProtectedGraph)
        BSXAudio2Graph_ApplyReverbType(spMainGraph, aucReverbIndex, apReverb, auiTransitionMS);
}
}   // namespace ns_BSXAudio2Audio_ApplyReverbType

// @f4 0x141af1d20  bsaudio/xaudio2/BSXAudio2Audio.cpp:1067
namespace ns_BSXAudio2Audio_GetReceiver {
// BSSpinLock::Lock
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();

// Holds a BSSpinLock for the lifetime of the scope (BSSpinLock::Unlock inlined in the destructor).
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, NULL); }
    ~SpinLockGuard()
    {
        uint32_t previous = lock->lockCount;
        uint32_t count = previous - 1;
        if (count == 0)
        {
            lock->owningThread = count;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, count, previous);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    BSSpinLock* lock;
};

// A sound entry: the sound and its data (the name lives at data + 0x34).
struct LocalSoundEntry {
    char* data;
    void* sound;
};

// BSTSmallArray<SoundEntry, 8>.
struct SoundArray {
    uint32_t capacity;   // 00 (top bit: inline storage)
    char pad04[4];
    union {
        LocalSoundEntry* heap;           // 08
        LocalSoundEntry local[8];
    };
    uint32_t size;       // 88

    LocalSoundEntry* Items() { return (capacity >> 31) ? local : heap; }
};

extern BSSpinLock MonitorLock;
extern SoundArray ActiveMonitorsA;
// The empty name.
extern const char* BSAudioMonitor_Receiver_NoMonitor;

struct SoundName {
    explicit SoundName(const char* text) : text(text) {}
    const char* text;
};

// Stand-in for BSXAudio2Audio.
struct BSXAudio2Audio {
    SoundName BSXAudio2Audio_GetReceiver(uint32_t id);
};

// src: RTTI - BSXAudio2Audio, virtual function slot 11: the name of sound `id` (empty when unknown).
SoundName BSXAudio2Audio::BSXAudio2Audio_GetReceiver(uint32_t auiMonitorID)
{
    SpinLockGuard guard(&MonitorLock);
    if (auiMonitorID < ActiveMonitorsA.size && ActiveMonitorsA.Items()[auiMonitorID].data != NULL && ActiveMonitorsA.Items()[auiMonitorID].sound != NULL)
    {
        return SoundName(ActiveMonitorsA.Items()[auiMonitorID].data + 0x34);
    }
    return SoundName(BSAudioMonitor_Receiver_NoMonitor);
}
}   // namespace ns_BSXAudio2Audio_GetReceiver

// @f4 0x141af1e20  bsaudio/xaudio2/BSXAudio2Audio.cpp:1078
namespace ns_BSXAudio2Audio_SetSpeedOfSound {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio* spMainGraph;

extern "C" __declspec(dllimport) long __stdcall X3DAudioInitialize(unsigned int speakerChannelMask, float speedOfSound, unsigned char* instance);

// src: reasoned layout: the X3DAudio instance handle at +0x18
struct BSXAudio2Audio {
    char unk00[0x18];
    unsigned char handle[20];  // 18
};

// src: XAudio2 import (X3DAudioInitialize); initializes the 3D audio handle for the global channel mask. Name unknown.
long BSXAudio2Audio_SetSpeedOfSound(BSXAudio2Audio* listener, float afSpeedUnitsPerSec)
{
    return X3DAudioInitialize(spMainGraph->channelMask, afSpeedUnitsPerSec, listener->handle);
}
}   // namespace ns_BSXAudio2Audio_SetSpeedOfSound

// @f4 0x141af1e40  bsaudio/xaudio2/BSXAudio2Audio.cpp:1086
namespace ns_BSXAudio2Audio_GetDeviceInfo {
// src: reasoned; the global audio object at 0x145b0d6c0 (pointer at +8, channel mask at +0x128)
struct Audio {
    void* unk000;
    void* device;               // 008
    char unk010[0x118];
    unsigned int channelMask;   // 128
};

extern Audio* spMainGraph;

void BSXAudio2Graph_GetDeviceInfo(Audio* audio);

// src: reasoned; BSXAudio2Graph_GetDeviceInfo on the global audio object when there is one. Name unknown.
void BSXAudio2Audio_GetDeviceInfo()
{
    Audio* audio = spMainGraph;
    if (audio) {
        BSXAudio2Graph_GetDeviceInfo(audio);
    }
}
}   // namespace ns_BSXAudio2Audio_GetDeviceInfo

// @f4 0x141af1f90  bsaudio/xaudio2/BSXAudio2Audio.cpp:787
class Object {
public:
    virtual void DeletingDestructor(unsigned int flags);
};

extern Object* registerBSXAudio2Audio;

void BSXAudio2DataSrc_KillSDM();

// src: reasoned; BSXAudio2DataSrc_KillSDM, then deletes the global object and clears it. Name unknown.
void BSXAudio2Audio_KillSDM()
{
    BSXAudio2DataSrc_KillSDM();
    if (registerBSXAudio2Audio) {
        registerBSXAudio2Audio->DeletingDestructor(1);
    }
    registerBSXAudio2Audio = 0;
}

// @f4 0x141af1fe0  bsaudio/xaudio2/BSXAudio2Audio.cpp:757
namespace ns_CreateGraphs {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();

struct AudioEngine
{
    char pad000[0x131];
    bool ready;     // 0x131
    char pad132[6];

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
};

AudioEngine* BSXAudio2Graph_ctor(void* self, int arg) throw();
void BSXAudio2Graph_scalar_deleting_dtor(AudioEngine*, unsigned) throw();

extern AudioEngine* spMainGraph;
extern AudioEngine* spProtectedGraph;

static void Reset(AudioEngine*& slot, AudioEngine* value) throw()
{
    if (value != slot)
    {
        AudioEngine* old = slot;
        slot = value;
        if (old)
            BSXAudio2Graph_scalar_deleting_dtor(old, 1);
    }
}

bool CreateGraphs() throw()
{
    void* memory = AudioEngine::operator new(0x138);
    AudioEngine* created = memory ? BSXAudio2Graph_ctor(memory, 0) : 0;
    Reset(spMainGraph, created);
    return spMainGraph && spMainGraph->ready && (!spProtectedGraph || spProtectedGraph->ready);
}
}   // namespace ns_CreateGraphs

// @f4 0x141af2140  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_XAudio2Monitor {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<Size>: local storage while bit 31 of the first word is set)
template <unsigned int Size>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiFlags & 0x80000000) ? cLocal : pHeap; }

    unsigned int uiFlags;    // 0x00
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[Size];
    };                       // 0x08
};

// src: modding community (BSTArray over an allocator; the element count follows the allocator)
template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(uiSize == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiSize); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);

    unsigned int uiSize;
};

// src: XAudio2 (IXAudio2Voice: DestroyVoice is slot 18)
class IXAudio2Voice
{
public:
    virtual void unresolved_vfunc_0();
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
    virtual void DestroyVoice();
};

// src: PC_PDB_2019 (the monitor's effect object: its destructor is slot 14)
class MonitorAPO
{
public:
    virtual void unresolved_vfunc_0();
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
    virtual ~MonitorAPO();
};

namespace
{
    // src: PC_PDB_2019 (anonymous XAudio2Monitor: an effect and the voice it watches)
    struct XAudio2Monitor
    {
        MonitorAPO* pEffect;   // 0x00
        IXAudio2Voice* pVoice;           // 0x08
    };

    // Destroys each monitor's voice and deletes its effect.
    // src: PC_PDB_2019 (anonymous MonitorReleaser)
    struct MonitorReleaser
    {
        BSContainer::ForEachResult operator()(XAudio2Monitor& arMonitor)
        {
            if (arMonitor.pVoice)
                arMonitor.pVoice->DestroyVoice();
            delete arMonitor.pEffect;
            return BSContainer::kContinue;
        }
    };
}

// src: PC_PDB_2019 0x141af2140
template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor& functor)
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (functor(*it) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult BSTArray<XAudio2Monitor, BSTSmallArrayHeapAllocator<128> >::ForEach<MonitorReleaser>(MonitorReleaser& functor);
}   // namespace ns_BSTArray_ForEach_XAudio2Monitor

// @f4 0x141af21e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSAudio(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudio(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudio(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSAudio(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSAudio(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio

// @f4 0x141af2350  bscore/BSTScatterTable.h:1058
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BSAudio(void* self);
}

struct EntryOwner
{
    char pad_0[0xd8];
    void* entryList_d8;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(self, self->entryList_d8, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BSAudio(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(self, self->entryList_d8, index, item, arg3, arg4);
    }
    return result;
}

// @f4 0x141af23f0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BSXAudio2Audio {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BSXAudio2Audio;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSAudio(BSFixedString& key, IBSTCreator<BSAudio>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSAudio();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > : public BSTDerivedCreator<BSXAudio2Audio, BSAudio > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<BSAudio>* creator = this;
        BSTSingletonImplicit_QInstance_BSAudio()->creators.BSTScatterTableBase_SetAtImpl_BSAudio(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > : public AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BSXAudio2Audio

// @f4 0x141af2440  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BSXAudio2Audio {
class BSAudio;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class BSXAudio2Audio;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSAudio(BSFixedString& key, IBSTCreator<BSAudio>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSAudio();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio >, BSTCreateFactoryManager<BSFixedString, BSAudio, 4 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<BSAudio>* creator = this;
    BSTSingletonImplicit_QInstance_BSAudio()->creators.BSTScatterTableBase_SetAtImpl_BSAudio(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_BSXAudio2Audio

// @f4 0x141af2490  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_XAUDIO2_SEND_DESCRIPTOR_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_XAUDIO2_SEND_DESCRIPTOR_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_XAUDIO2_SEND_DESCRIPTOR_ctor

// @f4 0x141af24c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_ctor

// @f4 0x141af24f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint32_t unk_field_17;
};

TargetObject* BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x88);
    return self;
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_ctor

// @f4 0x141af2550  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_IBSTCreator_BSAudio_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_IBSTCreator_BSAudio_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_IBSTCreator_BSAudio_ctor

// @f4 0x141af2580  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSAudio(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSAudio(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x141af25c0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_XAudio2Monitor_8_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint32_t unk_field_17;
};

TargetObject* BSTSmallArray_XAudio2Monitor_8_ctor(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x88);
    return self;
}
}   // namespace ns_BSTSmallArray_XAudio2Monitor_8_ctor

// @f4 0x141af2610  bsaudio/xaudio2/BSXAudio2Audio.cpp:467
namespace ns_BSXAudio2Graph_ctor {
// The default reverb parameters of a graph entry (the I3DL2 default preset).
static const XAUDIO2FX_REVERB_I3DL2_PARAMETERS DefaultReverbParamsC = XAUDIO2FX_I3DL2_PRESET_DEFAULT;
enum XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER { AllProcessors = XAUDIO2_ANY_PROCESSOR };
long XAudio2Create(IXAudio2**, unsigned int, XAUDIO2_WINDOWS_PROCESSOR_SPECIFIER);

namespace
{
    // Entry and graph field names are inferred from audio setup and monitor use.
    struct ReverbEntry
    {
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS startParams;
        XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
        IUnknown* effect;
        IXAudio2SubmixVoice* voice;
        UINT64 startTime;
        UINT64 endTime;
    };

    class BSXAudio2Graph : public IXAudio2EngineCallback
    {
    public:
        BSXAudio2Graph(bool aProtected);
        STDMETHOD_(void, OnProcessingPassStart)();
        STDMETHOD_(void, OnProcessingPassEnd)();
        STDMETHOD_(void, OnCriticalError)(HRESULT);
    private:
        IXAudio2* engine;
        IXAudio2MasteringVoice* masteringVoice;
        ReverbEntry entries[2];
        DWORD channelMask;
        UINT32 channels;
        bool callbacksRegistered;
        bool valid;
        bool monitorEnabled;
    };
}

bool BSXAudio2Graph_SetupMasteringVoice(BSXAudio2Graph*, bool);
bool BSXAudio2Graph_SetupReverb(BSXAudio2Graph*);

// src: PC_PDB_2019 0x141af2610
BSXAudio2Graph::BSXAudio2Graph(bool aProtected)
    : engine(NULL), masteringVoice(NULL)
{
    for (unsigned i = 0; i < _countof(entries); ++i)
    {
        entries[i].startParams = DefaultReverbParamsC;
        entries[i].targetParams = DefaultReverbParamsC;
        entries[i].effect = NULL;
        entries[i].voice = NULL;
        entries[i].startTime = 0;
        entries[i].endTime = 0;
    }

    channelMask = 0;
    channels = 0;
    callbacksRegistered = false;
    valid = false;
    monitorEnabled = !aProtected;

    valid = XAudio2Create(&engine, 0, AllProcessors) >= 0
        && BSXAudio2Graph_SetupMasteringVoice(this, aProtected) && BSXAudio2Graph_SetupReverb(this);
}
}   // namespace ns_BSXAudio2Graph_ctor

// @f4 0x141af27c0  bsaudio/xaudio2/BSXAudio2Audio.cpp:121
namespace ns_MonitorAPO_ctor {
class MonitorAPO;
class AudioEffectRegistration;

struct MonitorAPOState {
    void* buffer;
    uint32_t sampleCount;
    float interval;
};

extern const void* const MonitorAPO_vftable[];
extern const AudioEffectRegistration MonitorRegC;
extern const float real_3a83126f;

void CXAPOBase_ctor(MonitorAPO* monitor, const AudioEffectRegistration* registration);

// src: RTTI (MonitorAPO dispatch table) and the setup of its monitoring state.
MonitorAPO* InitializeAudioMonitor(MonitorAPO* monitor, float afDecayHalflife)
{
    CXAPOBase_ctor(monitor, &MonitorRegC);
    unsigned char* storage = reinterpret_cast<unsigned char*>(monitor);
    const float minimumInterval = real_3a83126f;
    *reinterpret_cast<const void* const**>(storage) = MonitorAPO_vftable;

    MonitorAPOState* state = reinterpret_cast<MonitorAPOState*>(storage + 0x30);
    state->buffer = nullptr;
    state->sampleCount = 0;

    if (afDecayHalflife > minimumInterval) {
        state->interval = afDecayHalflife;
    } else {
        state->interval = minimumInterval;
    }
    return monitor;
}
}   // namespace ns_MonitorAPO_ctor

// @f4 0x141af2820  bsaudio/xaudio2/BSXAudio2Audio.cpp:66
namespace ns_ReverbSendData_ctor {
// XAudio2 2.7 (DirectX SDK June 2010) I3DL2 reverb parameters, xaudio2fx.h
#pragma pack(push, 1)
struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS {
    float WetDryMix;
    int Room;
    int RoomHF;
    float RoomRolloffFactor;
    float DecayTime;
    float DecayHFRatio;
    int Reflections;
    float ReflectionsDelay;
    int Reverb;
    float ReverbDelay;
    float Diffusion;
    float Density;
    float HFReference;
};
#pragma pack(pop)

namespace {

class ReverbSendData {
public:
    ReverbSendData();

    XAUDIO2FX_REVERB_I3DL2_PARAMETERS params[2];   // 0x00
    void* first;     // 0x68
    void* second;    // 0x70
    void* third;     // 0x78
    void* fourth;    // 0x80
};

// Both parameter sets start from the defaults.
// src: PC_PDB_2019 0x141af2820
ReverbSendData::ReverbSendData()
{
    // XAUDIO2FX_I3DL2_PRESET_DEFAULT
    static const XAUDIO2FX_REVERB_I3DL2_PARAMETERS defaults = { 100, -10000, 0, 0.0f, 1.00f, 0.50f, -10000, 0.020f, -10000, 0.040f, 100.0f, 100.0f, 5000.0f };
    for (int i = 0; i < 2; ++i) {
        params[i] = defaults;
    }
    first = 0;
    second = 0;
    third = 0;
    fourth = 0;
}

}  // namespace
}   // namespace ns_ReverbSendData_ctor

// @f4 0x141af28d0
namespace ns_BSScrapArray_XAUDIO2_SEND_DESCRIPTOR_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_XAUDIO2_SEND_DESCRIPTOR_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_XAUDIO2_SEND_DESCRIPTOR_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_XAUDIO2_SEND_DESCRIPTOR_dtor

// @f4 0x141af2900  bscore/BSTArray.inl:155
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_dtor

// @f4 0x141af2930  bscore/BSTArray.inl:155
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_dtor {
// BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray::BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_dtor

// @f4 0x141af29a0
namespace ns_BSTSmallArray_XAudio2Monitor_8_dtor {
// BSTSmallArray_XAudio2Monitor_8_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_XAudio2Monitor_8_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray::BSTSmallArray_XAudio2Monitor_8_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_XAudio2Monitor_8_dtor

// @f4 0x141af2a10  bsaudio/xaudio2/BSXAudio2Audio.cpp:477
namespace ns_BSXAudio2Graph_dtor {
// The engine-callback interface the graph implements: the three slots of its
// vtable.  src: RTTI (??_7BSXAudio2Graph@?A0x10161111@@6B@ lists exactly these)
class IXAudio2EngineCallback {
public:
    virtual void OnProcessingPassStart() = 0;
    virtual void OnProcessingPassEnd() = 0;
    virtual void OnCriticalError(long error) = 0;
};

// The voice interface the graph destroys; DestroyVoice is its last slot.
// src: modding community (XAudio2)
class IXAudio2Voice {
public:
    virtual unsigned int GetVoiceDetails(void* details) = 0;
    virtual void SetOutputVoices(const void* sendList) = 0;
    virtual void SetEffectChain(const void* effectChain) = 0;
    virtual void EnableEffect(unsigned int effectIndex) = 0;
    virtual void DisableEffect(unsigned int effectIndex) = 0;
    virtual bool GetEffectState(unsigned int effectIndex) = 0;
    virtual void SetEffectParameters(unsigned int effectIndex, const void* parameters) = 0;
    virtual void GetEffectParameters(unsigned int effectIndex, void* parameters) = 0;
    virtual void SetFilterParameters(const void* parameters) = 0;
    virtual void GetFilterParameters(void* parameters) = 0;
    virtual void SetOutputFilterParameters(IXAudio2Voice* destination, const void* parameters) = 0;
    virtual void GetOutputFilterParameters(IXAudio2Voice* destination, void* parameters) = 0;
    virtual void SetVolume(float volume) = 0;
    virtual float GetVolume() = 0;
    virtual void SetChannelVolumes(unsigned int channels, const float* volumes) = 0;
    virtual void GetChannelVolumes(unsigned int channels, float* volumes) = 0;
    virtual void SetOutputMatrix(IXAudio2Voice* destination, unsigned int sourceChannels, unsigned int destinationChannels, const float* levelMatrix) = 0;
    virtual void GetOutputMatrix(IXAudio2Voice* destination, unsigned int sourceChannels, unsigned int destinationChannels, float* levelMatrix) = 0;
    virtual void DestroyVoice() = 0;
};

// The engine interface the graph drives: Initialize, the callback registration
// and COM reference counting.  src: modding community (XAudio2)
class IXAudio2 {
public:
    virtual long QueryInterface(const void* iid, void** object) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
    virtual unsigned int GetDeviceCount() = 0;
    virtual long GetDeviceDetails(unsigned int index, void* details) = 0;
    virtual long Initialize(unsigned int flags, unsigned int processor) = 0;
    virtual long RegisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
    virtual void UnregisterForCallbacks(IXAudio2EngineCallback* callback) = 0;
};

// One rendering-format block of the graph: thirteen 32-bit words, the last of
// which is the sample rate.  src: reasoned (layout the constructor fills)
struct AudioFormatDesc {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t sampleRate;
};

// One XAudio2 graph: the engine, its mastering voice and the rendering formats.
// src: RTTI (??_R0?AVBSXAudio2Graph@?A0x10161111@@@8)
class BSXAudio2Graph {
public:
    ~BSXAudio2Graph();

    void* vtable;                   // +0x00 ??_7BSXAudio2Graph@?A0x10161111@@6B@
    IXAudio2* engine;               // +0x08 the engine, driven through its own vtable
    IXAudio2Voice* masteringVoice;  // +0x10 destroyed before the engine is released
    AudioFormatDesc formatsA[2];    // +0x18
    void* unk80;                    // +0x80
    void* unk88;                    // +0x88
    void* unk90;                    // +0x90
    void* unk98;                    // +0x98
    AudioFormatDesc formatsB[2];    // +0xa0
    void* unk108;                   // +0x108
    void* unk110;                   // +0x110
    void* unk118;                   // +0x118
    void* unk120;                   // +0x120
    void* unk128;                   // +0x128
    bool callbacksRegistered;       // +0x130 the callbacks are still registered
    bool ready;                     // +0x131
    bool initialised;               // +0x132
};

// The graph's vtable, kept as data because the class is not re-created here.
extern char BSXAudio2Graph_vftable;

// Tears the graph down: destroys the mastering voice, unregisters the engine
// callbacks when they are still registered and releases the engine.
BSXAudio2Graph::~BSXAudio2Graph()
{
    vtable = &BSXAudio2Graph_vftable;

    if (masteringVoice) {
        masteringVoice->DestroyVoice();
        masteringVoice = 0;
    }

    if (engine) {
        if (callbacksRegistered)
            engine->UnregisterForCallbacks(reinterpret_cast<IXAudio2EngineCallback*>(this));
        engine->Release();
        engine = 0;
    }
}
}   // namespace ns_BSXAudio2Graph_dtor

// @f4 0x141af2a80  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_BSXAudio2Graph_BSTSmartPointerAutoPtr_operator_assign {
void BSXAudio2Graph_scalar_deleting_dtor(void* object, unsigned int flags);

struct Owner {
    void* object;  // 00
};

// src: reasoned; takes the new object and deletes the old one (BSXAudio2Graph_scalar_deleting_dtor with 1); returns the holder. Name unknown.
Owner* BSTSmartPointer_BSXAudio2Graph_BSTSmartPointerAutoPtr_operator_assign(Owner* owner, void* apRhs)
{
    void* old = owner->object;
    if (apRhs != old) {
        owner->object = apRhs;
        if (old) {
            BSXAudio2Graph_scalar_deleting_dtor(old, 1);
        }
    }
    return owner;
}
}   // namespace ns_BSTSmartPointer_BSXAudio2Graph_BSTSmartPointerAutoPtr_operator_assign

// @f4 0x141af2b70  bsaudio/xaudio2/BSXAudio2Audio.cpp:191
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(int value);
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
};

struct ObjectHolder
{
    VirtualObject* unknown000;
    VirtualObject* unknown008;
};

int MonitorReleaser_operator_call(void* self, ObjectHolder* holder)
{
    if (holder->unknown008 != NULL)
        holder->unknown008->unknown090();
    if (holder->unknown000 != NULL)
        holder->unknown000->unknown070(1);
    return 1;
}

// @f4 0x141af2bb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSXAudio2Audio {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSAudio;

class BSFixedString;

class BSXAudio2Audio;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public BSTDerivedCreator<BSXAudio2Audio, BSAudio> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VBSXAudio2Audio@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
struct AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<BSXAudio2Audio, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BSXAudio2Audio

// @f4 0x141af2c00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSXAudio2Audio {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSAudio;

class BSFixedString;

class BSXAudio2Audio;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VBSAudio@@$03@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>> : public BSTDerivedCreator<BSXAudio2Audio, BSAudio> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<BSXAudio2Audio, BSAudio>, BSTCreateFactoryManager<BSFixedString, BSAudio, 4>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSXAudio2Audio

// @f4 0x141af2c50
namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSAudio;

class BSXAudio2Audio;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VBSXAudio2Audio@@VBSAudio@@@@)
template <>
struct BSTDerivedCreator<BSXAudio2Audio, BSAudio> : public IBSTCreator<BSAudio> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<BSXAudio2Audio, BSAudio>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<BSXAudio2Audio, BSAudio>* object, unsigned int flags)
{
    object->BSTDerivedCreator<BSXAudio2Audio, BSAudio>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_scalar_deleting_dtor

// @f4 0x141af2ca0
namespace ns_IBSTCreator_BSAudio_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSAudio;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSAudio@@@@)
template <>
struct IBSTCreator<BSAudio> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<BSAudio>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<BSAudio>* object, unsigned int flags)
{
    object->IBSTCreator<BSAudio>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IBSTCreator_BSAudio_scalar_deleting_dtor

// @f4 0x141af2cf0
namespace ns_BSXAudio2Audio_scalar_deleting_dtor {
// BSXAudio2Audio::`scalar deleting destructor' // src: PDB 1.10.155

extern const unsigned char BSXAudio2Audio_vftable[];  // BSXAudio2Audio::`vftable' // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void __fastcall BSXAudio2GameSound_ClearDefaultOutputMatrices();                                  // BSXAudio2GameSound::ClearDefaultOutputMatrices // src: PDB 1.10.155
void __fastcall BSAudio_dtor(void* thisptr);                     // BSAudio::~BSAudio // src: PDB 1.10.155
void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uinitFence);
void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);

struct BSAudioListener;  // src: PDB 1.10.155

struct BSAudioListenerVtbl  // src: PDB 1.10.155
{
    void (__fastcall* dtor)(BSAudioListener*, int);  // dtr_BSAudioListener // src: PDB 1.10.155
};

struct BSAudioListener  // src: PDB 1.10.155
{
    const BSAudioListenerVtbl* vftable;  // src: PDB 1.10.155
};

struct BSXAudio2Audio  // src: PDB 1.10.155
{
    const unsigned char* vftable;
    BSAudioListener* pListener;  // src: PDB 1.10.155
};

BSXAudio2Audio* __fastcall BSXAudio2Audio_scalar_deleting_dtor(BSXAudio2Audio* thisptr, int deallocate)
{
    thisptr->vftable = BSXAudio2Audio_vftable;
    BSAudioListener* pListener = thisptr->pListener;
    if (pListener != nullptr)
        pListener->vftable->dtor(pListener, 1);
    thisptr->pListener = nullptr;
    BSXAudio2GameSound_ClearDefaultOutputMatrices();
    BSAudio_dtor(thisptr);
    if (deallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisptr, 0);
    }
    return thisptr;
}
}   // namespace ns_BSXAudio2Audio_scalar_deleting_dtor

// @f4 0x141af2d80
namespace ns_BSXAudio2Graph_scalar_deleting_dtor {
struct BSXAudio2Graph;
struct IXAudio2MasteringVoice;
struct IXAudio2;

struct BSXAudio2Graph
{
    void* m0; // +0x0
    IXAudio2* m8; // +0x8
    IXAudio2MasteringVoice* m10; // +0x10
    uint8_t pad18[0x118];
    unsigned char m130; // +0x130
};

struct IXAudio2MasteringVoice
{
    virtual void GetVoiceDetails();
    virtual void SetOutputVoices();
    virtual void SetEffectChain();
    virtual void EnableEffect();
    virtual void DisableEffect();
    virtual void GetEffectState();
    virtual void SetEffectParameters();
    virtual void GetEffectParameters();
    virtual void SetFilterParameters();
    virtual void GetFilterParameters();
    virtual void SetOutputFilterParameters();
    virtual void GetOutputFilterParameters();
    virtual void SetVolume();
    virtual void GetVolume();
    virtual void SetChannelVolumes();
    virtual void GetChannelVolumes();
    virtual void SetOutputMatrix();
    virtual void GetOutputMatrix();
    virtual void* DestroyVoice(int);
};

struct IXAudio2
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void* Release();
    virtual void GetDeviceCount();
    virtual void GetDeviceDetails();
    virtual void Initialize();
    virtual void RegisterForCallbacks();
    virtual void* UnregisterForCallbacks(void*);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSXAudio2Graph_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSXAudio2Graph_scalar_deleting_dtor(BSXAudio2Graph* apArg1, int apArg2)
{
    apArg1->m0 = BSXAudio2Graph_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->DestroyVoice(apArg2);
        apArg1->m10 = 0;
    }
    if (apArg1->m8 != 0)
    {
        if (apArg1->m130 != 0)
        {
            apArg1->m8->UnregisterForCallbacks(apArg1);
        }
        apArg1->m8->Release();
        apArg1->m8 = 0;
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSXAudio2Graph_scalar_deleting_dtor

// @f4 0x141af2e30
namespace ns_MonitorAPO_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CXAPOBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MonitorAPO_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CXAPOBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MonitorAPO_scalar_deleting_dtor

// @f4 0x141af2fa0  sdk/directx/include/xapobase.h:179
// src: reasoned layout: a reference count at +0x2c
struct Counted {
    char unk00[0x2c];
    volatile long refCount;  // 2c
};

// src: reasoned; atomically increments the reference count and returns the new value. Name unknown.
long CXAPOBase_AddRef(Counted* object)
{
    return _InterlockedIncrement(&object->refCount);
}

// @f4 0x141af3040  bsaudio/xaudio2/BSXAudio2Audio.cpp:593
namespace ns_BSXAudio2Graph_ApplyReverbType {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

struct BSIReverbType {
    virtual int Get00();
    virtual int Get08();
    virtual float Get10();
    virtual float Get18();
    virtual int Get20();
    virtual float Get28();
    virtual int Get30();
    virtual float Get38();
    virtual float Get40();
    virtual float Get48();
    virtual float Get50();
};

struct ReverbSendData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t CurrentParams_HFReference;
    float TargetParams_WetDryMix;
    int32_t TargetParams_Room;
    int32_t TargetParams_RoomHF;
    uint32_t TargetParams_RoomRolloffFactor;
    float TargetParams_DecayTime;
    float TargetParams_DecayHFRatio;
    int32_t TargetParams_Reflections;
    float TargetParams_ReflectionsDelay;
    int32_t TargetParams_Reverb;
    float TargetParams_ReverbDelay;
    float TargetParams_Diffusion;
    float TargetParams_Density;
    float TargetParams_HFReference;
    uint64_t pEffectAPO;
    uint64_t pReverbVoice;
    uint64_t startTick;
    uint64_t endTick;
};

struct BSXAudio2Graph {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ReverbSendData channels[2];

    void BSXAudio2Graph_ApplyReverbType(uint8_t index, BSIReverbType* source, uint64_t duration);
};

void BSXAudio2Graph::BSXAudio2Graph_ApplyReverbType(uint8_t aucReverbIndex, BSIReverbType* apReverb, uint64_t auiTransitionMS)
{
    if (!apReverb)
        return;
    if (aucReverbIndex >= 2)
        return;
    ReverbSendData* c = &channels[aucReverbIndex];
    uint64_t now = GetTickCount64();
    c->TargetParams_WetDryMix = 100.0f;
    c->startTick = now;
    c->TargetParams_RoomRolloffFactor = 0;
    c->endTick = now + auiTransitionMS;
    c->TargetParams_Room = apReverb->Get00();
    c->TargetParams_RoomHF = apReverb->Get08();
    c->TargetParams_DecayTime = apReverb->Get10();
    c->TargetParams_DecayHFRatio = apReverb->Get18();
    c->TargetParams_Reflections = apReverb->Get20();
    c->TargetParams_ReflectionsDelay = apReverb->Get28();
    c->TargetParams_Reverb = apReverb->Get30();
    c->TargetParams_ReverbDelay = apReverb->Get38();
    c->TargetParams_Density = apReverb->Get48();
    c->TargetParams_Diffusion = apReverb->Get40();
    c->TargetParams_HFReference = apReverb->Get50();
}
}   // namespace ns_BSXAudio2Graph_ApplyReverbType

// @f4 0x141af3400  sdk/directx/include/xapobase.h:234
namespace ns_CXAPOBase_CalcInputFrames {
// src: RTTI — MonitorAPO lives in an anonymous namespace in the game's type info.
namespace {

class MonitorAPO {
public:
    virtual int CXAPOBase_CalcInputFrames(unsigned int value);
};

}

// Hands back the value it was given.
int MonitorAPO::CXAPOBase_CalcInputFrames(unsigned int OutputFrameCount)
{
    return OutputFrameCount;
}
}   // namespace ns_CXAPOBase_CalcInputFrames

// @f4 0x141af3410  sdk/directx/include/xapobase.h:238
// Returns the second argument unchanged.
int CXAPOBase_CalcOutputFrames(int, int value) { return value; }

// @f4 0x141af3420  bscore/BSTArray.inl:1188
namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_Clear

// @f4 0x141af3450  bscore/BSTArray.inl:1188
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear {
// BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
};

struct SmallArray {
    void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 88
};

void SmallArray::BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Clear

// @f4 0x141af34b0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSAudio {
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSAudio(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSAudio

// @f4 0x141af3500  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSXAudio2Audio_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void BSAudio_ctor(Result1*);

Result1* BSTDerivedCreator_BSXAudio2Audio_BSAudio_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	BSAudio_ctor(r1);
	r1->pVtable = BSXAudio2Audio_vftable;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Create

// @f4 0x141af3570  bsaudio/xaudio2/BSXAudio2Audio.cpp:509
struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual int32_t unknown048(uint64_t first, uint64_t second, uint64_t third, uint32_t fourth, uint32_t fifth, uint64_t sixth, uint64_t seventh);
};

struct Source
{
    uint8_t unknown000[8];
    Handler* handler;
};

bool BSXAudio2Graph_CreateMonitorSubmix(Source* source, uint64_t first, uint64_t second, uint64_t third, uint64_t value)
{
    Handler* target = source->handler;
    return target->unknown048(first, second, third, 0, 0xffffffff, 0, value) >= 0;
}

// @f4 0x141af35b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSAudio_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAudio_DESTRUCTOR_DECLARED
#define BSAudio_DESTRUCTOR_DECLARED
class BSAudio {
public:
    virtual ~BSAudio();
};
#endif

void BSTDerivedCreator_BSXAudio2Audio_BSAudio_Destroy(void*, BSAudio* apCreatedObject)
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_BSXAudio2Audio_BSAudio_Destroy
#pragma pop_macro("BSAudio_DESTRUCTOR_DECLARED")

// @f4 0x141af35d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_XAUDIO2_SEND_DESCRIPTOR_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x141af35e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems()
{
}
}   // namespace ns_BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems

// @f4 0x141af3840  bsaudio/xaudio2/BSXAudio2Audio.cpp:659
namespace ns_BSXAudio2Graph_GetDeviceInfo {
extern const char str_empty[];
extern const char str_Index_u_Name_ls_Channels_hu_ChannelMask[];
extern const char str_Selected_device_u[];

void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* output, const char* text, uint32_t flags);
void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(void* output, const char* text);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

struct DeviceData
{
    char name[0x200];
    union {
        uint32_t flags;
        uint8_t flagBits;
    };
    uint8_t unk204[2];
    uint16_t unk206;
    uint32_t unk208;
    uint8_t unk20c[6];
    uint16_t unk212;
    uint8_t unk214[4];
    uint32_t unk218;
    uint8_t unk21c[0x10];
};

struct DeviceInfo
{
    uint16_t unk00;
    uint8_t unk02[0x1fe];
    DeviceData data;
};

struct IXAudio2
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDeviceCount(uint32_t* count) = 0;
    virtual void GetDeviceDetails(uint32_t index, DeviceInfo* info) = 0;
};

struct BSXAudio2Graph
{
    void* unk00;
    IXAudio2* devices;
    void GetDeviceInfo(void* output);
};

void BSXAudio2Graph::GetDeviceInfo(void* arInfoString)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(arInfoString, str_empty, 0);

    DeviceInfo testDetails;
    char clocalBufA[0x400];
    int selected = -1;
    uint32_t uidevices = 0;
    devices->GetDeviceCount(&uidevices);

    for (uint32_t index = 0; index < uidevices; ++index)
    {
        testDetails.unk00 = 0;
        memset(testDetails.unk02, 0, sizeof(testDetails.unk02));
        memset(&testDetails.data, 0, sizeof(testDetails.data));

        devices->GetDeviceDetails(index, &testDetails);

        if (selected == -1 && (testDetails.data.flagBits & 8))
            selected = (int)index;

        FormatTextBuffer(clocalBufA, 0x400, str_Index_u_Name_ls_Channels_hu_ChannelMask, index, testDetails.data.name,
                         testDetails.data.unk206, testDetails.data.unk218, testDetails.data.unk208,
                         testDetails.data.unk212, testDetails.data.flags);
        BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(arInfoString, clocalBufA);
    }

    if (selected == -1)
        selected = 0;

    FormatTextBuffer(clocalBufA, 0x400, str_Selected_device_u, selected);
    BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(arInfoString, clocalBufA);
}
}   // namespace ns_BSXAudio2Graph_GetDeviceInfo

// @f4 0x141af39e0  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAudio>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorBSAudioEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorBSAudioEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<BSAudio>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorBSAudioEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorBSAudioEntry* GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorBSAudioEntry* BSFixedStringIBSTCreatorBSAudioEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorBSAudioEntry* entries)
{
    BSFixedStringIBSTCreatorBSAudioEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x141af3b20  sdk/directx/include/xapobase.h:212
namespace ns_CXAPOBase_Initialize {
class BSCXAPOWrapper;

int CXAPOBase_Initialize(const BSCXAPOWrapper*)
{
    return 0;
}
}   // namespace ns_CXAPOBase_Initialize

// @f4 0x141af3b30  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BSAudio(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x141af3b50  bsaudio/xaudio2/BSXAudio2Audio.cpp:161
// src: PC_PDB_2019 0x141af3b50  (`anonymous namespace'::MonitorAPO::LockForProcess)
long MonitorAPO_LockForProcess(CXAPOBase* pThis, unsigned int auiInputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apInputParams,
                   unsigned int auiOutputParamCount,
                   const XAPO_LOCKFORPROCESS_BUFFER_PARAMETERS* apOutputParams)
{
    if (auiInputParamCount && apInputParams)
    {
        float ratio = 1.0f;
        const WAVEFORMATEX* pFormat = apInputParams[0].pFormat;
        *(unsigned int*)((char*)pThis + 0x30) = pFormat->nChannels;
        ratio /= (float)apInputParams[0].pFormat->nSamplesPerSec * *(float*)((char*)pThis + 0x3c);
        float r = powf(0.5f, ratio);
        *(float*)((char*)pThis + 0x38) = powf(r, (float)apInputParams[0].MaxFrameCount);
    }
    else
    {
        *(unsigned int*)((char*)pThis + 0x30) = 0;
        *(unsigned int*)((char*)pThis + 0x38) = 0;
    }
    // Qualified member call suppresses virtual dispatch -> direct tail call to
    // the decorated CXAPOBase::LockForProcess symbol, as in the original.
    return pThis->CXAPOBase::LockForProcess(auiInputParamCount, apInputParams, auiOutputParamCount, apOutputParams);
}

// @f4 0x141af3c00  bscore/BSTArray.inl:1478
// Stand-in for the container this move request runs on.  src: layout from the call site —
// a flag dword, an 8-byte item-buffer slot, and the BSTArrayBase part at +0x88.
struct ItemContainer {
    unsigned int flags;        // bit 31 set: use the buffer slot's address as-is
    unsigned int pad04;
    void* items;               // inline buffer start; read as a block pointer when bit 31 is clear
    unsigned char pad10[0x78];
    BSTArrayBase base;         // +0x88: the part that receives the MoveItems call
};

// Forwards a move request to the container's base part: the item buffer (its address, or the
// block pointer stored in the slot when flag bit 31 is clear) plus a fixed 16-byte item size.
void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_MoveItems(ItemContainer* container, unsigned int destIndex, unsigned int srcIndex, unsigned int count)
{
    void* items;
    if ((container->flags & 0x80000000u) != 0) {
        items = &container->items;
    } else {
        items = container->items;
    }
    container->base.MoveItems(items, destIndex, srcIndex, count, 0x10);
}

// @f4 0x141af3c40  bsaudio/xaudio2/BSXAudio2Audio.cpp:747
// Does nothing (an empty override or callback).
void BSXAudio2Graph_OnCriticalError()
{
}

// @f4 0x141af3c50  bsaudio/xaudio2/BSXAudio2Audio.cpp:702
namespace ns_BSXAudio2Graph_OnProcessingPassEnd {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

struct I3DL2Reverb {
  float wetDryMix;
  int room, roomHF;
  float roomRolloffFactor, decayTime, decayHFRatio;
  int reflections;
  float reflectionsDelay;
  int reverb;
  float reverbDelay, diffusion, density, hfReference;
};
struct NativeReverb {
  float wetDryMix;
  unsigned reflectionsDelay;
  unsigned char reverbDelay, rearDelay, positionLeft, positionRight;
  unsigned char positionMatrixLeft, positionMatrixRight, earlyDiffusion,
      lateDiffusion;
  unsigned char lowEQGain, lowEQCutoff, highEQGain, highEQCutoff;
  float roomFilterFrequency, roomFilterMain, roomFilterHF;
  float reflectionsGain, reverbGain, decayTime, density, roomSize;
};
extern void ReverbConvertI3DL2ToNative(const I3DL2Reverb *, NativeReverb *);
struct AudioVoice;
struct VoiceMethods {
  void *voiceMethods[6];
  long (*setEffectParameters)(AudioVoice *, unsigned, const void *, unsigned,
                              unsigned);
};
struct AudioVoice {
  VoiceMethods *methods;
};
template <class T> static inline T mix(T start, T end, float t) {
  float a = float(start);
  float b = float(end);
  return static_cast<T>(a + (b - a) * t);
}
struct ReverbTransition {
  I3DL2Reverb start, target;
  void *effect;
  AudioVoice *voice;
  unsigned __int64 startTime, endTime;
};
struct BSXAudio2Graph {
  char graphState[0x18];
  ReverbTransition reverbs[2];
  void UpdateReverb();
};
// src: BSXAudio2Graph virtual slot and its two reverb transitions
void BSXAudio2Graph::UpdateReverb() {
  for (ReverbTransition &reverb : reverbs) {
    if (!reverb.voice || reverb.endTime <= 0)
      continue;
    unsigned __int64 now = GetTickCount64();
    I3DL2Reverb transReverbC;
    NativeReverb nativeParams;
    if (now < reverb.endTime) {
      float t = float(now - reverb.startTime) /
                float(reverb.endTime - reverb.startTime);

      transReverbC.wetDryMix = 100.0f;
      transReverbC.room = mix(reverb.start.room, reverb.target.room, t);
      transReverbC.roomHF = mix(reverb.start.roomHF, reverb.target.roomHF, t);
      transReverbC.roomRolloffFactor = 0.0f;
      transReverbC.decayTime = mix(reverb.start.decayTime, reverb.target.decayTime, t);
      transReverbC.decayHFRatio =
          mix(reverb.start.decayHFRatio, reverb.target.decayHFRatio, t);
      transReverbC.reflections =
          mix(reverb.start.reflections, reverb.target.reflections, t);
      transReverbC.reflectionsDelay =
          mix(reverb.start.reflectionsDelay, reverb.target.reflectionsDelay, t);
      transReverbC.reverb = mix(reverb.start.reverb, reverb.target.reverb, t);
      transReverbC.reverbDelay =
          mix(reverb.start.reverbDelay, reverb.target.reverbDelay, t);
      transReverbC.diffusion = mix(reverb.start.diffusion, reverb.target.diffusion, t);
      transReverbC.density = mix(reverb.start.density, reverb.target.density, t);
      transReverbC.hfReference =
          mix(reverb.start.hfReference, reverb.target.hfReference, t);
      ReverbConvertI3DL2ToNative(&transReverbC, &nativeParams);
    } else {
      reverb.startTime = reverb.endTime = 0;
      memcpy_s(&reverb.start, sizeof(reverb.start), &reverb.target,
               sizeof(reverb.target));
      ReverbConvertI3DL2ToNative(&reverb.start, &nativeParams);
    }

    reverb.voice->methods->setEffectParameters(reverb.voice, 0, &nativeParams,
                                               sizeof(nativeParams), 0);
  }
}
}   // namespace ns_BSXAudio2Graph_OnProcessingPassEnd

// @f4 0x141af3ec0  bsaudio/xaudio2/BSXAudio2Audio.cpp:746
// Does nothing (an empty override or callback).
void BSXAudio2Graph_OnProcessingPassStart()
{
}

// @f4 0x141af3ed0  bsaudio/xaudio2/BSXAudio2Audio.cpp:560
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSXAudio2Graph_PatchVoiceToReverbIndex {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct IXAudio2SourceVoice;
struct IXAudio2Voice;

#pragma pack(push, 1)
struct XAUDIO2_SEND_DESCRIPTOR {
  unsigned Flags;
  IXAudio2Voice *pOutputVoice;
};
struct XAUDIO2_VOICE_SENDS {
  unsigned SendCount;
  XAUDIO2_SEND_DESCRIPTOR *pSends;
};
#pragma pack(pop)

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  void Resize(unsigned count) {
    size = 0;
    if (InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(T))) {
      if (count)
        size = count;
    }
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class BSAudioMonitor {
public:
  class Request {
  public:
    float fSendLevel;
    unsigned short usMonitorID;
    unsigned short flags;
  };
};
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T *heap;
    T local[N];
  } storage;
  unsigned size;
  const T *data() const { return capacity & 0x80000000u ? storage.local : storage.heap; }
  struct Iterator {
    const T *item;
    Iterator(const T *p) : item(p) {}
    const T &operator*() const { return *item; }
    Iterator &operator++() {
      ++item;
      return *this;
    }
    bool operator!=(const T *end) const { return item != end; }
  };
  Iterator begin() const {
    if (!size)
      return 0;
    return data();
  }
  const T *end() const {
    if (!size)
      return 0;
    return data() + size;
  }
};

struct IXAudio2SourceVoice {
  virtual void GetVoiceDetails();
  virtual long SetOutputVoices(const XAUDIO2_VOICE_SENDS *);
  virtual void SetEffectChain();
  virtual void EnableEffect();
  virtual void DisableEffect();
  virtual void GetEffectState();
  virtual void SetEffectParameters();
  virtual void GetEffectParameters();
  virtual void SetFilterParameters();
  virtual void GetFilterParameters();
  virtual void SetOutputFilterParameters();
  virtual void GetOutputFilterParameters();
  virtual void SetVolume();
  virtual void GetVolume();
  virtual void SetChannelVolumes();
  virtual void GetChannelVolumes();
  virtual long SetOutputMatrix(IXAudio2Voice *, unsigned, unsigned, const float *, unsigned);
  virtual void GetOutputMatrix(IXAudio2Voice *, unsigned, unsigned, float *);
};
namespace {
class BSXAudio2Graph {
public:
  void *graphInterface, *audio;
  IXAudio2Voice *masterVoice;
  char graphState[0x114];
  unsigned masterChannels;
  unsigned short graphFlags;
  bool monitorsEnabled;

private:
  void BuildSendList(BSScrapArray<XAUDIO2_SEND_DESCRIPTOR> &,
                     const BSTSmallArray<BSAudioMonitor::Request, 3> &, unsigned char);

public:
  void SetReverbSendOnVoice(IXAudio2SourceVoice *, unsigned, float, unsigned char);
  void SetMonitorSendOnVoice(IXAudio2SourceVoice *, unsigned, unsigned, float);
  void PatchVoiceToReverbIndex(IXAudio2SourceVoice *, unsigned,
                               const BSTSmallArray<BSAudioMonitor::Request, 3> &, unsigned char,
                               float) throw();
};
}
// src: PC_PDB_2019 0x141af3ed0
void BSXAudio2Graph::PatchVoiceToReverbIndex(IXAudio2SourceVoice *apVoice, unsigned auiSrcChannels,
                                             const BSTSmallArray<BSAudioMonitor::Request, 3> &arMonitorsA,
                                             unsigned char aucDesiredReverb, float afReverbLevel) throw() {
  if (apVoice) {
    unsigned count = auiSrcChannels * masterChannels;
    BSScrapArray<float> masterMatrix;
    masterMatrix.Resize(count);
    apVoice->GetOutputMatrix(masterVoice, auiSrcChannels, masterChannels,
                             static_cast<float *>(masterMatrix.data));
    BSScrapArray<XAUDIO2_SEND_DESCRIPTOR> sendsA;
    BuildSendList(sendsA, arMonitorsA, aucDesiredReverb);
    XAUDIO2_VOICE_SENDS sendList = {sendsA.size, static_cast<XAUDIO2_SEND_DESCRIPTOR *>(sendsA.data)};
    apVoice->SetOutputVoices(&sendList);
    apVoice->SetOutputMatrix(masterVoice, auiSrcChannels, masterChannels,
                             static_cast<float *>(masterMatrix.data), 0);
    SetReverbSendOnVoice(apVoice, auiSrcChannels, afReverbLevel, aucDesiredReverb);
    if (monitorsEnabled) {
      auto it = arMonitorsA.begin();
      const auto *end = arMonitorsA.end();
      for (; it != end; ++it) {
        const auto &monitor = *it;
        SetMonitorSendOnVoice(apVoice, auiSrcChannels, monitor.usMonitorID, monitor.fSendLevel);
      }
    }
  }
}
}   // namespace ns_BSXAudio2Graph_PatchVoiceToReverbIndex
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141af41f0  bsaudio/xaudio2/BSXAudio2Audio.cpp:495
namespace ns_BSXAudio2Graph_QChannelMask {
struct BSXAudio2Graph {
    char m_pad[0x128];
    int uiMasterChannelMask;
    int QChannelMask();
};

int BSXAudio2Graph::QChannelMask() { return uiMasterChannelMask; }
}   // namespace ns_BSXAudio2Graph_QChannelMask

// @f4 0x141af4200  bsaudio/BSAudio.h:70
namespace ns_BSAudioMonitor_Request_QID {
struct Request {
    uint32_t fSendLevel;
    uint16_t usMonitorID;
    unsigned int QID();
};

unsigned int Request::QID() {
    return usMonitorID;
}
}   // namespace ns_BSAudioMonitor_Request_QID

// @f4 0x141af4210  bsaudio/xaudio2/BSXAudio2Audio.cpp:494
namespace ns_BSXAudio2Graph_QMasteringVoice {
struct IXAudio2MasteringVoice;
struct BSXAudio2Graph {
    uint64_t unk00;
    uint64_t pXAudio2;
    void* pMasteringVoice;
    void* QMasteringVoice();
};

void* BSXAudio2Graph::QMasteringVoice() {
    return pMasteringVoice;
}
}   // namespace ns_BSXAudio2Graph_QMasteringVoice

// @f4 0x141af4220  bsaudio/xaudio2/BSXAudio2Audio.cpp:213
namespace ns_QMonitorVoice {
extern int32_t ActiveMonitorsA;
extern void* ActiveMonitorsA_ExtendedBuffer_Core_Buffer_InternalA_0;
static __forceinline bool Cond_1(uint32_t sign)
{
    return sign == 0;
}

void* QMonitorVoice(uint32_t auiID)
{
    void* ret_p2;
    uint32_t sign = (uint32_t)ActiveMonitorsA >> 0x1f;
    void* monitor = ActiveMonitorsA_ExtendedBuffer_Core_Buffer_InternalA_0;
    void** table = &ActiveMonitorsA_ExtendedBuffer_Core_Buffer_InternalA_0;
    uint64_t index = auiID;

    void** current = table;
    if (sign == 0)
        current = (void**)monitor;
    if ((current)[index + index] != 0)
    {
        current = table;
        if (sign == 0)
            current = (void**)monitor;
        if ((current)[index + index + 1] != 0)
        {
            if (Cond_1(sign))
                table = (void**)monitor;
            { ret_p2 = ((table))[index + index + 1]; goto exit_p2;
        }
    }
    return 0;
}
    ret_p2 = (void*)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace ns_QMonitorVoice

// @f4 0x141af4280  bsaudio/BSAudio.h:101
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSAudio_QOutputChannels(const UnknownRecord* record)
{
    return record->unk10;
}

// @f4 0x141af4290  bsaudio/xaudio2/BSXAudio2Audio.cpp:496
namespace ns_BSXAudio2Graph_QOutputChannels {
struct BSXAudio2Graph {
    char m_pad[0x12c];
    int uiOutputChannels;
    int QOutputChannels();
};

int BSXAudio2Graph::QOutputChannels() { return uiOutputChannels; }
}   // namespace ns_BSXAudio2Graph_QOutputChannels

// @f4 0x141af42a0  bsaudio/xaudio2/BSXAudio2Audio.cpp:223
int QPreferredProcessor()
{
    return -1;
}

// @f4 0x141af42b0  bsaudio/xaudio2/BSXAudio2Audio.cpp:415
// name: 0x88-byte entry table

// src: reasoned name (indexes a table of 0x88-byte entries by a small type code, clamping codes >= 2 to 0)
void* GetTypedTableEntry_141af42b0(void* base, uint8_t type)
{
    uint8_t index = type;
    if (type >= 2)
        index = 0;
    return *(void**)((char*)base + (static_cast<uint64_t>(index) + 1) * 0x88);
}

// @f4 0x141af42d0  bsaudio/BSAudio.h:69
namespace ns_BSAudioMonitor_Request_QSendLevel {
struct Request {
    float fSendLevel;
    float QSendLevel();
};

float Request::QSendLevel() {
    return fSendLevel;
}
}   // namespace ns_BSAudioMonitor_Request_QSendLevel

// @f4 0x141af42e0  bsaudio/xaudio2/BSXAudio2Audio.cpp:254
// Small stub that returns zero; purpose in this block not identified yet.
int QSourceVoiceFlags()
{
    return 0;
}

// @f4 0x141af42f0  bsaudio/xaudio2/BSXAudio2Audio.cpp:497
// movzx eax, byte ptr [rcx + 0x131]. // src: reasoned name

unsigned char BSXAudio2Graph_QValid(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x131);
}

// @f4 0x141af4300  bsaudio/xaudio2/BSXAudio2Audio.cpp:234
// QXAudio2InitFlags: returns zero.
int QXAudio2InitFlags()
{
    return 0;
}

// @f4 0x141af4310  bsaudio/xaudio2/BSXAudio2Audio.cpp:493
namespace ns_BSXAudio2Graph_QXAudio2Instance {
struct IXAudio2;
struct BSXAudio2Graph {
    uint64_t unk00;
    void* pXAudio2;
    void* QXAudio2Instance();
};

void* BSXAudio2Graph::QXAudio2Instance() {
    return pXAudio2;
}
}   // namespace ns_BSXAudio2Graph_QXAudio2Instance

// @f4 0x141af4320  sdk/directx/include/xapobase.h:159
namespace ns_CXAPOBase_QueryInterface {
extern const GUID GUID_a90bc001_e897_e897_55e4_9e4700000000;
extern const GUID GUID_00000000_0000_0000_c000_000000000046;

class CXAPOBase : public IXAPO {
public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppInterface);
    ULONG STDMETHODCALLTYPE AddRef();
};

// src: PC_PDB_2019 0x141af4320
HRESULT CXAPOBase::QueryInterface(REFIID riid, void** ppInterface)
{
    HRESULT result = S_OK;
    if (riid == GUID_a90bc001_e897_e897_55e4_9e4700000000) {
        *ppInterface = this;
        AddRef();
    } else if (riid == GUID_00000000_0000_0000_c000_000000000046) {
        *ppInterface = this;
        AddRef();
    } else {
        *ppInterface = NULL;
        result = E_NOINTERFACE;
    }
    return result;
}
}   // namespace ns_CXAPOBase_QueryInterface

// @f4 0x141af4390  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSAudio {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSAudio(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSAudio(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSAudio(Arg* arName, Arg* apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSAudio(&member, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSAudio

// @f4 0x141af43b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSAudio {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

// One slot of the hash map; a slot is free while its chain link is null.
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* chain;
};

struct HashMap
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    HashEntry inlineEntries[8];
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio_2(HashEntry* table, uint32_t hash, HashEntry* source);
    void BSTScatterTableBase_Rehash_BSAudio();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashMap::BSTScatterTableBase_Rehash_BSAudio()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = inlineEntries;
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio_2(entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSAudio

// @f4 0x141af4480  sdk/directx/include/xapobase.h:185
class Counted_141af4480 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void DeletingDestructor(unsigned int flags);
    char unk08[0x24];
    volatile long refCount;  // 2c
};

// src: reasoned; drops a reference, deleting the object (slot 14) at zero; returns the new count. Name unknown.
long CXAPOBase_Release(Counted_141af4480* object)
{
    long count = _InterlockedDecrement(&object->refCount);
    if (count == 0 && object) {
        object->DeletingDestructor(1);
    }
    return count;
}

// @f4 0x141af44b0  bscore/BSTArray.inl:1146
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10_141af44b0(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x88);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}

// @f4 0x141af4520  sdk/directx/include/xapobase.h:220
namespace ns_CXAPOBase_Reset {
class BSCXAPOWrapper;

void CXAPOBase_Reset(BSCXAPOWrapper*)
{
}
}   // namespace ns_CXAPOBase_Reset

// @f4 0x141af4530  bsaudio/xaudio2/BSXAudio2Audio.cpp:126
struct Fade_141af4530 {
    char unk00[0x30];
    void* unk30;     // 30
    unsigned int unk38; // 38
    float duration;  // 3c
};

// src: reasoned; resets the fade and stores its duration (at least 0.001). Name unknown.
void MonitorAPO_Reset(Fade_141af4530* fade, float duration)
{
    fade->unk30 = 0;
    fade->unk38 = 0;
    fade->duration = duration > 0.001f ? duration : 0.001f;
}

// @f4 0x141af47a0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSAudio(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAudio(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio_2

// @f4 0x141af48f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio_2 {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_uint64(Hash* out, void* value, int flag);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void BSTScatterTableBase_Rehash_BSAudio(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool BSTScatterTableBase_SetAtImpl_BSAudio(Container* self, void** aKey, void* aValue)
{
    Hash hashed;
    Result result;
    BSCRC32_GenerateCRC_uint64(&hashed, *aKey, 0);
    unsigned int hash = hashed.value;
    bool found = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(self, self->field_d8, hash, aKey, aValue, &result);
    while (!found) {
        BSTScatterTableBase_Rehash_BSAudio(self);
        found = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio(self, self->field_d8, hash, aKey, aValue, &result);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BSXAudio2Audio_2

// @f4 0x141af4ad0  bsaudio/xaudio2/BSXAudio2Audio.cpp:623
namespace ns_BSXAudio2Graph_SetReverbSendOnVoice {
struct BSXAudio2Graph
{
    void* object;
    uint64_t pXAudio2;
    uint64_t pMasteringVoice;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

struct Object_141af4ad0
{
    float x;
    float y;
    float z;
    float w;
};

struct IXAudio2SourceVoice
{
    virtual void GetVoiceDetails() = 0;
    virtual void SetOutputVoices() = 0;
    virtual void SetEffectChain() = 0;
    virtual void EnableEffect() = 0;
    virtual void DisableEffect() = 0;
    virtual void GetEffectState() = 0;
    virtual void SetEffectParameters() = 0;
    virtual void GetEffectParameters() = 0;
    virtual void SetFilterParameters() = 0;
    virtual void GetFilterParameters() = 0;
    virtual void SetOutputFilterParameters() = 0;
    virtual void GetOutputFilterParameters() = 0;
    virtual void SetVolume() = 0;
    virtual void GetVolume() = 0;
    virtual void SetChannelVolumes() = 0;
    virtual void GetChannelVolumes() = 0;
    virtual void SetOutputMatrix(void* object, uint32_t type, uint32_t count, const Object_141af4ad0& value, uint32_t flags) = 0;
};

void BSXAudio2Graph_SetReverbSendOnVoice(BSXAudio2Graph* table, IXAudio2SourceVoice* apVoice,
                   uint32_t auiVoiceChannelsC, float afSendLevelC, uint8_t aucDesiredReverb)
{
    uint8_t slot = aucDesiredReverb >= 2 ? 0 : aucDesiredReverb;
    void* object = table[slot + 1].object;

    if (apVoice != 0 && object != 0 && auiVoiceChannelsC <= 2)
    {
        Object_141af4ad0 fsendLevelA;
        fsendLevelA.x = afSendLevelC;
        fsendLevelA.y = afSendLevelC;
        fsendLevelA.z = afSendLevelC;
        fsendLevelA.w = afSendLevelC;
        apVoice->SetOutputMatrix(object, auiVoiceChannelsC, 2, fsendLevelA, 0);
    }
}
}   // namespace ns_BSXAudio2Graph_SetReverbSendOnVoice

// @f4 0x142aebdc0  bsaudio/xaudio2/BSXAudio2Audio.cpp:202
namespace ns_init_ActiveMonitorsA {
struct GlobalObject;
extern GlobalObject ActiveMonitorsA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_ActiveMonitorsA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ActiveMonitorsA()
{
    BSTArrayBase_ctor(&ActiveMonitorsA_iSize);
    return atexit_atonexit(atexit_ActiveMonitorsA);
}
}   // namespace ns_init_ActiveMonitorsA

// @f4 0x142aebde0  bsaudio/xaudio2/BSXAudio2Audio.cpp:203
namespace ns_init_InactiveMonitorsA {
struct GlobalObject;
extern GlobalObject InactiveMonitorsA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_InactiveMonitorsA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_InactiveMonitorsA()
{
    BSTArrayBase_ctor(&InactiveMonitorsA_iSize);
    return atexit_atonexit(atexit_InactiveMonitorsA);
}
}   // namespace ns_init_InactiveMonitorsA

// @f4 0x142aebe00  bsaudio/xaudio2/BSXAudio2Audio.cpp:201
extern uint32_t MonitorLock_uiLockCount;

void init_MonitorLock()
{
    MonitorLock_uiLockCount = 0;
}

// @f4 0x142aebe10  bsaudio/xaudio2/BSXAudio2Audio.cpp:88
extern char MonitorRegC_FriendlyName_8[0x1f0];
extern __declspec(align(16)) char MonitorRegC_CopyrightInfo_0[0x5e];
extern const __declspec(align(16)) char str_Copyright_c_2011_ZeniMax_Media[0x5e];
extern char MonitorRegC_CopyrightInfo_47[0x1a2];
extern uint64_t MonitorRegC_MajorVersion;
extern uint32_t MonitorRegC_Flags;
extern uint32_t MonitorRegC_MinInputBufferCount;
extern uint32_t MonitorRegC_MaxInputBufferCount;
extern uint32_t MonitorRegC_MinOutputBufferCount;
extern uint32_t MonitorRegC_MaxOutputBufferCount;

void init_MonitorRegC()
{
    memset(MonitorRegC_FriendlyName_8, 0, sizeof(MonitorRegC_FriendlyName_8));
    memcpy(MonitorRegC_CopyrightInfo_0, str_Copyright_c_2011_ZeniMax_Media, sizeof(MonitorRegC_CopyrightInfo_0));
    memset(MonitorRegC_CopyrightInfo_47, 0, sizeof(MonitorRegC_CopyrightInfo_47));
    MonitorRegC_MajorVersion = 1;
    MonitorRegC_Flags = 0x3f;
    MonitorRegC_MinInputBufferCount = 1;
    MonitorRegC_MaxInputBufferCount = 1;
    MonitorRegC_MinOutputBufferCount = 1;
    MonitorRegC_MaxOutputBufferCount = 1;
}

// @f4 0x142aebef0  bsaudio/xaudio2/BSXAudio2Audio.cpp:43
namespace ns_init_XAudio2Name {
class BSFixedString;

extern BSFixedString XAudio2Name;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_XAudio2Name();

// src: The initializer's string literal supplies the name.
void InitializeXAudio2FixedString()
{
    BSFixedString_ctor_char(&XAudio2Name, "XAudio2");
    atexit_atonexit(atexit_XAudio2Name);
}
}   // namespace ns_init_XAudio2Name

// @f4 0x142aebf20  bsaudio/xaudio2/BSXAudio2Audio.cpp:751
namespace ns_init_spMainGraph {
void atexit_spMainGraph();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spMainGraph()
{
    atexit_atonexit(atexit_spMainGraph);
}
}   // namespace ns_init_spMainGraph

// @f4 0x142aebf30  bsaudio/xaudio2/BSXAudio2Audio.cpp:752
namespace ns_init_spProtectedGraph {
void atexit_spProtectedGraph();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spProtectedGraph()
{
    atexit_atonexit(atexit_spProtectedGraph);
}
}   // namespace ns_init_spProtectedGraph

// @f4 0x142bfce00
extern uint32_t ActiveMonitorsA;
extern uint64_t ActiveMonitorsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t ActiveMonitorsA_iSize;

void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_ActiveMonitorsA()
{
    if ((ActiveMonitorsA & 0x80000000u) != 0 || ActiveMonitorsA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems(&ActiveMonitorsA, 0, ActiveMonitorsA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&ActiveMonitorsA);
        ActiveMonitorsA_iSize = 0;
    }
    BSTArrayBase_dtor(&ActiveMonitorsA_iSize);
}

// @f4 0x142bfce60
namespace ns_atexit_InactiveMonitorsA {
extern uint32_t InactiveMonitorsA;
extern uint64_t InactiveMonitorsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t InactiveMonitorsA_iSize;

void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_InactiveMonitorsA()
{
    if ((InactiveMonitorsA & 0x80000000u) != 0 || InactiveMonitorsA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_DestructItems(&InactiveMonitorsA, 0, InactiveMonitorsA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&InactiveMonitorsA);
        InactiveMonitorsA_iSize = 0;
    }
    BSTArrayBase_dtor(&InactiveMonitorsA_iSize);
}
}   // namespace ns_atexit_InactiveMonitorsA

// @f4 0x142bfcec0
namespace ns_atexit_XAudio2Name {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char XAudio2Name;
void BSFixedString_dtor(void *object);

void atexit_XAudio2Name() { BSFixedString_dtor(&XAudio2Name); }
}   // namespace ns_atexit_XAudio2Name

// @f4 0x142bfced0
namespace ns_atexit_spMainGraph {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* spMainGraph;
void BSXAudio2Graph_scalar_deleting_dtor(void*, int);

void atexit_spMainGraph()
{
    if (spMainGraph != 0)
    {
        BSXAudio2Graph_scalar_deleting_dtor(spMainGraph, 1);
        return;
    }
}
}   // namespace ns_atexit_spMainGraph

// @f4 0x142bfcef0
namespace ns_atexit_spProtectedGraph {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern void* spProtectedGraph;
void BSXAudio2Graph_scalar_deleting_dtor(void*, int);

void atexit_spProtectedGraph()
{
    if (spProtectedGraph != 0)
    {
        BSXAudio2Graph_scalar_deleting_dtor(spProtectedGraph, 1);
        return;
    }
}
}   // namespace ns_atexit_spProtectedGraph
