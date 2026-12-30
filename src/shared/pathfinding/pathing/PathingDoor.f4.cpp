// Functions of shared/pathfinding/pathing/PathingDoor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "TESFileContainer.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include "shared/IBSTCreator.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingDoor.h"
#include "types/TESObjectCELL.h"

// @f4 0x140777940  shared/pathfinding/pathing/PathingDoor.cpp:46
namespace ns_PathingDoor_ctor {
// src: PC_PDB_2019 0x140777940 (PathingDoor::PathingDoor, Shared/Pathfinding/Pathing/PathingDoor.cpp)

class BSPathingLocation
{
public:
    BSPathingLocation();

    void SetDoorLocation() { uFlags |= 2; }

    char data[0x2a];
    uint8_t uFlags;  // 2a
    char tail[0x5];
};

class __declspec(novtable) BSPathingDoor
{
public:
    BSPathingDoor() : uiRefCount(0) {}
    virtual ~BSPathingDoor();

    uint32_t uiRefCount;  // 08
};

struct ObjectRefHandle
{
    ObjectRefHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

class PathingDoor : public BSPathingDoor
{
public:
    PathingDoor();
    virtual ~PathingDoor();

    uint32_t DoorID;                     // 10
    ObjectRefHandle hDoor;               // 14
    BSPathingLocation ThisSideDoorLoc;   // 18
    BSPathingLocation OtherSideDoorLoc;  // 48
};

PathingDoor::PathingDoor() : DoorID(0)
{
    ThisSideDoorLoc.SetDoorLocation();
    OtherSideDoorLoc.SetDoorLocation();
}
}   // namespace ns_PathingDoor_ctor

// @f4 0x1407779e0  shared/pathfinding/pathing/PathingDoor.cpp:61
namespace ns_PathingDoor_ctor_uint {
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};


template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
private:
    Handle handle;
};


template <class T>
class BSTArray;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
private:
    T* pPtr;
};

class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    void SetDoorLocation() { flags |= 2; }

private:
    NiPoint3 location;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<const BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

class PathingDoor : public BSPathingDoor {
public:
    PathingDoor(uint32_t doorID);
    virtual ~PathingDoor();

private:
    uint32_t DoorID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
    BSPathingLocation ThisSideDoorLoc;
    BSPathingLocation OtherSideDoorLoc;
};

// src: PC_PDB_2019 0x1407779e0
PathingDoor::PathingDoor(uint32_t aDoorID) : DoorID(aDoorID)
{
    ThisSideDoorLoc.SetDoorLocation();
    OtherSideDoorLoc.SetDoorLocation();
}
}   // namespace ns_PathingDoor_ctor_uint

// @f4 0x140777b30  shared/pathfinding/pathing/PathingDoor.cpp:128
namespace ns_PathingDoor_IsOpen {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == BSUntypedPointerHandle_21_5_hNull)
            hDoor = GetHandle(AsReference(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777b30
bool PathingDoor::IsOpen() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spdoor = GetReference(QDoorHandle());
    if (spdoor)
        bResult = BGSOpenCloseForm::GetOpenState(spdoor) == BGSOpenCloseForm::OPEN_STATE_OPEN;
    return bResult;
}
}   // namespace ns_PathingDoor_IsOpen

// @f4 0x140777c10  shared/pathfinding/pathing/PathingDoor.cpp:143
namespace ns_PathingDoor_IsClosed {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == BSUntypedPointerHandle_21_5_hNull)
            hDoor = GetHandle(AsReference(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777c10
bool PathingDoor::IsClosed() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spdoor = GetReference(QDoorHandle());
    if (spdoor)
        bResult = BGSOpenCloseForm::GetOpenState(spdoor) == BGSOpenCloseForm::OPEN_STATE_CLOSED;
    return bResult;
}
}   // namespace ns_PathingDoor_IsClosed

// @f4 0x140777cf0  shared/pathfinding/pathing/PathingDoor.cpp:158
namespace ns_PathingDoor_IsOpening {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == BSUntypedPointerHandle_21_5_hNull)
            hDoor = GetHandle(AsReference(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777cf0
bool PathingDoor::IsOpening() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spdoor = GetReference(QDoorHandle());
    if (spdoor)
        bResult = BGSOpenCloseForm::GetOpenState(spdoor) == BGSOpenCloseForm::OPEN_STATE_OPENING;
    return bResult;
}
}   // namespace ns_PathingDoor_IsOpening

