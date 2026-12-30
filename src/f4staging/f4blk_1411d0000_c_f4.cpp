// src/f4staging/f4blk_1411d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411dc340
namespace f4m_1411dc340 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class BSFixedString;
extern BSFixedString DAT_146594830;   // "IMovementSetGoal"

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath,
                         const BSTSmartPointer<BSPathingRequest>& arspRequest);
};

class MovementControllerAI
{
public:
    virtual ~MovementControllerAI();
    virtual void UnknownVirtual08();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

class MovementControllerNPC : public MovementControllerAI {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class AITimer
{
public:
    float fStartTime;   // name is a guess
    float fDuration;    // name is a guess
};

template <class T>
class CombatFlagsT
{
public:
    T iFlags;   // name is a guess
};

class CombatPathController;
class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    enum STATE {};
    enum SPEED {};

protected:
    void StartPath();
    bool StartQueuedPath();

public:
    BSPointerHandle<Actor> hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathManager
{
public:
    bool GetPath(const CombatPath* apPath, BSTSmartPointer<BSPathingRequest>& arspRequest,
                 BSTSmartPointer<BSPathingSolution>& arspPath);
};

extern CombatPathManager* DAT_145a5c770;   // CombatPathManager pinstanceS

// src: PC_PDB_2019 0x1411dc340
bool CombatPath::StartQueuedPath()
{
    bool bResult = false;
    BSTSmartPointer<BSPathingRequest> sprequest;
    BSTSmartPointer<BSPathingSolution> sppath;
    CombatHandlePtr<Actor> spactor(hActor);
    if (spactor)
    {
        IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(
            spactor->QMovementControllerNPC()->GetInterface(DAT_146594830));
        if (pSetGoal && DAT_145a5c770->GetPath(this, sprequest, sppath))
        {
            pSetGoal->SetPath(sppath, sprequest);
            StartPath();
            bResult = eState != 6;
        }
    }
    return bResult;
}
}   // namespace f4m_1411dc340

// @f4 0x1411dc6f0
namespace f4m_1411dc6f0 {
class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(unsigned int value);

    void SaveData(float value) {
        const unsigned int newSize = size + sizeof(value);
        if (newSize > capacity)
            ExpandBuffer(newSize);
        *reinterpret_cast<float*>(data + size) = value;
        size = newSize;
    }

protected:
    void ExpandBuffer(unsigned int capacity);

private:
    void* streamState;
    unsigned char* data;
    unsigned int capacity;
    unsigned int size;
};

struct BSIntrusiveRefCounted {
    mutable volatile long refCount;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
};

class CombatPathingRequestMultiGoal : public BSPathingRequest {};
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* ptr) : ptr(ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* get() const { return ptr; }

private:
    T* ptr;
};

class BSFixedString;
class BSPathingSolution;
class IMovementPlayIdleResult;

class BSPathingStreamWrite {
public:
    virtual bool WriteFixedString(const BSFixedString&);
    virtual bool WriteFloat(float);
    virtual bool WriteUnsigned64(uint64_t);
    virtual bool WriteSigned64(int64_t);
    virtual bool WriteUnsigned32(unsigned int);
    virtual bool WriteSigned32(int);
    virtual bool WriteUnsigned16(unsigned short);
    virtual bool WriteSigned16(short);
    virtual bool WriteUnsigned8(unsigned char);
    virtual bool WriteSigned8(char);
    virtual bool WriteBool(bool);
    virtual bool WriteFormID(unsigned int);
    virtual bool WritePathingRequest(const BSTSmartPointer<BSPathingRequest>& request);
    virtual bool WritePathingSolution(const BSTSmartPointer<BSPathingSolution>&);
    virtual bool WriteMovementPlayIdleResult(const BSTSmartPointer<IMovementPlayIdleResult>&);
    virtual ~BSPathingStreamWrite();
};

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
    explicit PathingStreamSaveGame(BGSSaveGameBuffer*);
    virtual ~PathingStreamSaveGame();

private:
    BGSSaveGameBuffer* buffer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

template <class Request>
class CombatPathRequest {
protected:
    BSTSmartPointer<Request> spRequest;
};

class CombatPathRequestMultiGoal : public CombatPathRequest<CombatPathingRequestMultiGoal> {};

class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal {
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;

private:
    BSTArray<float> CostArray;
};

