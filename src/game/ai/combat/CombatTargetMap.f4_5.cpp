// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "BSPointerHandle.h"
#include <cmath>
#include <new>
#include "shared/CombatTargetLocationAngle.h"
#include "shared/BGSSaveGameBuffer.h"
#include "Actor.h"
#include "types/CombatObjectBase.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x141094f60  game/ai/combat/CombatTargetMap.cpp:783
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatTargetReservation_ReserveArc {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 DEG_360
extern const float DEG_360_CombatTargetMap;

template<class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager,
                                          BGSSaveGameBuffer, BGSLoadGameBuffer> {};


// src: PC_PDB_2019 class layout
class CombatTargetLocation : public CombatObject
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hOwner;
    unsigned int uiTargetID;
    CombatTargetLocationAngle Angle;
};

// src: PC_PDB_2019 class name
struct CombatTargetArc
{
    CombatTargetLocationAngle Angle;        // guessed name
    CombatTargetLocation* pTargetLocation;  // guessed name; null for a free arc
};

// src: PC_PDB_2019 BSTArray layout and the Insert implementation for unsigned int
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->QBuffer())[index];
    }

    bool Insert(unsigned int index, const T& item)
    {
        if (!this->InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                       this->QBuffer(), this->QAllocSize(), index, sizeof(T)))
            return false;
        new (&(*this)[index]) T(item);
        return true;
    }
};

// src: PC_PDB_2019 class layout
class CombatTargetReservation
{
protected:
    void ReserveArc(CombatTargetLocation* apTargetLocation, unsigned int auiArc);

private:
    unsigned int uiTargetID;
    BSTArray<CombatTargetArc, BSTArrayHeapAllocator> ArcArray;
};

// src: PC_PDB_2019 0x141094f60
void CombatTargetReservation::ReserveArc(CombatTargetLocation* apTargetLocation, unsigned int auiArc)
{
    float fullTurn = DEG_360_CombatTargetMap;
    CombatTargetArc& arc = ArcArray[auiArc];
    const float minimumGap = 0.01f;
    const float oldStart = arc.Angle.fStart;
    const float oldEnd = arc.Angle.fEnd;
    const CombatTargetArc reservation = {apTargetLocation->Angle, apTargetLocation};
    arc = reservation;

    const float reservedStart = arc.Angle.fStart;
    const float reservedEnd = arc.Angle.fEnd;
    float leadingWidth = std::fmod(reservedStart - oldStart, fullTurn);
    if (!(leadingWidth >= 0.0f))
        leadingWidth += fullTurn;
    float trailingWidth = std::fmod(oldEnd - reservedEnd, fullTurn);
    if (!(trailingWidth >= 0.0f))
        trailingWidth += fullTurn;

    // With a single reservation, the rest of the circle is one gap.
    if (ArcArray.size == 1)
    {
        leadingWidth = fullTurn - apTargetLocation->Angle.fWidth;
    }
    else if (trailingWidth > minimumGap)
    {
        const float halfWidth = trailingWidth * 0.5f;
        float center = std::fmod(reservedEnd + halfWidth, fullTurn);
        if (!(center >= 0.0f))
            center += fullTurn;
        CombatTargetArc trailingArc;
        trailingArc.Angle.fAngle = center;
        trailingArc.Angle.fWidth = trailingWidth;
        float start = std::fmod(center - trailingWidth * 0.5f, fullTurn);
        if (!(start >= 0.0f))
            start += fullTurn;
        trailingArc.Angle.fStart = start;
        float end = std::fmod(trailingWidth * 0.5f + center, fullTurn);
        if (!(end >= 0.0f))
            end += fullTurn;
        trailingArc.Angle.fEnd = end;
        trailingArc.pTargetLocation = nullptr;
        ArcArray.Insert(auiArc + 1, trailingArc);
        fullTurn = DEG_360_CombatTargetMap;
    }

    if (leadingWidth > minimumGap)
    {
        const float halfWidth = leadingWidth * 0.5f;
        float center = std::fmod(reservedStart - halfWidth, fullTurn);
        if (!(center >= 0.0f))
            center += fullTurn;
        CombatTargetArc leadingArc;
        leadingArc.Angle.fAngle = center;
        leadingArc.Angle.fWidth = leadingWidth;
        float start = std::fmod(center - leadingWidth * 0.5f, fullTurn);
        if (!(start >= 0.0f))
            start += fullTurn;
        leadingArc.Angle.fStart = start;
        float end = std::fmod(leadingWidth * 0.5f + center, fullTurn);
        if (!(end >= 0.0f))
            end += fullTurn;
        leadingArc.Angle.fEnd = end;
        leadingArc.pTargetLocation = nullptr;
        ArcArray.Insert(auiArc, leadingArc);
    }
}
}   // namespace ns_CombatTargetReservation_ReserveArc
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
