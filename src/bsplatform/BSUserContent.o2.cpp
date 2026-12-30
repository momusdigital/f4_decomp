// Functions of bsplatform/BSUserContent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <new>
#include <cassert>
#include <memory>
#include <type_traits>
#include <vector>
#include <intrin.h>
#include "shared/DynamicMemoryManagementPol.h"

// @f4 0x14256e890  bsplatform/BSUserContent.cpp:776
namespace ns_BSPlatform_BSCreation_ctor_BSUserContent {
template<class C,int Limit,class Policy> class BSStringT {
    C* data;
    unsigned short size,capacity;
public:
    bool Set(const C*,size_t);
    BSStringT(const C* text) : data(0),size(0),capacity(0) { Set(text,0); }
    ~BSStringT();
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> BSString;
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase&);
template<class T> class ArrayStorage : public BSTArrayHeapAllocator {
public:
    ArrayStorage() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayStorage();
};
template<class T,class A=BSTArrayHeapAllocator> class BSTArray : public ArrayStorage<T> {
    BSTArrayBase entries;
public:
    BSTArray() { BSTArrayBase_ctor(entries); }
    ~BSTArray();
};
namespace BSPlatform {
enum BNetPlatform : int;
BNetPlatform GetCurrentPlatform();
struct BNetImage {
    BSString url;
    unsigned width,height;
    BNetImage() : url(""), width(0),height(0) {}
};
class BSCreation {
    bool bIsBrief,bIsOwned,bIsBundle;
    BSString sTitle,sDescription,sAuthorName,sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString> Categories;
    BSString sContentId;
    int iContentId,iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished,bIsPublic;
    BSString sLastUpdated;
    int iProjectId,iBranchId,iVersion;
    uint64_t uiFileSize;
    bool bOnSale;
    unsigned uiPriceId;
    uint64_t uiOriginalPrice,uiCurrentPrice;
public:
    BSCreation();
};
// src: PC_PDB_2019 0x14256e890
BSCreation::BSCreation() : bIsBrief(false),bIsOwned(false),bIsBundle(false),
    sTitle(""),sDescription(""),sAuthorName(""),sAuthorEmail(""),Platform(GetCurrentPlatform()),
    sContentId(""),iContentId(0),iEntitlementId(0),sCatalogItemId(""),bIsPublished(),
    bIsPublic(),sLastUpdated(""),iProjectId(-1),iBranchId(-1),iVersion(-1),uiFileSize(0),
    bOnSale(),uiPriceId(0),uiOriginalPrice(0),uiCurrentPrice(0) {}
}
}   // namespace ns_BSPlatform_BSCreation_ctor_BSUserContent

// @f4 0x14256ea40  bsplatform/BSUserContent.cpp:807
namespace ns_BSPlatform_BSCreation_ctor_bnet {

template <class T, int N, class MemoryPolicy>
class BSStringT : public MemoryPolicy {
public:
    BSStringT() : pString(nullptr), usLen(0), usMax(0) { Set("", 0); }
    ~BSStringT() { Set("", 0); }

    bool Set(const T* apString, unsigned __int64 auiMaxLength);

