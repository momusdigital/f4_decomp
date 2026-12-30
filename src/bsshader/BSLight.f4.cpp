// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "NiPoint3A.h"
#include "NiObjectNET.h"
#include "shared/NiTObjectArray.h"
#include "types/NiRTTI.h"
#include "types/BSPointerAllocator.h"
#include "types/NiSwitchNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/BSFadeNode.h"

// @f4 0x14285b6b0  bsshader/BSLight.cpp:424
namespace ns_BSLight_AddFadeNode {

typedef void* NiTListIterator;

// src: PC_PDB_2019 (NiTListItem<T>)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;   // 0x0
    NiTListItem* m_pkPrev;   // 0x8
    T m_element;   // 0x10
};

// src: PC_PDB_2019 (BSPointerAllocator::Allocate, 0x141bb7450); the count leads the object
class BSPointerAllocator
{
public:
    void* Allocate();

    unsigned int m_uiCount;   // 0x0
    unsigned int pad_0004;
    void* pFreeList;   // 0x8 (name inferred)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

// src: PC_PDB_2019 (NiTListBase<TheAllocator, T>)
template <class TheAllocator, class T>
class NiTListBase
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    const T& GetNext(NiTListIterator& arPos) const
    {
        const T& element = static_cast<NiTListItem<T>*>(arPos)->m_element;
        arPos = static_cast<NiTListItem<T>*>(arPos)->m_pkNext;
        return element;
    }
    void MoveToBefore(NiTListIterator kPos, NiTListIterator kBefore);
    NiTListIterator AddHead(const T& element)
    {
        NiTListItem<T>* pkNode = static_cast<NiTListItem<T>*>(m_kAllocator.Allocate());
        pkNode->m_element = element;
        pkNode->m_pkPrev = 0;
        pkNode->m_pkNext = m_pkHead;
        if (m_pkHead)
            m_pkHead->m_pkPrev = pkNode;
        else
            m_pkTail = pkNode;
        m_kAllocator.m_uiCount++;
        m_pkHead = pkNode;
        return pkNode;
    }

    NiTListItem<T>* m_pkHead;   // 0x0
    NiTListItem<T>* m_pkTail;   // 0x8
    TheAllocator m_kAllocator;   // 0x10
};

// src: PC_PDB_2019 (FadeNodeListT<NiPointer<BSFadeNode> >)
template <class T>
class FadeNodeListT : public NiTListBase<NiTPointerAllocator<unsigned __int64>, T>
{
};


class BSLight;

// src: PC_PDB_2019 (BSShaderPropertyLightData::AttachLight, 0x1428b9960)
class BSShaderPropertyLightData
{
public:
    void AttachLight(BSLight* apLight, NiBound* apBound);

    unsigned char pad_0000[0x28];
};

// The scene node base (0x140 bytes); only its world bound is used here (name inferred).
class NiNode : public NiRefObject
{
public:
    unsigned char pad_0010[0xa0];
    NiBound kWorldBound;   // 0xb0
    unsigned char pad_00c0[0x80];
};

// src: PC_PDB_2019 (BSFadeNode layout; only the light data is used here)
class BSFadeNode : public NiNode
{
public:
    BSShaderPropertyLightData kLightData;   // 0x140
};

// src: PC_PDB_2019 (BSLight layout; only the members used here)
class BSLight : public NiRefObject
{
public:
    void AddFadeNode(BSFadeNode* apFadeNode);

    unsigned char pad_0010[0xb0];
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;   // 0xc0
    BSSpinLock FadeNodeListLock;   // 0xe0
    void* kGeomListFence;   // 0xe8
};

