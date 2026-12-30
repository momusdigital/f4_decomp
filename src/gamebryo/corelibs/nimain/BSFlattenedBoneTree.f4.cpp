// Functions of gamebryo/corelibs/nimain/BSFlattenedBoneTree in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "NiExtraData.h"
#include "types/NiCloningProcess.h"
#include "types/NiRTTI.h"
#include "types/NiTimeController.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "shared/NiTNewInterface.h"

// @f4 0x141ba07b0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:41
namespace ns_BSFlattenedBoneTree_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;


enum MEM_CONTEXT : int
{
    kCamera = 0x3b
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext()
    {
        etMemContextS = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiNode : public NiObject
{
public:
    NiNode(unsigned int);

protected:
    char nodeData[304];
};

extern char BSTScatterTableKernel_deadbeef_BSFixedString_int[];

class BSFlattenedBoneTree : public NiNode
{
public:
    BSFlattenedBoneTree() : NiNode(0)
    {
        iBoneCount = 0;
        iExpandedBoneCount = 0;
        pBoneA = nullptr;
        BoneMap_uiSize = 0;
        BoneMap_uiFree = 0;
        BoneMap_uiLastFree = 0;
        ((void**)this)[0x168 / 8] = BSTScatterTableKernel_deadbeef_BSFixedString_int;
        BoneMap_pTable = nullptr;
    }

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    void CopyMembers(BSFlattenedBoneTree* clone, NiCloningProcess& kCloning);

private:
    int iBoneCount;
    int iExpandedBoneCount;
    void* pBoneA;
    char pad336[12];
    int BoneMap_uiSize;
    int BoneMap_uiFree;
    int BoneMap_uiLastFree;
    void* BoneMap_pTerminator;
    char pad368[8];
    void* BoneMap_pTable;
};

// src: PC_PDB_2019 0x141ba07b0
NiObject* BSFlattenedBoneTree::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kCamera);
    BSFlattenedBoneTree* clone = new BSFlattenedBoneTree;
    CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_BSFlattenedBoneTree_CreateClone

// @f4 0x141ba08c0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:554
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSFlattenedBoneTree_CopyMembers {
#define NIREFOBJECT_SPECIAL_MEMBERS

class NiNode;
class NiCloningProcess;

// src: PDB 1.10.155 (namespace, the function)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned __int64 auiValue, unsigned int auiSize);
}

namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (class template: the member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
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
    T* getPtr() const { return m_pObject; }

    T* m_pObject;
};




// src: PDB 1.10.155 (class, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    unsigned char unknown120[0x20];

    void CopyMembers(NiNode* apDest, NiCloningProcess& arCloning);
};

// src: PDB 1.10.155 (class, members at their offsets, the constructor, the size, 0x40)
class NiTransform
{
public:
    NiTransform() : m_fScale(1.0f) {}

