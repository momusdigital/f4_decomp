// Functions of game/ai/combat/CombatPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <float.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <new>
#include "BSSpinLock.h"
#include <stdlib.h>
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/IBSTCreator.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "IMovementInterface.h"
#include "IMovementState.h"
#include "types/BSPathingRequest.h"
#include "types/BSPathingSolution.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatPathingRequest.h"
#include "types/CombatPathingGoalPolicyMultiGoal.h"
#include "types/CombatPathingLocationWeightedGoal.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "enums/BSCRC32.h"

// @f4 0x1411ed7e0  game/ai/combat/CombatPathingRequest.cpp:108
namespace ns_CombatPathingRequest_UpdateRequest {
class CombatPathingRequest;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};





template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    T* get() const { return object; }
    void ReleaseKnownReference() { object->DecRefCount(); }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(char* manager, unsigned int* state); // MemoryManager::UpdateInitState

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSPathingSolution {
public:
    ~BSPathingSolution();

    static void operator delete(void* memory)
    {
        GetMemoryManager().Deallocate(memory, false);
    }

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    bool DropLastReference() { return _InterlockedDecrement(&refCount) == 0; }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* const& pointer)
    {
        if (pointer)
            pointer->IncRefCount();
    }

    template <class T>
    static void Release(T* pointer)
    {
        if (pointer && pointer->DropLastReference())
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(object); }

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = object;
        if (other.object != previous) {
            T* replacement = other.object;
            RefCount::Acquire(other.object);
            object = replacement;
            RefCount::Release(previous);
        }
        return *this;
    }

    T* operator->() const { return object; }

private:
    T* object;
};


class IMovementQueryPathingState : public IMovementInterface {
public:
    virtual void ReservedSlot1();
    virtual bool GetCurrentSolution(BSTSmartPointer<BSPathingSolution>& path) const;
    virtual void ReservedSlot3();
    virtual void ReservedSlot4();
    virtual void ReservedSlot5();
    virtual void ReservedSlot6();
    virtual void ReservedSlot7();
    virtual void ReservedSlot8();
    virtual void ReservedSlot9();
    virtual void ReservedSlot10();
    virtual bool IsPathing() const;
};

extern "C" const BSFixedString IMovementQueryPathingState_TypeString;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual const IMovementInterface* GetInterface(const BSFixedString& id) const;
};


class CombatController {
public:
    bool SetupPathingRequest(CombatPathingRequest* request) const;
};

class ActorState : public IMovementState {};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
    uint8_t precedingCombatController[0x328 - 0x130];

public:
    CombatController* combatController;

    __declspec(noalias) const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
};

class BSPathingLocation {
public:
    ~BSPathingLocation();

    void SetHeading(float heading)
    {
        SetHeadingValue(targetHeading, headingFlags, heading);
    }

    void ClearHeading()
    {
        headingFlags &= ~(kUseHeading | kUseRelativeHeading);
        targetHeading = FLT_MAX;
    }

private:
    static void SetHeadingValue(float& target, uint8_t& flags, float heading)
    {
        target = heading;
        flags &= ~kUseRelativeHeading;
        flags |= kUseHeading;
    }

