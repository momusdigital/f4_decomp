// src/f4staging/f4blk_1406c0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1406c4020
namespace f4m_1406c4020 {
class CopiedReferencedObject {
public:
  virtual ~CopiedReferencedObject();
  long referenceCount;
};
// src: reasoned — copies an intrusive reference, releasing the previous output
// value.
void CopyObjectReference(const void *owner, CopiedReferencedObject **output) {
  CopiedReferencedObject *value =
      *reinterpret_cast<CopiedReferencedObject *const *>(
          static_cast<const uint8_t *>(owner) + 0x48);
  CopiedReferencedObject *previous = *output;
  if (value != previous) {
    if (value)
      _InterlockedIncrement(&value->referenceCount);
    *output = value;
    if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
      delete previous;
  }
}
}   // namespace f4m_1406c4020

// @f4 0x1406c4060
namespace f4m_1406c4060 {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void FUN_140f3fe10(BGSSaveGameBuffer* buffer);                // constructor
    void FUN_140f3fe30();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t GetUIDForData(const IPackageData* data) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (BSTEventSink<AttachReference::Event>)
class AttachReferenceEventSink
{
public:
    virtual ~AttachReferenceEventSink();
};

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
class TESFurnitureEventSink
{
public:
    virtual ~TESFurnitureEventSink();
};

// src: PC_PDB_2019 (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState, public AttachReferenceEventSink, public TESFurnitureEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        void SaveGame(BGSSaveFormBuffer* buffer);
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint8_t DeferredPathHelper[0x30 - 0x18];                // 18
    IAITarget* pActivateItem;                               // 30
    TESBoundObject* pActivateObject;                        // 38
    const IAIWorldLocation* pLocation;                      // 40
    BSTSmartPointer<BSPathingRequest> spRequest;            // 48
    ActivationCompletionInfo* pCompletionInfo;              // 50
    int32_t iNumToActivate;                                 // 58
    float fActivateAnimTimer;                               // 5c
    bool bActivateAnim;                                     // 60
    bool bLocationIsExactForFurniture;                      // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;                  // 62
    bool bWalkingEnterFailed;                               // 63
    bool bFailedPathingToFurniture;                         // 64
};

// src: PC_PDB_2019 0x1406c4060
void BGSProcedureActivateExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = pLocation != 0;
    uint8_t uipackDataUID = 0xff;
    if (apCustomData) {
        const BGSPackageDataList& list = apCustomData->PackageData;
        uipackDataUID = list.GetUIDForData(pActivateItem);
    }
    apSaveGameBuffer->Write(uipackDataUID);
    apSaveGameBuffer->SaveFormID(pActivateObject, 0);
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->Write(iNumToActivate);
    apSaveGameBuffer->Write(fActivateAnimTimer);
    apSaveGameBuffer->Write(bActivateAnim);
    apSaveGameBuffer->Write(bLocationIsExactForFurniture);
    apSaveGameBuffer->Write(bCheckedIfCanMaintainSpeedAtGoal);
    apSaveGameBuffer->Write(bWalkingEnterFailed);
    PathingStreamSaveGame stream;
    stream.FUN_140f3fe10(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spRequest);
    stream.Stream().WriteRequest(sprequest);
    bool bhasCompletionInfo = pCompletionInfo != 0;
    apSaveGameBuffer->Write(bhasCompletionInfo);
    if (bhasCompletionInfo)
        pCompletionInfo->SaveGame(apSaveGameBuffer);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fe30();
}
}   // namespace f4m_1406c4060

// @f4 0x1406c42d0
namespace f4m_1406c42d0 {
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void FUN_141b41ca0();       // constructor (empty string)
    void FUN_141b41e60();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
extern uint32_t DAT_1438cce04;      // the invalid handle value

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_handle(DAT_1438cce04) {}

    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

class TESObjectREFR;

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    bool LoadFormID(uint32_t& formID);
    void FUN_140d06d40(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
{
};


// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
};

// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void FUN_140f3fa20(BGSLoadGameBuffer* buffer);                // constructor
    void FUN_140f3fa40();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float m_time;
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString DAT_1458ceba8;      // type name of the travel exec state

// src: RTTI (BGSProcedureTravelExecState)
class BGSProcedureTravelExecState : public IProcedureTreeExecState
{
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: reasoned name (reads a form ID and looks the form up)
template <class T>
inline T* LoadForm(BGSLoadGameBuffer* buffer)
{
    uint32_t formID = 0;
    buffer->LoadFormID(formID);
    return dynamic_cast<T*>(TESForm::GetFormByNumericID(formID));
}

void FUN_141b0f450(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                               // the memory manager singleton
extern uint32_t DAT_1438cce00;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}


// src: PC_PDB_2019 (BSTEventSink<AttachReference::Event>)
class AttachReferenceEventSink
{
public:
    virtual ~AttachReferenceEventSink();
};

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
class TESFurnitureEventSink
{
public:
    virtual ~TESFurnitureEventSink();
};

void FUN_140d6df10(AttachReferenceEventSink* sink);              // registers an attach-reference sink
void FUN_140435e50(TESFurnitureEventSink* sink);                 // registers a furniture event sink

// src: PC_PDB_2019 (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState, public AttachReferenceEventSink, public TESFurnitureEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        ActivationCompletionInfo() : eType(0) {}

        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        // src: reasoned name (reads the completion info back)
        void LoadGame(BGSLoadGameBuffer* buffer)
        {
            buffer->LoadFormID(hActivateRef);
            buffer->LoadFormID(hTargetRef);
            buffer->LoadDataEndian(&eType, sizeof(eType), sizeof(eType));
        }