    unsigned char unknown000[0x3c];
    float m_fScale;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct CloneMapEntry
{
    NiObject* pKey;
    NiObject* pValue;
    CloneMapEntry* pNext;
};

// src: PDB 1.10.155 (class, members at their offsets, the method)
class CloneMapType
{
public:
    bool GetAt(NiObject* aKey, NiObject*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        CloneMapEntry* pFound = 0;
        if (pTable)
        {
            CloneMapEntry* pEntry = &pTable[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        CloneMapEntry* pEntry = pFound;        if (!pEntry)
            return false;
        arValue = pEntry->pValue;
        return true;
    }
    unsigned char unknown000[0xc];
    unsigned int uiSize;
    unsigned char unknown010[8];
    CloneMapEntry* pTerminator;
    unsigned char unknown020[8];
    CloneMapEntry* pTable;
};

// src: PDB 1.10.155 (class, the member at 0x0, the size, 0x78)
class NiCloningProcess
{
public:
    CloneMapType m_kCloneMap;
    unsigned char unknown030[0x78 - 0x30];
};

template <class TKey, class TValue>
struct BSTDefaultScatterTable
{
};

template <class TKey, class TValue, class TTable>
struct BSTHashMapTraits
{
};

template <class TTraits>
class BSTHashMapBase
{
public:
    template <class TOtherTraits>
    void CopyTo(BSTHashMapBase<TOtherTraits>& arOther) const;

    unsigned char unknown000[0x30];
};

template <class TKey, class TValue, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TKey, TValue, TTable> >
{
};

// src: PDB 1.10.155 (class, members at their offsets, the methods, the size, 0x180)
class BSFlattenedBoneTree : public NiNode
{
public:
    // src: PDB 1.10.155 (struct, members at their offsets, the assignment, the size, 0xa0)
    struct FlattenedBone
    {
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        unsigned char unknown099[0xa0 - 0x99];

        FlattenedBone& operator=(const FlattenedBone& arBone);
    };

    void CopyMembers(BSFlattenedBoneTree* apDest, NiCloningProcess& arCloning);

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    BSTHashMap<BSFixedString, int, BSTDefaultScatterTable<BSFixedString, int> > BoneMap;
};

// src: PC_PDB_2019 0x141ba08c0
void BSFlattenedBoneTree::CopyMembers(BSFlattenedBoneTree* apDest, NiCloningProcess& arCloning)
{
    if (!apDest)
        return;

    NiNode::CopyMembers(apDest, arCloning);
    apDest->iBoneCount = iBoneCount;
    const unsigned __int64 uiSize = apDest->iBoneCount * sizeof(FlattenedBone);
    struct { FlattenedBone* p; } w;
    w.p = static_cast<FlattenedBone*>(MemoryManager::Instance().Allocate(uiSize, 0x10, true));
    struct { FlattenedBone* p; } c;
    c.p = w.p;
    struct { int n; } nn;
    nn.n = apDest->iBoneCount;
    do {
        c.p = new (c.p) FlattenedBone();
        ++c.p;
    } while (--nn.n);
    apDest->pBoneA = w.p;

    BoneMap.CopyTo(apDest->BoneMap);

    for (int i = 0; i < iBoneCount; ++i)
    {
        apDest->pBoneA[i] = pBoneA[i];
        if (apDest->pBoneA[i].spGBNode)
        {
            NiObject* pClonedObject = 0;
            arCloning.m_kCloneMap.GetAt(apDest->pBoneA[i].spGBNode.getPtr(), pClonedObject);
            apDest->pBoneA[i].spGBNode = (NiNode*)pClonedObject;
        }
    }
}
}   // namespace ns_BSFlattenedBoneTree_CopyMembers
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x141ba0ad0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:221
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_BSFlattenedBoneTree_ConvertNodeTree {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS

class NiRTTI;
class NiObject;
class NiCollisionObject;
class NiTimeController;
class NiAVObject;
class NiNode;
class BSExtraDataArray;

namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiVal, unsigned int auiSeed);
    inline unsigned int HashPtr(unsigned __int64 auiVal) { unsigned int c; GenerateCRC(c, auiVal, 0); return c; }
}

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};

template <class K, class T, class Storage>
struct BSTScatterTableEntry {
    K key;
    T value;
    BSTScatterTableEntry* pNext;
};

