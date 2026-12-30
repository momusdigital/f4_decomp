// Functions of shared/misc/BGSAnimAudioStateManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "Setting.h"
#include <new.h>
#include <string.h>
#include <utility>
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include <new>
#include "shared/HandleManager.h"
#include "types/BGSSoundDescriptorForm.h"
#include "BSSoundHandle.h"
#include "types/EquippedItem.h"

// @f4 0x14016c210  shared/misc/BGSAnimAudioStateManager.cpp:263
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSAnimSoundStateManager_ProcessEvent {
// BGSAnimSoundStateManager::ProcessEvent (src: PC_PDB_2019 0x14016c210)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject {
public:
    unsigned char unknown000[0xa0];
    NiPoint3 unknown0a0;
};

class TESObjectREFR;

struct HandleEntry
{
    unsigned int flags;
    unsigned char unknown004[4];
    BSHandleRefObject* object;
};
extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle, NiPointer<T>& smartPointer);
};

template<class Manager>
class BSPointerHandleSmartPointer {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> >& handle)
    {
        ptr = 0;
        Manager::GetSmartPointer(handle, reinterpret_cast<NiPointer<TESObjectREFR>&>(ptr));
    }
    ~BSPointerHandleSmartPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    TESObjectREFR* ptr;
};

enum MEM_CONTEXT
{
    MC_ANIM_SOUND = 0x2f
};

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
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > TESObjectREFRHandle;

class RefPrimaryBase {
public:
    virtual ~RefPrimaryBase();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();
    virtual void unknownVirtual1d0();
    virtual void unknownVirtual1d8();
    virtual void unknownVirtual1e0();
    virtual void unknownVirtual1e8();
    virtual void unknownVirtual1f0();
    virtual void unknownVirtual1f8();
    virtual void unknownVirtual200();
    virtual void unknownVirtual208();
    virtual void unknownVirtual210();
    virtual void unknownVirtual218();
    virtual void unknownVirtual220();
    virtual void unknownVirtual228();
    virtual void unknownVirtual230();
    virtual void unknownVirtual238();
    virtual void unknownVirtual240();
    virtual void unknownVirtual248();
    virtual void unknownVirtual250();
    virtual void unknownVirtual258();
    virtual void unknownVirtual260();
    virtual void unknownVirtual268();
    virtual void unknownVirtual270();
    virtual void unknownVirtual278();
    virtual void unknownVirtual280();
    virtual void unknownVirtual288();
    virtual void unknownVirtual290();
    virtual void unknownVirtual298();
    virtual void unknownVirtual2a0();
    virtual void unknownVirtual2a8();
    virtual void unknownVirtual2b0();
    virtual void unknownVirtual2b8();
    virtual void unknownVirtual2c0();
    virtual void unknownVirtual2c8();
    virtual void unknownVirtual2d0();
    virtual void unknownVirtual2d8();
    virtual void unknownVirtual2e0();
    virtual void unknownVirtual2e8();
    virtual void unknownVirtual2f0();
    virtual void unknownVirtual2f8();
    virtual void unknownVirtual300();
    virtual void unknownVirtual308();
    virtual void unknownVirtual310();
    virtual void unknownVirtual318();
    virtual void unknownVirtual320();
    virtual void unknownVirtual328();
    virtual void unknownVirtual330();
    virtual void unknownVirtual338();
    virtual void unknownVirtual340();
    virtual void unknownVirtual348();
    virtual void unknownVirtual350();
    virtual void unknownVirtual358();
    virtual void unknownVirtual360();
    virtual void unknownVirtual368();
    virtual void unknownVirtual370();
    virtual void unknownVirtual378();
    virtual void unknownVirtual380();
    virtual void unknownVirtual388();
    virtual void unknownVirtual390();
    virtual void unknownVirtual398();
    virtual void unknownVirtual3a0();
    virtual void unknownVirtual3a8();
    virtual void unknownVirtual3b0();
    virtual void unknownVirtual3b8();
    virtual void unknownVirtual3c0();
    virtual void unknownVirtual3c8();
    virtual void unknownVirtual3d0();
    virtual void unknownVirtual3d8();
    virtual void unknownVirtual3e0();
    virtual void unknownVirtual3e8();
    virtual void unknownVirtual3f0();
    virtual void unknownVirtual3f8();
    virtual void unknownVirtual400();
    virtual void unknownVirtual408();
    virtual void unknownVirtual410();
    virtual void unknownVirtual418();
    virtual void unknownVirtual420();
    virtual void unknownVirtual428();
    virtual void unknownVirtual430();
    virtual void unknownVirtual438();
    virtual void unknownVirtual440();
    virtual void unknownVirtual448();
    virtual void unknownVirtual450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool formal) const;
    virtual void unknownVirtual468();

    unsigned char unknown008[0x18];
};

