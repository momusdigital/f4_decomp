// Functions of shared/ai/BGSPackageData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IAIWorldLocation.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BGSNamedPackageData.h"
#include "types/AIWorldLocationContext.h"

// @f4 0x1406a9970  shared/ai/BGSPackageData.cpp:65
namespace ns_BGSPackageDataRefOLD_AllocateLocation {
extern __declspec(thread) unsigned int etMemContextS;
extern const float fAIDistanceRadiusMinLocation_uValue_str;

enum MEM_CONTEXT { kPackageLocationMemory = 0x70 };

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT context, bool, const char*, int) : previous(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previous; }

private:
    unsigned int previous;
};


template <class T> class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle* handle, NiPointer<TESObjectREFR>& result);

inline NiPointer<TESObjectREFR> GetSmartPointer(ObjectRefHandle handle)
{
    NiPointer<TESObjectREFR> reference;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, reference);
    return reference;
}


class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
    static BGSAIWorldLocationRefRadius* Allocate(const NiPointer<TESObjectREFR>& reference, float radius);
};

class BGSPackageDataRefOLD {
public:
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext& context) const;

private:
    unsigned char packageData[0x18 - sizeof(void*)];
    ObjectRefHandle target;
};

// src: PC_PDB_2019 0x1406a9970
const IAIWorldLocation* BGSPackageDataRefOLD::AllocateLocation(AIWorldLocationContext&) const
{
    AutoMemContext context(kPackageLocationMemory, false, __FILE__, __LINE__);
    const NiPointer<TESObjectREFR> spRef = GetSmartPointer(target);
    const IAIWorldLocation* location = nullptr;
    if (spRef.get())
        location = BGSAIWorldLocationRefRadius::Allocate(spRef, fAIDistanceRadiusMinLocation_uValue_str);
    return location;
}
}   // namespace ns_BGSPackageDataRefOLD_AllocateLocation

// @f4 0x1406a9ac0  shared/ai/BGSPackageData.cpp:99
struct HandleRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct Reference
{
    char pad00[0x20];
    HandleRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    SmartPtr() throw() : ptr(0) {}
    ~SmartPtr() throw()
    {
        Reference* p = ptr;
        if (p)
        {
            HandleRefObject* o = &p->handleRefObject;
            if (((_InterlockedExchangeAdd(&o->count, -1) - 1) & 0x3ff) == 0)
                o->DeleteThis();
        }
    }
    Reference* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);

class Pkg
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool BGSPackageDataRefOLD_IsValidTarget(void* unused, Reference* target);   // slot 7

    uint32_t pad08, pad0c, pad10, pad14;
    uint32_t handle;                    // 0x18
};

bool Pkg::BGSPackageDataRefOLD_IsValidTarget(void* unused, Reference* target)
{
    SmartPtr sp;
    uint32_t h = handle;
    ResolveHandle(&h, sp);
    return sp.ptr == target;
}

// @f4 0x1406a9d90  shared/ai/BGSPackageData.cpp:332
namespace ns_BGSPackageDataLocation_RemapInterruptData {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Package location kinds; the names are not known.  src: PC_PDB_2019 PACK_LOC_TYPE
enum PACK_LOC_TYPE {
};

// src: PC_PDB_2019 PACK_INTERRUPT_TARGET
enum PACK_INTERRUPT_TARGET {
};

// src: PC_PDB_2019 PACK_INTERRUPT_LOCATION
enum PACK_INTERRUPT_LOCATION {
};

// Where a package runs.  src: PC_PDB_2019 PackageLocation
class PackageLocation : public IAIWorldLocationHandle {
public:
    // src: f4decomp_symbols.json (PackageLocation::GetLocType)
    PACK_LOC_TYPE GetLocType() const;
    // src: f4decomp_symbols.json (PackageLocation::SetLocType)
    void SetLocType(PACK_LOC_TYPE aeType);
    // src: f4decomp_symbols.json (PackageLocation::SetLocReference)
    void SetLocReference(TESObjectREFR* apRef);
    // The interrupt location of a location of kind 0xa, else -1.  src: PC_PDB_2019 0x1407267d0 (PackageLocation::GetPackageTargetUID)
    int GetLocInterruptData() const;