// @f4 0x140777dd0  shared/pathfinding/pathing/PathingDoor.cpp:173
namespace ns_PathingDoor_IsClosing {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

inline TESObjectREFR* AsReference(TESForm* apForm)
{
    if (!apForm)
        return 0;
    return apForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(apForm) : 0;
}

// The handle of a reference: none for a reference nothing holds any more.
inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->m_uiRefCount & 0x3FF) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class Pathing
{
public:
    TESForm* GetFormByNumericID(unsigned int auiID) const;
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // the pathing singleton

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE
    {
        OPEN_STATE_NONE = 0,
        OPEN_STATE_OPEN = 1,
        OPEN_STATE_OPENING = 2,
        OPEN_STATE_CLOSED = 3,
        OPEN_STATE_CLOSING = 4
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

class PathingDoor
{
public:
    virtual ~PathingDoor();
    virtual bool IsOpen() const;
    virtual bool IsClosed() const;
    virtual bool IsOpening() const;
    virtual bool IsClosing() const;

    // The door's handle, made from its form id the first time it is needed.
    BSPointerHandle<TESObjectREFR> QDoorHandle() const
    {
        if (hDoor == BSUntypedPointerHandle_21_5_hNull)
            hDoor = GetHandle(AsReference(BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(uiFormID)));
        return hDoor;
    }

    void* unk08;
    unsigned int uiFormID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
};

// src: PC_PDB_2019 0x140777dd0
bool PathingDoor::IsClosing() const
{
    bool bResult = true;
    NiPointer<TESObjectREFR> spdoor = GetReference(QDoorHandle());
    if (spdoor)
        bResult = BGSOpenCloseForm::GetOpenState(spdoor) == BGSOpenCloseForm::OPEN_STATE_CLOSING;
    return bResult;
}
}   // namespace ns_PathingDoor_IsClosing

// @f4 0x140777eb0  shared/pathfinding/pathing/PathingDoor.cpp:204
namespace ns_PathingDoor_GetThisSideDoorLoc {
class TESWorldSpace;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: a written-out copy constructor; with the implicit one the made handle is not passed through a stack
    // temporary and the null-handle path is laid out differently.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESObjectREFR;

// src: PC_PDB_2019 0x14047fc40 (TESObjectREFR::GetLinkedDoorTeleportRotation)
const NiPoint3& TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR* apRef);

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;                       // src: PC_PDB_2019 0x14040f290

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000a8a0
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (the handle of a reference; a reference nobody holds yet gets the null handle)
inline BSPointerHandle<TESObjectREFR> GetRefHandle(TESObjectREFR* apRef)
{
    if (apRef && apRef->QRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSPathingLocation, 0x30 bytes)
class BSPathingLocation
{
public:
    // src: PC_PDB_2019 0x1424891c0
    ~BSPathingLocation();
    // src: PC_PDB_2019 0x1424891f0
    BSPathingLocation& operator=(const BSPathingLocation& akOther);

    NiPoint3 Location;              // 00
    const BSNavmeshInfo* pNavMesh;           // 10
    const void* pNavMeshes;         // 18
    BSPathingCell* spCell;                   // 20
    unsigned short usTriangle;      // 28
    unsigned char uiFlags;          // 2a
    unsigned char uiClientData;     // 2b
};

// src: PC_PDB_2019 (Pathing)
class Pathing
{
public:
    // src: PC_PDB_2019 0x14076c940
    TESForm* GetFormByNumericID(unsigned int auiID) const;
    // src: PC_PDB_2019 0x140768860
    BSPathingLocation MakePathingLocation(const NiPoint3& akPoint, TESObjectCELL* apCell, TESWorldSpace* apWorld);
};

// src: PC_PDB_2019 (Pathing::pinstanceS)
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;


// src: PC_PDB_2019 (PathingDoor, 0x78 bytes; GetThisSideDoorLoc is virtual function slot 10)
class PathingDoor : public BSPathingDoor
{
public:
    virtual bool GetThisSideDoorLoc(BSPathingLocation& arRetLocation) const;

    unsigned int DoorID;                                    // 10
    // The handle and the location are filled in on first use, also from const callers.
    mutable BSPointerHandle<TESObjectREFR> hDoor;           // 14
    mutable BSPathingLocation ThisSideDoorLoc;              // 18
    BSPathingLocation OtherSideDoorLoc;                     // 48
};

// src: PC_PDB_2019 0x140777eb0
bool PathingDoor::GetThisSideDoorLoc(BSPathingLocation& arRetLocation) const
{
    // Flag 2 marks a location that still has to be worked out from the door reference.
    // Q14: written as a '<= 0' comparison; '!(uiFlags & 2)' or '== 0' compiles to a shift, not and mask instead of
    // the test and setbe.
    bool bResult = (ThisSideDoorLoc.uiFlags & 2) <= 0;
    if (!bResult)
    {
        // No handle yet: find the door reference by its pathing form id and make one.
        if (hDoor.m_handle.m_handle == BSUntypedPointerHandle_21_5_hNull.m_handle.m_handle)
        {
            TESForm* pForm = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(DoorID);
            TESObjectREFR* pDoor = 0;
            // Q14: the reference type test is a conditional inside the null test; one combined 'if' merges the two
            // tests and drops the second null test before the handle is made.
            if (pForm)
                pDoor = pForm->cFormType == 0x40 ? static_cast<TESObjectREFR*>(pForm) : 0;
            hDoor = GetRefHandle(pDoor);
        }
        // Look the door up by a copy of its handle.
        // Q14: the handle is copied into a local first; looked up through the member directly, the copy is made
        // in another place and the stack slots differ.
        BSPointerHandle<TESObjectREFR> hCopy = hDoor;
        // Q14: the lookup goes through LookupRefByHandle and a second holder that owns the reference; one owning
        // holder handed straight to GetSmartPointer keeps the pointer in other registers and stack slots.
        BSScopedHandleRef<TESObjectREFR> spdoor(LookupRefByHandle(hCopy));
        if (spdoor)
        {
            // Build the pathing location of the door's teleport point in its cell and worldspace.
            // Q14: the pathing instance and the cell are read into locals before the worldspace call; passed
            // inline they are read after the calls and fewer registers are saved.
            Pathing* pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
            TESObjectCELL* pCell = spdoor->parentCell;
            TESWorldSpace* pWorld = spdoor->GetWorldSpace();
            ThisSideDoorLoc = pPathing->MakePathingLocation(TESObjectREFR_GetLinkedDoorTeleportPosition(spdoor), pCell, pWorld);
            bResult = true;
        }
    }
    arRetLocation = ThisSideDoorLoc;
    return bResult;
}
}   // namespace ns_PathingDoor_GetThisSideDoorLoc

// @f4 0x140778630  shared/pathfinding/pathing/PathingDoor.cpp:328
namespace ns_PathingDoor_GetOtherSideDoor {
template<class Interface> class BSPointerHandleSmartPointer;
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    enum {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle() : m_uiHandle(0) {}

    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : m_uiHandle(rhs.m_uiHandle) {}
    unsigned int m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};




class TESObjectREFR;

class DoorTeleportData {
public:
    unsigned long long uiUnknown00;         // meaning unknown
    BSPointerHandle<TESObjectREFR> linkedDoor;  // 0x08 (name is a guess)
};

class TESFileArray;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    DoorTeleportData* GetTeleport() const;
};
extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;


// One slot of the global reference handle table (names are guesses).
struct HandleEntry {
    unsigned int iBits;             // 0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;     // 0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.m_uiHandle;
        if (iHandle) {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        } else {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

inline BSPointerHandle<TESObjectREFR> TESObjectREFR::GetHandle()
{
    if (this && !(m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
}

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRSmartPointer;

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};
class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int id) const;
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing; // pinstanceS

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) pPtr->IncRefCount(); }
    ~BSTSmartPointer() { if (pPtr) pPtr->DecRefCount(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) {
        T* old = pPtr;
        if (rhs.pPtr) rhs.pPtr->IncRefCount();
        pPtr = rhs.pPtr;
        if (old) old->DecRefCount();
        return *this;
    }
    T* pPtr;
};

class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    void IncRefCount() { _InterlockedIncrement(&m_refCount); }
    void DecRefCount() { if (!_InterlockedDecrement(&m_refCount)) delete this; }
    long m_refCount; // name inferred
};