template <class K, class T, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef T mapped_type;
    typedef BSTScatterTableEntry<K, T, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& aKey, const typename Traits::mapped_type& aVal, Functor& aFunctor) {
        if (!apEntries)
            return false;
        unsigned int uiSize = reinterpret_cast<unsigned int*>(this)[1];
        unsigned int& rFreeCount = reinterpret_cast<unsigned int*>(this)[2];
        unsigned int& rFreeIdx = reinterpret_cast<unsigned int*>(this)[3];
        typename Traits::entry_type* pSentinel = reinterpret_cast<typename Traits::entry_type**>(this)[2];
        unsigned int uiMask = uiSize - 1;
        typename Traits::entry_type* pHome = &apEntries[auiHash & uiMask];
        if (!pHome->pNext) {
            pHome->key = aKey;
            pHome->value = aVal;
            pHome->pNext = pSentinel;
            --rFreeCount;
            return true;
        }
        typename Traits::entry_type* pCur = pHome;
        do {
            if (pCur->key.pData == aKey.pData) {
                pCur->value = aVal;
                return true;
            }
            pCur = pCur->pNext;
        } while (pCur != pSentinel);
        if (!rFreeCount)
            return false;
        unsigned int uiProbe = rFreeIdx;
        while (apEntries[uiProbe].pNext) {
            uiProbe = (uiProbe + 1) & uiMask;
        }
        rFreeIdx = uiProbe;
        typename Traits::entry_type* pFree = &apEntries[uiProbe];
        unsigned int uiOtherHash = BSCRC32::HashPtr(reinterpret_cast<unsigned __int64>(pHome->key.pData));
        typename Traits::entry_type* pOtherHome = &apEntries[uiOtherHash & uiMask];
        if (pOtherHome == pHome) {
            pFree->key = aKey;
            pFree->value = aVal;
            pFree->pNext = pHome->pNext;
            pHome->pNext = pFree;
        } else {
            typename Traits::entry_type* pPrev = pOtherHome;
            while (pPrev->pNext != pHome) {
                pPrev = pPrev->pNext;
            }
            pFree->key = pHome->key;
            pFree->value = pHome->value;
            pFree->pNext = pHome->pNext;
            pPrev->pNext = pFree;
            pHome->key = aKey;
            pHome->value = aVal;
            pHome->pNext = pSentinel;
        }
        --rFreeCount;
        return true;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    BSTScatterTableBase() : uiSize(0), uiFreeCount(0), uiFreeOffset(0), pSentinel(0), pEntries(0) {}
protected:
    ~BSTScatterTableBase();
public:
    unsigned int uiPad0;                    // +0x00
    unsigned int uiSize;                    // +0x04
    unsigned int uiFreeCount;               // +0x08
    unsigned int uiFreeOffset;              // +0x0c
    const void* pSentinel;                  // +0x10
    unsigned char pad18[0x08];              // +0x18
    typename Traits::entry_type* pEntries;  // +0x20

private:
    friend class BSFlattenedBoneTree;
    void Rehash();
};

template <class K, class T, int MinSize = 8>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<
    K, T,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<K>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, T, BSTScatterTableDefaultKVStorage> >,
    MinSize> > {
};

typedef BSTScatterTableTraits<
    BSFixedString, int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, int, BSTScatterTableDefaultKVStorage> >,
    8> BoneNameMapTraits;

typedef BSTScatterTableTraits<
    NiObject*, NiObject*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage> >,
    256> CloneMapTraits;

typedef BSTScatterTableTraits<
    NiObject*, bool,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<NiObject*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage> >,
    256> ProcessMapTraits;

extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
extern unsigned char BSTScatterTableKernel_deadbeef_NiObject_bool_256;
extern unsigned char BSTScatterTableKernel_deadbeef_BSFixedString_int;
extern unsigned char bUseFlattenedBoneTree_uValue_str;
extern float NiPoint3_UNIT_ALL;
extern float NiPoint3_UNIT_ALL_y;
extern float NiPoint3_UNIT_ALL_z;
extern unsigned int NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
extern NiRTTI NiNode_ms_RTTI;

class BSReadWriteLockScope {
public:
    BSReadWriteLock* pLock;
    BSReadWriteLockScope(BSReadWriteLock* apLock) : pLock(apLock) {
        pLock->LockForRead();
    }
    ~BSReadWriteLockScope() {
        if (pLock)
            pLock->UnlockRead();
    }
};

class NiExtraDataContainer {
public:
    unsigned char pad0[0x10];
    unsigned int ExtraA_iSize;        // +0x10
    unsigned char pad14[0x04];
    BSReadWriteLock kLock;      // +0x18