// src: PC_PDB_2019 0x14285b6b0
void BSLight::AddFadeNode(BSFadeNode* apFadeNode)
{
    BSShaderPropertyLightData* pLightData = &apFadeNode->kLightData;
    if (pLightData)
    {
        BSAutoLock<BSSpinLock> kLock(FadeNodeListLock);
        NiTListIterator kPos = kGeomListFence ? kGeomListFence : lFadeNodeList.GetHeadPos();
        while (kPos)
        {
            NiTListIterator kCurrent = kPos;
            if (lFadeNodeList.GetNext(kPos) == apFadeNode)
            {
                if (kGeomListFence)
                    lFadeNodeList.MoveToBefore(kCurrent, kGeomListFence);
                pLightData->AttachLight(this, &apFadeNode->kWorldBound);
                return;
            }
        }
        pLightData->AttachLight(this, &apFadeNode->kWorldBound);
        lFadeNodeList.AddHead(apFadeNode);
    }
}
}   // namespace ns_BSLight_AddFadeNode

// @f4 0x14285b9c0  bsshader/BSLight.cpp:505
namespace ns_BSLight_RemoveAllObjects {


class BSLight;

class BSShaderPropertyLightData {
public:
    void RemoveLight(BSLight* apLight);
};

class BSFadeNode : public NiRefObject {
public:
    BSShaderPropertyLightData* GetLightData() { return &kLightData; }

    uint8_t auiData10[0x130];
    BSShaderPropertyLightData kLightData;  // +0x140
};

extern void (*BSShaderManager_pGarbageCollectorCallback)(BSFadeNode* apFadeNode);  // called for a fade node the light held the last reference to

template <class T>
class NiTPointerAllocator {};

template <class T>
struct NiTListItem {
    NiTListItem* pNext;
    NiTListItem* pPrev;
    T kElement;
};

typedef void* NiTListIterator;

template <class Allocator, class T>
class NiTPointerListBase {
public:
    NiTListIterator GetHeadPos() const { return pHead; }
    const T& GetNext(NiTListIterator& arPos) const
    {
        const T& rElement = static_cast<NiTListItem<T>*>(arPos)->kElement;
        arPos = static_cast<NiTListItem<T>*>(arPos)->pNext;
        return rElement;
    }

    void RemoveAll();

    NiTListItem<T>* pHead;
    NiTListItem<T>* pTail;
    uint64_t uiData10;
    uint64_t uiData18;
};

template <class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<uint64_t>, T> {};

class BSLight : public NiRefObject {
public:
    void RemoveAllObjects();

    uint8_t auiData10[0xa8];
    NiPointer<NiRefObject> spLight;  // +0xB8
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;  // +0xC0
    BSSpinLock FadeNodeListLock;  // +0xE0
};

// src: PC_PDB_2019 0x14285b9c0
void BSLight::RemoveAllObjects()
{
    BSAutoLock<BSSpinLock> kAutoLock(FadeNodeListLock);
    NiTListIterator kPos = lFadeNodeList.GetHeadPos();
    while (kPos) {
        BSFadeNode* pFadeNode = lFadeNodeList.GetNext(kPos);
        if (pFadeNode) {
            BSShaderPropertyLightData* pLightData = pFadeNode->GetLightData();
            if (pLightData)
                pLightData->RemoveLight(this);
            if (pFadeNode->GetRefCount() == 1 && BSShaderManager_pGarbageCollectorCallback)
                BSShaderManager_pGarbageCollectorCallback(pFadeNode);
        }
    }
    lFadeNodeList.RemoveAll();
}
}   // namespace ns_BSLight_RemoveAllObjects

// @f4 0x14285c4d0  bsshader/BSLight.cpp:1308
namespace ns_BSLight_ClearRenderPasses {
void BSShaderUtil_InvalidateRenderPasses(void* a_passes);   // BSShaderUtil::ClearRenderPasses

struct Node {
    Node* next;
    uint64_t unk08;
    void* object;             // +0x10
};

class BSLight {
public:
    void ClearRenderPasses();

    uint8_t unk00[0xe0];
    BSSpinLock lock;          // +0xe0
    Node* head;     // +0xe8
};

// src: PC_PDB_2019 0x14285c4d0
// Clears the render passes of every node in the light's list under the lock, then forgets the list.
void BSLight::ClearRenderPasses()
{
    Node* node = head;
    BSAutoLock<BSSpinLock> guard(lock);
    while (node) {
        void*& object = node->object;
        node = node->next;
        if (object) {
            BSShaderUtil_InvalidateRenderPasses(object);
        }
    }
    head = 0;
}
}   // namespace ns_BSLight_ClearRenderPasses

