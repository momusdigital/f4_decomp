// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/IDebugText.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "shared/Handler.h"
#include "types/BSPathingAvoidNode.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingSolution.h"

// @f4 0x1407a10c0  shared/pathfinding/builders/PathBuilderFlight.cpp:1590
namespace ns_PathBuilderFlight_ValidateFlightPathLocation {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Acquire(T* p) { _InterlockedIncrement(&p->uiRefCount); }
    template <class T> static void Release(T* p) { if (_InterlockedDecrement(&p->uiRefCount) == 0) delete p; }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pObject(rhs.pObject) { if (pObject) RefCountPolicy::Acquire(pObject); }
    ~BSTSmartPointer() { T* p = pObject; if (p) RefCountPolicy::Release(p); }
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSPathingSpace {
public:
    virtual void GetType();
    virtual void IsEqual();
    virtual bool GetHeight(const NiPoint3& arLocation, float afRadius, float* apHeight) const;
    virtual ~BSPathingSpace();
    volatile long uiRefCount;   // 08
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetHeightQuery(BSTSmartPointer<BSPathingSpace>& arspQuery) const;
    volatile long uiRefCount;   // 08
};

class BSPathingLocation {
public:
    const BSTSmartPointer<BSPathingCell>& GetCell() const;
};

class PathingRequest {
public:
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation Start;    // 10
};

class PathingRequestFly : public PathingRequest {
};

extern float real_ff7fffff;

namespace PathBuilderFlight {
bool ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius);
}

// src: PC_PDB_2019 0x1407a10c0
bool PathBuilderFlight::ValidateFlightPathLocation(const PathingRequestFly& arRequest, NiPoint3& arLocation, float afRadius) {
    float fnewHeight = real_ff7fffff;
    {
        BSTSmartPointer<BSPathingCell> spCell(arRequest.Start.GetCell());
        BSTSmartPointer<BSPathingSpace> spQuery;
        spCell->GetHeightQuery(spQuery);
        spQuery->GetHeight(arLocation, afRadius, &fnewHeight);
    }
    fnewHeight += afRadius;
    if (fnewHeight > arLocation.z) {
        arLocation.z = fnewHeight;
        return true;
    }
    return false;
}
}   // namespace ns_PathBuilderFlight_ValidateFlightPathLocation

// @f4 0x1407a1c40  shared/pathfinding/builders/PathBuilderFlight.cpp:251
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PathBuilderFlight_lambda_1db7676f_operator_call {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1407a1c40 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names are ours; bytes no member names are
// gaps named by their offset)

class BSPathingRequest;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefCountPolicy> class BSTSmartPointer;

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

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }
protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }
    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }
    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters, the nested ObjectType); GetSmartPointer as
// the engine's header defines it, with the body of the game's own copy of this instance (0x140023740): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base NiPointer over the interface's object type, the constructor from a handle and its parameter)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PC_PDB_2019 0x140d86620 (GetLength); src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    float GetLength() const;

    // Actor::GetCurrentPathingRequest (src: PDB 1.10.155): the shared map has no name at this address.
    bool GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetPathingRequest) const;
    // Actor::GetWidth (src: PDB 1.10.155): the shared map has no name at this address.
    float GetWidth() const;

    uint8_t unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (members pPtr, the constructors, the destructor, GetPtr, the dereference and operator!)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    bool operator!() const { return pPtr == 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (base, virtual slots 0 to 7, the statics fDefaultActorRadiusC and fDefaultActorHeightC; the
// size, 0x140)
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void CheckValid() const;
    virtual void PrintDebugText(IDebugText* apDebugText) const;
    virtual bool UpdateRequest();

    static const float fDefaultActorRadiusC;
    static const float fDefaultActorHeightC;

    uint8_t unknown00c[0x134];
};

// src: PDB 1.10.155 (base; the size, 0x180; the members at their offsets)
class PathingRequestFlyLand : public BSPathingRequest
{
public:
    virtual ~PathingRequestFlyLand();
    virtual unsigned int GetType() const;
    virtual void CopyTo(BSPathingRequest* apDest) const;
    virtual void Write(BSPathingStreamWrite& arStream) const;
    virtual void Read(BSPathingStreamRead& arStream);

    // PathingRequestFlyLand::GetClassType (src: PDB 1.10.155): the shared map has no name at this address.
    static unsigned int GetClassType();

    uint8_t unknown140[0x20];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLandingRef;  // 160
    NiPoint3 GroundLocation;                                                     // 164
    uint8_t unknown170[0x10];
};

// src: PDB 1.10.155 (class template BSTArray: base allocator and base, the member template Add with its parameters,
// declared only)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    template <class T0, class U1, class U2>
    unsigned int Add(T0 aP0, U1 aP1, U2 aP2);
};