    unsigned int GetSize() {
        BSReadWriteLockScope lock(&kLock);
        return ExtraA_iSize;
    }
};

class NiCloningProcess {
public:
    unsigned char pad00[0x08];
    BSTScatterTable<NiObject*, NiObject*, 256> kCloneMap;     // +0x08 (0x28B)
    unsigned char pad30[0x08];
    BSTScatterTable<NiObject*, bool, 256> kProcessMap;        // +0x38 (0x28B)
    unsigned int eCopyType;                            // +0x60
    unsigned char cAppendChar;                         // +0x64
    unsigned char pad65[0x03];
    NiPoint3 kScale;                                   // +0x68

    NiCloningProcess() {
        kCloneMap.pSentinel = &BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
        kProcessMap.pSentinel = &BSTScatterTableKernel_deadbeef_NiObject_bool_256;
        eCopyType = NiObjectNET_ms_eCopyType;
        cAppendChar = NiObjectNET_ms_cAppendCharacter;
        kScale.x = NiPoint3_UNIT_ALL;
        kScale.y = NiPoint3_UNIT_ALL_y;
        kScale.z = NiPoint3_UNIT_ALL_z;
    }
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const; // slot 2 (+0x10)
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* pkSceneObject; // +0x10
    virtual void _cpad_3();
    virtual void _cpad_4();
    virtual void _cpad_5();
    virtual void _cpad_6();
    virtual void _cpad_7();
    virtual void _cpad_8();
    virtual void _cpad_9();
    virtual void _cpad_10();
    virtual void _cpad_11();
    virtual void _cpad_12();
    virtual void _cpad_13();
    virtual void _cpad_14();
    virtual void _cpad_15();
    virtual void _cpad_16();
    virtual void _cpad_17();
    virtual void _cpad_18();
    virtual void _cpad_19();
    virtual void _cpad_20();
    virtual void _cpad_21();
    virtual void _cpad_22();
    virtual void _cpad_23();
    virtual void _cpad_24();
    virtual void _cpad_25();
    virtual void _cpad_26();
    virtual void _cpad_27();
    virtual void _cpad_28();
    virtual void _cpad_29();
    virtual void _cpad_30();
    virtual void _cpad_31();
    virtual void _cpad_32();
    virtual void _cpad_33();
    virtual void _cpad_34();
    virtual void _cpad_35();
    virtual void _cpad_36();
    virtual void _cpad_37();
    virtual void _cpad_38();
    virtual void _cpad_39();
    virtual void SetSceneGraphObject(NiAVObject* pkNewObject); // +0x140
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;           // +0x10
    NiTimeController* m_spControllers; // +0x18
    NiExtraDataContainer* m_spExtraData;  // +0x20
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;             // +0x28
    NiTransform m_kLocal;           // +0x30
    NiTransform m_kWorld;           // +0x70
    unsigned char padb0[0x50];
    NiPointer<NiCollisionObject> m_spCollisionObject; // +0x100
    unsigned char pad108[0x18];

    void CopyMembers(NiAVObject* pkDest, NiCloningProcess& kCloning);
};

class NiNode : public NiAVObject {
public:
    unsigned char pad120[0x08];
    NiAVObject** m_pChildren;       // +0x128
    unsigned short m_usAllocSize;   // +0x130
    unsigned short m_usNumChildren; // +0x132
    unsigned short m_usGrowBy;      // +0x134
    unsigned char pad136[0x0a];

    NiNode(unsigned int uiInitialSize);
};

template <class T>
inline T* NiDynamicCast(NiObject* pkObj) {
    return (pkObj && pkObj->GetRTTI() == &NiNode_ms_RTTI) ? static_cast<T*>(pkObj) : 0;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    T& operator[](unsigned int i) { return static_cast<T*>(this->data)[i]; }
    unsigned int QSize() const { return this->size; }
    bool Reserve(unsigned int auiCount) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return this->InitialReserve(functor, auiCount, sizeof(T));
    }
    unsigned int AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->QAllocSize(), sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
};

