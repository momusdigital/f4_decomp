#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "ActorValueOwner.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "TESForm.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <math.h>
#include <type_traits>
#include "types/NiCamera.h"
#include "types/bhkWorld.h"
#include "shared/NiQuaternion.h"

class ActorValueInfo;

// Q14: stand-in body for the engine's inline NiTransform::operator*(const NiPoint3&) (kept copy 0x14000a540): the
// rotated point scaled and translated with SSE
struct __declspec(align(16)) AlignedPoint : public NiPoint3
{
    float pad;
};
inline AlignedPoint TransformPoint(const NiTransform& kTransform, const NiPoint3& kPoint)
{
    const NiMatrix3& kRotate = kTransform.m_Rotate;
    const NiPoint3& kTranslate = kTransform.m_Translate;
    __m128 vTranslate;
    vTranslate.m128_f32[0] = kTranslate.x;
    vTranslate.m128_f32[1] = kTranslate.y;
    vTranslate.m128_f32[2] = kTranslate.z;
    __m128 vRotated;
    vRotated.m128_f32[0] = kRotate.m_pEntry[0].m_pt[0] * kPoint.x + kRotate.m_pEntry[1].m_pt[0] * kPoint.y + kRotate.m_pEntry[2].m_pt[0] * kPoint.z;
    __m128 vT = _mm_load_ps(vTranslate.m128_f32);
    vRotated.m128_f32[1] = kRotate.m_pEntry[0].m_pt[1] * kPoint.x + kRotate.m_pEntry[1].m_pt[1] * kPoint.y + kRotate.m_pEntry[2].m_pt[1] * kPoint.z;
    vRotated.m128_f32[2] = kRotate.m_pEntry[0].m_pt[2] * kPoint.x + kRotate.m_pEntry[1].m_pt[2] * kPoint.y + kRotate.m_pEntry[2].m_pt[2] * kPoint.z;
    __m128 vS = _mm_mul_ps(_mm_set_ps1(kTransform.m_fScale), _mm_load_ps(vRotated.m128_f32));
    NiPoint4 kScaled;
    _mm_store_ps(kScaled.m_pt, vS);
    NiPoint4 kResult;
    _mm_store_ps(kResult.m_pt, _mm_add_ps(vT, vS));
    AlignedPoint kRet;
    _mm_store_ps(&kRet.x, _mm_load_ps(kResult.m_pt));
    return kRet;
}

// Q14: stand-in body for the engine's inline NiMatrix3::operator*(const NiMatrix3&) (kept copy 0x14013e380)
inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    NiMatrix3 kResult;
    const __m128 kMat0 = _mm_load_ps(mat.m_pEntry[0].m_pt);
    const __m128 kMat1 = _mm_load_ps(mat.m_pEntry[1].m_pt);
    const __m128 kRow0 = _mm_load_ps(m_pEntry[0].m_pt);
    const __m128 kRow1 = _mm_load_ps(m_pEntry[1].m_pt);
    const __m128 kRow2 = _mm_load_ps(m_pEntry[2].m_pt);
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_mul_ps(_mm_shuffle_ps(kMat0, kMat0, 0x00), kRow0));
    __m128 s1 = _mm_shuffle_ps(kMat0, kMat0, 0x55);
    __m128 s2 = _mm_shuffle_ps(kMat0, kMat0, 0xaa);
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(_mm_load_ps(kResult.m_pEntry[0].m_pt), _mm_mul_ps(s1, kRow1)), _mm_mul_ps(s2, kRow2)));
    _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0x00), kRow0), _mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0x55), kRow1)), _mm_mul_ps(_mm_shuffle_ps(kMat1, kMat1, 0xaa), kRow2)));
    const __m128 kMat2 = _mm_load_ps(mat.m_pEntry[2].m_pt);
    _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0x00), kRow0), _mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0x55), kRow1)), _mm_mul_ps(_mm_shuffle_ps(kMat2, kMat2, 0xaa), kRow2)));
    return kResult;
}