// src: PC_PDB_2019 0x1411dc6f0
void CombatPathRequestWeightedMultiGoal::SaveGame(BGSSaveGameBuffer* buffer) const {
    {
        PathingStreamSaveGame stream(buffer);
        BSPathingStreamWrite& writer = stream;
        writer.WritePathingRequest(BSTSmartPointer<BSPathingRequest>(spRequest.get()));
    }
    const BSTArray<float>* costs = &CostArray;
    const unsigned int count = costs ? CostArray.size : 0;
    buffer->SaveVariableSizedValue(count);
    for (unsigned int index = 0; index < count; ++index)
        buffer->SaveData((*costs)[index]);
}
}   // namespace f4m_1411dc6f0

// @f4 0x1411dc860
namespace f4m_1411dc860 {
extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class BSPathingStart : public BSPathingLocation
{
public:
    uint64_t uiUnknown30;   // meaning unknown
};

class BSPathingGoal
{
public:
    uint64_t uiUnknown00, uiUnknown08;   // meaning unknown
    BSPathingLocation Location;          // +0x10, name is a guess
    uint64_t uiUnknown40, uiUnknown48;   // meaning unknown
};

// Only the sizes of these request members matter here (from the request layout).
class BSPathingRestrictions
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};

class BSPathingSearchParameters
{
public:
    uint64_t uiUnknown00, uiUnknown08;   // meaning unknown
};

class BSPathingActorAttributes
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
};

class MovementActorAvoidanceParameters
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
};

class MeanderSettingsData
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};

class IMovementParameters
{
public:
    long uiRefCount;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory)
    {
        MemoryManager::GetSingleton().Deallocate(apMemory, false);
    }
};

class CombatPathBuilder;

template <class T>
class CombatFlagsT
{
public:
    bool IsFlagSet(int aiBit) const { return ((iFlags >> aiBit) & 1) != 0; }
    uint32_t iFlags;   // name is a guess
};

class Actor;

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58(const BSTSmartPointer<BSPathingSolution>& aspSolution);
    virtual void UnknownVirtual60();
    virtual void FinishedBuilding(CombatPathBuilder* apBuilder);

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    BSTArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};
static_assert(sizeof(BSPathingRequest) == 0x140, "pdb size");

class CombatPathingRequest : public BSPathingRequest
{
public:
    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
};

class CombatPathUtilities
{
public:
    static BSPathingSolution* BuildStraightPath(const BSPathingLocation& arStart, const BSPathingLocation& arGoal);
};

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class BSFixedString;
extern BSFixedString DAT_146594830;   // "IMovementSetGoal"

class IMovementSetGoal : public IMovementInterface
{
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution>& arspPath,
                         const BSTSmartPointer<BSPathingRequest>& arspRequest);
    virtual void ClearGoal();
};

class MovementControllerAI
{
public:
    virtual ~MovementControllerAI();
    virtual void UnknownVirtual08();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};

class MovementControllerNPC : public MovementControllerAI {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};

class CombatObject : public NiRefObject {};

class CombatPath : public CombatObject
{
public:
    BSPointerHandle<Actor> hActor;
};

class CombatPathingRequestStandard;

template <class T>
class CombatPathRequest
{
public:
    bool Start(CombatPath* apPath);
    BSTSmartPointer<CombatPathingRequest> spRequest;
};

class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard>
{
public:
    bool Start(CombatPath* apPath);
};