    enum { kUseHeading = 1, kUseRelativeHeading = 2 };
    uint8_t precedingHeadingFlags[0x2b];
    uint8_t headingFlags;
    uint8_t precedingHeading[4];
    float targetHeading;
    uint8_t locationData[4];
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void Clear()
    {
        T* element = static_cast<T*>(data);
        if (element) {
            uint32_t elementCount = size;
            if (elementCount) {
                size_t count = elementCount;
                do {
                    element->~T();
                    ++element;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }
};

class BSPathingRequest {
public:
    virtual bool UpdateRequest();

protected:
    uint8_t precedingStartLocation[8];
    BSPathingLocation startLocation;
    uint8_t precedingOptionalStarts[0x120 - 0x48];
    BSTArray<BSPathingLocation> optionalStarts;
    uint8_t requestData[0x140 - 0x138];
};

class CombatPathingRequest : public BSPathingRequest {
public:
    bool UpdateRequest() override;

private:
    BSPointerHandle<Actor> hActor;
    uint8_t precedingUpdatingPath[0x160 - 0x144];
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// src: PC_PDB_2019 0x1411ed7e0
bool CombatPathingRequest::UpdateRequest()
{
    struct ActorReference {
        NiPointer<Actor> owned;
        Actor* snapshot;
    } resolved;
    NiPointer<Actor>& spactor = resolved.owned;
    BSPointerHandle<Actor> handle(hActor);
    bool updated = false;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spactor);

    if (spactor.get()) {
        if (BSPathingRequest::UpdateRequest()) {
            optionalStarts.Clear();

            // Keep the owning reference while using the actor for movement queries.
            resolved.snapshot = spactor.get();
            Actor* actor = resolved.snapshot;
            const IMovementQueryPathingState* pathing = static_cast<const IMovementQueryPathingState*>(
                actor->QMovementControllerNPC()->GetInterface(IMovementQueryPathingState_TypeString));
            BSTSmartPointer<BSPathingSolution> sppath;
            if (pathing && pathing->IsPathing() && pathing->GetCurrentSolution(sppath)) {
                startLocation.SetHeading(actor->GetMovementHeading());
                spUpdatingPath = sppath;
            } else {
                startLocation.ClearHeading();
            }

            CombatController* controller = spactor.get()->combatController;
            if (!controller || controller->SetupPathingRequest(this))
                updated = true;
        }
        spactor.ReleaseKnownReference();
    }

    return updated;
}
}   // namespace ns_CombatPathingRequest_UpdateRequest

// @f4 0x1411edfd0  game/ai/combat/CombatPathingRequest.cpp:284
namespace ns_CombatPathingRequest_AddSearchArea_CombatPathingSearchArea {
template <unsigned int LOCAL_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? const_cast<char*>(kLocal.cBuffer) : kLocal.pHeap;
    }
    uint32_t uiAllocSize;   // bit 31: the local buffer is in use
    union Data
    {
        void* pHeap;
        char cBuffer[LOCAL_SIZE];
    } kLocal;
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    T* QData() const { return static_cast<T*>(this->QBuffer()); }
    uint32_t Add(const T& arItem);
    template <class T2, class A2>
    bool AppendTo(BSTArray<T2, A2>& arDest) const;

    uint32_t uiSize;
};

namespace CombatMathUtilities
{
    class GenericShape
    {
    public:
        unsigned short usID;
        char pad02[0x9e];
    };

    class ShapeCollection
    {
    public:
        BSTArray<GenericShape, BSTSmallArrayHeapAllocator<0x140> > kShapes;

        uint32_t FindShapeIndex(unsigned short ausID) const
        {
            uint32_t uiIndex = 0xFFFFFFFF;
            const uint32_t uiCount = kShapes.uiSize;
            for (uint32_t i = 0; i < uiCount && uiIndex == 0xFFFFFFFF; ++i)
            {
                if (kShapes.QData()[i].usID == ausID)
                    uiIndex = i;
            }
            return uiIndex;
        }
    };
}

class CombatObject : public NiRefObject
{
};

class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection
{
public:
    CombatPathingSearchArea();
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

};



class CombatPathingRequest : public BSPathingRequest
{
public:
    void AddSearchArea(const CombatPathingSearchArea* apSearchArea, unsigned short ausSearchAreaID);

