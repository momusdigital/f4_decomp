// Functions of shared/ai/BGSPackageDataRef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <new>
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/BGSPackageDataList.h"
#include "BSTSingletonImplicit.h"
#include "types/AITargetContext.h"
#include "types/IAITarget.h"
#include "types/IPackageDataAIWorldLocationHandle.h"

// @f4 0x1406b13b0  shared/ai/BGSPackageDataRef.cpp:168
namespace ns_BGSPackageDataRef_GetObjectA {
class TESBoundObject;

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
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // data.objectReference (offset 0xe0) is not in the shared headers yet.
    TESBoundObject* QBaseObject() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR> GetRef(AITargetContext& arContext) const;
};

class BGSPackageDataRef
{
public:
    virtual ~BGSPackageDataRef();
    virtual TESBoundObject* GetObjectA(AITargetContext& arContext) const;

    void* unk08;
    void* NameAndFlags;
    PackageTarget* pTarget;
};

// src: PC_PDB_2019 0x1406b13b0 (GetObject, renamed GetObjectA by the Windows headers)
TESBoundObject* BGSPackageDataRef::GetObjectA(AITargetContext& arContext) const
{
    TESBoundObject* pObject = 0;
    NiPointer<TESObjectREFR> spref = GetReference(pTarget->GetRef(arContext));
    if (spref)
        pObject = spref->QBaseObject();
    return pObject;
}
}   // namespace ns_BGSPackageDataRef_GetObjectA

// @f4 0x1406b15e0  shared/ai/BGSPackageDataRef.cpp:128
namespace ns_BGSPackageDataRef_IsRefAtLocation {
class TESQuest;

// src: reasoned name (switches the thread's memory context for its scope and restores the previous one)
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t auiContext)
    {
        uiPrevious = etMemContextS;
        etMemContextS = auiContext;
    }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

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


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetRadius() const;   // src: PC_PDB_2019 0x14047e610
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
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

// src: reasoned name (owns one reference: one taken over from a handle lookup, or one it adds to a plain pointer;
// drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    explicit BSScopedHandleRef(T* apObject)
    {
        this->m_pObject = apObject;
        if (apObject)
            apObject->IncRefCount();
    }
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
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x14000ac90
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (AIWorldLocationContext)
class AIWorldLocationContext
{
public:
    TESObjectREFR& rUser;                       // 00
    const BGSPackageDataList& rPackageData;     // 08
    const TESQuest* pQuest;                     // 10
};

// src: PC_PDB_2019 (AITargetContext: the reference and the quest a target is evaluated for)
class AITargetContext
{
public:
    AITargetContext(TESObjectREFR* apRef, const TESQuest* apQuest) : pRef(apRef), pQuest(apQuest) {}

    TESObjectREFR* pRef;                // 00
    const TESQuest* pQuest;             // 08
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR> GetRef(AITargetContext& arContext) const;   // src: PC_PDB_2019 0x1407293f0
};

// src: PC_PDB_2019 (BGSAIWorldLocationUtils)
namespace BGSAIWorldLocationUtils
{
    // src: PC_PDB_2019 0x1406a31d0
    bool IsRefAtLocationRef(TESObjectREFR& arRef, TESObjectREFR& arThatRef, float afRadius);
}


// src: PC_PDB_2019 (BGSPackageDataRef, 0x20 bytes; its BGSPackageDataPointerTemplate base is folded in)
// src: reasoned name (the members: the target the data points to is read at 18)
class BGSPackageDataRef : public IAITarget
{
public:
    virtual bool IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const;

    void* pData;                        // 10  not used here
    PackageTarget* pPointer;            // 18
};

// src: PC_PDB_2019 0x14371b430
extern SettingT<GameSettingCollection> fAIDistanceRadiusMinLocation;

// src: PC_PDB_2019 0x1406b15e0
bool BGSPackageDataRef::IsRefAtLocation(AIWorldLocationContext& arContext, TESObjectREFR* apThatRef) const
{
    bool result = false;

    // The work is done under the AI memory context; the user is held while its target is resolved.
    ScopedMemoryContext context(112);
    BSScopedHandleRef<TESObjectREFR> spUser(&arContext.rUser);

    // Resolve the reference the package data points to, for this user and quest.
    // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
    // handed straight to GetSmartPointer gives a longer function with other registers in their roles.
    AITargetContext targContext(&arContext.rUser, arContext.pQuest);
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pPointer->GetRef(targContext)));

    // The reference counts as reached within the minimum radius, widened by the size of an actor reference.
    float radius = fAIDistanceRadiusMinLocation.uValue.f;
    if (spref)
    {
        // Q14: the actor is cast from the held pointer member; casting the holder through its conversion
        // operator folds the actor test into a branch and gives a shorter function.
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (pActor)
            radius += spref->GetRadius();
        result = BGSAIWorldLocationUtils::IsRefAtLocationRef(*spref, *apThatRef, radius);
    }
    return result;
}
}   // namespace ns_BGSPackageDataRef_IsRefAtLocation