    T* pString;
    unsigned short usLen;
    unsigned short usMax;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// BSTArrayBase::~BSTArrayBase
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// Stand-ins for the allocator and count base classes with their out-of-line constructors and destructors.
struct BSTArrayHeapAllocatorBase : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_ctor(this); }
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayCountBase : BSTArrayBase {
    BSTArrayCountBase() { BSTArrayBase_ctor(this); }
    ~BSTArrayCountBase() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocatorBase, public BSTArrayCountBase {
public:
    BSTArray() {}
};

namespace bnet {
class UgcContent;
}

namespace BSPlatform {

enum BNetPlatform {};
BNetPlatform GetCurrentPlatform();

struct BNetImage {
    BNetImage() : uiSize(0) {}
    BSString sUrl;
    unsigned __int64 uiSize;
};

class BSCreation {
public:
    BSCreation(const bnet::UgcContent& arContent);
    void SetCreation(const bnet::UgcContent& arContent);

    bool bIsBrief;
    bool bIsOwned;
    bool bIsBundle;
    BSString sTitle;
    BSString sDescription;
    BSString sAuthorName;
    BSString sAuthorEmail;
    BNetImage PreviewImage;
    BSTArray<BNetImage, BSTArrayHeapAllocator> DetailedImages;
    BNetPlatform Platform;
    BSTArray<BSString, BSTArrayHeapAllocator> Categories;
    BSString sContentId;
    int iContentId;
    int iEntitlementId;
    BSString sCatalogItemId;
    bool bIsPublished;
    bool bIsPublic;
    BSString sLastUpdated;
    int iProjectId;
    int iBranchId;
    int iVersion;
    unsigned __int64 uiFileSize;
    bool bOnSale;
    unsigned int uiPriceId;
    unsigned __int64 uiOriginalPrice;
    unsigned __int64 uiCurrentPrice;
};

// src: PC_PDB_2019 0x14256ea40
BSCreation::BSCreation(const bnet::UgcContent& arContent)
    : bIsBrief(false), bIsOwned(false), bIsBundle(false),
      Platform(GetCurrentPlatform()),
      iContentId(0), iEntitlementId(0),
      bIsPublished(false), bIsPublic(false),
      iProjectId(-1), iBranchId(-1), iVersion(-1),
      uiFileSize(0), bOnSale(false), uiPriceId(0),
      uiOriginalPrice(0), uiCurrentPrice(0) {
    SetCreation(arContent);
}

}  // namespace BSPlatform
}   // namespace ns_BSPlatform_BSCreation_ctor_bnet

// @f4 0x1425701c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor_BSUserContent {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

namespace BSPlatform
{
namespace BSUserContent
{
enum DLC { DLC_AutumnLeaves = 0 };
} // namespace BSUserContent
} // namespace BSPlatform

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArray : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArray() {}
};

// src: PC_PDB_2019 0x1425701c0
template class BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor_BSUserContent

// @f4 0x1425701f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

namespace BSPlatform
{
namespace BSUserContent
{
enum DLC { DLC_AutumnLeaves = 0 };
} // namespace BSUserContent
} // namespace BSPlatform

// The heap block base of the array, constructed first and destroyed if a later base throws.
template <class Allocator>
struct ArrayHeapGuard : Allocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator>
class BSTArrayCopy : public ArrayHeapGuard<Allocator>, public ArrayBaseGuard
{
public:
    BSTArrayCopy() {}
};

// src: PC_PDB_2019 0x1425701f0
// A second, byte-identical copy of BSTArray<DLC, BSTArrayHeapAllocator>. The shared symbol map binds that
// constructor name to 0x1425701c0, one name per address (Q6), so this copy keeps its own class name.
template class BSTArrayCopy<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor

// @f4 0x142571480  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSStringT {
// src: PC_PDB_2019 0x142571480
// bool BSTArray<BSStringT<char,-1,DynamicMemoryManagementPol>,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

class BSStringT
{
	unsigned char m_storage[16];
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int aiAllocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, aiAllocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSStringT, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_SetAllocSize_BSStringT

// @f4 0x1425714d0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetAllocSize {
// src: PC_PDB_2019 0x1425714d0
// bool BSTArray<BSPlatform::BNetImage,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

namespace BSPlatform
{
	class BNetImage
	{
		unsigned char m_storage[24];
	};
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int aiAllocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, aiAllocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_BSPlatform_BNetImage_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142571520  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSPlatform {
// src: PC_PDB_2019 0x142571520 (BSPlatform/BSUserContent.cpp)
// BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::SetAllocSize(unsigned int)


namespace BSPlatform
{
	namespace BSUserContent
	{
		class ReleaseNote
		{
			unsigned char m_storage[88];
		};
	}
}

// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int aiAllocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			// the BSTArrayBase subobject follows the allocator base
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(BSTArrayHeapAllocator)),
								 functor, capacity, aiAllocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BSUserContent::ReleaseNote, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_SetAllocSize_BSPlatform

// @f4 0x1425715c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetAllocSize {
// src: PC_PDB_2019 0x1425715c0
// bool BSTArray<BSPlatform::BSUserContent::DLC,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)


// BSTArrayBase::SetAllocSize, 0x141b10f40: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int capacity, unsigned int allocSize, unsigned int itemSize);

namespace BSPlatform
{
	namespace BSUserContent
	{
		class DLC
		{
			unsigned char m_storage[4];
		};
}
}

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	bool SetAllocSize(unsigned int aiAllocSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_SetAllocSize(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSTArrayHeapAllocator)), functor, capacity, aiAllocSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<BSPlatform::BSUserContent::DLC, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
}   // namespace ns_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_SetAllocSize