    uint32_t hActor;
    int Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingSolution* spUpdatingPath;
};

// src: PC_PDB_2019 0x1411edfd0
void CombatPathingRequest::AddSearchArea(const CombatPathingSearchArea* apSearchArea, unsigned short ausSearchAreaID)
{
    if (!apSearchArea)
        return;

    uint32_t uiIndex;
    if (ausSearchAreaID)
    {
        uiIndex = apSearchArea->FindShapeIndex(ausSearchAreaID);
        if (uiIndex >= 0xFFFFFFFF)
            return;
    }
    else
    {
        uiIndex = 0;
    }

    if (!spSearchArea)
        spSearchArea = new CombatPathingSearchArea();

    if (ausSearchAreaID)
    {
        spSearchArea->kShapes.Add(apSearchArea->kShapes.QData()[uiIndex]);
    }
    else
    {
        CombatMathUtilities::ShapeCollection* pShapes = spSearchArea;
        apSearchArea->kShapes.AppendTo(pShapes->kShapes);
    }
}
}   // namespace ns_CombatPathingRequest_AddSearchArea_CombatPathingSearchArea

// @f4 0x1411ee140  game/ai/combat/CombatPathingRequest.cpp:308
namespace ns_CombatPathingRequest_AddPreferredSearchArea {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace CombatMathUtilities { class GenericShape; }
class CombatPathingSearchArea;
class MemoryManager;

// src: PC_PDB_2019 (class CombatPathingRequest, 360 bytes)
class CombatPathingRequest {
public:
    void AddPreferredSearchArea(CombatMathUtilities::GenericShape const& arShape, unsigned short ausSearchAreaID, bool abAddUnique);
    unsigned char pad0[0x158];
    CombatPathingSearchArea* spSearchArea; // +0x158
};

// src: PC_PDB_2019 (symbol map): MemoryManager::Allocate, MemoryManager::UpdateInitState
class MemoryManager {
public:
    void* Allocate(uint64_t size, unsigned int alignment, bool clear);
    friend void CombatPathingRequest::AddPreferredSearchArea(CombatMathUtilities::GenericShape const&, unsigned short, bool);
    friend class CombatPathingSearchArea;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

// src: PC_PDB_2019 (class GenericShape, 160 bytes)
namespace CombatMathUtilities {
class GenericShape {
public:
    unsigned short usID;      // +0x00
    unsigned char pad0[1];    // +0x02
    unsigned char ucFlags;    // +0x03
    unsigned char pad1[156];  // +0x04
};
class ShapeCollection;
} // namespace CombatMathUtilities

// src: RTTI (vftable of BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320> >)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t count;          // +0x00, high bit marks inline storage
    uint32_t reserved;       // +0x04
    union {
        void* data;          // +0x08
        uint8_t inlineData[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    unsigned int Add(const T& item);

    T& operator[](uint32_t index) {
        void* buffer = ((count & 0x80000000u) != 0) ? inlineData : data;
        return reinterpret_cast<T*>(buffer)[index];
    }
};

// src: PC_PDB_2019 (symbol map): ShapeCollection::RemoveShapes
namespace CombatMathUtilities {
class ShapeCollection : public BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320> > {
public:
    void RemoveShapes(unsigned short id);
};
} // namespace CombatMathUtilities

// src: PC_PDB_2019 (class CombatPathingSearchArea, vftable ??_7CombatPathingSearchArea@@6B@)
class CombatPathingSearchArea {
public:
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    CombatPathingSearchArea();
    virtual void Unk00();
    virtual void Release();
    volatile long refCount;   // +0x08
    CombatMathUtilities::ShapeCollection shapes; // +0x10
    unsigned char padTail[8];
};

// src: PC_PDB_2019 0x1411ee140
void CombatPathingRequest::AddPreferredSearchArea(CombatMathUtilities::GenericShape const& arShape, unsigned short ausSearchAreaID, bool abAddUnique)
{
    CombatPathingSearchArea* area = spSearchArea;
    if (!area) {
        CombatPathingSearchArea* created = new CombatPathingSearchArea();
        CombatPathingSearchArea* previous = spSearchArea;
        if (previous != created) {
            if (created)
                _InterlockedIncrement(&created->refCount);
            spSearchArea = created;
            if (previous) {
                if (_InterlockedDecrement(&previous->refCount) == 0)
                    previous->Release();
            }
        }
    } else if (abAddUnique) {
        area->shapes.RemoveShapes(ausSearchAreaID);
    }

    CombatPathingSearchArea* current = spSearchArea;
    unsigned int index = current->shapes.Add(arShape);
    current->shapes[index].usID = ausSearchAreaID;
    current->shapes[index].ucFlags |= 0x80;
}
}   // namespace ns_CombatPathingRequest_AddPreferredSearchArea

// @f4 0x1411eef20  game/ai/combat/CombatPathingRequest.cpp:613
namespace ns_CombatPathingRequestMultiGoal_LoadGame {
// Shared declarations of the combat pathing unit.  src: PC_PDB_2019 0x1411eef20 (callee signatures)


class PathingStreamLoadGame : public BSPathingStreamRead
{
public:
    PathingStreamLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual ~PathingStreamLoadGame();

private:
    BGSLoadGameBuffer* m_pLoadGameBuffer;
};


class CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

struct BSPathingLocation
{
    void Read(BSPathingStreamRead& arStream);