        BSPointerHandle<TESObjectREFR> hActivateRef;    // 00
        BSPointerHandle<TESObjectREFR> hTargetRef;      // 04
        int32_t eType;                                  // 08
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    uint8_t DeferredPathHelper[0x30 - 0x18];                // 18
    IAITarget* pActivateItem;                               // 30
    TESBoundObject* pActivateObject;                        // 38
    const IAIWorldLocation* pLocation;                      // 40
    BSTSmartPointer<BSPathingRequest> spRequest;            // 48
    ActivationCompletionInfo* pCompletionInfo;              // 50
    int32_t iNumToActivate;                                 // 58
    float fActivateAnimTimer;                               // 5c
    bool bActivateAnim;                                     // 60
    bool bLocationIsExactForFurniture;                      // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;                  // 62
    bool bWalkingEnterFailed;                               // 63
    bool bFailedPathingToFurniture;                         // 64
};

// src: PC_PDB_2019 0x1406c42d0
void BGSProcedureActivateExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasLocation = false;
    uint8_t uipackDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uipackDataUID, sizeof(uipackDataUID), sizeof(uipackDataUID));
    pActivateItem = 0;
    if (apCustomData)
        pActivateItem = static_cast<IAITarget*>(apCustomData->PackageData.GetByUID(uipackDataUID));
    pActivateObject = LoadForm<TESBoundObject>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bhasLocation, sizeof(bhasLocation), sizeof(bhasLocation));
    if (bhasLocation) {
        BSFixedString string;
        string.FUN_141b41ca0();
        apLoadGameBuffer->FUN_140d06d40(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pLocation = location;
        string.FUN_141b41e60();
    }
    apLoadGameBuffer->LoadDataEndian(&iNumToActivate, sizeof(iNumToActivate), sizeof(iNumToActivate));
    apLoadGameBuffer->LoadDataEndian(&fActivateAnimTimer, sizeof(fActivateAnimTimer), sizeof(fActivateAnimTimer));
    apLoadGameBuffer->LoadDataEndian(&bActivateAnim, sizeof(bActivateAnim), sizeof(bActivateAnim));
    apLoadGameBuffer->LoadDataEndian(&bLocationIsExactForFurniture, sizeof(bLocationIsExactForFurniture), sizeof(bLocationIsExactForFurniture));
    apLoadGameBuffer->LoadDataEndian(&bCheckedIfCanMaintainSpeedAtGoal, sizeof(bCheckedIfCanMaintainSpeedAtGoal), sizeof(bCheckedIfCanMaintainSpeedAtGoal));
    apLoadGameBuffer->LoadDataEndian(&bWalkingEnterFailed, sizeof(bWalkingEnterFailed), sizeof(bWalkingEnterFailed));
    PathingStreamLoadGame stream;
    stream.FUN_140f3fa20(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().ReadRequest(sprequest);
    spRequest = sprequest;
    bool bhasCompletionInfo;
    apLoadGameBuffer->LoadDataEndian(&bhasCompletionInfo, sizeof(bhasCompletionInfo), sizeof(bhasCompletionInfo));
    if (bhasCompletionInfo) {
        pCompletionInfo = new ActivationCompletionInfo;
        pCompletionInfo->LoadGame(apLoadGameBuffer);
        switch (pCompletionInfo->eType) {
        case 0:
            FUN_140d6df10(this);
            break;
        case 1:
            FUN_140435e50(this);
            break;
        }
    }
    bFailedPathingToFurniture = false;
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.FUN_140f3fa40();
}
}   // namespace f4m_1406c42d0

// @f4 0x1406c4610
namespace f4m_1406c4610 {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Handle(Arg* arg) = 0;  // vtable +0xd0
};

// An object with an optional part at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x40];
    Part* part;

    void FUN_1406c4610(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::FUN_1406c4610(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace f4m_1406c4610
