// Functions of shared/extradata/ExtraDataList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "NiObject.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "types/BGSLocation.h"
#include "types/BSMultiBoundRoom.h"

// @f4 0x140090390  shared/extradata/ExtraDataList.cpp:11113
namespace ns_ExtraDataList_SetLocation {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_HeadingTarget = 0x45,
    kExtraData_Location = 0x89
};



// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};


// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraLocation : public BSExtraData {
public:
    explicit ExtraLocation(BGSLocation* apLocation);
    virtual ~ExtraLocation();

    BGSLocation* pLocation;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetLocation(BGSLocation* apLoc);
};

// src: PC_PDB_2019 0x140090390
void ExtraDataList::SetLocation(BGSLocation* apLoc)
{
    ScopedMemoryContext context(94);
    if (apLoc) {
        ExtraLocation* pExtra = static_cast<ExtraLocation*>(ExtraDataList_GetExtraData(this, kExtraData_Location));
        if (pExtra) {
            pExtra->pLocation = apLoc;
        } else {
            AddExtra(new ExtraLocation(apLoc));
        }
    } else {
        RemoveExtra(kExtraData_Location);
    }
}
}   // namespace ns_ExtraDataList_SetLocation

// @f4 0x1400909d0  shared/extradata/ExtraDataList.cpp:11266
namespace ns_ExtraDataList_SetMultiBound {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_MultiBound = 0x5E
};




class BSMultiBound : public NiRefObject {};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraMultiBound : public BSExtraData {
public:
    ExtraMultiBound();
    virtual ~ExtraMultiBound();

    NiPointer<BSMultiBound> spMultiBound;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetMultiBound(BSMultiBound* apMultiBound);
};

// src: PC_PDB_2019 0x1400909d0
void ExtraDataList::SetMultiBound(BSMultiBound* apBound)
{
    ScopedMemoryContext context(94);
    if (apBound) {
        ExtraMultiBound* pExtra = static_cast<ExtraMultiBound*>(ExtraDataList_GetExtraData(this, kExtraData_MultiBound));
        if (pExtra) {
            pExtra->spMultiBound = apBound;
        } else {
            pExtra = new ExtraMultiBound();
            pExtra->spMultiBound = apBound;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_MultiBound);
    }
}
}   // namespace ns_ExtraDataList_SetMultiBound

// @f4 0x140090b40  shared/extradata/ExtraDataList.cpp:11301
namespace ns_ExtraDataList_SetOcclusionShape {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_OcclusionShape = 0x6d
};


// src: PC_PDB_2019 (class name)
class BSOcclusionShape : public NiRefObject {};


// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name and constructor).  Reasoned field.
class ExtraOcclusionShape : public BSExtraData {
public:
    ExtraOcclusionShape();
    virtual ~ExtraOcclusionShape();

    NiPointer<BSOcclusionShape> spData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetOcclusionShape(BSOcclusionShape* apPlane);
};

// src: PC_PDB_2019 0x140090b40
void ExtraDataList::SetOcclusionShape(BSOcclusionShape* apPlane)
{
    ScopedMemoryContext context(94);
    if (apPlane) {
        ExtraOcclusionShape* pExtra = static_cast<ExtraOcclusionShape*>(ExtraDataList_GetExtraData(this, kExtraData_OcclusionShape));
        if (pExtra) {
            pExtra->spData = apPlane;
        } else {
            ExtraOcclusionShape* pNew = new ExtraOcclusionShape();
            pNew->spData = apPlane;
            AddExtra(pNew);
        }
    } else {
        RemoveExtra(kExtraData_OcclusionShape);
    }
}
}   // namespace ns_ExtraDataList_SetOcclusionShape

// @f4 0x140090d30  shared/extradata/ExtraDataList.cpp:10530
namespace ns_ExtraDataList_SetPortal {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};
enum EXTRA_DATA_TYPE {
    kExtraData_Portal = 0x74
};




class BSPortal : public NiRefObject {};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraPortal : public BSExtraData {
public:
    ExtraPortal();
    virtual ~ExtraPortal();

    NiPointer<BSPortal> spPortal;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPortal(BSPortal* apPortal);
};

// src: PC_PDB_2019 0x140090d30
void ExtraDataList::SetPortal(BSPortal* apPortal)
{
    ScopedMemoryContext context(94);
    if (apPortal) {
        ExtraPortal* pExtra = static_cast<ExtraPortal*>(ExtraDataList_GetExtraData(this, kExtraData_Portal));
        if (pExtra) {
            pExtra->spPortal = apPortal;
        } else {
            pExtra = new ExtraPortal();
            pExtra->spPortal = apPortal;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_Portal);
    }
}
}   // namespace ns_ExtraDataList_SetPortal

// @f4 0x140090f20  shared/extradata/ExtraDataList.cpp:10562
namespace ns_ExtraDataList_SetRoom {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_HeadingTarget = 0x45,
    kExtraData_Room = 0x75
};



// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};



// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraRoom : public BSExtraData {
public:
    ExtraRoom();
    virtual ~ExtraRoom();

    NiPointer<BSMultiBoundRoom> spRoom;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* ExtraDataList_GetExtraData(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetRoom(BSMultiBoundRoom* apRoom);
};

// src: PC_PDB_2019 0x140090f20
void ExtraDataList::SetRoom(BSMultiBoundRoom* apRoom)
{
    ScopedMemoryContext context(94);
    if (apRoom) {
        ExtraRoom* pExtra = static_cast<ExtraRoom*>(ExtraDataList_GetExtraData(this, kExtraData_Room));
        if (pExtra) {
            pExtra->spRoom = apRoom;
        } else {
            pExtra = new ExtraRoom();
            pExtra->spRoom = apRoom;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_Room);
    }
}
}   // namespace ns_ExtraDataList_SetRoom