// @f4 0x1406b1840  shared/ai/BGSPackageDataRef.cpp:310
namespace ns_UnitTestBGSPackageDataRef {
namespace BSCRC32
{
	void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int aSeed);
}

class BSIntrusiveRefCountedLike
{
public:
	virtual ~BSIntrusiveRefCountedLike();
};

class BGSPackageDataRef : public BSIntrusiveRefCountedLike, public IPackageData
{
};

template <class T>
struct IBSTCreator
{
	virtual ~IBSTCreator();
	virtual T* CreateImpl() const = 0;
};


template <class Key, class Creator, unsigned int N, template <class> class Singleton>
class BSTFactoryManager : public Singleton<BSTFactoryManager<Key, Creator, N, Singleton> >
{
public:
	struct Entry
	{
		Key key;
		const Creator* value;
		Entry* next;
	};

	struct iterator
	{
		iterator(const Entry* p) : pEntry(p) {}
		const Entry* pEntry;
	};

	__forceinline const Entry* FindEntry(const Key& akKey) const
	{
		unsigned int crc;
		BSCRC32::GenerateCRC(crc, (unsigned __int64)akKey.pData, 0);
		if (!pEntries)
		{
			return 0;
		}
		const Entry* pEntry = &pEntries[crc & (uiCapacity - 1)];
		if (!pEntry || !pEntry->next)
		{
			return 0;
		}
		do
		{
			if (pEntry->key.pData == akKey.pData)
			{
				return pEntry;
			}
			pEntry = pEntry->next;
			if (!pEntry)
			{
				return 0;
			}
		} while (pEntry != pSentinel);
		return 0;
	}

	__forceinline const Creator* GetFactory(const Key& akKey) const
	{
		iterator it(FindEntry(akKey));
		return it.pEntry ? it.pEntry->value : 0;
	}

	char pad00[0xc];
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiFreeIdx;
	Entry* pSentinel;
	char storage[0x1800];
	Entry* pEntries;
};

class BGSPackageDataList
{
public:
	BGSPackageDataList();
	~BGSPackageDataList();
	unsigned char Add(IPackageData* apData, unsigned char aIndex);
	void DeleteData();

	void* data[4];
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, BSTSingletonImplicit> PackageDataFactory;

extern BSFixedString kPackageDataRef2TypeName_2;

struct PackageCreate
{
	static __forceinline IPackageData* Create(const BSFixedString& akKey)
	{
		const IBSTCreator<IPackageData>* pCreator = PackageDataFactory::QInstance().GetFactory(akKey);
		return pCreator ? pCreator->CreateImpl() : 0;
	}
};

// src: PC_PDB_2019 0x1406b1840
void UnitTestBGSPackageDataRef()
{
	BGSPackageDataList PackageDataList;
	BGSPackageDataRef* pRef = static_cast<BGSPackageDataRef*>(PackageCreate::Create(kPackageDataRef2TypeName_2));
	PackageDataList.Add(pRef, 0xff);
	PackageDataList.DeleteData();
}
}   // namespace ns_UnitTestBGSPackageDataRef

// @f4 0x1406b1ce0  shared/ai/BGSNamedPackageData.h:462
namespace ns_BGSPackageDataPointerTemplate_ctor_IAITarget {
class BSFixedString {
public:
    BSFixedString();

    const char* data;
};

class MemoryManager {
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool aligned);

protected:
    static void UpdateInitState(char* manager, uint32_t* state);

    friend class PackageTarget;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;





// A BSFixedString whose low two pointer bits carry flags.
struct BSFixedStringAndFlags {
    uint64_t raw;
};

template <class T>
class BGSNamedPackageData : public T {
public:
    BGSNamedPackageData()
    {
        name.raw = 1;
        new (&name) BSFixedString();
    }

    BSFixedStringAndFlags name;
};

class PackageTarget {
public:
    PackageTarget();

    uint8_t type;
    void* data;
    uint32_t count;

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* memory);
};

extern const BSFixedString kPackageDataRef2TypeName;

template <class T, class Target, const BSFixedString& TypeName>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T> {
public:
    BGSPackageDataPointerTemplate();

    Target* Pointer;
};

// src: PC_PDB_2019 0x1406b1ce0
template <>
BGSPackageDataPointerTemplate<IAITarget, PackageTarget, kPackageDataRef2TypeName>::BGSPackageDataPointerTemplate()
    : Pointer(0)
{
    Pointer = new PackageTarget();
}
}   // namespace ns_BGSPackageDataPointerTemplate_ctor_IAITarget
