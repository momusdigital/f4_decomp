// src: PC_PDB_2019 0x140e9eca0 (function name, parameter and local names)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSIMPLELIST_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "shared/BGSEquipIndex.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BGSObjectInstance.h"
#include "types/AMMO_DATA.h"
#include "shared/HandleManager.h"

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts,
// virtual slots and template arguments of the stand-in types; template parameter names are ours as
// listed in the note; untouched ranges are gaps named by their offset)

class BipedAnim;
class NiAVObject;
class NiCamera;
class NiNode;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class TBO_InstanceData;

// src: PDB 1.10.155 (the handle instance for this reference type; its copy constructor written
// here member-wise)
template <>
class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) { iBits = arOther.iBits; }
};

// the invalid reference handle (src: PDB 1.10.155), a .rdata handle with no name in the shared map beyond its address
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
__forceinline void* operator new(size_t aSize) // the allocation is inlined at its call site, as in the game
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PDB 1.10.155 (enumeration, the enumerators)
enum ITEM_REMOVE_REASON
{
    IRR_NONE = 0,
    IRR_STEALING = 1,
    IRR_SELLING = 2,
    IRR_DROPPING = 3,
    IRR_STORE_IN_CONTAINER = 4,
    IRR_STORE_IN_TEAMMATE = 5
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum REMOVE_TYPE
{
    REMOVE_TYPE_NONE = 0,
    REMOVE_TYPE_STOLEN = 1,
    REMOVE_TYPE_CONSUMED = 2,
    REMOVE_TYPE_SCRIPT = 3,
    REMOVE_TYPE_DROPPED = 4,
    REMOVE_TYPE_GIVEN = 5,
    REMOVE_TYPE_PUT_IN_CONTAINER = 6,
    REMOVE_TYPE_COUNT = 7
};


// a .data global with no name in the shared map: the default equip index (BGSEquipIndex_DEFAULT, src: PDB 1.10.155)
extern const BGSEquipIndex BGSEquipIndex_DEFAULT;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount, QRefCount,
// IsHandleValid, QHandleEntryIndex, ClearHandleEntryIndex and SetHandleEntryIndex; the low ten bits
// of the count are handle references, the bits from eleven up the handle entry index; a private
// stand-in because the shared header declares no QRefCount or QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QRefCount() const { return m_uiRefCount & 0x3ff; }
    bool IsHandleValid() const { return QRefCount() != 0; }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
    void ClearHandleEntryIndex();
    void SetHandleEntryIndex(unsigned int auiIndex);
};

// src: PDB 1.10.155 (the destructor, the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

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

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = rentry.spPointer.getPtr();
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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructors and their parameters)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle()
    {
        if (getPtr() && !getPtr()->QRefCount())
            return BSUntypedPointerHandle_21_5_hNull;
        return Manager::CreateHandle(getPtr());
    }
};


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



// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add, Clear with its parameter and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    template <class TElement, class TAllocator>
    bool CopyTo(BSTArray<TElement, TAllocator>& arDestArray) const;

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x141b11be0 (Deallocate); src: PDB 1.10.155 (members, Initialize, QAllocSize and QBuffer, with the bodies of the
// game's own copies)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, the constructor, QAllocSize, QBuffer and Deallocate); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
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
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 0x140ba7c70 (the assignment of a pointer); src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};


// src: PDB 1.10.155 (member)
class NiPoint4
{
public:
    float m_pt[4];
};


// src: PDB 1.10.155 (base, constructors with their parameters, the pad member; a private stand-in
// until include/ has the constructors)
class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs.x, arRhs.y, arRhs.z) {}
    NiPoint3A(float fX, float fY, float fZ) : NiPoint3(fX, fY, fZ) {}
    unsigned char unknown00C[0x4];
};


// src: PDB 1.10.155 (member, the point-times-matrix operator with its parameter)
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        NiPoint3A result;
        result.x = m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z;
        result.y = m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z;
        result.z = m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z;
        return result;
    }

    NiPoint4 m_pEntry[3];
};


// src: PDB 1.10.155 (members, the size)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 00
    NiPoint3 m_Translate;    // 30
    float m_fScale;          // 3C
};


class NiUpdateData;

// src: PDB 1.10.155 (members, the size, Update)
class NiAVObject
{
public:
    void Update(NiUpdateData& arData);

    uint8_t unknown000[0x30];
    NiTransform m_kLocal;        // 30
    NiTransform m_kWorld;        // 70
    NiBound m_kWorldBound;       // B0
    uint8_t unknown0C0[0x120 - 0xC0];
};

// src: PDB 1.10.155 0x1400d2800 (the constructor, with its parameters); src: PDB 1.10.155 (class and members)
class NiUpdateData
{
public:
    NiUpdateData(float aTime, unsigned int aFlags)
        : fTime(aTime), pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0)
    {
    }

    void SetCamera(NiCamera* apCamera) { pCamera = apCamera; }

    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PDB 1.10.155 (base TESForm)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base TESObject, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};