namespace {
    struct ChildBoneAccum {
        short sParent;      // +0x00
        short sFirstChild;  // +0x02
        short sNumChildren; // +0x04
        short sNextSibling; // +0x06
        NiNode* pNode;      // +0x08
        bool b0;            // +0x10
        bool b1;            // +0x11
        bool b2;            // +0x12
        unsigned char pad13[5];
    };

    void TraverseChildGraph(BSScrapArray<ChildBoneAccum>& arAccum, int aiParent, const NiNode* apNode);
    inline int CanFlatten(const NiNode* apNode) {
        if (!apNode->m_spControllers && !apNode->m_spCollisionObject) {
            NiExtraDataContainer* pExtra = apNode->m_spExtraData;
            if (!pExtra || static_cast<unsigned short>(pExtra->GetSize()) == 0)
                return 1;
        }
        return 0;
    }
    inline void AddNodeToAccum(BSScrapArray<ChildBoneAccum>& arAccum, int aiParent, int& aiPrevSibling, NiNode* apNode) {
        int bCanFlatten = CanFlatten(apNode);
        unsigned char bFlag = static_cast<unsigned char>(bCanFlatten);
        unsigned int uiIdx = arAccum.AddUninitialized();
        ChildBoneAccum& entry = arAccum[uiIdx];
        entry.sParent = static_cast<short>(aiParent);
        entry.sFirstChild = -1;
        entry.sNumChildren = 0;
        entry.sNextSibling = -1;
        entry.pNode = apNode;
        entry.b0 = (bFlag == 0);
        entry.b1 = false;
        entry.b2 = false;
        if (aiParent >= 0) {
            ChildBoneAccum& parent = arAccum[aiParent];
            if (parent.sNumChildren++ == 0)
                parent.sFirstChild = static_cast<short>(uiIdx);
        }
        if (aiPrevSibling >= 0) {
            arAccum[aiPrevSibling].sNextSibling = static_cast<short>(uiIdx);
        }
        aiPrevSibling = static_cast<int>(uiIdx);
        TraverseChildGraph(arAccum, static_cast<int>(uiIdx), apNode);
    }
}

class BSFlattenedBoneTree : public NiNode {
public:
    struct FlattenedBoneTransform : public NiTransform {
        FlattenedBoneTransform() { m_fScale = 1.0f; }
        FlattenedBoneTransform& operator=(const NiTransform& r) {
            NiTransform::operator=(r);
            return *this;
        }
    };
    struct FlattenedBone {
        FlattenedBoneTransform m_kLocal;  // +0x00
        FlattenedBoneTransform m_kWorld;  // +0x40
        short sParent;                    // +0x80
        short sFirstChild;                // +0x82
        short sNumChildren;               // +0x84
        short sNextSibling;               // +0x86
        NiPointer<NiNode> spBone;         // +0x88
        BSFixedString sName;              // +0x90
    };

    static void* operator new(size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }
    static void* operator new[](size_t auiSize) {
        return MemoryManager::Instance().Allocate(auiSize, 16, true);
    }

    BSFlattenedBoneTree(unsigned int auiInitialSize)
        : NiNode(auiInitialSize), iNumBones(0), uiPad144(0), pBones(0) {
        kBoneMap.pSentinel = &BSTScatterTableKernel_deadbeef_BSFixedString_int;
    }

    static NiAVObject* ConvertNodeTree(NiAVObject* apSrcRoot);

    int iNumBones;                  // +0x140
    unsigned int uiPad144;          // +0x144
    FlattenedBone* pBones;          // +0x148
    unsigned char pad150[0x08];     // +0x150
    BSTScatterTable<BSFixedString, int, 8> kBoneMap; // +0x158
};

