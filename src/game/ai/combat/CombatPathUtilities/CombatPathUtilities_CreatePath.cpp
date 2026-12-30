#include "f4_common.h"
#include "MagicTarget.h"
#include "NiRefObject.h"
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathRequestMultiGoal.h"

// src: PC_PDB_2019 0x1411f7bd0 (function name, parameter names)
// src: PC_PDB_2019 0x1411f79d0 (the one-location overload's name and parameter names)
// src: PDB 1.10.155 (class, base, member, method, parameter, local and enumerator names, layouts)

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x140011fe0); the game's code inlines it.
inline void* BSTArrayHeapAllocator::QBuffer()
{
    return data;
}

class ScrapHeap;

// src: PDB 1.10.155 (members, QBuffer, with the body of the game's own copy 0x140036310); a private stand-in until
// include/ has it
class BSScrapArrayAllocator
{
public:
    const void* QBuffer() const { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the converting copy constructor and its
// parameter, the destructor, operator[] and Clear with their parameters); the inline members with their bodies as the
// template defines them (operator[] as its own copy 0x141211c70 indexes)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    template <class OtherType, class OtherAllocator>
    BSTArray(const BSTArray<OtherType, OtherAllocator>& aCopy);
    ~BSTArray() { Clear(true); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (members, the copy constructor and assignment and their parameter, member-wise, as the game's own
// copies 0x140007950 and 0x1400079e0 copy them)
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class TESForm;

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PDB 1.10.155 (member, the constructor and its parameter, the conversion to the flag word)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    operator T() { return Flags; }

    T Flags;
};

// src: PDB 1.10.155 (enumerator); a private stand-in until include/ has it
class CombatPathingRequest
{
public:
    enum FLAGS
    {
        RESTRICT_TO_LOADED_AREA = 0x800000
    };
};

// src: PDB 1.10.155 (the empty base of the path destinations)
class CombatPathDestination
{
};

// src: PDB 1.10.155 (base, members, the constructor and its parameters, with the body of the game's own copy
// 0x140860d50); a private stand-in until include/ has it
class CombatPathDestinationLocation : public CombatPathDestination
{
public:
    CombatPathDestinationLocation(const BGSWorldLocation& arWorldLoc, float afRadius)
        : Destination(arWorldLoc), fRadius(afRadius) {}

    BGSWorldLocation Destination;
    float fRadius;
};

// src: PDB 1.10.155 (base, member, the constructor and its parameter, with the body of the game's own copy
// 0x14120de10); a private stand-in until include/ has it
class CombatPathDestinationLocations : public CombatPathDestination
{
public:
    CombatPathDestinationLocations(const BSScrapArray<BSTTuple<BGSWorldLocation, float> >& arDestinationArray)
        : DestinationArray(arDestinationArray) {}

    BSTArray<BSTTuple<BGSWorldLocation, float>, BSTArrayHeapAllocator> DestinationArray;
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};



// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
private:
    uint8_t unknown030[0xE0];
};


// src: PDB 1.10.155 (enumerators)
enum FLY_STATE
{
    FLY_STATE_NONE = 0,
    FLY_STATE_PERCHING = 5
};

// src: PDB 1.10.155 (the virtual destructor in slot 0)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base)
struct IMovementState : public IMovementInterface
{
};

// src: PDB 1.10.155 (base, the bit fields of the first state word, GetFlying); a private stand-in until include/ has
// it
class ActorState : public IMovementState
{
public:
    // An actor flies in every fly state except none and perching.
    bool GetFlying() const { return nFlyState != FLY_STATE_NONE && nFlyState != FLY_STATE_PERCHING; }

private:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    uint8_t unknown00C[0x4];
};

// src: PDB 1.10.155 (bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

class CombatPath;
class CombatPathRequestStandard;

// src: PDB 1.10.155 (the two CreatePath overloads and their parameters); CreateCombatPath from the shared symbol map;
// a private stand-in until include/ has it
class CombatPathUtilities
{
public:
    static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arDestination, float afRadius,
                                  CombatFlagsT<__int64> aParameters);
    static CombatPath* CreatePath(Actor* apActor,
                                  const BSScrapArray<BSTTuple<BGSWorldLocation, float> >& arLocationArray,
                                  CombatFlagsT<__int64> aParameters);

protected:
    template <class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const DestinationType& arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

// A path to one location: a flight request for a flying actor, a standard request otherwise.
CombatPath* CombatPathUtilities::CreatePath(Actor* apActor, const BGSWorldLocation& arDestination, float afRadius,
                                            CombatFlagsT<__int64> aParameters)
{
    CombatPathDestinationLocation location(arDestination, afRadius);
    if (apActor->GetFlying())
        return CreateCombatPath<CombatPathRequestFlight, CombatPathDestinationLocation>(apActor, location, aParameters);
    return CreateCombatPath<CombatPathRequestStandard, CombatPathDestinationLocation>(apActor, location, aParameters);
}

// A path to the best of several locations. A single location takes the one-location path, kept to the loaded area.
CombatPath* CombatPathUtilities::CreatePath(Actor* apActor,
                                            const BSScrapArray<BSTTuple<BGSWorldLocation, float> >& arLocationArray,
                                            CombatFlagsT<__int64> aParameters)
{
    if (arLocationArray.size == 1)
    {
        return CreatePath(apActor, arLocationArray[0].First, arLocationArray[0].Second,
                          aParameters | CombatPathingRequest::RESTRICT_TO_LOADED_AREA);
    }
    return CreateCombatPath<CombatPathRequestMultiGoal, CombatPathDestinationLocations>(
        apActor, CombatPathDestinationLocations(arLocationArray), aParameters);
}