class PathingDoor : public BSPathingDoor {
public:
    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    PathingDoor(unsigned int id);
    virtual bool GetOtherSideDoor(BSTSmartPointer<BSPathingDoor>& aspOutMatchingDoor) const;
    unsigned int DoorID;
    mutable BSPointerHandle<TESObjectREFR> hDoor;
    BSPathingLocation ThisSideDoorLoc, OtherSideDoorLoc;
};

// src: PC_PDB_2019 0x140778630
bool PathingDoor::GetOtherSideDoor(BSTSmartPointer<BSPathingDoor>& aspOutMatchingDoor) const
{
    bool found = false;
    if (hDoor.m_uiHandle == BSUntypedPointerHandle_21_5_hNull.m_uiHandle) {
        TESForm* form = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(DoorID);
        TESObjectREFR* ref = 0;
        if (form)
            ref = form->cFormType == 0x40 ? static_cast<TESObjectREFR*>(form) : 0;
        hDoor = ref->GetHandle();
    }
    TESObjectREFRSmartPointer spdoor(hDoor);
    if (spdoor) {
        DoorTeleportData* teleport = spdoor->GetTeleport();
        TESObjectREFRSmartPointer spotherDoor(teleport ? BSPointerHandle<TESObjectREFR>(teleport->linkedDoor)
                                                      : BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle_21_5_hNull));
        if (spotherDoor) {
            BSTSmartPointer<BSPathingDoor> matchingDoor(new PathingDoor(spotherDoor->iFormID));
            aspOutMatchingDoor = matchingDoor;
            found = true;
        }
    }
    return found;
}
}   // namespace ns_PathingDoor_GetOtherSideDoor

