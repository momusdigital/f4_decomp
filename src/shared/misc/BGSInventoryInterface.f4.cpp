// Functions of shared/misc/BGSInventoryInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/BGSInventoryItem.h"

// @f4 0x1401a33e0  shared/misc/BGSInventoryInterface.cpp:82
namespace ns_InventoryInterface_Handle_ctor_TESBoundObject {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};
class TESBoundObject;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // src: f4decomp_symbols.json (TESObjectREFR::FindInventoryItemIndex)
    unsigned int FindInventoryItemIndex(TESBoundObject* apObject) const;
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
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
    BSUntypedPointerHandle() : iBits(0) {}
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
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
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

namespace InventoryInterface {
    // A handle to an item in a reference's inventory.  src: PC_PDB_2019 InventoryInterface::Handle
    class Handle {
    public:
        Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, TESBoundObject* apObject);

    private:
        void ConstructHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, unsigned int auiItemIndex);

    public:
        unsigned int uiID;
    };
}

// The handle of an object's entry in the owner's inventory.
// src: PC_PDB_2019 0x1401a33e0
InventoryInterface::Handle::Handle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahItemOwner, TESBoundObject* apObject)
    : uiID(0xffffffff)
{
    NiPointer<TESObjectREFR> spitemOwner;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahItemOwner, spitemOwner);
    unsigned int uiItemIndex = 0xffffffff;
    if (spitemOwner) {
        uiItemIndex = spitemOwner->FindInventoryItemIndex(apObject);
    }
    ConstructHandle(ahItemOwner, uiItemIndex);
}
}   // namespace ns_InventoryInterface_Handle_ctor_TESBoundObject

// @f4 0x1401a3560  shared/misc/BGSInventoryInterface.cpp:97
namespace ns_InventoryInterface_Handle_ConstructHandle {
// Win32 critical section (kernel32 imports).
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);


template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	bool operator==(const BSUntypedPointerHandle& arOther) const { return iHandle == arOther.iHandle; }

	uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

// A CRITICAL_SECTION wrapper (0x28 bytes).
struct BSCriticalSection
{
	void Lock() { EnterCriticalSection((_RTL_CRITICAL_SECTION*)cs); }
	void Unlock() { LeaveCriticalSection((_RTL_CRITICAL_SECTION*)cs); }

	char cs[0x28];
};



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator {
	public:
		iterator(T* ap) : p(ap) {}
		T& operator*() const { return *p; }
		T* operator->() const { return p; }
		iterator& operator++() { ++p; return *this; }
		bool operator!=(const iterator& o) const { return p != o.p; }
		T* p;
	};

	uint32_t QSize() const { return size; }
	bool IsEmpty() const { return size == 0; }
	iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
	iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }

	template <class A0, class A1, class A2>
	unsigned int Add(A0 a0, A1 a1, A2 a2);
};

class BGSInventoryInterface
{
public:
	struct Agent
	{
		unsigned int uiHandleID;                    // 00
		BSPointerHandle<TESObjectREFR> hItemOwner;   // 04
		unsigned short usInventoryIndex;             // 08
		unsigned short usRefCount;                   // 0a
	};

	char pad00[0xb8];
	BSTArray<Agent> AgentsA;   // b8
};

namespace InventoryInterface
{
	class Handle
	{
	public:
		void ConstructHandle(BSPointerHandle<TESObjectREFR> ahItemOwner, unsigned int auiInventoryIndex);

		unsigned int uiID;
	};
}

extern BSCriticalSection AgentLock_cs;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface::pinstanceS
extern unsigned int InventoryInterface_Handle_uiNextHandleID;             // the next handle id

// src: PC_PDB_2019 0x1401a3560
void InventoryInterface::Handle::ConstructHandle(BSPointerHandle<TESObjectREFR> ahItemOwner, unsigned int auiInventoryIndex)
{
	uiID = 0xFFFFFFFF;
	if (auiInventoryIndex < 0xFFFFFFFF) {
		BSAutoLock<BSCriticalSection> kLocker(AgentLock_cs);
		BGSInventoryInterface* pInterface = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
		BSPointerHandle<TESObjectREFR> hOwner(ahItemOwner);
		unsigned int uiFoundID = 0xFFFFFFFF;
		BSTArray<BGSInventoryInterface::Agent>::iterator pIter = pInterface->AgentsA.begin();
		BSTArray<BGSInventoryInterface::Agent>::iterator pEnd = pInterface->AgentsA.end();
		for (; pIter != pEnd; ++pIter) {
			if (pIter->hItemOwner == hOwner && pIter->usInventoryIndex == auiInventoryIndex) {
				uiFoundID = pIter->uiHandleID;
				++pIter->usRefCount;
				break;
			}
		}
		if (uiFoundID != 0xFFFFFFFF) {
			uiID = uiFoundID;
		} else {
			unsigned int uiNewID = InventoryInterface_Handle_uiNextHandleID++;
			uiID = uiNewID;
			BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->AgentsA.Add(uiNewID, ahItemOwner, auiInventoryIndex);
		}
	}
}
}   // namespace ns_InventoryInterface_Handle_ConstructHandle