// Q14: the engine's member-wise NiMatrix3 copy (each row copied as four floats); the shared header declares no
// assignment operator
inline void SetMatrix(NiMatrix3& kDest, const NiMatrix3& kSrc)
{
    for (int i = 0; i < 3; i++)
    {
        kDest.m_pEntry[i].m_pt[0] = kSrc.m_pEntry[i].m_pt[0];
        kDest.m_pEntry[i].m_pt[1] = kSrc.m_pEntry[i].m_pt[1];
        kDest.m_pEntry[i].m_pt[2] = kSrc.m_pEntry[i].m_pt[2];
        kDest.m_pEntry[i].m_pt[3] = kSrc.m_pEntry[i].m_pt[3];
    }
}


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
                delete pObject;
        }
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& rhs);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSConnectPoint
{
    class Parent : public BSIntrusiveRefCounted
    {
    public:
        static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

        BSFixedString kParentName;   // 0x8
        BSFixedString kName;         // 0x10
        NiQuaternion kRotation;      // 0x18
        NiPoint3 kPoint;             // 0x28
    };
}

typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> ParentPointer;

typedef BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR
{
public:
    ObjectRefHandle GetHandle();

    uint64_t unk00;   // 0x0
    uint64_t SourceFiles_pArray;   // 0x8
    uint64_t unk10;   // 0x10
    uint64_t unk18;   // 0x18
    uint64_t unk20;   // 0x20
    uint64_t unk28;   // 0x28
    uint64_t unk30;   // 0x30
    uint64_t unk38;   // 0x38
    uint64_t unk40;   // 0x40
    uint64_t unk48;   // 0x48
    uint64_t unk50;   // 0x50
    ActorValueOwner kActorValueOwner;   // 0x58
};

namespace Workshop
{
    struct MatchingConnectPoint
    {
        MatchingConnectPoint();

        unsigned int uiRefHandle;     // 0x0
        ParentPointer spParent;       // 0x8
        ParentPointer spChild;        // 0x10
        NiMatrix3 kRotation;          // 0x20
        NiPoint3 kPoint;              // 0x50
        float fUnk5c;                 // 0x5c
        float fDistance;              // 0x60
        float fAngle;                 // 0x64
    };
}

namespace
{
    bool ConnectPointNamesMatch(const BSFixedString* apParent, const BSFixedString* apChild);

    struct SnappedReferencePointStatus
    {
        int eStatus;
        ParentPointer spPoint;
    };

    TESObjectREFR* GetSnappedReference(const TESObjectREFR& arRef, const NiPoint3& arPoint, const bhkWorld& arWorld,
        SnappedReferencePointStatus& arStatus, float afRadius);
}

bool PointInFrustum(NiPoint3 kPoint, NiCamera* pCamera, float fRadius);
NiCamera* Main_WorldRootCamera();

extern const float Workshop_fPointInFrustumRadius_uValue_str;
extern const float real_40800000;
extern const float DEG_180_Workshop;
extern TESForm* WorkshopIgnoreNonRefOccupiedSnapPoint_pForm;

struct SnapSearch
{
    std::aligned_storage<0x400, 16>::type unk000;
    const NiTransform* pInverseTransform;          // 0x400
    NiPoint3 kSearchPoint;                         // 0x408
    const bhkWorld* pWorld;                        // 0x418
    BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator> kMatches;   // 0x420
    Workshop::MatchingConnectPoint kBestMatch;     // 0x440
    std::aligned_storage<0xb0, 16>::type unk4b0;
    ParentPointer spParentPoint;                   // 0x560
    uint64_t unk568;                               // 0x568
    uint64_t unk570;                               // 0x570
    float fSnapRadius;                             // 0x578
    float fZAngle;                                 // 0x57c
};

// Q14: stand-in for the array's iterator class (a pointer wrapper)
class MatchIteratorBase
{
public:
    ~MatchIteratorBase() {}
};

