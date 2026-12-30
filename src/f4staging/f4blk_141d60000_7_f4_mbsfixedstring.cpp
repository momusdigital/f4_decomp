// src/f4staging/f4blk_141d60000_7_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiExtraData.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>

// @f4 0x141d67e20
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141d67e20 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiAVObject;

// src: PC_PDB_2019 BSTSmartPointerIntrusiveRefCount
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }
    static unsigned int Release(T* apObj)
    {
        return static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)));
    }
};

// src: PC_PDB_2019 BSTSmartPointer
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    // Q14: local copy after Release preserves the post-decrement reload without emitting a redundant null check
    ~BSTSmartPointer()
    {
        if (pPtr && RefManager<T>::Release(pPtr) == 0)
        {
            T* p = pPtr;
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (pPtr != arOther.pPtr)
        {
            T* pOld = pPtr;
            if (arOther.pPtr)
                RefManager<T>::Acquire(arOther.pPtr);
            pPtr = arOther.pPtr;
            if (pOld && RefManager<T>::Release(pOld) == 0)
            {
                pOld->~T();
                MemoryManager::Instance().Deallocate(pOld, false);
            }
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 NiObjectNET
class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
};

// src: PC_PDB_2019 NiNode
class NiNode : public NiObjectNET
{
};

namespace BSConnectPoint
{
// src: PC_PDB_2019 BSConnectPoint::ConnectPointName
class ConnectPointName
{
public:
    ConnectPointName(const BSFixedString& arName)
    {
        Init(arName);
    }

    ConnectPointName(const BSFixedString& arName, const char* apSuffix)
    {
        Init(arName);
        if (apSuffix)
        {
            char* pDest = SuffixA;
            while (*apSuffix && pDest < SuffixA + sizeof(SuffixA))
                *pDest++ = *apSuffix++;
            *pDest = 0;
        }
    }

    // Splits "XX<base>,<suffix>" (or '|') into the base name and suffix buffers.
    // Q14: unsigned state and indexed scan match the switch lowering and register assignment.
    void Init(const BSFixedString& arName)
    {
        const char* pSource = arName.QString();
        char* pBase = BaseNameA;
        char* pSuffix = SuffixA;
        unsigned int iPart = 0;
        size_t i = 2;
        bool bDone = false;
        while (!bDone)
        {
            char c = pSource[i++];
            switch (iPart)
            {
            case 0:
                if (c == ',' || c == '|')
                {
                    iPart = 1;
                }
                else
                {
                    *pBase++ = c;
                    if (!c || pBase >= BaseNameA + sizeof(BaseNameA) - 1)
                        bDone = true;
                }
                break;
            case 1:
                *pSuffix++ = c;
                if (!c || pSuffix >= SuffixA + sizeof(SuffixA) - 1)
                    bDone = true;
                break;
            default:
                bDone = true;
                break;
            }
        }
        *pSuffix = 0;
        *pBase = 0;
    }

    bool Match(const ConnectPointName& arOther) const
    {
        if (SuffixA[0] && arOther.SuffixA[0])
        {
            if (_stricmp(SuffixA, arOther.SuffixA) != 0)
                return false;
        }
        return strcmp(BaseNameA, arOther.BaseNameA) == 0;
    }

    char BaseNameA[128];
    char SuffixA[128];
};

// src: PC_PDB_2019 BSConnectPoint::Parent
class Parent : public BSIntrusiveRefCounted
{
public:
    NiNode* FindOrCreateNode(NiNode* apRoot, const char* apSuffix, NiNode* apAltSearchRoot,
                             void (*aAttachFunc)(NiAVObject*, NiNode*)) const;

    BSFixedString ParentName;
    BSFixedString Name;
    float fRotW;
    float fRotX;
    float fRotY;
    float fRotZ;
    NiPoint3 Pos;
    float fScale;
};

// src: PC_PDB_2019 BSConnectPoint::Parents
class Parents : public NiExtraData
{
public:
    BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> FindMatch(const ConnectPointName& arName) const;

    BSTArrayHeapAllocator kPointsAlloc;
    BSTArrayBase kPointsBase;
};

// Q14: Parents::FindMatch resides in the same translation unit above FindOrCreateNode;
// its body allows escape analysis to keep spParent.pPtr in rbx across Parent::FindOrCreateNode.
// @f4-second-body 0x141d67b50
BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> Parents::FindMatch(const ConnectPointName& arName) const
{
    BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> spResult;
    const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pData =
        static_cast<const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>*>(kPointsAlloc.data);
    const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pBegin = kPointsBase.size ? pData : 0;
    const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pEnd =
        kPointsBase.size ? pData + kPointsBase.size : 0;
    for (const BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount>* pIt = pBegin; pIt != pEnd; ++pIt)
    {
        ConnectPointName pointName((*pIt)->Name);
        if (pointName.Match(arName))
        {
            spResult = *pIt;
            break;
        }
    }
    return spResult;
}

NiNode* FindOrCreateNode(NiNode* apRoot, const BSFixedString& arName, const char* apSuffix, NiNode* apAltSearchRoot,
                         void (*aAttachFunc)(NiAVObject*, NiNode*));
}

// Extra data key name for connect point parents ("CPA").
extern BSFixedString DAT_146542bc0;

// src: PC_PDB_2019 0x141d67e20
NiNode* BSConnectPoint::FindOrCreateNode(NiNode* apRoot, const BSFixedString& arName, const char* apSuffix,
                                         NiNode* apAltSearchRoot, void (*aAttachFunc)(NiAVObject*, NiNode*))
{
    NiNode* pRet = 0;
    if (apRoot)
    {
        const Parents* pcpa = static_cast<const Parents*>(apRoot->GetExtraData(DAT_146542bc0));
        if (pcpa)
        {
            ConnectPointName searchName(arName, apSuffix);
            BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> spParent = pcpa->FindMatch(searchName);
            if (spParent)
                pRet = spParent->FindOrCreateNode(apRoot, apSuffix, apAltSearchRoot, aAttachFunc);
        }
    }
    return pRet;
}
}   // namespace f4m_141d67e20
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