// src: PDB 1.10.155 (bases, the destructor in slot 0, RemoveItem in slot 109, Get3D in slots 139 and
// 140, GetBiped in slots 161 and 162, IsDead in slot 192, the members, the size, 0x110, GetHandle,
// GetHasOwner, SetOwner, GetInventoryObjectCount, SetLocationOnReference, SetCenterOnCreation and
// GetWeightInContainer with their parameters; the other slots by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    struct RemoveItemData
    {
        RemoveItemData(TESBoundObject* apObject, int aiNumber, ITEM_REMOVE_REASON aeReason, unsigned int auiStackID,
                       TESObjectREFR* apOtherCont, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
            : pObject(apObject), iNumber(aiNumber), eReason(aeReason), pOtherContainer(apOtherCont), pDropLoc(apDropLoc),
              pRotate(apRotate)
        {
            if (auiStackID != 0xffffffff) StackDataA.Add(auiStackID);
        }

        BSTSmallArray<unsigned int, 4> StackDataA;  // 00
        TESBoundObject* pObject;                    // 20
        int iNumber;                                // 28
        ITEM_REMOVE_REASON eReason;                 // 2C
        TESObjectREFR* pOtherContainer;             // 30
        const NiPoint3* pDropLoc;                   // 38
        const NiPoint3* pRotate;                    // 40
    };

    virtual ~TESObjectREFR();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknownVirtual030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknownVirtual0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RemoveItem(TESObjectREFR::RemoveItemData& arData);
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped() const;
    virtual const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& GetBiped(bool abFirstPerson) const;
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle()
    {
        if (this && !QRefCount())
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    bool GetHasOwner() const;
    void SetOwner(TESForm* apOwner);
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    void SetLocationOnReference(const NiPoint3& arPoint);
    void SetCenterOnCreation(bool abVal);
    float GetWeightInContainer();

    uint8_t unknown030[0xB8 - 0x30];
    TESObjectCELL* pParentCell;    // B8
    struct Data
    {
        uint8_t unknown000[0x10];
        NiPoint3 Location;         // 10
        uint8_t unknown01C[0x14];
    } data;                       // C0
    uint8_t unknown0F0[0x20];
};

// src: PDB 1.10.155 (member)
class TESObjectCELL
{
public:
    static bool CheckNeedLootBag();
    TESObjectREFR* GetLootBag();
    TESObjectREFR* CreateLootBagAtRef(TESObjectREFR* apRef);
    TESForm* GetOwner() const;
};

// src: PDB 1.10.155 (member)
class BGSProjectile;


// src: PDB 1.10.155 (base, data, the size, 0x1B0)
class TESAmmo : public TESBoundObject
{
public:
    uint8_t unknown068[0x160 - 0x68];
    AMMO_DATA data;                // 160
    uint8_t unknown178[0x1B0 - 0x178];
};

// src: PDB 1.10.155 (base TESBoundObject)
class TESNPC : public TESBoundObject
{
};


// src: PDB 1.10.155 (bases, PlayPickUpSound in slot 198, DropObject in slot 235, the size, 0x490, and
// the methods with their parameters)
class Actor : public TESObjectREFR
{
public:
    virtual void PlayPickUpSound(TESBoundObject* apObject, bool abSound, bool abAlternate);
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject,
                                                         BSTSmallArray<unsigned int, 4>* apStackDataA, int aiNumber,
                                                         const NiPoint3* apPoint, const NiPoint3* apRotate);

    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const;
    void SetCurrentAmmoCount(BGSEquipIndex aEquipIndex, unsigned int auiCount);
    bool EquipAmmo(BGSEquipIndex aEquipIndex);
    void AdjustArrowsInQuiver(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>& aspBiped,
                              BGSEquipIndex aEquipIndex, NiNode* apQuiverBone);
    TESNPC* GetNPC() const;

    uint8_t unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (bases, PlayPickUpSound and DropObject as overrides, AddPlayerRemoveItemEvent with
// its parameters, the DroppedRefList member, the size, 0xE10)
class PlayerCharacter : public Actor
{
public:
    void PlayPickUpSound(TESBoundObject* apObject, bool abSound, bool abAlternate) override;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DropObject(const BGSObjectInstance& arObject,
        BSTSmallArray<unsigned int, 4>* apStackDataA, int aiNumber, const NiPoint3* apPoint,
        const NiPoint3* apRotate) override;

    void AddPlayerRemoveItemEvent(TESObject* pObject, TESObjectREFR* apRef, TESObjectREFR* apOwner, REMOVE_TYPE aeType);

    uint8_t unknown490[0x880 - 0x490];
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > DroppedRefList;    // 880
    uint8_t unknown890[0xE10 - 0x890];
};

// src: PDB 1.10.155 (Enable with its parameters)
class bhkWorld
{
public:
    static bool Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
};

// src: PDB 1.10.155 (ResetSim with its parameter)
class bhkNPCollisionObject
{
public:
    static void ResetSim(NiAVObject* apObject, bool);
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

// Drops the object: into the cell's loot bag when there is one, otherwise onto the floor, adjusting
// the equipped ammo along the way; the dropped reference's handle is returned.
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlayerCharacter::DropObject(const BGSObjectInstance& arObject,
    BSTSmallArray<unsigned int, 4>* apStackDataA, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate)
{
    TESObjectCELL* pCell = pParentCell; // read again after the loot-bag calls; without it the cell is reloaded at each use
    if (TESObjectCELL::CheckNeedLootBag() && pCell)
    {
        TESObjectREFR* pLootBag = pCell->GetLootBag();
        if (!pLootBag)
            pLootBag = pCell->CreateLootBagAtRef(this);


        if (pLootBag)
        {
            TESObjectREFR::RemoveItemData data(static_cast<TESBoundObject*>(arObject.pObject), aiNumber,
                                               IRR_STORE_IN_CONTAINER, 0xffffffff, pLootBag, 0, 0);
            if (apStackDataA)
                apStackDataA->CopyTo(data.StackDataA);
            RemoveItem(data);
            return BSUntypedPointerHandle_21_5_hNull;
        }
    }

    TESAmmo* pCurrentAmmo = GetCurrentAmmo(BGSEquipIndex_DEFAULT);

    TESObjectREFR::RemoveItemData data(static_cast<TESBoundObject*>(arObject.pObject), aiNumber, IRR_DROPPING,
                                       0xffffffff, 0, apPoint, apRotate);
    if (apStackDataA)
        apStackDataA->CopyTo(data.StackDataA);

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spobjREFR(RemoveItem(data));

    if (spobjREFR)
    {
        if (!spobjREFR->GetHasOwner())
        {
            TESObjectCELL* pOwnerCell = pPlayer_2->pParentCell; // Q14: the player's parent cell, kept for the bytes (the PDB lists no such local); 1233 B with it (exact), 1233 B without it with 2 bytes differing
            if (pOwnerCell->GetOwner())
                spobjREFR->SetOwner(pPlayer_2->GetNPC());
        }


        TESAmmo* pAmmo = GetCurrentAmmo(BGSEquipIndex_DEFAULT);
        if (pAmmo && pAmmo == arObject.pObject &&  pAmmo->data.uiHealth == 0 )
        {
            unsigned int uiCount = GetInventoryObjectCount(static_cast<TESBoundObject*>(arObject.pObject));
            unsigned int uiAmmoCount = GetCurrentAmmoCount(BGSEquipIndex_DEFAULT);
            SetCurrentAmmoCount(BGSEquipIndex_DEFAULT, uiAmmoCount < uiCount ? uiAmmoCount : uiCount);
            AdjustArrowsInQuiver(GetBiped(false), BGSEquipIndex_DEFAULT, 0);
        }
        else if ( pCurrentAmmo && !pAmmo )
        {
            EquipAmmo(BGSEquipIndex_DEFAULT);
        }

        NiAVObject* pObject3D = spobjREFR->Get3D();
        if (pObject3D)
        {
            bhkWorld::Enable(pObject3D, false, true, true);

            NiUpdateData UpdateData(0.0f, 0);
            pObject3D->Update(UpdateData);

            bhkWorld::Enable(pObject3D, true, true, true);

            NiPoint3 location = spobjREFR->data.Location;
            location += location - pObject3D->m_kWorldBound.m_kCenter;

            spobjREFR->SetLocationOnReference(location);

            bhkNPCollisionObject::ResetSim(pObject3D, true);
        }
        else
        {
            unsigned int uiHandle = spobjREFR->GetHandle().iBits; // read again after the allocation call below
            if (uiHandle)
            {
                if (DroppedRefList.m_item.iBits)
                {
                    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >* pNode =
                        new BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >(DroppedRefList.m_item);
                    pNode->m_pkNext = DroppedRefList.m_pkNext;
                    DroppedRefList.m_pkNext = pNode;
                }
                DroppedRefList.m_item.iBits = uiHandle;
            }

            spobjREFR->SetCenterOnCreation(true);
        }

        if (!pPlayer_2->IsDead(false))
            PlayPickUpSound(static_cast<TESBoundObject*>(arObject.pObject), false, false);

        AddPlayerRemoveItemEvent(static_cast<TESObject*>(arObject.pObject), spobjREFR.getPtr(), pPlayer_2.getPtr(),
                                 REMOVE_TYPE_DROPPED);
    }

    GetWeightInContainer();
    return spobjREFR.GetHandle();
}