struct MatchIterator : public MatchIteratorBase
{
    MatchIterator() : pItem(0) {}
    explicit MatchIterator(Workshop::MatchingConnectPoint** apItem) : pItem(apItem) {}
    Workshop::MatchingConnectPoint*& operator*() const { return *pItem; }
    MatchIterator& operator++() { ++pItem; return *this; }
    bool operator==(const MatchIterator& arOther) const { return pItem == arOther.pItem; }
    bool operator!=(const MatchIterator& arOther) const { return pItem != arOther.pItem; }

    Workshop::MatchingConnectPoint** pItem;
};

// Q14: stand-in for the search predicate
struct SameChildName
{
    explicit SameChildName(BSStringPool::Entry* apName) : pName(apName) {}
    bool operator()(const Workshop::MatchingConnectPoint* apMatch) const { return pName == apMatch->spChild->kName.pData; }

    BSStringPool::Entry* pName;
};

typedef BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator> MatchArray;

// Q14: the engine's inline BSTArray::push_back (the shared array template declares no members)
inline void PushBack(MatchArray& arArray, Workshop::MatchingConnectPoint* const& apItem)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray);
    unsigned int uiIndex = arArray.AddUninitialized(kFunctor, arArray.capacity, sizeof(Workshop::MatchingConnectPoint*));
    if (uiIndex != 0xFFFFFFFF)
    {
        Workshop::MatchingConnectPoint** ppSlot = static_cast<Workshop::MatchingConnectPoint**>(arArray.data) + uiIndex;
        if (ppSlot)
            *ppSlot = apItem;
    }
}

enum ForEachResult { kStop, kContinue };

struct ChildSnapPointVisitor
{
    ForEachResult operator()(const ParentPointer& arChildSnapPoint) const;

    const NiTransform& rItemTransform;
    SnapSearch& rSearch;
    unsigned int& ruiNameMatches;
    TESObjectREFR*& rpRef;
    unsigned int& ruiFailures;
};