// src: PDB 1.10.155 (base, member m_uiRefCount; the size, 0x20)
template <class T, class TAllocator>
class BSTArrayRefCounted : public BSTArray<T, TAllocator>
{
public:
    unsigned int m_uiRefCount;
};

// src: PDB 1.10.155 (base)
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
};

namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Scaleform::Alg::Max: its parameters)
        template <class T>
        inline const T Max(T a, T b)
        {
            return a > b ? a : b;
        }
    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// The function is PathBuilderFlight::AddAvoidNodesForLandingActors.
// src: PDB 1.10.155 (the lambda type and its captures in their order, and its call operator)
class lambda_1db7676fbd2852e8a0e9941fb0a58241
{
public:
    BSContainer::ForEachResult operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* aActor) const;

    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& arspRef;
    BSPathingAvoidNodeArray& arAvoidNodeA;
};

// src: PDB 1.10.155 0x1407a1c40 (the lambda's call operator)
BSContainer::ForEachResult lambda_1db7676fbd2852e8a0e9941fb0a58241::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* aActor) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spactor(*aActor);
    if (!spactor)
        return BSContainer::Continue;

    if (spactor.getPtr() == arspRef.getPtr())
        return BSContainer::Continue;

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spcurRequest;
    spactor->GetCurrentPathingRequest(spcurRequest);
    if (!spcurRequest)
        return BSContainer::Continue;

    if (spcurRequest->GetType() == PathingRequestFlyLand::GetClassType())
    {
        PathingRequestFlyLand* pFlyLand = static_cast<PathingRequestFlyLand*>(spcurRequest.GetPtr());
        if (pFlyLand)
        {
            arAvoidNodeA.Add(pFlyLand->GroundLocation, Scaleform::Alg::Max(spactor->GetWidth(), spactor->GetLength()) * 0.5f, 1.0f);
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_PathBuilderFlight_lambda_1db7676f_operator_call
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1407a1d90  shared/pathfinding/builders/PathBuilderFlight.cpp:281
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PathBuilderFlight_FindNavMeshLandingLocation {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b) { NiPoint3 r; r.z = a.z - b.z; r.y = a.y - b.y; r.x = a.x - b.x; return r; }


class BSPathingGoal
{
public:
	float fTargetAngle;                // 00
	char pad04[0x8];
	float fTargetAngleTolerance;       // 0C
	BSPathingLocation Location;        // 10
};

class PathingRequestFlyLand
{
public:
	char pad000[0x48];
	BSPathingGoal Goal;                // 048
	char pad088[0xEC];
	float fSearchRadius;               // 174
	float fSphereRadius;               // 178
	unsigned short usMaxSearchAttempts;   // 17C
	bool bSetGoalAngle;                // 17E
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
	T* operator->() const { return pPtr; }

	T* pPtr;   // 00
};


template <class Interface>
class BSPointerHandleSmartPointer
{
public:
	void* pPtr;   // 00
};

// A handle to a reference.
template <class T>
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

	unsigned int uiHandle;   // 00
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	~BSTArray() { Clear(); }

	void Clear()
	{
		if (data)
		{
			Deallocate();
			size = 0;
		}
	}
	T* begin()
	{
		if (!size)
			return 0;
		return static_cast<T*>(data);
	}
	T* end()
	{
		if (!size)
			return 0;
		return static_cast<T*>(data) + size;
	}
};

// The navmesh nodes a search keeps away from, shared by reference count.
class BSPathingAvoidNodeArray : public BSTArray<BSPathingAvoidNode>
{
public:
	BSPathingAvoidNodeArray() : uiRefCount(0) {}
	~BSPathingAvoidNodeArray() { Clear(); }

	unsigned int uiRefCount;   // 18
};

class NavMeshSearchFitSphere
{
public:
	NavMeshSearchFitSphere();
	virtual ~NavMeshSearchFitSphere();

	bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afSearchRadius, float afSphereRadius,
	                                  BSPathingLocation& arResult, BSPathingAvoidNodeArray* apAvoidNodes, unsigned char aucCheckHeight,
	                                  bool abIgnoreDoors);

	char pad008[0x1A8];
};

