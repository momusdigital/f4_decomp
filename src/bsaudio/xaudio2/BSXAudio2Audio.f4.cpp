// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <xaudio2.h>
#include <Windows.h>
#include <x3daudio.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "shared/BSAudio.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "types/BSGameSound.h"
#include "shared/BSTScatterTableEntry.h"
#include "BSTSingletonImplicit.h"

// @f4 0x141af1160  bsaudio/xaudio2/BSXAudio2Audio.cpp:894
namespace ns_BSXAudio2Audio_GetGameSound {
extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
}

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID : public FileID {
    uint32_t uiDir;
};

} // namespace BSResource


class BSXAudio2GameSound : public BSGameSound {
public:
    BSXAudio2GameSound(const BSResource::ID& arFile);
    uint8_t PadC8[0x248 - 200];
};


class BSXAudio2Audio : public BSAudio {
protected:
    virtual BSGameSound* GetGameSound(const BSResource::ID& arFile);

private:
    unsigned char X3DInstance[20];
};

struct AutoMemContext {
    uint32_t uiOldContext;

    AutoMemContext(uint32_t auiContext) {
        uiOldContext = etMemContextS;
        etMemContextS = auiContext;
    }

    ~AutoMemContext() {
        etMemContextS = uiOldContext;
    }
};

// src: PC_PDB_2019 0x141af1160
BSGameSound* BSXAudio2Audio::GetGameSound(const BSResource::ID& arFile) {
    AutoMemContext context(0x2F);
    void* mem = MemoryManager::GetSingleton()->Allocate(sizeof(BSXAudio2GameSound), 0, false);
    if (mem) {
        return new (mem) BSXAudio2GameSound(arFile);
    }
    return 0;
}
}   // namespace ns_BSXAudio2Audio_GetGameSound

// @f4 0x141af1210  bsaudio/xaudio2/BSXAudio2Audio.cpp:902
namespace ns_BSXAudio2Audio_ReleaseGameSound {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct BSGameSound
{
    virtual void OutputModelChangedImpl();
    virtual void* Delete(uint32_t flags);
};

struct BSXAudio2Audio
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void BSXAudio2Audio_ReleaseGameSound(BSGameSound* object);
};

void BSXAudio2Audio::BSXAudio2Audio_ReleaseGameSound(BSGameSound* apSound)
{
    ScopedMemoryContext scope(0x2f);
    if (apSound)
        apSound->Delete(1);
}
}   // namespace ns_BSXAudio2Audio_ReleaseGameSound

// @f4 0x141af13c0  bsaudio/xaudio2/BSXAudio2Audio.cpp:983
namespace ns_BSXAudio2Audio_ReleaseSourceVoice {
enum MEM_CONTEXT { kAudioContext = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int)
        : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2Audio {
public:
    void ReleaseSourceVoice(IXAudio2SourceVoice* voice);
};

// src: PC_PDB_2019 0x141af13c0
void BSXAudio2Audio::ReleaseSourceVoice(IXAudio2SourceVoice* apVoice)
{
    AutoMemContext context(kAudioContext, false, __FILE__, __LINE__);
    if (apVoice)
        apVoice->DestroyVoice();
}
}   // namespace ns_BSXAudio2Audio_ReleaseSourceVoice

// @f4 0x141af14d0  bsaudio/xaudio2/BSXAudio2Audio.cpp:825
namespace ns_BSXAudio2Audio_Init {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* state);

public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
};