    uint32_t m_data[12];
    uint32_t m_field30;
    uint32_t m_field34;
    uint32_t m_field38;
    uint32_t m_field3C;
};

class ElementArray64
{
public:
    bool Resize(uint32_t auiCount);
    BSPathingLocation& operator[](uint32_t auiIndex) { return m_pData[auiIndex]; }

private:
    BSPathingLocation* m_pData;
    uint32_t m_uiSize;
    uint32_t m_uiCapacity;
};

class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

private:
    uint8_t m_unknown008[0x160];
    ElementArray64 m_locations;    // 0x168
    uint8_t m_unknown178[0x20];    // 0x178
    uint32_t m_field198;           // 0x198
};

// src: PC_PDB_2019 0x1411eef20
void CombatPathingRequestMultiGoal::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);

    PathingStreamLoadGame stream(apLoadGameBuffer);

    uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    m_locations.Resize(count);

    for (uint32_t i = 0; i < count; ++i)
    {
        BSPathingLocation& location = m_locations[i];
        location.Read(stream);
        apLoadGameBuffer->LoadDataEndian(&location.m_field30, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&location.m_field38, 4, 4);
    }

    apLoadGameBuffer->LoadDataEndian(&m_field198, 4, 4);
}
}   // namespace ns_CombatPathingRequestMultiGoal_LoadGame

// @f4 0x1411ef140  game/ai/combat/CombatPathingRequest.cpp:645
namespace ns_CombatPathingDebugData_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void* apAllocator);
extern "C" void BSTArrayBase_ctor(void* apBase);

extern long NiRefObject_ms_uiObjects;

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arRHS);
    void* pData;
};

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    long m_uiRefCount;
};

struct DebugArray {
    DebugArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatPathingDebugData : public NiRefObject {
public:
    CombatPathingDebugData(const BSFixedString& arName);
    virtual ~CombatPathingDebugData();

    DebugArray kArray;
    CombatPathingRequest* pUnk28;
    struct Named {
        Named(const BSFixedString& arName) : uiUnk30(0), kName(arName) {}
        uint32_t uiUnk30;
        BSFixedString kName;
    } kNamed;
};

// src: PC_PDB_2019 0x1411ef140
CombatPathingDebugData::CombatPathingDebugData(const BSFixedString& arName) : pUnk28(0), kNamed(arName)
{
}
}   // namespace ns_CombatPathingDebugData_ctor