class TESObjectREFR : public RefPrimaryBase, public BSHandleRefObject {
public:
    TESObjectREFRHandle GetHandle();
    void AddAnimSound(const BSFixedString& soundName, const BSFixedString& nodeName, unsigned int descriptorId);
    void RemoveAnimSound(const BSFixedString& soundName);

    unsigned char unknown030[0xe0];
};



struct BSTSmartPointerIntrusiveRefCount {
    template<class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
        {
            ptr->~T();
            MemoryManager::Instance().Deallocate(ptr, false);
        }
    }
};

template<class T, class Policy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() { Policy::Release(ptr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* newPtr = other.ptr;
        if (ptr != newPtr)
        {
            T* oldPtr = ptr;
            ptr = newPtr;
            if (newPtr)
                _InterlockedIncrement(&newPtr->refCount);
            if (oldPtr)
                Policy::Release(oldPtr);
        }
        return *this;
    }

    T* ptr;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry();
extern "C" void BSTScatterTableBase_KillTable_AnimSoundEntry(void* scatterTable, void* destroyValue, bool formal);
extern "C" bool TESObjectREFR_IsCellAttached(TESObjectREFR* owner);
extern "C" bool BGSSoundDescriptorForm_GetIsLoop(BGSSoundDescriptorForm* descriptor);
extern "C" bool BSSoundHandle_Stop(void* soundHandle);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(void* scatterTable, void* entries, unsigned int hash, const BSFixedString* key, void* outFunctor);
extern "C" bool BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(void* scatterTable, void* entries, unsigned int hash, const void* key, void* outFunctor);

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

namespace {

class AnimSoundEntry {
public:
    long refCount;
    BSSoundHandle soundHandle;
    BSFixedString unknown010;
    unsigned char unknown018[13];
    bool unknown025;
    unsigned char unknown026[2];
};

struct AnimSoundTable {
    unsigned char unknown000[4];
    unsigned int capacity;
    unsigned char unknown008[8];
    void* sentinel;
    unsigned char unknown018[8];
    void* entries;

    ~AnimSoundTable() { BSTScatterTableBase_KillTable_AnimSoundEntry(this, &BSTScatterTableKernel_NoOpFunctor_AnimSoundEntry, true); }
    __forceinline bool RemoveAt(const BSFixedString& key, BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount>& value)
    {
        unsigned int soundHash;
        BSCRC32::GenerateCRC(soundHash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        struct OutFunctor { BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount>* outValue; };
        OutFunctor outFunctor;
        outFunctor.outValue = &value;
        return BSTScatterTableKernel_ConditionalRemoveAt_AnimSoundEntry(this, entries, soundHash, &key, &outFunctor);
    }
};

class RefAnimSounds {
public:
    void StopAllSounds();

    unsigned char unknown000[8];
    AnimSoundTable table;
    long refCount;
    unsigned char unknown034[4];
};

struct RefAnimSoundsTableEntry {
    TESObjectREFRHandle key;
    unsigned char unknown004[4];
    BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> value;
    RefAnimSoundsTableEntry* next;
};

struct RefAnimSoundsTable {
    __forceinline bool GetAt(const TESObjectREFRHandle& key, BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount>& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.iBits, 0);
        RefAnimSoundsTableEntry* found = 0;
        if (entries)
        {
            RefAnimSoundsTableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.iBits == key.iBits)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    __forceinline bool RemoveAt(const TESObjectREFRHandle& key, BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount>& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.iBits, 0);
        struct OutFunctor { BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount>* outValue; };
        OutFunctor outFunctor;
        outFunctor.outValue = &value;
        return BSTScatterTableKernel_ConditionalRemoveAt_RefAnimSounds(this, entries, hash, &key, &outFunctor);
    }

    unsigned char unknown000[4];
    unsigned int capacity;
    unsigned char unknown008[8];
    RefAnimSoundsTableEntry* sentinel;
    unsigned char unknown018[8];
    RefAnimSoundsTableEntry* entries;
};

BGSSoundDescriptorForm* GetDescriptorForTag(TESObjectREFR& owner, const BSFixedString& tag);
void PlayAnimSound(TESObjectREFR& owner, const BSFixedString& soundName, const BSFixedString& nodeName, NiAVObject& node, BGSSoundDescriptorForm& descriptor, bool formal);

}

template<class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() { Clear(); }
    void Clear()
    {
        if (data)
        {
            unsigned int n = size;
            T* item = static_cast<T*>(data);
            for (unsigned int i = 0; i < n; ++i)
                item[i].~T();
            Deallocate();
            size = 0;
        }
    }
    void Add(T&& value)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(std::move(value));
    }
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};