// @f4 0x14285d8f0  bsshader/BSLight.cpp:728
namespace ns_BSLight_ParseObjectRemove {
class BSFadeNode;

template <class T> class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs) {
        if (m_pObject != rhs.m_pObject) {
            if (rhs.m_pObject)
                rhs.m_pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = rhs.m_pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

template <class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};


template <class T> class NiTPointerAllocator {};

template <class Allocator, class T> class NiTPointerListBase {
public:
    T Remove(const T& element) {
        for (NiTListItem<T>* pkItem = m_pkHead; pkItem; pkItem = pkItem->m_pkNext) {
            if (pkItem->m_element.m_pObject != element.m_pObject)
                continue;
            if (pkItem->m_pkPrev)
                pkItem->m_pkPrev->m_pkNext = pkItem->m_pkNext;
            else
                m_pkHead = pkItem->m_pkNext;
            if (pkItem->m_pkNext)
                pkItem->m_pkNext->m_pkPrev = pkItem->m_pkPrev;
            else
                m_pkTail = pkItem->m_pkPrev;
            T kResult(pkItem->m_element);
            pkItem->m_element = T();
            m_kAllocator.Deallocate(pkItem);
            return kResult;
        }
        return T();
    }
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
};

template <class T> class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {
public:
    NiTListItem<T>* pSpareNode;
};

class NiNode;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiAVObject : public NiObject {
public:
    char pad10[0x108 - 0x10];
    unsigned __int64 m_uFlags;
    bool IsFadeNodeFlag() const { return ((m_uFlags >> 14) & 1) != 0; }
};

class NiNode : public NiAVObject {
public:
    char pad110[0x128 - 0x110];
    NiAVObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class BSLight;

class BSShaderPropertyLightData {
public:
    void RemoveLight(BSLight* apSSLight);
};

class BSFadeNode : public NiNode {
public:
    char pad138[0x140 - 0x138];
    BSShaderPropertyLightData kLightData;
};

class BSLight : public NiRefObject {
public:
    void ParseObjectRemove(NiNode* apNode);

    char pad10[0xc0 - 0x10];
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
};

// src: PC_PDB_2019 0x14285d8f0
void BSLight::ParseObjectRemove(NiNode* apNode)
{
    if (!apNode)
        return;
    if (apNode->IsFadeNodeFlag()) {
        BSFadeNode* pFade = apNode->IsFadeNode();
        if (pFade) {
            BSShaderPropertyLightData* pLightData = &pFade->kLightData;
            if (pLightData)
                pLightData->RemoveLight(this);
            BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
            FadeNodeListT<NiPointer<BSFadeNode> >& rList = lFadeNodeList;
            rList.Remove(pFade);
            return;
        }
    }
    for (unsigned int i = 0; i < apNode->m_usSize;) {
        NiAVObject* pChild = apNode->m_pBase[i++];
        if (pChild) {
            NiNode* pNode = pChild->IsNode();
            if (pNode)
                ParseObjectRemove(pNode);
        }
    }
}
}   // namespace ns_BSLight_ParseObjectRemove

// @f4 0x14285e770  bsshader/BSLight.cpp:1406
namespace ns_BSLight_UpdateGeometryForShadowLight_Recurse {
class NiNode;
class BSFadeNode;
class NiLight;



template<class T>
class NiPointer
{
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& other)
    {
        return *this = other.m_pObject;
    }
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

namespace DirectX {
struct __declspec(align(16)) XMFLOAT4X4A { float m[4][4]; }; // projection matrix
}


template<class T, class Owner>
struct NiTFlags
{
    T flags;
    bool GetBit(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal, m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};


class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class BSFadeNode : public NiNode {};


template<class T>
class NiTPointerAllocator : public BSPointerAllocator
{
public:
    unsigned int count;
};

template<class T>
struct NiTListItem
{
    NiTListItem* next;
    NiTListItem* previous;
    T element;
};

template<class Allocator, class T>
class NiTListBase
{
protected:
    typedef NiTListItem<T> Item;
    Item* head;
    Item* tail;
    Allocator allocator;
};

template<class Allocator, class T>
class NiTPointerListBase : public NiTListBase<Allocator, T>
{
public:
    void AddTail(const T& element)
    {
        Item* item = static_cast<Item*>(allocator.Allocate());
        item->element = element;
        item->next = 0;
        item->previous = tail;
        if (tail)
            tail->next = item;
        else
            head = item;
        tail = item;
        ++allocator.count;
    }
};

template<class T>
class FadeNodeListT : public NiTPointerListBase<NiTPointerAllocator<uint64_t>, T>
{
    NiTListItem<T>* initialItem; // inferred from the constructor
};

class BSLight : public NiRefObject
{
    float fLODDimmer, fLuminance;
    unsigned int usFrustumCull;
    DirectX::XMFLOAT4X4A kGoboProjection;
    NiMatrix3 kShapeRotation;
    NiPoint3A bPointPosition;
    float fCenterAndHalfExtents[6]; // center and half extents
    NiPointer<NiLight> spLight;
    FadeNodeListT<NiPointer<BSFadeNode> > lFadeNodeList;
    BSSpinLock FadeNodeListLock;
protected:
    void UpdateGeometryForShadowLight_Recurse(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x14285e770
void BSLight::UpdateGeometryForShadowLight_Recurse(NiAVObject* apObject)
{
    if (apObject->m_uFlags.GetBit(14) && apObject->IsFadeNode()) {
        BSAutoLock<BSSpinLock> lock(FadeNodeListLock);
        lFadeNodeList.AddTail(static_cast<BSFadeNode*>(apObject));
    } else if (apObject->IsNode()) {
        NiNode* node = static_cast<NiNode*>(apObject);
        unsigned int count = node->m_kChildren.m_usSize;
        for (unsigned int i = 0; i < count; ++i) {
            NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
            if (child)
                UpdateGeometryForShadowLight_Recurse(child);
        }
    }
}
}   // namespace ns_BSLight_UpdateGeometryForShadowLight_Recurse

// @f4 0x14285f3a0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:323
namespace ns_NiTPointerListBase_Remove_NiPointer {



template <class T> class NiTPointerAllocator : public BSPointerAllocator
{
};

typedef void* NiTListIterator;

template <class T> class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: Gamebryo (NiTListBase / NiTPointerListBase: a doubly linked list of pointers)
template <class TheAllocator, class T> class NiTListBase
{
public:
    NiTListIterator GetHeadPos() const { return m_pkHead; }
    const T& GetNext(NiTListIterator& kPos) const
    {
        const T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }

protected:
    struct AntiBloatAllocator : public TheAllocator
    {
        unsigned int m_uiCount;
    };

    void DeleteItem(NiTListItem<T>* pkItem)
    {
        pkItem->m_element = 0;
        m_kAllocator.Deallocate(pkItem);
    }

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    AntiBloatAllocator m_kAllocator;
};

template <class TheAllocator, class T> class NiTPointerListBase : public NiTListBase<TheAllocator, T>
{
public:
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();

        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = m_pkHead->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;

        T element = pkNode->m_element;
        DeleteItem(pkNode);
        m_kAllocator.m_uiCount--;
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = m_pkTail->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;

        T element = pkNode->m_element;
        DeleteItem(pkNode);
        m_kAllocator.m_uiCount--;
        return element;
    }

    T RemovePos(NiTListIterator& kPos)
    {
        NiTListItem<T>* pkNode = (NiTListItem<T>*)kPos;

        if (pkNode == m_pkHead)
        {
            kPos = pkNode->m_pkNext;
            return RemoveHead();
        }
        if (pkNode == m_pkTail)
        {
            kPos = 0;
            return RemoveTail();
        }

        NiTListItem<T>* pkPrev = pkNode->m_pkPrev;
        NiTListItem<T>* pkNext = pkNode->m_pkNext;
        kPos = pkNext;
        if (pkPrev)
            pkPrev->m_pkNext = pkNext;
        if (pkNext)
            pkNext->m_pkPrev = pkPrev;

        T element = pkNode->m_element;
        DeleteItem(pkNode);
        m_kAllocator.m_uiCount--;
        return element;
    }

    T Remove(const T& element);
};

// NiTPointerListBase::Remove: removes the first item equal to element and returns it (or element itself when absent).
// src: PC_PDB_2019 0x14285f3a0
template <class TheAllocator, class T> T NiTPointerListBase<TheAllocator, T>::Remove(const T& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}

template class NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode> >;
}   // namespace ns_NiTPointerListBase_Remove_NiPointer

// @f4 0x14285f730  gamebryo/corelibs/nimain/nitpointerlistbase.inl:100
namespace ns_NiTPointerListBase_RemoveHead_NiPointer {
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemoveHead
// src: PC_PDB_2019 0x14285f730
// src: Fallout 3 twin NiTPointerListBase::RemoveHead (f3_decomp staging/blk_00b60000_o2.cpp), CC0




template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class TheAllocator, class T>
class NiTListBase
{
public:
	class AntiBloatAllocator : public TheAllocator
	{
	public:
		unsigned int m_uiCount;
	};

	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	AntiBloatAllocator m_kAllocator;
};

template <class TheAllocator, class T>
class NiTPointerListBase : public NiTListBase<TheAllocator, T>
{
public:
	T RemoveHead();
	void DeleteItem(NiTListItem<T>* pkItem)
	{
		pkItem->m_element = 0;
		this->m_kAllocator.Deallocate(pkItem);
	}
};

template <class TheAllocator, class T>
T NiTPointerListBase<TheAllocator, T>::RemoveHead()
{
	NiTListItem<T>* pkNode = this->m_pkHead;
	this->m_pkHead = pkNode->m_pkNext;
	if (this->m_pkHead)
		this->m_pkHead->m_pkPrev = 0;
	else
		this->m_pkTail = 0;
	T element = pkNode->m_element;
	DeleteItem(pkNode);
	this->m_kAllocator.m_uiCount--;
	return element;
}

template NiPointer<BSFadeNode> NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode> >::RemoveHead();
}   // namespace ns_NiTPointerListBase_RemoveHead_NiPointer

// @f4 0x14285f7b0  bsshader/BSLight.h:99
namespace ns_FadeNodeListT_NiPointer_BSFadeNode_RemoveItem {


// src: PC_PDB_2019 (NiTListItem<T>)
template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

// src: PC_PDB_2019 (NiTPointerAllocator<T>)
template <class T>
class NiTPointerAllocator
{
public:
    struct AllocNode
    {
        AllocNode* m_pkNext;
        void* m_pkData;
        T m_element;
    };

    void Deallocate(void* apDel)
    {
        AllocNode* pNode = static_cast<AllocNode*>(apDel);
        pNode->m_pkNext = m_pkFreeList;
        m_pkFreeList = pNode;
    }

    AllocNode* m_pkFreeList;
};

// src: PC_PDB_2019 (NiTPointerListBase)
template <class TAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& arElement);
    T RemovePos(void*& akPos);

    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
    TAllocator m_kAllocator;
};

// src: PC_PDB_2019 0x14285f860
template <class TAllocator, class T>
T NiTPointerListBase<TAllocator, T>::RemovePos(void*& akPos)
{
    NiTListItem<T>* pItem = static_cast<NiTListItem<T>*>(akPos);
    if (!pItem)
        return T();

    if (pItem == m_pkHead)
    {
        m_pkHead = pItem->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
    }
    else if (pItem == m_pkTail)
    {
        m_pkTail = pItem->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
    }
    else
    {
        if (pItem->m_pkPrev)
            pItem->m_pkPrev->m_pkNext = pItem->m_pkNext;
        if (pItem->m_pkNext)
            pItem->m_pkNext->m_pkPrev = pItem->m_pkPrev;
    }

    akPos = pItem->m_pkNext;
    T kElement = pItem->m_element;
    pItem->m_element = 0;
    --m_uiCount;
    m_kAllocator.Deallocate(pItem);
    return kElement;
}

// src: PC_PDB_2019 0x14285f3a0
template <class TAllocator, class T>
T NiTPointerListBase<TAllocator, T>::Remove(const T& arElement)
{
    NiTListItem<T>* pItem = m_pkHead;
    while (pItem)
    {
        if (pItem->m_element == arElement)
        {
            if (pItem == m_pkHead)
            {
                m_pkHead = pItem->m_pkNext;
                if (m_pkHead)
                    m_pkHead->m_pkPrev = 0;
                else
                    m_pkTail = 0;
            }
            else if (pItem == m_pkTail)
            {
                m_pkTail = pItem->m_pkPrev;
                if (m_pkTail)
                    m_pkTail->m_pkNext = 0;
                else
                    m_pkHead = 0;
            }
            else
            {
                if (pItem->m_pkPrev)
                    pItem->m_pkPrev->m_pkNext = pItem->m_pkNext;
                if (pItem->m_pkNext)
                    pItem->m_pkNext->m_pkPrev = pItem->m_pkPrev;
            }

            T kResult = pItem->m_element;
            pItem->m_element = 0;
            --m_uiCount;
            m_kAllocator.Deallocate(pItem);
            return kResult;
        }
        pItem = pItem->m_pkNext;
    }
    return T();
}

// src: PC_PDB_2019 (NiTPointerList)
template <class T>
class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T>
{
};

// src: PC_PDB_2019 (FadeNodeListT)
template <class T>
class FadeNodeListT : public NiTPointerList<T>
{
public:
    void RemoveItem(BSFadeNode* apItem, void* akIterator);
};

// src: PC_PDB_2019 0x14285f7b0
template <>
void FadeNodeListT<NiPointer<BSFadeNode> >::RemoveItem(BSFadeNode* apItem, void* akIterator)
{
    if (akIterator != 0)
        RemovePos(akIterator);
    else
        Remove(apItem);
}
}   // namespace ns_FadeNodeListT_NiPointer_BSFadeNode_RemoveItem

// @f4 0x14285f950  gamebryo/corelibs/nimain/nitpointerlistbase.inl:124
namespace ns_NiTPointerListBase_RemoveTail_NiPointer {
// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode>>::RemoveTail
// src: PC_PDB_2019 0x14285f950
// src: New Vegas twin NiTPointerListBase::RemoveTail (fnv_decomp staging/blk_00c20000_od_ob1_variant.cpp), CC0




template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class TheAllocator, class T>
class NiTListBase
{
public:
	class AntiBloatAllocator : public TheAllocator
	{
	public:
		unsigned int m_uiCount;
	};

	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	AntiBloatAllocator m_kAllocator;
};

template <class TheAllocator, class T>
class NiTPointerListBase : public NiTListBase<TheAllocator, T>
{
public:
	T RemoveTail();
	void DeleteItem(NiTListItem<T>* pkItem)
	{
		pkItem->m_element = 0;
		this->m_kAllocator.Deallocate(pkItem);
	}
};

template <class TheAllocator, class T>
T NiTPointerListBase<TheAllocator, T>::RemoveTail()
{
	NiTListItem<T>* pkNode = this->m_pkTail;
	this->m_pkTail = pkNode->m_pkPrev;
	if (this->m_pkTail)
		this->m_pkTail->m_pkNext = 0;
	else
		this->m_pkHead = 0;
	T element = pkNode->m_element;
	DeleteItem(pkNode);
	this->m_kAllocator.m_uiCount--;
	return element;
}

template NiPointer<BSFadeNode> NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSFadeNode> >::RemoveTail();
}   // namespace ns_NiTPointerListBase_RemoveTail_NiPointer