// @f4 0x1407788a0  shared/pathfinding/pathing/PathingDoor.cpp:366
namespace ns_PathingDoor_PrintDebugText {
// src: PC_PDB_2019 0x1407788a0

template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle == arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The null handle (runtime-initialized).
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t QRefCount() const { return m_uiRefCount & 0x3FF; }
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};



template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPtr);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetDisplayFullName() const; // slot 0x3a

    TESFileArray* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Pathing {
public:
    TESForm* GetFormByNumericID(unsigned int auiFormID) const;

};

// Pathing singleton instance (runtime-initialized).
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

int FormatTextBuffer(char* apBuffer, size_t aBufferSize, const char* apFormat, ...);



class PathingDoor : public BSPathingDoor {
public:
    virtual void PrintDebugText(char* apDebugText, int aiMaxSize) const;

    __forceinline const ObjectRefHandle& GetDoorHandle() const; // inlined in the game

    unsigned int DoorID;                              // +0x10
    mutable ObjectRefHandle hDoor;                    // +0x14
    BSPathingLocation ThisSideDoorLoc;                // +0x18
    BSPathingLocation OtherSideDoorLoc;               // +0x48
};

template <class T>
__forceinline BSPointerHandle<T> MakeHandle(T* apPtr) {
    if (apPtr && apPtr->QRefCount() == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPtr);
}

const ObjectRefHandle& PathingDoor::GetDoorHandle() const {
    if (hDoor == BSUntypedPointerHandle_21_5_hNull) {
        TESForm* pForm = BSTSingletonSDMBase_pinstanceS_Pathing->GetFormByNumericID(DoorID);
        TESObjectREFR* pRef = nullptr;
        if (pForm) {
            pRef = (pForm->cFormType == 0x40) ? static_cast<TESObjectREFR*>(pForm) : nullptr;
        }
        hDoor = MakeHandle(pRef);
    }
    return hDoor;
}

void PathingDoor::PrintDebugText(char* apDebugText, int aiMaxSize) const {
    ObjectRefHandle hHandle = GetDoorHandle();
    NiPointer<TESObjectREFR> spdoor;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hHandle, spdoor);
    if (spdoor) {
        unsigned int uiFormID = spdoor->iFormID;
        FormatTextBuffer(apDebugText, aiMaxSize, "%s(%08x)", spdoor->GetDisplayFullName(), uiFormID);
    } else {
        FormatTextBuffer(apDebugText, aiMaxSize, "<Unknown Door>");
    }
}
}   // namespace ns_PathingDoor_PrintDebugText

// @f4 0x1407795e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_PathingDoor_BSPathingDoor_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class BSPathingLocation;
extern void BSPathingLocation_ctor(BSPathingLocation*);

class BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation() { BSPathingLocation_ctor(this); }
    ~BSPathingLocation();
    void SetUnused() { uiFlags |= 2; }
};

struct BSIntrusiveRefCounted {
    mutable unsigned refCount;
    BSIntrusiveRefCounted() : refCount(0) {}
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

class PathingDoor : public BSPathingDoor {
    unsigned DoorID, hDoor;
    BSPathingLocation ThisSideDoorLoc, OtherSideDoorLoc;
public:
    PathingDoor() : DoorID(0), hDoor(0) {
        ThisSideDoorLoc.SetUnused();
        OtherSideDoorLoc.SetUnused();
    }
    virtual ~PathingDoor();
};


template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1407795e0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BSPathingDoor* BSTDerivedCreator<PathingDoor, BSPathingDoor>::Create() const;
}   // namespace ns_BSTDerivedCreator_PathingDoor_BSPathingDoor_Create