struct BGSAnimSoundEvent {
    unsigned char unknown000[8];
    BSFixedString tag;
    unsigned char unknown010[8];
    BSFixedString soundName;
    TESObjectREFRHandle hOwner;
    unsigned char unknown024[4];
};

extern "C" BSFixedString PlayTagC;
extern "C" BSFixedString PlayAtTagC;
extern "C" BSFixedString StopTagC;
extern "C" BSFixedString ReleaseTagC;
extern "C" BSFixedString ReleaseAllTagC;
extern "C" BSSpinLock AnimSoundLock;
extern "C" TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern "C" RefAnimSoundsTable AnimSoundMap_at_8;
extern "C" char str_empty_2[];

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool formal1, bool formal2);
};

namespace TESAudio {
    bool SoundDistanceTest(const BGSSoundDescriptorForm& descriptor, const TESObjectREFR& owner, const NiPoint3* point);
}

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };


template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle, NiPointer<T>& smartPointer)
{
    if (handle.iBits != 0)
    {
        unsigned int index = handle.iBits & 0x1fffff;
        unsigned int age = handle.iBits & 0x3e00000;
        HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        T* object = entry->object ? static_cast<T*>(entry->object) : static_cast<T*>(0);
        smartPointer = object;
        if (((entry->flags & 0x4000000) == 0) || ((entry->flags & 0x3e00000) != age) || ((smartPointer->GetRefCount() >> 11) != index))
            smartPointer = 0;
    }
    else
    {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

namespace BGSAnimSoundStateManager {

BSEventNotifyControl ProcessEvent(const BGSAnimSoundEvent& arEvtC)
{
    AutoMemContext memContext(MC_ANIM_SOUND, false, __FILE__, __LINE__);
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spownerRef(arEvtC.hOwner);
    if (spownerRef.ptr)
    {
        NiAVObject* node = spownerRef.ptr->Get3D();
        if (node && (arEvtC.tag.pData == PlayTagC.pData || arEvtC.tag.pData == PlayAtTagC.pData))
        {
            BSFixedString nodeName;
            BGSSoundDescriptorForm* descriptor = 0;
            if (arEvtC.tag.pData == PlayTagC.pData)
            {
                descriptor = GetDescriptorForTag(*spownerRef.ptr, arEvtC.soundName);
            }
            else
            {
                BSScrapArray<BSFixedString> splitResults;
                splitResults.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&splitResults), 2, sizeof(BSFixedString));
                const char* soundText = arEvtC.soundName.QString();
                unsigned int textLength = static_cast<unsigned int>(strlen(soundText)) + 1;
                {
                    MemoryManager::AutoScrapBuffer buffer(textLength, 8);
                    char* pBuf = static_cast<char*>(buffer.pPtr);
                    strcpy_s(pBuf, textLength, soundText);
                    splitResults.Clear();
                    char* context = 0;
                    char* token = strtok_s(pBuf, str_empty_2, &context);
                    while (token)
                    {
                        splitResults.Add(BSFixedString(token));
                        token = strtok_s(0, str_empty_2, &context);
                    }
                }
                if (splitResults.size >= 2)
                {
                    descriptor = GetDescriptorForTag(*spownerRef.ptr, splitResults[0]);
                    node = BSUtilities::GetObjectByName(node, splitResults[1], true, true);
                    nodeName = splitResults[1];
                }
            }
            if (descriptor && node && TESAudio::SoundDistanceTest(*descriptor, *spownerRef.ptr, &node->unknown0a0))
            {
                AnimSoundLock.Lock(0);
                if (TESObjectREFR_IsCellAttached(spownerRef.ptr))
                    PlayAnimSound(*spownerRef.ptr, arEvtC.soundName, nodeName, *node, *descriptor, spownerRef.ptr == TESObjectREFR_pPlayerRefr);
                if (BGSSoundDescriptorForm_GetIsLoop(descriptor))
                    spownerRef.ptr->AddAnimSound(arEvtC.soundName, nodeName, descriptor->iFormID);
                AnimSoundLock.Unlock();
            }
        }
        else if (arEvtC.tag.pData == StopTagC.pData)
        {
            AnimSoundLock.Lock(0);
            {
                BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount> spentry;
                BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> sprefSounds;
                if (AnimSoundMap_at_8.GetAt(spownerRef.ptr->GetHandle(), sprefSounds))
                {
                    if (sprefSounds.ptr->table.RemoveAt(arEvtC.soundName, spentry))
                    {
                        if (spentry.ptr->unknown025)
                            spownerRef.ptr->RemoveAnimSound(arEvtC.soundName);
                        BSSoundHandle_Stop(&spentry.ptr->soundHandle);
                    }
                }
            }
            AnimSoundLock.Unlock();
        }
        else if (arEvtC.tag.pData == ReleaseTagC.pData)
        {
            AnimSoundLock.Lock(0);
            {
                BSTSmartPointer<AnimSoundEntry, BSTSmartPointerIntrusiveRefCount> spentry;
                BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> sprefSounds;
                if (AnimSoundMap_at_8.GetAt(spownerRef.ptr->GetHandle(), sprefSounds))
                {
                    if (sprefSounds.ptr->table.RemoveAt(arEvtC.soundName, spentry))
                    {
                        if (spentry.ptr->unknown025)
                            spownerRef.ptr->RemoveAnimSound(arEvtC.soundName);
                        spentry.ptr->soundHandle.Release(true);
                    }
                }
            }
            AnimSoundLock.Unlock();
        }
        else if (arEvtC.tag.pData == ReleaseAllTagC.pData)
        {
            AnimSoundLock.Lock(0);
            {
                BSTSmartPointer<RefAnimSounds, BSTSmartPointerIntrusiveRefCount> sprefSounds;
                if (AnimSoundMap_at_8.RemoveAt(spownerRef.ptr->GetHandle(), sprefSounds))
                    sprefSounds.ptr->StopAllSounds();
            }
            AnimSoundLock.Unlock();
        }
    }

    return BSEventNotifyControl_Continue;
}

}
}   // namespace ns_BGSAnimSoundStateManager_ProcessEvent
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14016d160  shared/misc/BGSAnimAudioStateManager.cpp:126
namespace ns_BGSAnimAudioStateManager_lambda_0761635c_operator_call {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The captures of the lambda that drops the sounds the reference no longer plays: the reference, by reference.
struct LocalUnknown_Lambda {
    explicit LocalUnknown_Lambda(NiPointer<TESObjectREFR>& arspRef) : rspRef(arspRef) {}