// @f4 0x1411f0730  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyMultiGoal {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderOpen_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderOpen {
public:
    CombatPathBuilderOpen(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderOpen_ctor(this, actor, data); }
    virtual ~CombatPathBuilderOpen();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x110];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyMultiGoal(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyMultiGoal

// @f4 0x1411f0820  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestMultiGoal {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestMultiGoal(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestMultiGoal

// @f4 0x1411f0920  game/ai/combat/CombatPathBuilder.inl:53
namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestStandard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
struct NiRefObject { virtual ~NiRefObject(); volatile long rc; };
// src: RTTI
class Actor : public NiRefObject {};
template<class T> struct NiPointer {
    T* p;
    NiPointer(T* x) : p(x) { if (p) _InterlockedIncrement(&p->rc); }
    template<class U> NiPointer(NiPointer<U>&& o) : p(o.p) { o.p = 0; }
    ~NiPointer() { T* o = p; if (o && _InterlockedDecrement(&o->rc) == 0) delete o; }
};
void CombatPathBuilderStandard_ctor(void* self, const NiPointer<NiRefObject>& actor, void* data);
// src: RTTI
class __declspec(novtable) CombatPathBuilderStandard {
public:
    CombatPathBuilderStandard(const NiPointer<NiRefObject>& actor, void* data) { CombatPathBuilderStandard_ctor(this, actor, data); }
    virtual ~CombatPathBuilderStandard();
    static void* operator new(unsigned __int64 s) { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.Allocate(s, 0, false); }
    static void operator delete(void* p);
    char pad[0x1c8];
};
// src: RTTI
template<class B, class G, class S> class CombatPathBuilderT : public B {
public:
    CombatPathBuilderT(const NiPointer<NiRefObject>& actor, void* data) : B(actor, data) {}
    virtual ~CombatPathBuilderT();
};
// src: reasoned name (creates a CombatPathBuilderT for an actor)
CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestStandard(Actor* apRequest, void* arspSolution)
{
    return new CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(NiPointer<Actor>(apRequest), arspSolution);
}
}   // namespace ns_CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestStandard

// @f4 0x1411f1020  game/ai/movement/StaticAvoidNodeManager.h:136
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1411f1020
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda { void* pCapture; };

template <class F> struct MapVisitor
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void BSTScatterTableBase_ForEachImpl_lambda_e605f7e8(MapVisitor<Lambda>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& aFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor<F> kVisitor = { &eresult, &aFunctor };
        kAvoidNodes.BSTScatterTableBase_ForEachImpl_lambda_e605f7e8(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda>(Lambda&);

// @f4 0x1411f2280  game/ai/combat/CombatPathingRequest.h:238
namespace ns_CombatPathingRequestMultiGoal_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPathingRequest
{
public:
    BSPathingRequest();
    virtual ~BSPathingRequest();

    char requestState[0x138];
};

struct CombatPathingGoalRange
{
    CombatPathingGoalRange() : fMinGoalDistance(FLT_MAX), fMaxGoalDistance(FLT_MAX) {}

    float fMinGoalDistance;
    float fMaxGoalDistance;
};

class CombatPathingSearchArea;
class CombatPathingRequest : public BSPathingRequest
{
public:
    CombatPathingRequest() : pCombatController(0), uiPathFlags(0), pSearchPolicy(0), pGoalPolicy(0) {}
    virtual ~CombatPathingRequest();

    void* pCombatController;
    unsigned int uiPathFlags;
    CombatPathingGoalRange GoalRange;
    CombatPathingSearchArea* pSearchPolicy;
    BSPathingSolution* pGoalPolicy;
};


class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    CombatPathingRequestMultiGoal();
    virtual ~CombatPathingRequestMultiGoal();

    BSTArray<CombatPathingLocationWeightedGoal> GoalArray;
    BSTArray<BSFastNavmeshTriLocation> GoalLocationArray;
    unsigned int uiChosenGoal;
};

// src: PC_PDB_2019 0x1411f2280
CombatPathingRequestMultiGoal::CombatPathingRequestMultiGoal() : uiChosenGoal(0xFFFFFFFF)
{
}
}   // namespace ns_CombatPathingRequestMultiGoal_ctor

// @f4 0x1411f4300  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingRequestMultiGoal {
// Memory manager and path request type identifiers.