enum MEM_CONTEXT { kAudioContext = 46 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class BSXAudio2AudioListener {
public:
    BSXAudio2AudioListener();

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

private:
    char baseState[0x48];

public:
    X3DAUDIO_LISTENER listener;
};

class BSXAudio2GameSound {
public:
    static void SetupDefaultOutputMatrices();
};

struct MasteringDevice {
    char deviceState[0x128];
    unsigned int channelMask;
    unsigned int channelCount;
};

class BSXAudio2Audio {
public:
    virtual bool Init();

private:
    BSXAudio2AudioListener* listener;
    unsigned int channelCount;
    bool initialized;
    __declspec(align(4)) X3DAUDIO_HANDLE audio3D;
};

extern "C" HMODULE hXAudio2Dll;
extern "C" MasteringDevice* spMainGraph;
extern "C" BSXAudio2Audio* BSXAudio2GameSound_pAudioImplementation;
extern "C" X3DAUDIO_LISTENER* BSXAudio2GameSound_pXAudioListener;
extern "C" bool CreateGraphs();

// src: PC_PDB_2019 0x141af14d0
bool BSXAudio2Audio::Init()
{
    AutoMemContext context(kAudioContext);
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    if (!hXAudio2Dll)
        hXAudio2Dll = LoadLibraryA("XAudio2_7.dll");

    const bool success = CreateGraphs();
    if (success) {
        channelCount = spMainGraph->channelCount;
        X3DAudioInitialize(spMainGraph->channelMask, 24041.564453125f, audio3D);
        initialized = true;
        BSXAudio2AudioListener* newListener = new BSXAudio2AudioListener;
        listener = newListener;
        BSXAudio2GameSound_pAudioImplementation = this;
        BSXAudio2GameSound_pXAudioListener = &newListener->listener;
        BSXAudio2GameSound::SetupDefaultOutputMatrices();
    }
    return success;
}
}   // namespace ns_BSXAudio2Audio_Init

// @f4 0x141af1600  bsaudio/xaudio2/BSXAudio2Audio.cpp:861
namespace ns_BSXAudio2Audio_Shutdown {
extern "C" {
    __declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule);
    __declspec(dllimport) void __stdcall CoUninitialize();
}

extern __declspec(thread) uint32_t etMemContextS;

struct BSAutoMemContext {
    uint32_t prev;
    BSAutoMemContext(uint32_t ctx) : prev(etMemContextS) {
        etMemContextS = ctx;
    }
    ~BSAutoMemContext() {
        etMemContextS = prev;
    }
};

struct IXAudio2 {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void GetDeviceCount() = 0;
    virtual void GetDeviceDetails() = 0;
    virtual void Initialize() = 0;
    virtual void RegisterForCallbacks() = 0;
    virtual void UnregisterForCallbacks() = 0;
    virtual void CreateSourceVoice() = 0;
    virtual void CreateSubmixVoice() = 0;
    virtual void CreateMasteringVoice() = 0;
    virtual void StartEngine() = 0;
    virtual void StopEngine() = 0;
};

struct IXAudio2VoiceStub {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14(int) = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void DestroyVoice() = 0;
};

struct BSXAudio2Graph {
    void* vftable;
    IXAudio2* pXAudio2;
};

extern void BSXAudio2Graph_scalar_deleting_dtor(BSXAudio2Graph*, uint32_t);

struct BSXAudio2Monitor {
    IXAudio2VoiceStub* pVoice0;
    IXAudio2VoiceStub* pVoice1;
};

template <class T, uint32_t N>
struct BSTSmallArray {
    uint32_t capacity;
    union {
        T* heap;
        T inlineData[N];
    };
    uint32_t size;

    T* data() {
        if (!size) {
            return 0;
        }
        return (capacity & 0x80000000) ? inlineData : heap;
    }
    T* begin() {
        return data();
    }
    T* end() {
        return !size ? 0 : data() + size;
    }
};

extern BSTSmallArray<BSXAudio2Monitor, 8> ActiveMonitorsA;
extern BSTSmallArray<BSXAudio2Monitor, 8> InactiveMonitorsA;
extern void* hXAudio2Dll;
extern BSXAudio2Graph* spMainGraph;
extern BSXAudio2Graph* spProtectedGraph;

class BSAudio {
public:
    virtual ~BSAudio();
    virtual void Init();
    virtual void Shutdown();

    uint8_t pad08[0x0C];
    bool bInitialized;
    uint8_t pad15[3];
};