    NiPointer<TESObjectREFR>& rspRef;
};

// The sounds of one reference by animation event name.  src: PC_PDB_2019 (BSTScatterTable<BSFixedString,BSTSmartPointer<AnimSoundEntry> >), modding community (layout)
class Unknown_SoundTable {
public:
    // src: PC_PDB_2019 0x14016def0 (BSTScatterTableBase<...>::ConditionalRemoveImpl<lambda>)
    void BSTScatterTableBase_ConditionalRemoveImpl_AnimSoundEntry(const LocalUnknown_Lambda& aFunctor);

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    void* sentinel;
    void* unk20;
    void* entries;
};

// The animation sounds of one reference.  src: PC_PDB_2019 (RefAnimSounds, in an anonymous namespace)
class Unknown_RefAnimSounds {
public:
    // src: PC_PDB_2019 0x1401710c0 (RefAnimSounds::StopAllSounds)
    void RefAnimSounds_StopAllSounds();

    uint32_t uiRefCount;
    Unknown_SoundTable kSounds;
};

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<RefAnimSounds,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// The lambda that updates the sounds of each reference; it has no captures.
struct Unknown_Lambda {
    // Drops the sounds a live reference no longer plays, or stops all of them and removes a reference that is gone.
    BSContainer::ForEachResult BGSAnimAudioStateManager_lambda_0761635c_operator_call(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSTSmartPointer<Unknown_RefAnimSounds>& arspSounds, bool& arRemoveRef) const;
};

// src: PC_PDB_2019 0x14016d160 (a lambda's operator())
BSContainer::ForEachResult Unknown_Lambda::BGSAnimAudioStateManager_lambda_0761635c_operator_call(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSTSmartPointer<Unknown_RefAnimSounds>& arspSounds, bool& arRemoveRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        arspSounds->kSounds.BSTScatterTableBase_ConditionalRemoveImpl_AnimSoundEntry(LocalUnknown_Lambda(spref));
    } else {
        arspSounds->RefAnimSounds_StopAllSounds();
        arRemoveRef = true;
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_BGSAnimAudioStateManager_lambda_0761635c_operator_call

// @f4 0x14016d490  shared/misc/BGSAnimAudioStateManager.cpp:195
namespace ns_GetDescriptorForTag {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESActorBase;

// src: PC_PDB_2019 (TESBoundObject: GetSoundForTag in vtable slot 93)
class TESBoundObject : public TESForm
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString& arTag) const;   // slot 93 (+0x2e8)
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESActorBase* GetLevCreaTemplate(unsigned int auiIndex) const;
};

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase : public TESBoundObject
{
};

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(const char* apName);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: data.objectReference at 0xe0, spExtraList at 0x100)
class TESObjectREFR : public TESForm
{
public:
    char cBases[0xe0 - sizeof(TESForm)];
    TESBoundObject* pObjectReference;
    char cData[0x18];
    ExtraDataList* spExtraList;
};