extern const char str_CombatPathingRequestMultiGoal[];      // "CombatPathingRequestMultiGoal"  // src: STRING
extern char MemoryManager_Instance_cbuffer[];            // memory manager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // memory manager init fence
extern unsigned int CombatPathingRequestMultiGoal_GetClassType_uiclassType;      // CombatPathingRequestMultiGoal class type
extern unsigned int CombatPathingRequestMultiGoal_GetClassType_local_static_guard;      // class type init guard

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* pBuffer, unsigned int* puiInitFence);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* puiResult, const char* pszString, unsigned int uiForceCase, unsigned int uiSeed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pBuffer, void* pMemory, bool bAligned);

// Types

// src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x08
};

// src: PDB 1.10.155
class CombatPathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155
class BSPathingSolution
{
public:
    ~BSPathingSolution();

    static void operator delete(void* pMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pMemory, false);
    }

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* pPtr) { pPtr->IncRef(); }

    template <class T> static void Release(T* pPtr)
    {
        if (pPtr != 0 && pPtr->DecRef() == 0)
            delete pPtr;
    }
};

// src: PDB 1.10.155
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    explicit BSTSmartPointer(T* pTarget) : pPtr(pTarget) { Attach(); }

    BSTSmartPointer(const BSTSmartPointer& rOther) : pPtr(rOther.pPtr) { Attach(); }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y>& rOther) : pPtr(rOther.pPtr) { Attach(); }

    ~BSTSmartPointer() { RefManager::Release(pPtr); }

    T* get() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;    // 0x00

private:
    void Attach()
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
};

// The request passed to the builder is held for the duration of the call.
template <> class BSTSmartPointer<CombatPathingRequest>
{
public:
    explicit BSTSmartPointer(CombatPathingRequest* request) : pPtr(request) {}
    CombatPathingRequest* pPtr;
};
class ScopedPathingRequestReference
{
public:
    explicit ScopedPathingRequestReference(CombatPathingRequest* request) : request_(request)
    {
        if (request_) request_->IncRef();
    }
    ~ScopedPathingRequestReference()
    {
        if (request_ && request_->DecRef() == 0) delete request_;
    }
private:
    ScopedPathingRequestReference(const ScopedPathingRequestReference&);
    ScopedPathingRequestReference& operator=(const ScopedPathingRequestReference&);
    CombatPathingRequest* request_;
};

// src: PDB 1.10.155
class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    static unsigned int GetClassType()
    {
        if ((CombatPathingRequestMultiGoal_GetClassType_local_static_guard & 1) == 0)
        {
            unsigned int auiClassType = 0;
            CombatPathingRequestMultiGoal_GetClassType_local_static_guard |= 1u;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&auiClassType, str_CombatPathingRequestMultiGoal, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingRequestMultiGoal_GetClassType_uiclassType = auiClassType;
        }

        return CombatPathingRequestMultiGoal_GetClassType_uiclassType;
    }
};

// src: PDB 1.10.155
class CombatPathingRequestBuilder
{
public:
    bool BuildPath(
        const BSTSmartPointer<CombatPathingRequest>& spRequest,
        const BSTSmartPointer<BSPathingSolution>& spRetSolution) const;
};

// src: PC_PDB_2019 0x1411f4300
template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder
{
public:
    virtual bool BuildPath(
        const BSTSmartPointer<BSPathingRequest>& aspRequest,
        BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

// src: PC_PDB_2019 0x1411f4300
template <>
bool AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool bResult;
    if (aspRequest.get() != 0 && aspRequest->GetType() == CombatPathingRequestMultiGoal::GetClassType())
    {
        CombatPathingRequest* request = static_cast<CombatPathingRequest*>(aspRequest.get());
        ScopedPathingRequestReference castReference(request);
        BSTSmartPointer<CombatPathingRequest> typedRequest(request);
        ScopedPathingRequestReference argumentReference(request);
        bResult = CombatPathingRequestBuilder::BuildPath(typedRequest, aspRetSolution);
    }
    else
    {
        bResult = false;
    }

    return bResult;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingRequestMultiGoal

// @f4 0x1411f4440  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingRequestStandard {
// Memory manager and path request type identifiers.

extern const char str_CombatPathingRequestStandard[];      // "CombatPathingRequestStandard"  // src: STRING
extern char MemoryManager_Instance_cbuffer[];            // memory manager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // memory manager init fence
extern unsigned int CombatPathingRequestStandard_GetClassType_uiclassType;      // CombatPathingRequestStandard class type
extern unsigned int CombatPathingRequestStandard_GetClassType_local_static_guard;      // class type init guard

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* pBuffer, unsigned int* puiInitFence);
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* puiResult, const char* pszString, unsigned int uiForceCase, unsigned int uiSeed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pBuffer, void* pMemory, bool bAligned);