class BSXAudio2Audio : public BSAudio {
public:
    virtual void Shutdown();

    uint8_t X3DInstance[20];
    uint8_t pad2C[4];
};

// src: PC_PDB_2019 0x141af1600
void BSXAudio2Audio::Shutdown() {
    BSAutoMemContext memCtx(0x2E);

    if (spMainGraph && spMainGraph->pXAudio2) {
        spMainGraph->pXAudio2->StopEngine();
    }
    if (spProtectedGraph && spProtectedGraph->pXAudio2) {
        spProtectedGraph->pXAudio2->StopEngine();
    }

    for (BSXAudio2Monitor* it = ActiveMonitorsA.begin(), *end = ActiveMonitorsA.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    for (BSXAudio2Monitor* it = InactiveMonitorsA.begin(), *end = InactiveMonitorsA.end(); it != end; ++it) {
        if (it->pVoice1) {
            it->pVoice1->DestroyVoice();
        }
        IXAudio2VoiceStub* pVoice0 = it->pVoice0;
        if (pVoice0) {
            pVoice0->Slot14(1);
        }
    }

    if (spMainGraph) {
        BSXAudio2Graph* p = spMainGraph;
        spMainGraph = 0;
        BSXAudio2Graph_scalar_deleting_dtor(p, 1);
    }
    if (spProtectedGraph) {
        BSXAudio2Graph* p = spProtectedGraph;
        spProtectedGraph = 0;
        BSXAudio2Graph_scalar_deleting_dtor(p, 1);
    }

    if (hXAudio2Dll) {
        FreeLibrary(hXAudio2Dll);
        hXAudio2Dll = 0;
    }

    CoUninitialize();
    bInitialized = false;
}
}   // namespace ns_BSXAudio2Audio_Shutdown

// @f4 0x141af1c20  bsaudio/xaudio2/BSXAudio2Audio.cpp:1050
namespace {
class XAudio2Monitor {
public:
    void* pSourceVoice;
    void* pCallback;
};
}

// BSTSmallArray<XAudio2Monitor, 8>: the capacity's top bit marks the inline storage.
class XAudio2MonitorArray {
public:
    XAudio2Monitor* GetData() { return bLocal ? reinterpret_cast<XAudio2Monitor*>(acLocal) : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        XAudio2Monitor* pHeap;
        char acLocal[8 * sizeof(XAudio2Monitor)];
    };
    uint32_t uiSize;
};

extern BSSpinLock MonitorLock;              // MonitorLock
extern XAudio2MonitorArray ActiveMonitorsA;     // ActiveMonitorsA
extern unsigned char InactiveMonitorsA[];         // InactiveMonitorsA
void BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add(void* apArray, XAudio2Monitor* apMonitor);  // BSTArray<XAudio2Monitor,...>::Add

class BSXAudio2Audio {
public:
    virtual void ReleaseMonitor(uint32_t auiMonitorID);
};

// src: PC_PDB_2019 0x141af1c20
void BSXAudio2Audio::ReleaseMonitor(uint32_t auiMonitorID)
{
    BSAutoLock<BSSpinLock> kLock(MonitorLock);
    if (auiMonitorID < ActiveMonitorsA.uiSize) {
        if (ActiveMonitorsA.GetData()[auiMonitorID].pSourceVoice && ActiveMonitorsA.GetData()[auiMonitorID].pCallback) {
            BSTArray_XAudio2Monitor_BSTSmallArrayHeapAllocator_128_Add(InactiveMonitorsA, &ActiveMonitorsA.GetData()[auiMonitorID]);
            ActiveMonitorsA.GetData()[auiMonitorID].pSourceVoice = nullptr;
            ActiveMonitorsA.GetData()[auiMonitorID].pCallback = nullptr;
        }
    }
}