class AIProcess;

// src: PC_PDB_2019 (Actor: pCurrentProcess at 0x300)
class Actor : public TESObjectREFR
{
public:
    char cActor[0x300 - sizeof(TESObjectREFR)];
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

    AIProcess* pCurrentProcess;
};

namespace
{
    // The sound lookup run on each equipped weapon.
    struct SoundForTagFunctor
    {
        BGSSoundDescriptorForm*& rpSound;
        const BSFixedString& rTag;
    };

}

// Passes the equipped items of one form type to the functor.
template <class F>
struct EquippedTypeFilter
{
    const unsigned char& rcType;
    const F* const& rpFunctor;
};

void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(BSTArray<EquippedItem>* apItems, const EquippedTypeFilter<SoundForTagFunctor>& arFilter);   // BSTArray<EquippedItem>::ForEach<lambda>

// src: PC_PDB_2019 (AIProcess, 232 bytes)
class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock();                  // AIProcess::GetEquippedItemArray (its lock)
    BSTArray<EquippedItem>* GetEquippedItemArray();      // AIProcess::GetEquippedItemArray

    // Runs the functor on the equipped items of a form type, under the equipped items' lock.
    template <class F>
    void ForEachEquippedItemOfType(unsigned char acType, const F& arFunctor)
    {
        const F* const pFunctor = &arFunctor;
        BSAutoLock<BSSpinLock> kLock(GetEquippedItemArrayLock());
        BSTArray<EquippedItem>* pItems = GetEquippedItemArray();
        if (pItems)
        {
            const EquippedTypeFilter<F> kFilter = { acType, pFunctor };
            BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_e7548c45(pItems, kFilter);
        }
    }
};