// Types

// src: PDB 1.10.155
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x08
};

// src: PDB 1.10.155
class CombatPathingRequest : public BSPathingRequest
{
};

// src: PDB 1.10.155
class BSPathingSolution
{
public:
    ~BSPathingSolution();

    static void operator delete(void* pMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pMemory, false);
    }

    unsigned int IncRef() const { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() const { return _InterlockedDecrement(&uiRefCount); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Acquire(T* pPtr) { pPtr->IncRef(); }

    template <class T> static void Release(T* pPtr)
    {
        if (pPtr != 0 && pPtr->DecRef() == 0)
            delete pPtr;
    }
};

// src: PDB 1.10.155
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    explicit BSTSmartPointer(T* pTarget) : pPtr(pTarget) { Attach(); }

    BSTSmartPointer(const BSTSmartPointer& rOther) : pPtr(rOther.pPtr) { Attach(); }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y>& rOther) : pPtr(rOther.pPtr) { Attach(); }

    ~BSTSmartPointer() { RefManager::Release(pPtr); }

    T* get() const { return pPtr; }

    T* operator->() const { return pPtr; }

    T* pPtr;    // 0x00

private:
    void Attach()
    {
        if (pPtr)
            RefManager::Acquire(pPtr);
    }
};

// The request passed to the builder is held for the duration of the call.
template <> class BSTSmartPointer<CombatPathingRequest>
{
public:
    explicit BSTSmartPointer(CombatPathingRequest* request) : pPtr(request) {}
    CombatPathingRequest* pPtr;
};
class ScopedPathingRequestReference
{
public:
    explicit ScopedPathingRequestReference(CombatPathingRequest* request) : request_(request)
    {
        if (request_) request_->IncRef();
    }
    ~ScopedPathingRequestReference()
    {
        if (request_ && request_->DecRef() == 0) delete request_;
    }
private:
    ScopedPathingRequestReference(const ScopedPathingRequestReference&);
    ScopedPathingRequestReference& operator=(const ScopedPathingRequestReference&);
    CombatPathingRequest* request_;
};

// src: PDB 1.10.155
class CombatPathingRequestStandard : public CombatPathingRequest
{
public:
    static unsigned int GetClassType()
    {
        if ((CombatPathingRequestStandard_GetClassType_local_static_guard & 1) == 0)
        {
            unsigned int auiClassType = 0;
            CombatPathingRequestStandard_GetClassType_local_static_guard |= 1u;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&auiClassType, str_CombatPathingRequestStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingRequestStandard_GetClassType_uiclassType = auiClassType;
        }

        return CombatPathingRequestStandard_GetClassType_uiclassType;
    }
};

// src: PDB 1.10.155
class CombatPathingRequestBuilder
{
public:
    bool BuildPath(
        const BSTSmartPointer<CombatPathingRequest>& spRequest,
        const BSTSmartPointer<BSPathingSolution>& spRetSolution) const;
};