// @f4 0x141af1e60  bsaudio/xaudio2/BSXAudio2Audio.cpp:781
namespace ns_BSXAudio2Audio_InitSDM {
extern __declspec(align(8)) char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

template <class Key> struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    static unsigned int Hash(const BSFixedString& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return hash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Growth>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(typename Traits::Entry* entries, unsigned int hash, const typename Traits::KeyType& key,
        const typename Traits::ValueType& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value)
    {
        const unsigned int hash = Traits::Hash::Hash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();
    unsigned char storage[0xd8];
    typename Traits::Entry* entries;
};

template <class Key, class Value, unsigned int Capacity, template <class> class HashPolicy>
class BSTStaticHashMapBase
{
public:
    template <class Entry> struct Allocator;
    typedef BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, HashPolicy<Key>, Allocator<Entry>, 8> Traits;
    typedef BSTScatterTableBase<Traits> Table;
};


template <class Key, class Creator, unsigned int Capacity, template <class> class Singleton = BSTSingletonImplicit>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, Capacity, Singleton>>
{
public:
    typedef Key KeyType;
    typedef Creator CreatorType;
    typedef BSTStaticHashMapBase<Key, const Creator*, Capacity, BSTScatterTableDefaultHashPolicy> CreatorMap;

    void Register(const Key& key, const Creator* creator) { creators.SetAt(key, creator); }

private:
    unsigned __int64 state;
    typename CreatorMap::Table creators;
};

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() = 0;
    virtual Product* Create() const = 0;
    virtual void Destroy(Product* product) const = 0;
};

template <class Derived, class Product>
struct BSTDerivedCreator : IBSTCreator<Product>
{
    Product* Create() const override;
    void Destroy(Product* product) const override;
};

template <class Key, class Product, unsigned int Capacity>
class BSTCreateFactoryManager : public BSTFactoryManager<Key, IBSTCreator<Product>, Capacity>
{
public:
    typedef Product ProductType;
};

template <class Creator, class Factory>
class AutoRegisterFactory : public Creator
{
public:
    explicit AutoRegisterFactory(typename Factory::KeyType& key) { Factory::QInstance().Register(key, this); }
    virtual ~AutoRegisterFactory();

    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* memory);
};

template <class Derived, class Factory>
struct AutoRegisterCreator : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>
{
    explicit AutoRegisterCreator(typename Factory::KeyType& key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, typename Factory::ProductType>, Factory>(key)
    {}
};

class BSXAudio2Audio
{
public:
    static void InitSDM();
};

typedef BSTCreateFactoryManager<BSFixedString, BSAudio, 4> AudioFactory;
typedef AutoRegisterCreator<BSXAudio2Audio, AudioFactory> AudioRegistration;
extern AudioRegistration* registerBSXAudio2Audio;
extern BSFixedString XAudio2Name;

// src: PC_PDB_2019 0x141af1e60
void BSXAudio2Audio::InitSDM()
{
    registerBSXAudio2Audio = new AudioRegistration(XAudio2Name);
}
}   // namespace ns_BSXAudio2Audio_InitSDM

// @f4 0x141af3170  bsaudio/xaudio2/BSXAudio2Audio.cpp:429
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSXAudio2Graph_BuildSendList {
// src: PC_PDB_2019 0x141af3170 (function name, parameter and local names, array types)
#define BSTARRAY_SPECIAL_MEMBERS

// XAudio2 2.7 layout (DirectX SDK): the game uses the 0x34-byte 2.7 form.
struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS
{
    float WetDryMix;
    int Room, RoomHF;
    float RoomRolloffFactor, DecayTime, DecayHFRatio;
    int Reflections;
    float ReflectionsDelay;
    int Reverb;
    float ReverbDelay, Diffusion, Density, HFReference;
};

// Private copies of the array templates: the shared BSTArray_inst.h does not have these members yet.
namespace AudioArrays
{
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return bLocal ? &kData : kData.pHeapBuffer; }
    const void* GetData() const { return bLocal ? &kData : kData.pHeapBuffer; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->GetData())[index]; }
    const T* begin() const
    {
        if (size == 0)
            return 0;
        return static_cast<const T*>(this->GetData());
    }
    const T* end() const
    {
        if (size == 0)
            return 0;
        return static_cast<const T*>(this->GetData()) + size;
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    bool SetAllocSize(uint32_t count)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, count, sizeof(T));
    }
    uint32_t AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(data) + index) T(item);
        return index;
    }
};
}