// src: PC_PDB_2019 0x1411dc860
bool CombatPathRequestStraightPath::Start(CombatPath* apPath)
{
    bool bResult = false;
    if (spRequest->Flags.IsFlagSet(1) && spRequest->Flags.IsFlagSet(0))
    {
        return CombatPathRequest<CombatPathingRequestStandard>::Start(apPath);
    }
    else
    {
        BSTSmartPointer<BSPathingSolution> sppath(
            CombatPathUtilities::BuildStraightPath(spRequest->Start, spRequest->Goal.Location));
        spRequest->UnknownVirtual58(sppath);
        spRequest->FinishedBuilding(0);

        CombatHandlePtr<Actor> spactor(apPath->hActor);
        if (spactor)
        {
            IMovementSetGoal* pSetGoal = static_cast<IMovementSetGoal*>(
                spactor->QMovementControllerNPC()->GetInterface(DAT_146594830));
            if (pSetGoal)
            {
                pSetGoal->SetPath(sppath, spRequest);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_1411dc860

// @f4 0x1411dcc70
namespace f4m_1411dcc70 {
// src: PC_PDB_2019 0x1411dcc70
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    char* pBuffer;              // +0x08
    unsigned int uiBufferSize;  // +0x10
    unsigned int uiPosition;    // +0x14

    template <class T> void WriteDataImpl(T aValue)
    {
        unsigned int uiNewPosition = uiPosition + sizeof(T);
        if (uiNewPosition > uiBufferSize)
            ExpandBuffer(uiNewPosition);
        *(T*)(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPosition;
    }
protected:
    void ExpandBuffer(unsigned int auiNewSize);
};

class PathingRequest
{
public:
    virtual ~PathingRequest();
    volatile long iRefCount;
};

template <class T> class BSTSmartPointer
{
public:
    template <class U> BSTSmartPointer(const BSTSmartPointer<U>& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            delete p;
    }
    T* pPtr;
};

class PathingStreamSaveGame
{
public:
    PathingStreamSaveGame(BGSSaveGameBuffer* apBuffer);
    virtual ~PathingStreamSaveGame();
    void* pBuffer;
};

struct PathingStreamVT_1411dcc70
{
    void* slots[12];
    void (*WriteRequest)(PathingStreamSaveGame* self, const BSTSmartPointer<PathingRequest>& arspRequest); // +0x60
};

class PathingRequestFlyOrbit : public PathingRequest {};

class CombatPathRequestOrbit
{
public:
    BSTSmartPointer<PathingRequestFlyOrbit> spRequest; // +0x00
    float fOrbitRadius;                        // +0x08
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

void CombatPathRequestOrbit::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    {
        PathingStreamSaveGame kStream(apSaveGameBuffer);
        (*(PathingStreamVT_1411dcc70**)&kStream)->WriteRequest(&kStream, spRequest);
    }
    apSaveGameBuffer->WriteDataImpl(fOrbitRadius);
}
}   // namespace f4m_1411dcc70

// @f4 0x1411dcea0
namespace f4m_1411dcea0 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void FUN_140d09eb0(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        FUN_140d0a110(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      FUN_140d09eb0(source, bytes, sizeof(T), flags);
    }
  }
};

struct TESForm {
  char formData[0x20];
};
extern void FUN_140d09aa0(BGSSaveGameBuffer *, TESForm *, unsigned);
struct HandleRef {
  virtual ~HandleRef();
  virtual void DeleteThis();
  long referenceCount;
  void release() {
    if (!(_InterlockedDecrement(&referenceCount) & 0x3ff))
      DeleteThis();
  }
};
struct ObjectReference : TESForm {
  HandleRef handle;
};
struct ResolvedReference {
  ObjectReference *value;
  ResolvedReference(ObjectReference *p) : value(p) {}
  void release() {
    ObjectReference *old = value;
    if (old)
      old->handle.release();
  }
};
struct ReferenceHandle {
  unsigned value;
};
extern bool FUN_14000ab60(ReferenceHandle &, ObjectReference *&);

class PathingRequest {
public:
  virtual ~PathingRequest();
  long refCount;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    T *object = ptr;
    if (object && !_InterlockedDecrement(&object->refCount))
      delete object;
  }
};

struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[12];
    void (*writeRequest)(PathingStreamSaveGame *, const NiPointer<PathingRequest> &);
  } *methods;
  BGSSaveGameBuffer *buffer;
};
extern void FUN_140f3fe10(PathingStreamSaveGame *, BGSSaveGameBuffer *);
extern void FUN_140f3fe30(PathingStreamSaveGame *);

enum LANDING_TYPE {};
class PathingRequestFlyLand;
template <class T> class CombatPathRequestAdapter {
public:
  NiPointer<PathingRequest> spRequest;
};
class CombatPathRequestLanding
    : public CombatPathRequestAdapter<PathingRequestFlyLand> {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  ReferenceHandle hLandingRef;
  float fHeading;
  LANDING_TYPE eLandingType;
  float fSearchRadius;
};
// src: PC_PDB_2019 0x1411dcea0
void CombatPathRequestLanding::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
  PathingStreamSaveGame stream;
  FUN_140f3fe10(&stream, apSaveGameBuffer);
  {
    NiPointer<PathingRequest> request(spRequest);
    stream.methods->writeRequest(&stream, request);
  }
  FUN_140f3fe30(&stream);
  {
    ReferenceHandle handle = hLandingRef;
    ObjectReference *ref = 0;
    FUN_14000ab60(handle, ref);
    ResolvedReference resolved(ref);
    FUN_140d09aa0(apSaveGameBuffer, resolved.value, 0);
    resolved.release();
  }
  apSaveGameBuffer->SaveData(&fHeading, sizeof(fHeading));
  apSaveGameBuffer->FUN_140d09eb0(&eLandingType, 4, 4, 0);
  apSaveGameBuffer->SaveData(&fSearchRadius, sizeof(fSearchRadius));
}
}   // namespace f4m_1411dcea0