// src: PC_PDB_2019 0x1411f4440
template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder
{
public:
    virtual bool BuildPath(
        const BSTSmartPointer<BSPathingRequest>& aspRequest,
        BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

// src: PC_PDB_2019 0x1411f4440
template <>
bool AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool bResult;
    if (aspRequest.get() != 0 && aspRequest->GetType() == CombatPathingRequestStandard::GetClassType())
    {
        CombatPathingRequest* request = static_cast<CombatPathingRequest*>(aspRequest.get());
        ScopedPathingRequestReference castReference(request);
        BSTSmartPointer<CombatPathingRequest> typedRequest(request);
        ScopedPathingRequestReference argumentReference(request);
        bResult = CombatPathingRequestBuilder::BuildPath(typedRequest, aspRetSolution);
    }
    else
    {
        bResult = false;
    }

    return bResult;
}

}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_CombatPathingRequestStandard

// @f4 0x1411f47a0  bscore/BSTArray.inl:1313
struct Base_BSPathingLocation_ctor
{
    Base_BSPathingLocation_ctor();
    char data[0x30];
};

// A 64-byte record: the base part and two counters that start at zero.
struct Record : public Base_BSPathingLocation_ctor
{
    Record() : first(0), second(0) {}

    uint32_t first;     // 0x30
    uint32_t pad34;
    uint32_t second;    // 0x38
    uint32_t pad3c;
};

struct RecordStorage
{
    void BSTArray_ConstructDefaultItems_CombatPathingLocationWeightedGoal(uint32_t start, uint32_t count);

    Record* records;
};

// Default-constructs count records in place, starting at index start.
void RecordStorage::BSTArray_ConstructDefaultItems_CombatPathingLocationWeightedGoal(uint32_t start, uint32_t count)
{
    Record* record = records + start;
    for (uint32_t i = 0; i < count; ++i, ++record)
        new (record) Record();
}

// @f4 0x1411f47f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingDebugData_CombatObjectBase_Create {
class BSFixedString {
public:
    BSFixedString(const char*);
    BSFixedString(const BSFixedString&);
    const char* data;
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence, BSFixedString_QEmptyString_local_static_guard;
extern long NiRefObject_ms_uiObjects;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern void atexit_BSFixedString_QEmptyString_empty();
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    void* Allocate(uint64_t, unsigned int, bool);
    static MemoryManager* GetInstance() {
        if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};
inline const BSFixedString& EmptyName() {
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new(&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
class NiRefObject {
public:
    virtual ~NiRefObject();
    unsigned int refCount;
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
class CombatObjectBase : public NiRefObject {};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
struct PathDataArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    PathDataArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
struct PathingRequestPointer {
    void* pointer;
    PathingRequestPointer() : pointer(0) {}
};
struct CombatPathFlags {
    int flags;
    CombatPathFlags() : flags(0) {}
};
class CombatPathingDebugData : public CombatObjectBase {
public:
    PathDataArray PathData;
    PathingRequestPointer spRequest;
    CombatPathFlags Flags;
    BSFixedString Name;
    __forceinline CombatPathingDebugData(const BSFixedString& name) : Name(name) {}
};
template<class Derived, class Base> struct BSTDerivedCreator : IBSTCreator<Base> {
    virtual Base* Create() const;
};
// src: PC_PDB_2019 0x1411f47f0
template<> CombatObjectBase* BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>::Create() const {
    void* storage = MemoryManager::GetInstance()->Allocate(sizeof(CombatPathingDebugData), 0, false);
    return storage ? new(storage) CombatPathingDebugData(EmptyName()) : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingDebugData_CombatObjectBase_Create

// @f4 0x1411f4a70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingSearchArea_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

extern void BSTArrayBase_ctor(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArray {
    unsigned capacityAndLocalFlag;
    union {
        T local[N];
        T* heap;
    } storage;
    BSTArrayBase count;
public:
    BSTSmallArray() : capacityAndLocalFlag(0x80000000u) {
        BSTArrayBase_ctor(&count);
    }
};

namespace CombatMathUtilities {
    struct GenericShape {
        unsigned char shapeData[160];
    };
    struct ShapeCollection {
        BSTSmallArray<GenericShape, 2> ShapeArray;
    };
}

class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection {
public:
    virtual ~CombatPathingSearchArea();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1411f4a70
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatPathingSearchArea_CombatObjectBase_Create