    char eLocType;
    unsigned int iRad;
    unsigned int uiRefCollectionIndex;
    TESForm* pObject;
};

// One piece of a package's data.  src: PC_PDB_2019 IPackageData
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET aeTarget, PACK_INTERRUPT_LOCATION aeLocationData,
                                    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// Package data that names a place.  src: PC_PDB_2019 IPackageDataAIWorldLocationHandle
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {
};


// src: PC_PDB_2019 kPackageDataLocationTypeName
extern const char kPackageDataLocationTypeName[];

// Package data that owns a pointer to its value.  src: PC_PDB_2019 BGSPackageDataPointerTemplate
template <class T, class Data_t, const char* TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T> {
public:
    Data_t* Pointer;
};

// A location in a package.  src: PC_PDB_2019 BGSPackageDataLocation
class BGSPackageDataLocation : public BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName> {
public:
    virtual void RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION aeLocationData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
};

// When the location is the interrupt location being remapped, points it at the reference instead.
// src: PC_PDB_2019 0x1406a9d90
void BGSPackageDataLocation::RemapInterruptData(PACK_INTERRUPT_TARGET, PACK_INTERRUPT_LOCATION aeLocationData, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref) {
        // Kind 0xa is an interrupt location; kind 0 is near a reference.
        if (Pointer->GetLocType() == 0xa && Pointer->GetLocInterruptData() == aeLocationData) {
            Pointer->SetLocType(static_cast<PACK_LOC_TYPE>(0));
            Pointer->SetLocReference(spref);
        }
    }
}
}   // namespace ns_BGSPackageDataLocation_RemapInterruptData

// @f4 0x1406ab230  shared/ai/BGSNamedPackageData.h:462
// addr: 0x1406ab230
// src: PC_PDB_2019 0x1406ab230
// src: public symbol name, PC_PDB_2019 0x1406ab230
// BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle,PackageLocation,kPackageDataLocationTypeName> constructor

// BSFixedString
struct LocalBSFixedString {
    uint64_t data;

    // constructor body
    void BSFixedString_ctor();

    LocalBSFixedString() // forwards to the constructor body
    {
        BSFixedString_ctor();
    }
};

// PackageLocation
struct LocalPackageLocation;

// PackageLocation constructor
LocalPackageLocation* PackageLocation_ctor(void* mem);

struct LocalBGSPackageDataPointerTemplate {
    void* vtableAIWorldLocationHandle;
    void* vtablePackageData;
    uint64_t name;
    LocalPackageLocation* Pointer;
};

extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle[];
extern void* BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData[];
extern void* BGSPackageDataPointerTemplate_vftable[];
extern void* BGSPackageDataPointerTemplate_vftable_2[];
void MemoryManager_UpdateInitState(char* name, uint32_t* state);
void* MemoryManager_Allocate(char* manager, uint64_t size, uint32_t alignment, bool aligned);
}

LocalBGSPackageDataPointerTemplate* BGSPackageDataPointerTemplate_ctor_IPackageDataAIWorldLocationHandle(LocalBGSPackageDataPointerTemplate* self)
{
    self->vtableAIWorldLocationHandle = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle;
    self->vtablePackageData = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData;
    self->name = 1;
    new (&self->name) LocalBSFixedString;
    self->vtableAIWorldLocationHandle = BGSPackageDataPointerTemplate_vftable;
    self->vtablePackageData = BGSPackageDataPointerTemplate_vftable_2;
    self->Pointer = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    self->Pointer = mem ? PackageLocation_ctor(mem) : 0;
    return self;
}