// src: PC_PDB_2019 0x141ba0ad0
NiAVObject* BSFlattenedBoneTree::ConvertNodeTree(NiAVObject* apSrcRoot)
{
    NiAVObject* pRet = apSrcRoot;
    if (!bUseFlattenedBoneTree_uValue_str || !apSrcRoot)
        return apSrcRoot;

    NiNode* pSrcRoot = NiDynamicCast<NiNode>(apSrcRoot);
    if (pSrcRoot) {

    BSScrapArray<ChildBoneAccum> srcInfoA;
    srcInfoA.Reserve(100);

    int iPrevSibling = -1;
    unsigned int uiNumChildren = pSrcRoot->m_usNumChildren;
    for (unsigned int i = 0; i < uiNumChildren; ++i) {
        NiNode* pChild = NiDynamicCast<NiNode>(pSrcRoot->m_pChildren[i]);
        if (!pChild)
            continue;

        AddNodeToAccum(srcInfoA, -1, iPrevSibling, pChild);
    }

    unsigned int uiCount = srcInfoA.QSize();
    unsigned int c0 = 0, c1 = 0, c2 = 0;
    for (unsigned int j = 0; j < uiCount; ++j) {
        if (srcInfoA[j].b0)
            ++c0;
        else if (srcInfoA[j].b1)
            ++c1;
        else if (srcInfoA[j].b2)
            ++c2;
    }
    if (c0 + c1 + c2 >= uiCount)
        return pRet;

    BSFlattenedBoneTree* pTree = new BSFlattenedBoneTree(pSrcRoot->m_usGrowBy);
    unsigned int uiNumBones = srcInfoA.QSize();
    pTree->iNumBones = static_cast<int>(uiNumBones);
    FlattenedBone* pBoneMem = static_cast<FlattenedBone*>(MemoryManager::Instance().Allocate(sizeof(FlattenedBone) * uiNumBones, 16, true));
    FlattenedBone* pCur = pBoneMem;
    unsigned int uiRem = uiNumBones;
    do {
        pCur = new (pCur) FlattenedBone();
        ++pCur;
    } while (--uiRem);
    pTree->pBones = pBoneMem;

    {
        NiPointer<NiCollisionObject> spCol = pSrcRoot->m_spCollisionObject;
        pSrcRoot->m_spCollisionObject = 0;
        if (pSrcRoot->m_spCollisionObject && pSrcRoot->m_spCollisionObject->pkSceneObject != pSrcRoot) {
            pSrcRoot->m_spCollisionObject->SetSceneGraphObject(pSrcRoot);
        }

        NiCloningProcess cloning;
        pSrcRoot->CopyMembers(pTree, cloning);

        pTree->m_spCollisionObject = spCol;
        if (pTree->m_spCollisionObject && pTree->m_spCollisionObject->pkSceneObject != pTree) {
            pTree->m_spCollisionObject->SetSceneGraphObject(pTree);
        }
    }

    unsigned int uiAttach = pSrcRoot->m_usNumChildren;
    for (unsigned int j = 0; j < uiAttach; ++j) {
        NiAVObject* pChild = pSrcRoot->m_pChildren[j];
        if (pChild) {
            (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*, bool)>(*reinterpret_cast<const char* const*>(pTree) + 0x1d0))(pTree, pChild, true);
        }
    }

    for (int i = pTree->iNumBones - 1; i >= 0; --i) {
        FlattenedBone& bone = pTree->pBones[i];
        const ChildBoneAccum& info = srcInfoA[i];
        NiNode* pBone = info.pNode;
        bone.m_kLocal = pBone->m_kLocal;
        bone.m_kWorld = pBone->m_kWorld;
        bone.sName = pBone->m_name;
        bone.sParent = info.sParent;
        bone.sFirstChild = info.sFirstChild;
        bone.sNumChildren = info.sNumChildren;
        bone.sNextSibling = info.sNextSibling;
        bone.spBone = 0;

        if (bone.sName.QLength()) {
            unsigned int h = BSCRC32::HashPtr(reinterpret_cast<unsigned __int64>(bone.sName.pData));
            BSTScatterTableKernel<BoneNameMapTraits>::NoOpPreviousValueFunctor kFunctor;
            BSTScatterTable<BSFixedString, int, 8>* pMap = &pTree->kBoneMap;
            if (!pMap->SetAt(pMap->pEntries, h, bone.sName, i, kFunctor)) {
                do {
                    pMap->Rehash();
                } while (!pMap->SetAt(pMap->pEntries, h, bone.sName, i, kFunctor));
            }
        }

        if (!info.b0 && !info.b1 && !info.b2) {
            (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*)>(*reinterpret_cast<const char* const*>(pBone->m_pkParent) + 0x1e8))(pBone->m_pkParent, pBone);
        } else {
            bone.spBone = pBone;
        }
    }

    NiNode* pParent = pSrcRoot->m_pkParent;
    if (pParent) {
        (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*)>(*reinterpret_cast<const char* const*>(pParent) + 0x1e8))(pParent, pSrcRoot);
        (*reinterpret_cast<void (* const*)(NiNode*, NiAVObject*, bool)>(*reinterpret_cast<const char* const*>(pParent) + 0x1d0))(pParent, pTree, true);
    }

        return pTree;
    }
    return pRet;
}
}   // namespace ns_BSFlattenedBoneTree_ConvertNodeTree
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x141ba2380  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:47
namespace ns_BSFlattenedBoneTree_FlattenedBone_Clear {

class BSFlattenedBoneTree {
public:
    struct FlattenedBone {
        NiTransform Local, World;
        short iParent, iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        void Clear();
    };
};

extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void atexit_BSFixedString_QEmptyString_empty();

// src: PC_PDB_2019 0x141ba2380
void BSFlattenedBoneTree::FlattenedBone::Clear()
{
    spGBNode = nullptr;
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    Name = BSFixedString_QEmptyString_empty;
    uiChildCount = 0;
    bDeferredAttach = false;
    iParent = -1;
    iFirstChild = -1;
}
}   // namespace ns_BSFlattenedBoneTree_FlattenedBone_Clear