// src: PC_PDB_2019 0x1402142b0
ForEachResult ChildSnapPointVisitor::operator()(const ParentPointer& arChildSnapPoint) const
{
    bool status = false;
    NiPoint3 childPointWS = TransformPoint(rItemTransform, arChildSnapPoint->kPoint);
    float fDX = childPointWS.x - rSearch.kSearchPoint.x;
    float fDY = childPointWS.y - rSearch.kSearchPoint.y;
    float fDZ = childPointWS.z - rSearch.kSearchPoint.z;
    if (ConnectPointNamesMatch(&rSearch.spParentPoint->kName, &arChildSnapPoint->kName))
    {

    ++ruiNameMatches;
    if (PointInFrustum(childPointWS, Main_WorldRootCamera(), Workshop_fPointInFrustumRadius_uValue_str))
    {
        float fDistSqr = fDY * fDY + fDX * fDX + fDZ * fDZ;
        NiPoint3 hitPointRotLS = TransformPoint(*rSearch.pInverseTransform, rSearch.spParentPoint->kPoint);
        float fHX = childPointWS.x - hitPointRotLS.x;
        float fHY = childPointWS.y - hitPointRotLS.y;
        float fHZ = childPointWS.z - hitPointRotLS.z;
        float fHitDistSqr = fHY * fHY + fHX * fHX + fHZ * fHZ;
        if (fDistSqr <= rSearch.fSnapRadius * 2.0f)
        {
            SnappedReferencePointStatus kStatus;
            kStatus.eStatus = 4;
            kStatus.spPoint.pPtr = 0;
            TESObjectREFR* pSnapped = GetSnappedReference(*rpRef, childPointWS, *rSearch.pWorld, kStatus, real_40800000);
            bool bNotSnapped = kStatus.eStatus != 3;
            ActorValueInfo* pInfo = 0;
            if ((rpRef && WorkshopIgnoreNonRefOccupiedSnapPoint_pForm && WorkshopIgnoreNonRefOccupiedSnapPoint_pForm->cFormType == 0x62 && (pInfo = reinterpret_cast<ActorValueInfo*>(WorkshopIgnoreNonRefOccupiedSnapPoint_pForm)) != 0
                    && rpRef->kActorValueOwner.GetActorValue(*pInfo) != 0.0f)
                || (!pSnapped && bNotSnapped))
            {
                NiTransform itemTransfWS;
                itemTransfWS.m_Translate = childPointWS;
                itemTransfWS.m_fScale = 1.0f;
                NiMatrix3 kChildRot;
                arChildSnapPoint->kRotation.ToRotation(kChildRot);
                itemTransfWS.m_Rotate = rItemTransform.m_Rotate * kChildRot;
                NiMatrix3 itemRotInv;
                itemTransfWS.m_Rotate.Inverse(itemRotInv);
                NiMatrix3 diffRot;
                diffRot = itemRotInv * rItemTransform.m_Rotate;
                NiPoint3 eulerDiff;
                diffRot.ToEulerAnglesZXY(eulerDiff.z, eulerDiff.x, eulerDiff.y);
                float fAngle = fabsf(eulerDiff.z - DEG_180_Workshop - rSearch.fZAngle);
                if (fHitDistSqr < rSearch.kBestMatch.fDistance)
                {
                    rSearch.kBestMatch.kPoint = childPointWS;
                    {
                        NiMatrix3 kRot;
                        arChildSnapPoint->kRotation.ToRotation(kRot);
                        TESObjectREFR*& rRef1 = rpRef;
                        rSearch.kBestMatch.kRotation = rItemTransform.m_Rotate * kRot;
                        rSearch.kBestMatch.uiRefHandle = rRef1->GetHandle().iBits;
                    }
                    rSearch.kBestMatch.spParent = rSearch.spParentPoint;
                    rSearch.kBestMatch.spChild = arChildSnapPoint;
                    rSearch.kBestMatch.fDistance = fHitDistSqr;
                    rSearch.kBestMatch.fAngle = fAngle;
                    status = true;
                }
                else if (fHitDistSqr == rSearch.kBestMatch.fDistance)
                {
                    BSStringPool::Entry* pName = arChildSnapPoint->kName.pData;
                    if (rSearch.kBestMatch.spChild->kName.pData != pName)
                    {
                        Workshop::MatchingConnectPoint** ppBegin = 0;
                        if (rSearch.kMatches.size)
                            ppBegin = static_cast<Workshop::MatchingConnectPoint**>(rSearch.kMatches.data);
                        MatchIterator kIter(ppBegin);
                        Workshop::MatchingConnectPoint** ppEnd = (rSearch.kMatches.size == 0) ? 0 : static_cast<Workshop::MatchingConnectPoint**>(rSearch.kMatches.data) + rSearch.kMatches.size;
                        bool bListed = false;
                        for (; kIter != MatchIterator(ppEnd); ++kIter)
                        {
                            bListed = SameChildName(pName)(*kIter);
                            if (bListed)
                                break;
                        }
                        if (!bListed)
                        {
                            Workshop::MatchingConnectPoint* pMatch = new Workshop::MatchingConnectPoint;
                            {
                                NiMatrix3 kRot;
                                arChildSnapPoint->kRotation.ToRotation(kRot);
                                TESObjectREFR** __restrict ppRef2 = &rpRef;
                                pMatch->kPoint = childPointWS;
                                pMatch->kRotation = rItemTransform.m_Rotate * kRot;
                                pMatch->uiRefHandle = (*ppRef2)->GetHandle().iBits;
                            }
                            pMatch->spParent = rSearch.spParentPoint;
                            pMatch->spChild = arChildSnapPoint;
                            pMatch->fDistance = fHitDistSqr;
                            pMatch->fAngle = fAngle;
                            PushBack(rSearch.kMatches, pMatch);

                            status = true;
                        }
                    }
                }
            }
        }
    }
        if (!status)
            ++ruiFailures;
    }
    return kContinue;
}