// @f4 0x1406ab760  shared/ai/BGSNamedPackageData.h:221
namespace ns_BGSNamedPackageData_IPackageData_dtor {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// BGSNamedPackageData_IPackageData_dtor: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void BGSNamedPackageData_IPackageData_dtor(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace ns_BGSNamedPackageData_IPackageData_dtor

// @f4 0x1406ab7f0  shared/ai/BGSNamedPackageData.h:341
namespace ns_BGSPackageDataBasicTemplate_dtor_IAITarget {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// src: RTTI
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle() {}
};

// src: RTTI
class IAITarget : public IAIWorldLocationHandle {
};

// src: RTTI
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// A package data value with a name.  src: RTTI (BGSNamedPackageData<IAITarget>)
template <class T>
class BGSNamedPackageData : public T, public IPackageData {
public:
    virtual ~BGSNamedPackageData();

    BSFixedString name;
};

template <class T>
BGSNamedPackageData<T>::~BGSNamedPackageData() {
    reinterpret_cast<uintptr_t&>(name.data) &= ~static_cast<uintptr_t>(3);
}

template class BGSNamedPackageData<IAITarget>;
}   // namespace ns_BGSPackageDataBasicTemplate_dtor_IAITarget

// @f4 0x1406ab840  shared/ai/BGSNamedPackageData.h:341
namespace ns_BGSPackageDataBasicTemplate_dtor_int {
// Destructor body of BGSNamedPackageData<IPackageData> (src: RTTI vtable names).

class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

class IPackageData
{
public:
    virtual ~IPackageData() {}
    virtual void ResetValue();
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    // The low two bits of the name pointer hold flags; they are cleared before release.
    ~BGSNamedPackageData()
    {
        name.data = reinterpret_cast<void*>(reinterpret_cast<unsigned __int64>(name.data) & ~static_cast<unsigned __int64>(3));
    }

    virtual void ResetValue();

    BSFixedString name;
};

void BGSPackageDataBasicTemplate_dtor(BGSNamedPackageData<IPackageData>* a_this)
{
    a_this->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace ns_BGSPackageDataBasicTemplate_dtor_int

// @f4 0x1406ab9c0
namespace ns_BGSPackageDataSaveableTemplate_dtor_int {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// BGSPackageDataSaveableTemplate_dtor_int: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void BGSPackageDataSaveableTemplate_dtor_int(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace ns_BGSPackageDataSaveableTemplate_dtor_int

// @f4 0x1406aba00
namespace ns_BGSPackageDataSaveableTemplate_dtor_float {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// BGSPackageDataSaveableTemplate_dtor_float: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void BGSPackageDataSaveableTemplate_dtor_float(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace ns_BGSPackageDataSaveableTemplate_dtor_float

// @f4 0x1406abac0
namespace ns_BGSPackageDataBool_dtor {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// BGSPackageDataBool_dtor: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void BGSPackageDataBool_dtor(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace ns_BGSPackageDataBool_dtor

// @f4 0x1406abb00
namespace ns_BGSPackageDataFloat_dtor {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// BGSPackageDataFloat_dtor: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void BGSPackageDataFloat_dtor(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace ns_BGSPackageDataFloat_dtor

// @f4 0x1406abb40
namespace ns_BGSPackageDataInt_dtor {
// The engine's shared string handle; its destructor is bound in the shared symbol map.  src: symbol map
class BSFixedString {
public:
    ~BSFixedString();

    void* data;
};

// Package data interface.  src: RTTI (class and vtable)
class IPackageData {
public:
    virtual ~IPackageData() {}
};

// Package data with a name.  src: RTTI (class template and vtable)
template <class T>
class BGSNamedPackageData : public T {
public:
    ~BGSNamedPackageData()
    {
        *(uint64_t*)&name.data &= ~(uint64_t)3;
    }

    BSFixedString name;
};

// BGSPackageDataInt_dtor: a second copy of the BGSNamedPackageData<IPackageData> destructor (the named one is bound to
// 0x1406ab880).  src: RTTI (vtable of the class), placeholder name
void BGSPackageDataInt_dtor(BGSNamedPackageData<IPackageData>* self)
{
    self->BGSNamedPackageData<IPackageData>::~BGSNamedPackageData();
}
}   // namespace ns_BGSPackageDataInt_dtor