// @f4 0x1401a3650  shared/misc/BGSInventoryInterface.cpp:204
namespace ns_BGSInventoryInterface_RequestInventoryItem {

// src: Windows API (kernel32 imports)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// src: reasoned name (the critical section that guards the inventory interface's agent array)
extern _RTL_CRITICAL_SECTION AgentLock_cs;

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
    Handle m_handle;
};



// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTArray<BGSInventoryInterface::Agent,BSTArrayHeapAllocator>: the allocator's block at 00,
// the element count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned name (the element at an index)
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: PC_PDB_2019 (BGSInventoryInterface, 0xd0 bytes; the agent array at b8)
class BGSInventoryInterface
{
public:
    // src: PC_PDB_2019 (BGSInventoryInterface::Agent, 12 bytes)
    // src: reasoned name (the members: the inventory handle the array is sorted by, the handle of the reference
    // whose inventory list holds the item, and the index of the item in that list)
    struct Agent
    {
        uint32_t uiHandleID;                         // 00
        BSPointerHandle<TESObjectREFR> hListOwner;   // 04
        uint16_t usStackIndex;                       // 08
    };

    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandleID) const;

    // src: PC_PDB_2019 (BSTSingletonSDM base sub-object at 00)
    uint64_t unk00;                                      // 00
    // src: PC_PDB_2019 (BSTEventSource<InventoryInterface::CountChangedEvent> base sub-object, 08 to 60,
    // and BSTEventSource<InventoryInterface::FavoriteChangedEvent> base sub-object, 60 to b8)
    uint64_t unk08;                                       // 08
    uint64_t pSinksA_pBuffer;                                       // 10
    uint64_t unk18;                                       // 18
    uint64_t unk20;                                       // 20
    uint64_t unk28;                                       // 28
    uint64_t unk30;                                       // 30
    uint64_t unk38;                                       // 38
    uint64_t unk40;                                       // 40
    uint64_t unk48;                                       // 48
    uint64_t unk50;                                       // 50
    uint64_t unk58;                                       // 58
    uint64_t unk60;                                       // 60
    uint64_t unk68;                                       // 68
    uint64_t unk70;                                       // 70
    uint64_t unk78;                                       // 78
    uint64_t pPendingRegistersA_pBuffer;                                       // 80
    uint64_t unk88;                                       // 88
    uint64_t unk90;                                       // 90
    uint64_t pPendingUnregistersA_pBuffer;                                       // 98
    uint64_t unka0;                                       // a0
    uint64_t unka8;                                       // a8
    uint64_t unkb0;                                       // b0
    BSTArray<Agent, BSTArrayHeapAllocator> AgentArray;   // b8
};

// src: PC_PDB_2019 0x1401a4800
template <class T, class U, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arKey, const U& arContext,
    bool& abFound);

// src: PC_PDB_2019 0x1401a3650
// Finds the inventory item an inventory handle stands for: the agent registered for the handle names the
// reference that owns the item and the item's index in that reference's inventory list.
const BGSInventoryItem* BGSInventoryInterface::RequestInventoryItem(const unsigned int& arHandleID) const
{
    const BGSInventoryItem* pItem = 0;
    if (arHandleID != 0xffffffff) {
        // The agent array is shared between threads.
        EnterCriticalSection(&AgentLock_cs);
        // Find the agent of the handle in the sorted array.
        bool bfound = false;
        uint32_t uiIndex = FindFirstGreaterEqualSorted<Agent, BGSInventoryInterface, BSTArrayHeapAllocator, unsigned int>(
            AgentArray, arHandleID, *this, bfound);
        if (bfound) {
            // Look up the reference that owns the item; if it still exists, ask it for the item.
            // Q14: the lookup goes through an inline helper, and the owning holder is made inside the branch where
            // the reference was found; one holder with a null-testing destructor filled by the lookup directly
            // tests the pointer again before the release and is 10 bytes longer.
            NiPointer<TESObjectREFR> spfound(LookupRefByHandle(AgentArray[uiIndex].hListOwner));
            if (spfound) {
                BSScopedHandleRef<TESObjectREFR> splistOwnerREFR(spfound);
                pItem = splistOwnerREFR->GetInventoryItemAt(AgentArray[uiIndex].usStackIndex);
            }
        }
        LeaveCriticalSection(&AgentLock_cs);
    }
    return pItem;
}
}   // namespace ns_BGSInventoryInterface_RequestInventoryItem