namespace BSAudioMonitor
{
class Request
{
public:
    uint32_t uiUnknown00;   // meaning unknown
    uint16_t usIndex;       // slot in ActiveMonitorsA (ActiveMonitorsA)
};
}

namespace
{
class MonitorAPO;

struct XAudio2Monitor
{
    MonitorAPO* effect;
    IXAudio2SubmixVoice* voice;
};

struct ReverbEntry
{
    XAUDIO2FX_REVERB_I3DL2_PARAMETERS kUnknownParams00;   // meaning unknown
    XAUDIO2FX_REVERB_I3DL2_PARAMETERS targetParams;
    IUnknown* effect;
    IXAudio2SubmixVoice* voice;
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
};

class BSXAudio2Graph : public IXAudio2EngineCallback
{
public:
    void BuildSendList(AudioArrays::BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>& arSendsA,
                       const AudioArrays::BSTSmallArray<BSAudioMonitor::Request, 3>& arMonitors,
                       unsigned char aucDesiredReverb);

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

extern AudioArrays::BSTSmallArray<XAudio2Monitor, 8> ActiveMonitorsA;   // ActiveMonitorsA

namespace
{

// Reasoned name: the validity test QMonitorVoice and the game's other monitor users repeat on a slot index.
inline bool QMonitorValid(unsigned int auiIndex)
{
    return ActiveMonitorsA[auiIndex].effect && ActiveMonitorsA[auiIndex].voice;
}

// src: PC_PDB_2019 0x141af4220 (name; body from the kept copy)
inline IXAudio2SubmixVoice* QMonitorVoice(unsigned int auiIndex)
{
    return QMonitorValid(auiIndex) ? ActiveMonitorsA[auiIndex].voice : 0;
}
}

// src: PC_PDB_2019 0x141af3170
void BSXAudio2Graph::BuildSendList(AudioArrays::BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>& arSendsA,
                                   const AudioArrays::BSTSmallArray<BSAudioMonitor::Request, 3>& arMonitors,
                                   unsigned char aucDesiredReverb)
{
    arSendsA.SetAllocSize(arMonitors.size + 2);

    XAUDIO2_SEND_DESCRIPTOR temp;
    temp.Flags = XAUDIO2_SEND_USEFILTER;
    temp.pOutputVoice = masteringVoice;
    arSendsA.Add(temp);

    if (aucDesiredReverb >= 2)
        aucDesiredReverb = 0;
    if (entries[aucDesiredReverb].voice)
    {
        temp.Flags = XAUDIO2_SEND_USEFILTER;
        temp.pOutputVoice = entries[aucDesiredReverb].voice;
        arSendsA.Add(temp);
    }

    if (monitorEnabled)
    {
        temp.Flags = 0;
        for (const BSAudioMonitor::Request* it = arMonitors.begin(), *end = arMonitors.end(); it != end; ++it)
        {
            if (QMonitorValid(it->usIndex))
            {
                temp.pOutputVoice = QMonitorVoice(it->usIndex);
                arSendsA.Add(temp);
            }
        }
    }
}
}   // namespace ns_BSXAudio2Graph_BuildSendList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141af35f0  bsaudio/xaudio2/BSXAudio2Audio.cpp:521
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSXAudio2Graph_GetCompatableSourceVoice {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct IXAudio2SourceVoice;
struct IXAudio2VoiceCallback;
struct IXAudio2Voice;
struct tWAVEFORMATEX { unsigned short wFormatTag, nChannels; };

#pragma pack(push, 1)
struct XAUDIO2_SEND_DESCRIPTOR { unsigned Flags; IXAudio2Voice* pOutputVoice; };
struct XAUDIO2_VOICE_SENDS { unsigned SendCount; XAUDIO2_SEND_DESCRIPTOR* pSends; };
#pragma pack(pop)

struct IXAudio2 {
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDeviceCount();
    virtual void GetDeviceDetails();
    virtual void Initialize();
    virtual void RegisterForCallbacks();
    virtual void UnregisterForCallbacks();
    virtual long CreateSourceVoice(IXAudio2SourceVoice**, const tWAVEFORMATEX*, unsigned, float, IXAudio2VoiceCallback*, const XAUDIO2_VOICE_SENDS*, const void*);
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
class BSAudioMonitor {
public:
    class Request { public: float fSendLevel; unsigned short usMonitorID; unsigned short flags; };
};
template<class T, unsigned N> class BSTSmallArray {
public:
    unsigned capacity;
    union { T* heap; T local[N]; } storage;
    unsigned size;
    const T* data() const { return capacity & 0x80000000u ? storage.local : storage.heap; }
    struct Iterator {
        const T* item;
        Iterator(const T* p) : item(p) {}
        const T& operator*() const { return *item; }
        Iterator& operator++() { ++item; return *this; }
        bool operator!=(const T* end) const { return item != end; }
    };
    Iterator begin() const { if (!size) return 0; return data(); }
    const T* end() const { if (!size) return 0; return data() + size; }
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
extern BSSpinLock MonitorLock;
class BSXAudio2Graph {
public:
    void* graphInterface;
    IXAudio2* audio;
    char graphState[0x122];
    bool monitorsEnabled;
    void BuildSendList(BSScrapArray<XAUDIO2_SEND_DESCRIPTOR>&, const BSTSmallArray<BSAudioMonitor::Request,3>&, unsigned char);
    void SetReverbSendOnVoice(IXAudio2SourceVoice*, unsigned, float, unsigned char);
    void SetMonitorSendOnVoice(IXAudio2SourceVoice*, unsigned, unsigned, float);
    IXAudio2SourceVoice* GetCompatableSourceVoice(const tWAVEFORMATEX*, const BSTSmallArray<BSAudioMonitor::Request,3>&, IXAudio2VoiceCallback*, bool, unsigned char);
};

// src: PC_PDB_2019 0x141af35f0
IXAudio2SourceVoice* BSXAudio2Graph::GetCompatableSourceVoice(const tWAVEFORMATEX* apFormat,
    const BSTSmallArray<BSAudioMonitor::Request,3>& arMonitorsA, IXAudio2VoiceCallback* apCallbackInterface,
    bool abMusicVoice, unsigned char aucDesiredReverb) {
    MemoryContext context(47);
    IXAudio2SourceVoice* presultVoice = 0;
    if (apFormat) {
        BSScrapArray<XAUDIO2_SEND_DESCRIPTOR> sendsA;
        MonitorLock.Lock();
        BuildSendList(sendsA, arMonitorsA, aucDesiredReverb);
        XAUDIO2_VOICE_SENDS sendList = { sendsA.size, static_cast<XAUDIO2_SEND_DESCRIPTOR*>(sendsA.data) };
        if (audio->CreateSourceVoice(&presultVoice, apFormat, 0, 2.0f, apCallbackInterface, &sendList, 0) >= 0) {
            SetReverbSendOnVoice(presultVoice, apFormat->nChannels, 0.0f, aucDesiredReverb);
            if (monitorsEnabled) {
                auto it = arMonitorsA.begin();
                const auto* end = arMonitorsA.end();
                for (; it != end; ++it) {
                    const auto& monitor = *it;
                    SetMonitorSendOnVoice(presultVoice, apFormat->nChannels, monitor.usMonitorID, monitor.fSendLevel);
                }
            }
        }
        MonitorLock.Unlock();
    }
    return presultVoice;
}
}   // namespace ns_BSXAudio2Graph_GetCompatableSourceVoice
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