class ProcessLists
{
public:
	char pad00[0x40];
	BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;   // 40
};

namespace MovementUtils
{
	float ComputeHeadingFromVector(const NiPoint3& arVector);
}

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefPointer;

// The captures of the lambda that adds each high actor near the landing to the nodes to avoid.
struct AvoidActorClosure
{
	const RefPointer* pRef;
	BSPathingAvoidNodeArray* pAvoidNodes;
};

// That lambda's body, which the game compiled as its own function.
int PathBuilderFlight_lambda_1db7676f_operator_call(const AvoidActorClosure* apClosure, BSPointerHandle<Actor> aHandle);

// Q14: the process lists, a global without a name in the symbol map
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class PathBuilderFlight
{
public:
	static bool FindNavMeshLandingLocation(const BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>& arspRequest,
	                                       const RefPointer& arspRef, float aActorRadius, BSPathingLocation& arLandingLoc);
};

// src: PC_PDB_2019 0x1407a1d90
// Searches the navmesh for room to land, shrinking the sphere on each attempt and keeping clear of the high actors;
// when it finds a spot and the request asks for it, turns the goal to face from the landing spot to the goal.
bool PathBuilderFlight::FindNavMeshLandingLocation(
	const BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount>& arspRequest, const RefPointer& arspRef,
	float aActorRadius, BSPathingLocation& arLandingLoc)
{
	bool bFound = false;
	BSPathingAvoidNodeArray avoidNodeA;
	const float fSphereRadius = arspRequest->fSphereRadius;

	{
		AvoidActorClosure kAvoid = {&arspRef, &avoidNodeA};
		BSTArray<BSPointerHandle<Actor> >& rActors = BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActorHandleArray;
		for (BSPointerHandle<Actor>* pIter = rActors.begin(), *pEnd = rActors.end(); pIter != pEnd; ++pIter)
			if (PathBuilderFlight_lambda_1db7676f_operator_call(&kAvoid, *pIter) != 1)
				break;
	}

	for (unsigned short i = 0; i < arspRequest->usMaxSearchAttempts; ++i)
	{
		if (bFound)
			break;
		const unsigned short usAttempts = arspRequest->usMaxSearchAttempts;
		NavMeshSearchFitSphere searchFitSphere;
		bFound = searchFitSphere.FindClosestLocationForSphere(
			arspRequest->Goal.Location, arspRequest->fSearchRadius,
			(1.0f - (float)i / (float)(usAttempts - 1)) * fSphereRadius, arLandingLoc, &avoidNodeA,
			true, false);
	}

	if (bFound)
	{
		PathingRequestFlyLand* pRequest = arspRequest.pPtr;
		if (pRequest->bSetGoalAngle)
		{
			NiPoint3 kDir;
			kDir = pRequest->Goal.Location.Location - arLandingLoc.Location;
			float fHeading = MovementUtils::ComputeHeadingFromVector(kDir);
			pRequest->Goal.Location.uiClientData &= ~8;
			pRequest->Goal.Location.uiClientData |= 4;
			pRequest->Goal.fTargetAngle = fHeading;
			pRequest->Goal.fTargetAngleTolerance = 0.0f;
		}
	}
	return bFound;
}
}   // namespace ns_PathBuilderFlight_FindNavMeshLandingLocation
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1407a38e0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFly {
struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetTypeId();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestFly_GetClassType();
bool PathBuilderFlight_BuildFlightPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFly(Handler* handler, const CountedRef& request, SharedBlockRef aspRetSolution)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFly_GetClassType()) {
        BSPathingRequest* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        handled = PathBuilderFlight_BuildFlightPath(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFly

// @f4 0x1407a39b0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyAction {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetTypeId();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestFlyAction_GetClassType();
bool PathBuilderFlight_BuildFlightActionPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyAction(Handler* handler, const CountedRef& request, SharedBlockRef aspRetSolution)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyAction_GetClassType()) {
        BSPathingRequest* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        handled = PathBuilderFlight_BuildFlightActionPath(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyAction

// @f4 0x1407a3a80  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyHover {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetTypeId();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestFlyHover_GetClassType();
bool PathBuilderFlight_BuildFlightHoverPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyHover(Handler* handler, const CountedRef& request, SharedBlockRef aspRetSolution)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyHover_GetClassType()) {
        BSPathingRequest* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        handled = PathBuilderFlight_BuildFlightHoverPath(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyHover

// @f4 0x1407a3b50  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyLand {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetTypeId();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestFlyLand_GetClassType();
bool PathBuilderFlight_BuildFlightLandPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyLand(Handler* handler, const CountedRef& request, SharedBlockRef aspRetSolution)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyLand_GetClassType()) {
        BSPathingRequest* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        handled = PathBuilderFlight_BuildFlightLandPath(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyLand

// @f4 0x1407a3c20  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyOrbit {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetTypeId();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestFlyOrbit_GetClassType();
bool PathBuilderFlight_BuildFlightOrbitPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyOrbit(Handler* handler, const CountedRef& request, SharedBlockRef aspRetSolution)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyOrbit_GetClassType()) {
        BSPathingRequest* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        handled = PathBuilderFlight_BuildFlightOrbitPath(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyOrbit

// @f4 0x1407a3cf0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyTakeOff {

struct HeapManager {
    uint32_t field_00;
};

extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* heap, int32_t* state);
void MemoryManager_Deallocate(HeapManager* heap, void* memory, bool flag);
void BSPathingSolution_dtor(void* block);


struct SharedBlockRef {
    BSPathingSolution* block;

    SharedBlockRef(const SharedBlockRef& other)
    {
        block = other.block;
        if (block != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
    }

    ~SharedBlockRef()
    {
        BSPathingSolution* held = block;
        if (held != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            BSPathingSolution_dtor(held);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
        }
    }
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    virtual uint32_t GetTypeId();
    int32_t uiRefCount;
};

struct CountedRef {
    BSPathingRequest* object;
};


uint32_t PathingRequestFlyTakeOff_GetClassType();
bool PathBuilderFlight_BuildFlightTakeOffPath(CountedRef* target, SharedBlockRef* source);

// Runs a handler on the request object when its type matches the expected one.
bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyTakeOff(Handler* handler, const CountedRef& request, SharedBlockRef aspRetSolution)
{
    bool handled;
    if (request.object != 0 && request.object->GetTypeId() == PathingRequestFlyTakeOff_GetClassType()) {
        BSPathingRequest* object = request.object;
        CountedRef copy = { object };
        if (object != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        handled = PathBuilderFlight_BuildFlightTakeOffPath(&copy, &aspRetSolution);
        if (object != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0)
            delete object;
    } else {
        handled = false;
    }
    return handled;
}


}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestFlyTakeOff

// @f4 0x142bbe7a0
// src: PC_PDB_2019 0x142a66be0: fFlightLandingSearchRadiusBaseDefault. One definition, two functions: its dynamic initializer 0x142a66be0 and its atexit
// destructor 0x142bbe7a0.
SettingT<INISettingCollection> fFlightLandingSearchRadiusBaseDefault("fFlightLandingSearchRadiusBaseDefault:Pathfinding", 550.0f);