// @f4 0x141ba2430  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:123
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TraverseChildGraph {
#define BSTARRAY_SPECIAL_MEMBERS



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* QData() { return static_cast<T*>(this->data); }
	T& operator[](unsigned int uiIndex) { return QData()[uiIndex]; }

	unsigned int AddUninitializedItem()
	{
		unsigned int uiCapacity = this->capacity;
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, uiCapacity, sizeof(T));
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

extern const NiRTTI NiNode_ms_RTTI;   // the RTTI GetRTTI() is compared with (NiNode's)




// The extra data block of an NiObjectNET: a BSTArray of entries guarded by a read-write lock.
struct NiExtraDataContainer
{
	BSTArray<NiExtraData*> kExtra;   // 00
	mutable BSReadWriteLock kLock;   // 18

	unsigned int GetSize() const
	{
		BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLocker(kLock);
		return kExtra.size;
	}
};


class NiObjectNET : public NiObject
{
public:
	NiTimeController* GetControllers() const { return m_spControllers; }
	unsigned short GetExtraDataSize() const
	{
		return m_pExtra ? (unsigned short)m_pExtra->GetSize() : 0;
	}

	void* m_kName;                                   // 10
	NiPointer<NiTimeController> m_spControllers;     // 18
	NiExtraDataContainer* m_pExtra;                  // 20
};

class NiAVObject : public NiObjectNET
{
public:
	NiCollisionObject* GetCollisionObject() const { return m_spCollisionObject; }

	unsigned char pad28[0x100 - 0x28];
	NiPointer<NiCollisionObject> m_spCollisionObject;   // 100
	unsigned char pad108[0x120 - 0x108];
};

template <class T, class TAlloc>
class NiTArray
{
public:
	virtual ~NiTArray();
	unsigned int GetSize() const { return m_usSize; }
	T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

	T* m_pBase;
	unsigned short m_usMaxSize;
	unsigned short m_usSize;
	unsigned short m_usESize;
	unsigned short m_usGrowBy;
};
template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {};

class NiNode : public NiAVObject
{
public:
	unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
	NiAVObject* GetAt(unsigned int i) const { return m_kChildren.GetAt(i); }

	NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
	uint32_t DirtyState;                                  // 138
	float fMeshLODFadeAmount;                             // 13c
};

namespace
{
	struct ChildBoneAccum
	{
		short sParent;                  // 00
		short sFirstChild;              // 02
		unsigned short usNumChildren;   // 04
		short sNextSibling;             // 06
		const NiNode* pNode;            // 08
		bool bRequired;                 // 10
		bool bChildRequired;            // 11
		bool bDescendantRequired;       // 12
	};

	inline bool IsSimpleNode(const NiNode* apNode)
	{
		return !apNode->GetControllers() && !apNode->GetCollisionObject() && !apNode->GetExtraDataSize();
	}

	// src: PC_PDB_2019 0x141ba2430
	void TraverseChildGraph(BSScrapArray<ChildBoneAccum>& arBoneAccumA, int aiParent, const NiNode* apNode)
	{
		int iPrevSibling = -1;
		const unsigned int uiCount = apNode->GetArrayCount();
		for (unsigned int i = 0; i < uiCount; ++i)
		{
			NiAVObject* pChild = apNode->GetAt(i);
			if (!pChild)
				continue;

			if (pChild->GetRTTI() == &NiNode_ms_RTTI)
			{
				const NiNode* pChildNode = static_cast<const NiNode*>(pChild);
				bool bRequired = !IsSimpleNode(pChildNode);

				unsigned int uiIndex = arBoneAccumA.AddUninitializedItem();
				ChildBoneAccum& kAccum = arBoneAccumA[uiIndex];
				kAccum.sFirstChild = -1;
				kAccum.sNextSibling = -1;
				kAccum.sParent = (short)aiParent;
				kAccum.pNode = pChildNode;
				kAccum.bRequired = bRequired;
				kAccum.usNumChildren = 0;
				kAccum.bChildRequired = false;
				kAccum.bDescendantRequired = false;

				if (aiParent >= 0)
				{
					ChildBoneAccum& kParent = arBoneAccumA[aiParent];
					if (kParent.usNumChildren++ == 0)
						kParent.sFirstChild = (short)uiIndex;
				}
				if (iPrevSibling >= 0)
					arBoneAccumA[iPrevSibling].sNextSibling = (short)uiIndex;
				iPrevSibling = uiIndex;

				TraverseChildGraph(arBoneAccumA, uiIndex, pChildNode);

				if (!bRequired)
					continue;
			}

			if (aiParent >= 0)
			{
				arBoneAccumA[aiParent].bChildRequired = true;
				for (int iAncestor = arBoneAccumA[aiParent].sParent; iAncestor >= 0; iAncestor = arBoneAccumA[iAncestor].sParent)
					arBoneAccumA[iAncestor].bDescendantRequired = true;
			}
		}
	}
}
}   // namespace ns_TraverseChildGraph
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142aeebc0  gamebryo/corelibs/nimain/BSFlattenedBoneTree.cpp:36
namespace ns_init_bUseFlattenedBoneTree {
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
}   // namespace ns_init_bUseFlattenedBoneTree

// @f4 0x142bfdff0
// src: PC_PDB_2019 0x142aeebc0: bUseFlattenedBoneTree. One definition, two functions: its dynamic initializer 0x142aeebc0 and its atexit
// destructor 0x142bfdff0.
SettingT<INISettingCollection> bUseFlattenedBoneTree("bUseFlattenedBoneTree:Debug", true);