namespace
{
    // The sound for the tag: from the actor's equipped weapon, else from its base object, else the sound named by the tag.
    // src: PC_PDB_2019 0x14016d490
    BGSSoundDescriptorForm* GetDescriptorForTag(TESObjectREFR& arRef, const BSFixedString& arTag)
    {
        BGSSoundDescriptorForm* psound = 0;
        Actor* pActor = arRef.cFormType == 0x41 ? static_cast<Actor*>(&arRef) : 0;
        AIProcess* pProcess = pActor ? pActor->GetCurrentProcess() : 0;
        if (pProcess)
        {
            const SoundForTagFunctor kFunctor = { psound, arTag };
            pProcess->ForEachEquippedItemOfType(0x2b, kFunctor);
        }
        if (!psound)
        {
            TESBoundObject* pObject = arRef.spExtraList->GetLevCreaTemplate(0);
            if (!pObject)
                pObject = arRef.pObjectReference;
            psound = pObject ? pObject->GetSoundForTag(arTag) : 0;
            if (!psound)
                psound = BGSAudio::GetSoundDescriptor(arTag.QString());
        }
        return psound;
    }
}
}   // namespace ns_GetDescriptorForTag

// @f4 0x14016ec10  bscore/BSStringUtilities.h:33
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The empty string.
extern const char str_empty[];



// A BSTArray<BSFixedString, BSScrapArrayAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    // BSTArray<BSFixedString,BSScrapArrayAllocator>::Add, out of line.  src: PC_PDB_2019 0x140039980
    uint32_t BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton(BSFixedString&& amValue);

    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(BSFixedString&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Splits the string at every character of apSplitOn into arSplitStrings; with abAllowEmptyFields, separators that
// follow each other, and separators at either end, give empty strings.
// src: PC_PDB_2019 0x14016ec10 (BSStringUtilities::Split<BSFixedString,BSScrapArrayAllocator>)
void BSStringUtilities_Split_BSFixedString_BSScrapArrayAllocator(const char* apString, const char* apSplitOn, Unknown_Array& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t length = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(length, 8);
    char* text = static_cast<char*>(buff.pPtr);
    strcpy_s(text, length, apString);
    arSplitStrings.Clear();
    if (abAllowEmptyFields && length > 1 && apSplitOn && *apString == *apSplitOn) {
        arSplitStrings.BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton(BSFixedString(str_empty));
    }
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, apSplitOn, &ptokContext); token; token = strtok_s(nullptr, apSplitOn, &ptokContext)) {
        arSplitStrings.Push(BSFixedString(token));
        if (abAllowEmptyFields) {
            while (*ptokContext && strchr(apSplitOn, *ptokContext)) {
                *ptokContext = '\0';
                arSplitStrings.Push(BSFixedString(ptokContext));
                ++ptokContext;
            }
        }
    }
    if (abAllowEmptyFields && length > 1 && strchr(apSplitOn, apString[length - 2])) {
        arSplitStrings.BSTArray_BSFixedString_BSScrapArrayAllocator_Add_DynamicIdleDataSingleton(BSFixedString(str_empty));
    }
}

// @f4 0x14016ff00  bscore/BSTScatterTable.h:209

// A reference counted object whose count is its first field.  src: reasoned name
struct RefCountedObject {
    volatile long refCount;  // +0x00
};

// A pointer that adds a reference when copied.  src: reasoned name
struct RefPointer {
    RefCountedObject* object;  // +0x00

    RefPointer(const RefPointer& aOther)
    {
        object = aOther.object;
        if (aOther.object)
            _InterlockedIncrement(&aOther.object->refCount);
    }
};

// What the initializer fills in.  src: reasoned name
struct InitTarget {
    BSFixedString name;   // +0x00
    RefPointer pointer;   // +0x08
    void* value;          // +0x10

    InitTarget(void* aValue, const BSFixedString& aName, const RefPointer& aPointer)
        : name(aName), pointer(aPointer), value(aValue)
    {
    }
};

// Constructs the target in place from a value, a name and a shared pointer.
// src: reasoned name
void InitTarget_Construct(InitTarget* self, void* value, const BSFixedString& name, const RefPointer& pointer)
{
    new (self) InitTarget(value, name, pointer);
}
