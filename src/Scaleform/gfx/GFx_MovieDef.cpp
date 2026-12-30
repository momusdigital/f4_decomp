// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <atomic>
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <math.h>
#include <stdarg.h>
#include "shared/ConstructedObject.h"
#include "shared/DataDesc.h"
#include "shared/MemoryHeap.h"
#include "shared/ObjectSlot.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/TableType.h"
#include "shared/HandleManager.h"
#include "MemoryManager.h"
#include "shared/RefCounted.h"
#include "shared/RefObject.h"
#include "shared/Resource.h"

// @f4 0x1421ed1e0  Scaleform/kernel/SF_RefCount.h:409
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor(ObjectSlot* destination, ObjectSlot* src)
{
    void* object = src->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_ctor

// @f4 0x1421ed220  Scaleform/kernel/SF_RefCount.h:409
typedef void (*Callback1V)(uint64_t);

int64_t * Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef(int64_t *self,int64_t *src)
{
  int64_t value1;

  value1 = *src;
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  *self = *src;
  return self;
}

// @f4 0x1421ed270  Scaleform/kernel/sf_hash.h:1156
namespace ns_Scaleform_HashNode_operator_eq_String {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
struct Entry { void* a; void* b; };

class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<Entry, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_HashNode_operator_eq_String

// @f4 0x1421ed2a0  Scaleform/kernel/sf_stringhash.h:146
namespace ns_Scaleform_StringLH_HashNode_operator_eq_uint {
// src: PC_PDB_2019 0x1421ed2a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<unsigned int, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_operator_eq_uint

// @f4 0x1421ed2d0  Scaleform/kernel/sf_stringhash.h:146
namespace ns_Scaleform_StringLH_HashNode_operator_eq_ResourceHandle {
// src: PC_PDB_2019 0x1421ed2d0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef int              SInt32;

class String {
protected:
    struct DataDesc {
        UPInt           Size;
        volatile SInt32 RefCount;
        char            Data[1];
    };

    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData        = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    const char* ToCStr() const { return GetData()->Data; }

    static int CompareNoCase(const char* a, const char* b);

    struct NoCaseHashFunctor {
    };

    // Case-insensitive key: the string the node is compared against.
    struct NoCaseKey {
        const String* pStr;
        NoCaseKey(const String& str) : pStr(&str) {}
    };
};

// Case-insensitive comparison of a stored string with a lookup key.
inline bool operator==(const String& str, const String::NoCaseKey& strKey)
{
    return (String::CompareNoCase(str.ToCStr(), strKey.pStr->ToCStr()) == 0);
}

// A structure-local version of String.
class StringLH : public String {
public:
    StringLH();
};

namespace GFx {

// A reference-counted handle to a resource the movie definition owns.
class ResourceHandle {
public:
    void* pResource;  // +0x00
    void* pManager;   // +0x08
};

}  // namespace GFx

template <class U, class HashF>
struct StringLH_HashNode {
    StringLH First;
    U        Second;

    template <class K>
    bool operator==(const K& src) const { return (First == src); }
};

template <>
template <>
bool StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor>::operator==<String::NoCaseKey>(const String::NoCaseKey& src) const
{
    return (First == src);
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_operator_eq_ResourceHandle

// @f4 0x1421ed6c0  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_bool_AllocatorGH {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_bool_AllocatorGH(uint64_t self,uint64_t pmemAddr,uint64_t *key)
{
  uint64_t bernsteinHashFunctionCIS;

  bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*key & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*key & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunctionCIS));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_bool_AllocatorGH

// @f4 0x1421ed720  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_uint_String {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_StringLH_HashNode_uint(uint64_t self,uint64_t pmemAddr,uint64_t *key)
{
  uint64_t bernsteinHashFunctionCIS;

  bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*key & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*key & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunctionCIS));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_uint_String

// @f4 0x1421ed780  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_ResourceHandle_String {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_ResourceHandle(uint64_t self,uint64_t pmemAddr,uint64_t *key)
{
  uint64_t bernsteinHashFunctionCIS;

  bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*key & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*key & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunctionCIS));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_ResourceHandle_String

// @f4 0x1421ed820  Scaleform/kernel/sf_hash.h:933
namespace ns_Scaleform_HashSet_Add_bool {
// src: PC_PDB_2019 0x1421ed820 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<HashNode<String,bool,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct DataDesc
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct LocalNoCaseHashFunctor
{
    uint64_t operator()(const String& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// HashNode<String,bool,NoCaseHashFunctor>::NodeRef
struct LocalNodeRef
{
    const String* pFirst;
    const bool* pSecond;

    uint64_t GetHash() const { return LocalNoCaseHashFunctor()(*pFirst); }
};

// HashNode::NodeHashF
struct LocalNodeHashF
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class LocalHashSet
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2(void* pmemAddr, const LocalNodeRef& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_HashNode(const LocalNodeRef& key);
};

void LocalHashSet::Scaleform_HashSet_Add_HashNode(const LocalNodeRef& key)
{
    const uint64_t hashValue = LocalNodeHashF()(key);
    Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2(this, key, hashValue);
}
}   // namespace ns_Scaleform_HashSet_Add_bool

// @f4 0x1421ed880  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_bool_NodeRef {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorGH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class U, class HashF> struct HashNode
	{
		struct NodeRef
		{
			const C* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed880 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace ns_Scaleform_HashSetBase_Add_bool_NodeRef

// @f4 0x1421ed8f0  Scaleform/kernel/sf_hash.h:933
namespace ns_Scaleform_HashSet_Add_StringLH_HashNode_uint {
// src: PC_PDB_2019 0x1421ed8f0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<unsigned int,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct DataDesc
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct LocalNoCaseHashFunctor
{
    uint64_t operator()(const String& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// StringLH_HashNode<unsigned int,NoCaseHashFunctor>::NodeRef
struct LocalNodeRef
{
    const String* pFirst;
    const uint32_t* pSecond;

    uint64_t GetHash() const { return LocalNoCaseHashFunctor()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct LocalNodeHashF
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class LocalHashSet
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef_2(void* pmemAddr, const LocalNodeRef& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_StringLH_HashNode_uint(const LocalNodeRef& key);
};

void LocalHashSet::Scaleform_HashSet_Add_StringLH_HashNode_uint(const LocalNodeRef& key)
{
    const uint64_t hashValue = LocalNodeHashF()(key);
    Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef_2(this, key, hashValue);
}
}   // namespace ns_Scaleform_HashSet_Add_StringLH_HashNode_uint

// @f4 0x1421ed950  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_uint_NodeRef {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421ed950 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_uint_NodeRef

// @f4 0x1421ed9c0  Scaleform/kernel/sf_hash.h:933
namespace ns_Scaleform_HashSet_Add_ResourceHandle {
// src: PC_PDB_2019 0x1421ed9c0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSet<StringLH_HashNode<GFx::ResourceHandle,String::NoCaseHashFunctor>, ...>::Add<NodeRef>(const NodeRef&) (symbols file)

// Scaleform::String::BernsteinHashFunctionCIS
uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);

// Scaleform::String::DataDesc
struct DataDesc
{
    enum { Flag_LengthIsSizeShift = 63 };
    uint64_t Size;
    int32_t RefCount;
    char Data[1];

    uint64_t GetSize() const { return Size & ~((uint64_t)1 << Flag_LengthIsSizeShift); }
};

// Scaleform::String
struct String
{
    enum { HT_Mask = 3 };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(uint64_t)HT_Mask);
        return u.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

// String::NoCaseHashFunctor
struct LocalNoCaseHashFunctor
{
    uint64_t operator()(const String& data) const
    {
        uint64_t size = data.GetSize();
        const char* pdata = data.ToCStr();
        return Scaleform_String_BernsteinHashFunctionCIS(pdata, size, 5381);
    }
};

// StringLH_HashNode<ResourceHandle,NoCaseHashFunctor>::NodeRef
struct LocalNodeRef
{
    const String* pFirst;
    const void* pSecond;   // const ResourceHandle*

    uint64_t GetHash() const { return LocalNoCaseHashFunctor()(*pFirst); }
};

// StringLH_HashNode::NodeHashF
struct LocalNodeHashF
{
    template<class K>
    uint64_t operator()(const K& data) const { return data.GetHash(); }
};

class LocalHashSet
{
public:
    void* pTable;

    // HashSetBase::add
    void Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2(void* pmemAddr, const LocalNodeRef& key, uint64_t hashValue);

    void Scaleform_HashSet_Add_ResourceHandle(const LocalNodeRef& key);
};

void LocalHashSet::Scaleform_HashSet_Add_ResourceHandle(const LocalNodeRef& key)
{
    const uint64_t hashValue = LocalNodeHashF()(key);
    Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2(this, key, hashValue);
}
}   // namespace ns_Scaleform_HashSet_Add_ResourceHandle

// @f4 0x1421eda20  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_ResourceHandle_NodeRef {
namespace Scaleform
{
	typedef size_t UPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	namespace GFx
	{
		class ResourceHandle;
	}

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		struct NodeRef
		{
			const String* pFirst;
			const U* pSecond;
		};

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType;

		template <class CRef> void Add(void* pmemAddr, const CRef& key)
		{
			const UPInt hashValue = HashF()(key);
			add(pmemAddr, key, hashValue);
		}

	private:
		template <class CRef> void add(void* pmemAddr, const CRef& key, UPInt hashValue);

		TableType* pTable;
	};

	typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421eda20 (Scaleform 4 GFx_MovieDef.cpp)
	template void HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceHandle, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::Add<NodeT::NodeRef>(void* pmemAddr, const NodeT::NodeRef& key);
}
}   // namespace ns_Scaleform_HashSetBase_Add_StringLH_HashNode_ResourceHandle_NodeRef

// @f4 0x1421eda90  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_AllocatorGH_HashsetCachedEntry {
extern uint64_t Scaleform_String_BernsteinHashFunctionCIS(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_String_AllocatorGH(uint64_t self,uint64_t pmemAddr,uint64_t *key)
{
  uint64_t bernsteinHashFunctionCIS;

  bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS((uint64_t)((int64_t)(*key & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*key & 0xfffffffffffffffc) & 0x7fffffffffffffff), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunctionCIS));
  return;
}
}   // namespace ns_Scaleform_HashSetBase_Add_AllocatorGH_HashsetCachedEntry

// @f4 0x1421edc00  Scaleform/kernel/sf_hash.h:1390
namespace ns_Scaleform_Hash_FindAlt {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_bool_AllocatorGH(void*, void*, void*);

void* Scaleform_Hash_FindAlt(void* apArg1, Object* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_bool_AllocatorGH(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_Hash_FindAlt

// @f4 0x1421edc50  Scaleform/kernel/sf_hash.h:664
namespace ns_Scaleform_HashSetBase_FindAlt_bool {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_bool_AllocatorGH(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_bool(void* apArg1, Object* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_bool_AllocatorGH(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_bool

// @f4 0x1421edca0  Scaleform/kernel/sf_hash.h:664
namespace ns_Scaleform_HashSetBase_FindAlt_uint {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_uint(void* apArg1, Object* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_uint

// @f4 0x1421edcf0  Scaleform/kernel/sf_hash.h:664
namespace ns_Scaleform_HashSetBase_FindAlt_StringLH_HashNode_ResourceHandle {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_ResourceHandle(void*, void*, void*);

void* Scaleform_HashSetBase_FindAlt_StringLH_HashNode_ResourceHandle(void* apArg1, Object* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_ResourceHandle(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_StringLH_HashNode_ResourceHandle

// @f4 0x1421edd40  Scaleform/kernel/sf_stringhash.h:302
namespace ns_Scaleform_StringHashLH_FindAlt_uint {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(void*, void*, void*);

void* Scaleform_StringHashLH_FindAlt_uint(void* apArg1, Object* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_StringHashLH_FindAlt_uint

// @f4 0x1421edd90  Scaleform/kernel/sf_stringhash.h:302
namespace ns_Scaleform_StringHashLH_FindAlt_GFx {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void* Scaleform_HashSetBase_findIndexAlt_ResourceHandle(void*, void*, void*);

void* Scaleform_StringHashLH_FindAlt_GFx(void* apArg1, Object* apArg2, void* key)
{
    void* result = Scaleform_HashSetBase_findIndexAlt_ResourceHandle(apArg1, key, key);
    if ((__int64)result >= 0)
    {
        apArg2->m8 = result;
        apArg2->m0 = apArg1;
        return apArg2;
    }
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_StringHashLH_FindAlt_GFx

// @f4 0x1421edde0  Scaleform/kernel/sf_hash.h:664
namespace ns_Scaleform_HashSetBase_FindAlt_HashNode_GFx_ResourceId_GFx_MovieDef {
struct Table
{
    void* unk00;
    uint64_t mask;
};

struct Container
{
    Table* table;
};

struct Result
{
    Container* owner;
    int64_t index;
};

int64_t Scaleform_HashSetBase_findIndexCore_ResourceId(Container* container, uint32_t* key, uint64_t hash);

Result* Scaleform_HashSetBase_FindAlt_HashNode_GFx_ResourceId_GFx_MovieDef(Container* container, Result* result, uint32_t* key)
{
    Table* table = container->table;
    if (table != 0)
    {
        uint64_t hash = ((uint64_t)*key >> 8) ^ *key;
        hash &= table->mask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_ResourceId(container, key, hash);
        if (index >= 0)
        {
            result->index = index;
            result->owner = container;
            return result;
        }
    }
    result->owner = 0;
    result->index = 0;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_HashNode_GFx_ResourceId_GFx_MovieDef

// @f4 0x1421ede50  Scaleform/kernel/sf_hash.h:676
namespace ns_Scaleform_HashSetBase_FindAlt_HashNode_GFx_ResourceId_GFx_MovieDef_2 {
struct Container;

struct Inner {
    uint64_t unk00;
    uint64_t mask;
};

struct Context {
    Inner* inner;
};

struct LookupResult {
    Context* owner;
    intptr_t item;
};
int64_t Scaleform_HashSetBase_findIndexCore_ResourceId(Container*,uint32_t*,uint64_t);

LookupResult* Scaleform_HashSetBase_FindAlt_HashNode_GFx_ResourceId_GFx_MovieDef_2(Context* context, LookupResult* result, uint32_t* value)
{
    Inner* inner = context->inner;
    Context* owner = context;
    intptr_t found = -1;
    if (inner != 0) {
        uint32_t number = *value;
        uint64_t key = ((uint64_t)number >> 8) ^ number;
        key &= inner->mask;
        found = Scaleform_HashSetBase_findIndexCore_ResourceId((Container*)context, value, key);
    }
    if (found < 0) {
        owner = 0;
        found = 0;
    }
    result->owner = owner;
    result->item = found;
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_HashNode_GFx_ResourceId_GFx_MovieDef_2

// @f4 0x1421edeb0  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_uint {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Data
{
    uint8_t unknown000[0x20];
    Element unknown020[1];
};

struct Object
{
    Data* unknown000;
};

int64_t Scaleform_HashSetBase_findIndex_uint();

void* Scaleform_HashSetBase_Get_uint(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndex_uint();
    if (index >= 0)
        return &object->unknown000->unknown020[index];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_Get_uint

// @f4 0x1421edee0  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_ShapeMeshProvider {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider(Object* object);

Element* Scaleform_HashSetBase_GetAlt_ShapeMeshProvider(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ShapeMeshProvider

// @f4 0x1421edf10  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_uint_NoCaseKey {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(Object* object);

Element* Scaleform_HashSetBase_GetAlt_uint_NoCaseKey(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_uint_NoCaseKey

// @f4 0x1421edf40  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_ResourceHandle {
struct Container {
    uint8_t* data;
};

int64_t Scaleform_HashSetBase_findIndexAlt_ResourceHandle(Container* self);

void* Scaleform_HashSetBase_GetAlt_ResourceHandle(Container* self)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_ResourceHandle(self);
    if (index >= 0)
        return self->data + (index * 5) * 8 + 0x20;
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ResourceHandle

// @f4 0x1421edf70  Scaleform/kernel/sf_stringhash.h:245
namespace ns_Scaleform_StringHashLH_GetAlt_uint_NoCaseKey {
// The key passed to the alternate-hash lookup: one pointer to a string.
struct NoCaseKey
{
    const void* m_string;  // 00
};

// A hash node, 32 bytes: the value at +8.
struct HashNode
{
    uint64_t m_unk00;       // 00
    unsigned int m_value;   // 08
    unsigned int m_unk0c;   // 0C
    uint64_t m_unk10;       // 10
    uint64_t m_unk18;       // 18
};

// The hash set stores its nodes in an array pointed to by its first field.
struct StringHash
{
    HashNode* m_nodes;  // 00

    bool Scaleform_StringHashLH_GetAlt_uint_NoCaseKey(const NoCaseKey& a_key, unsigned int* a_value) const;
};

// findIndexAlt: returns the node index, or a negative value if not found.
int64_t Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(const void* a_set, const NoCaseKey& a_key);

// src: PC_PDB_2019 0x1421edf70
bool StringHash::Scaleform_StringHashLH_GetAlt_uint_NoCaseKey(const NoCaseKey& key, unsigned int* pvalue) const
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(this, key);
    if (index >= 0) {
        HashNode* node = m_nodes + (index + 1);
        if (node != 0) {
            if (pvalue != 0) {
                *pvalue = node->m_value;
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_Scaleform_StringHashLH_GetAlt_uint_NoCaseKey

// @f4 0x1421ee050  Scaleform/kernel/sf_hash.h:383
namespace ns_Scaleform_HashSetBase_GetAlt_ResourceId {
struct Element
{
    uint8_t unknown000[0x20];
};

struct Object
{
    Element* unknown000;
};

int64_t Scaleform_HashSetBase_findIndexAlt_ResourceId(Object* object);

Element* Scaleform_HashSetBase_GetAlt_ResourceId(Object* object)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_ResourceId(object);
    if (index >= 0)
        return &object->unknown000[index + 1];
    return nullptr;
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ResourceId

// @f4 0x1421ee090  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_ShapeMeshProvider {
struct MeshProvider_RCImpl {
    virtual void V0();
    virtual void AddRef();
    virtual void Release();
};
struct ShapeMeshProvider {
    uint64_t u00, u08;
    MeshProvider_RCImpl ref;
};
struct PtrShape { ShapeMeshProvider* pObject; };
struct NodeRef { ShapeMeshProvider* const* pFirst; const PtrShape* pSecond; };
struct HashNode {
    ShapeMeshProvider* first;
    PtrShape second;
    void operator=(const NodeRef& src) {
        first = *src.pFirst;
        const PtrShape* s = src.pSecond;
        if (s->pObject) s->pObject->ref.AddRef();
        if (second.pObject) second.pObject->ref.Release();
        second.pObject = s->pObject;
    }
};
struct Entry {
    int64_t nextInChain;
    uint64_t cachedHash;
    HashNode value;
};
struct Table { uint64_t entryCount; uint64_t sizeMask; Entry entries[1]; };
extern "C" void Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef_2(void* self, void* pmemAddr, const NodeRef& key, uint64_t hash);
static inline uint64_t FixedHash8(const void* data) {
    uint64_t size = 8;
    const uint8_t* p = static_cast<const uint8_t*>(data);
    uint64_t h = 5381;
    while (size) {
        h = h * 65599 + p[--size];
    }
    return h;
}
struct HashSet {
    Table* pTable;
    int64_t FindIndexCore(const NodeRef& key, uint64_t hashValue) const {
        int64_t index = static_cast<int64_t>(hashValue);
        const Entry* e = &pTable->entries[index];
        if (e->nextInChain == -2 || e->cachedHash != hashValue) return -1;
        for (;;) {
            if (e->cachedHash == hashValue && e->value.first == *key.pFirst) return index;
            index = e->nextInChain;
            if (index == -1) break;
            e = &pTable->entries[index];
        }
        return -1;
    }
    void Set(void* pmemAddr, const NodeRef& key);
};
// src: PC_PDB_2019 0x1421ee090
void HashSet::Set(void* pmemAddr, const NodeRef& key) {
    uint64_t hashValue = FixedHash8(key.pFirst);
    int64_t index = -1;
    if (pTable != 0) {
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    }
    if (index >= 0) {
        pTable->entries[index].value = key;
    } else {
        Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef_2(this, pmemAddr, key, hashValue);
    }
}
}   // namespace ns_Scaleform_HashSetBase_Set_ShapeMeshProvider

// @f4 0x1421ee1c0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_ResourceId_StringLH {
// src: PC_PDB_2019 0x1421ee1c0
// Scaleform::HashSetBase<HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId>>, ...>::Set<NodeRef>
// (Scaleform/GFx/GFx_MovieDef.cpp): stores the value for a resource id, adding a new entry when it is not present.

struct ResourceId
{
    uint32_t idValue;
    bool operator==(const ResourceId& other) const { return idValue == other.idValue; }
};

struct StringLH
{
    void* dataDesc;
};

// Scaleform::String::operator=(const String&)
void Scaleform_String_operator_assign_SF_String(StringLH* destination, const StringLH* source);

struct ResourceNodeRef
{
    const ResourceId* pFirst;
    const StringLH* pSecond;
};

struct ResourceHashNode
{
    ResourceId first;
    StringLH second;

    ResourceHashNode& operator=(const ResourceNodeRef& src)
    {
        first = *src.pFirst;
        Scaleform_String_operator_assign_SF_String(&second, src.pSecond);
        return *this;
    }
};

struct ResourceHashEntry
{
    int64_t nextInChain;      // -2 empty, -1 end of chain
    uint64_t hashValue;
    ResourceHashNode value;

    bool IsEmpty() const { return nextInChain == -2; }
};

struct ResourceHashTable
{
    uint64_t entryCount;
    uint64_t sizeMask;
    ResourceHashEntry entries[1];
};

inline uint64_t HashResourceIdBytes(const void* data, uint64_t size)
{
    const uint8_t* bytes = (const uint8_t*)data;
    uint64_t hash = 5381;
    do
    {
        size--;
        hash = hash * 65599 + bytes[size];
    } while (size > 0);
    return hash;
}

struct ResourceHashSet
{
    ResourceHashTable* pTable;

    // Scaleform HashSetBase::add<NodeRef>
    void Scaleform_HashSetBase_add_ResourceId_StringLH(void* pmemAddr, const ResourceNodeRef& key, uint64_t hashValue);

    ResourceHashEntry& E(int64_t index) { return pTable->entries[index]; }

    int64_t FindIndexCore(const ResourceNodeRef& key, uint64_t hashValue)
    {
        int64_t index = (int64_t)hashValue;
        ResourceHashEntry* entry = &E(index);
        if (entry->IsEmpty() || entry->hashValue != hashValue)
            return -1;
        for (;;)
        {
            if (entry->hashValue == hashValue && entry->value.first == *key.pFirst)
                return index;
            index = entry->nextInChain;
            if (index == -1)
                break;
            entry = &E(index);
        }
        return -1;
    }

    void Scaleform_HashSetBase_Set_ResourceId_StringLH(void* pmemAddr, const ResourceNodeRef& key);
};

void ResourceHashSet::Scaleform_HashSetBase_Set_ResourceId_StringLH(void* pmemAddr, const ResourceNodeRef& key)
{
    uint64_t hashValue = HashResourceIdBytes(key.pFirst, sizeof(ResourceId));
    int64_t index = -1;
    if (pTable != 0)
        index = FindIndexCore(key, hashValue & pTable->sizeMask);
    if (index >= 0)
        E(index).value = key;
    else
        Scaleform_HashSetBase_add_ResourceId_StringLH(pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_ResourceId_StringLH

// @f4 0x1421ee2c0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_String_StringLH {
namespace Scaleform {

struct StringData {
    unsigned __int64 LengthAndFlags;  // length in the low 63 bits
    unsigned int RefCount;
    char Text[1];
};

struct String {
    unsigned __int64 HeapTypeBits;  // StringData pointer with flag bits in the low two bits
};

struct StringLH : String {};

struct HashSetBase {
    struct TableType {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;
};

}  // namespace Scaleform

extern "C" unsigned __int64 Scaleform_String_BernsteinHashFunctionCIS(const void* text, unsigned __int64 length, unsigned __int64 init);
extern "C" __int64 Scaleform_HashSetBase_findIndexCore_StringLH(Scaleform::HashSetBase* self, const Scaleform::StringLH* key, unsigned __int64 hashAndMask);
extern "C" void Scaleform_String_operator_assign_SF_String(Scaleform::String* dest, const Scaleform::StringLH* src);
extern "C" void Scaleform_HashSetBase_add_String_StringLH(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key, unsigned __int64 hash);

void Scaleform_HashSetBase_Set_AllocatorGH_StringLH(Scaleform::HashSetBase* self, void* pmemAddr, const Scaleform::StringLH* key)
{
    Scaleform::StringData* data = (Scaleform::StringData*)(key->HeapTypeBits & 0xFFFFFFFFFFFFFFFCull);
    unsigned __int64 hash = Scaleform_String_BernsteinHashFunctionCIS(data->Text, data->LengthAndFlags & 0x7FFFFFFFFFFFFFFFull, 0x1505ull);
    Scaleform::HashSetBase::TableType* table = self->pTable;
    if (table != nullptr)
    {
        __int64 index = Scaleform_HashSetBase_findIndexCore_StringLH(self, key, hash & table->SizeMask);
        if (index >= 0)
        {
            Scaleform::String* dest = (Scaleform::String*)&table[index + 2].EntryCount + index;
            Scaleform_String_operator_assign_SF_String(dest, key);
            return;
        }
    }
    Scaleform_HashSetBase_add_String_StringLH(self, pmemAddr, key, hash);
}
}   // namespace ns_Scaleform_HashSetBase_Set_String_StringLH

// @f4 0x1421ee370  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_ShapeMeshProvider(void* self, void* pmemAddr);
void* __fastcall Scaleform_HashsetCachedNodeEntry_ctor_Render_ShapeMeshProvider_Ptr_FixedSizeHash(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj {
    uint64_t pad[2];
    RefBase base;
};

struct Ptr {
    RefObj* pObject;
    void Construct(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct HashNode {
    void* First;
    Ptr Second;
    void Construct(const HashNode& src) {
        First = src.First;
        Second.Construct(src.Second);
    }
    void operator=(const HashNode& src) {
        First = src.First;
        Second = src.Second;
    }
};

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode Value;
    Entry(const Entry& o) {
        Scaleform_HashsetCachedNodeEntry_ctor_Render_ShapeMeshProvider_Ptr_FixedSizeHash(this, &o);
    }
    void SetValue(const HashNode& k) { Value = k; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee370
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_ShapeMeshProvider(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef

// @f4 0x1421ee510  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_MovieDef {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_HashOp(void* self, void* pmemAddr);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void __fastcall Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourceHandle_HashOp(void* dst, const void* src);
}

namespace Scaleform {

struct HashNode {
    uint32_t FirstId;
    uint32_t pad04;
    uint32_t HType;
    uint32_t pad0c;
    void* pResource;
    HashNode(const HashNode& o)
        : FirstId(o.FirstId), HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            Scaleform_GFx_Resource_AddRef(pResource);
        }
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle hash node into the coalesced hash set.
// src: PC_PDB_2019 0x1421ee510
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_HashOp(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.FirstId = key.FirstId;
        pe->Value.HType = key.HType;
        pe->Value.pResource = key.pResource;
        if (pe->Value.HType == 0 && pe->Value.pResource) {
            Scaleform_GFx_Resource_AddRef(pe->Value.pResource);
        }
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourceHandle_HashOp(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourceHandle_HashOp(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_MovieDef

// @f4 0x1421eec10  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef_2 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider(void* self, void* pmemAddr, size_t newSize);
void* __fastcall Scaleform_HashsetCachedNodeEntry_ctor_Render_ShapeMeshProvider_Ptr_FixedSizeHash(void* dst, const void* src);
}

namespace Scaleform {

struct RefBase {
    virtual void Dummy0();
    virtual void AddRef();
    virtual void Release();
};

struct RefObj {
    uint64_t pad[2];
    RefBase base;
};

struct Ptr {
    RefObj* pObject;
    void Construct(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        pObject = src.pObject;
    }
    void operator=(const Ptr& src) {
        if (src.pObject) {
            src.pObject->base.AddRef();
        }
        if (pObject) {
            pObject->base.Release();
        }
        pObject = src.pObject;
    }
};

struct NodeRef {
    void* const* pFirst;
    const Ptr* pSecond;
};
struct HashNode {
    void* First;
    Ptr Second;
    void Construct(const NodeRef& src) {
        First = *src.pFirst;
        Second.Construct(*src.pSecond);
    }
    void operator=(const NodeRef& src) {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
};

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode Value;
    Entry(const Entry& o) {
        Scaleform_HashsetCachedNodeEntry_ctor_Render_ShapeMeshProvider_Ptr_FixedSizeHash(this, &o);
    }
    void SetValue(const NodeRef& k) { Value = k; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts a cached-hash refcounted object entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421eec10
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_Render_ShapeMeshProvider_GFx_MovieDef_2

// @f4 0x1421eee00  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_MovieDef_2 {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_HashOp(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_GFx_Resource_AddRef(void* p);
void* __fastcall Scaleform_HashNode_operator_assign_ResourceId_ResourceHandle_HashOp_NodeRef(void* dst, const void* src);
}

namespace Scaleform {

struct LocalResourceHandle {
    uint32_t HType;
    void* pResource;
    LocalResourceHandle(const LocalResourceHandle& o) : HType(o.HType), pResource(o.pResource) {
        if (HType == 0 && pResource) {
            Scaleform_GFx_Resource_AddRef(pResource);
        }
    }
    void Construct(const LocalResourceHandle& o) {
        HType = o.HType;
        pResource = o.pResource;
        if (HType == 0 && pResource) {
            Scaleform_GFx_Resource_AddRef(pResource);
        }
    }
};

struct NodeRef {
    const uint32_t* pFirst;
    const LocalResourceHandle* pSecond;
};

struct HashNode {
    uint32_t FirstId;
    LocalResourceHandle Second;
    HashNode(const HashNode& o) : FirstId(o.FirstId), Second(o.Second) {}
    void Construct(const NodeRef& o) {
        FirstId = *o.pFirst;
        Second.Construct(*o.pSecond);
    }
};

struct Entry {
    intptr_t NextInChain;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), Value(o.Value) {}
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts a ResourceId-to-ResourceHandle node ref into the coalesced hash set.
// src: PC_PDB_2019 0x1421eee00
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_HashOp(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_HashOp(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->Value.Construct(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        uint32_t id = pe->Value.FirstId;
        size_t naturalIndex = ((id >> 8) ^ id) & pTable->SizeMask;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            Scaleform_HashNode_operator_assign_ResourceId_ResourceHandle_HashOp_NodeRef(&pe->Value, &key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            Scaleform_HashNode_operator_assign_ResourceId_ResourceHandle_HashOp_NodeRef(&pe->Value, &key);
            pe->NextInChain = -1;
        }
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_ResourceId_GFx_MovieDef_2

// @f4 0x1421ef900  Scaleform/kernel/sf_hash.h:681
namespace ns_Scaleform_HashSetBase_findIndex_uint {
// src: PC_PDB_2019 0x1421ef900
// Scaleform HashSetBase<unsigned int>::findIndex: -1 for an empty table, otherwise hashes the key bytes and
// returns the index of the matching entry in its bucket chain, or -1.

namespace Scaleform
{
template <class C>
class FixedSizeHash
{
public:
    unsigned __int64 operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        unsigned __int64 size = sizeof(C);
        unsigned __int64 h = 5381;
        while (size > 0)
        {
            size--;
            h = ((h << 16) + (h << 6) - h) + (unsigned __int64)p[size];
        }
        return h;
    }
};

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

template <>
template <>
__int64 HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>,
                    HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::findIndex<unsigned int>(const unsigned int& key) const
{
    if (!pTable)
        return -1;
    unsigned __int64 hashValue = FixedSizeHash<unsigned int>()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_uint

// @f4 0x1421ef990  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider {
namespace Scaleform
{
namespace Render
{
struct ShapeMeshProvider;  // src: PC_PDB_2019 0x1421ef990
} // namespace Render

struct ShapeMeshProviderPtr  // src: PDB 1.10.155
{
    Render::ShapeMeshProvider* pObject;  // 0x00
    Render::ShapeMeshProvider** pPrev;   // 0x08
};

struct HashsetCachedNodeEntry  // src: PDB 1.10.155
{
    unsigned __int64 NextInChain;  // 0x00
    unsigned __int64 HashValue;    // 0x08
    ShapeMeshProviderPtr Value;    // 0x10
};

struct TableType  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;        // 0x00
    unsigned __int64 SizeMask;          // 0x08
    HashsetCachedNodeEntry Entries[1];  // 0x10
};

struct HashSetBase  // src: PDB 1.10.155
{
    TableType* pTable;  // 0x00
};
} // namespace Scaleform

// HashSetBase<...>::findIndexAlt  // src: PC_PDB_2019 0x1421ef990
unsigned __int64 Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider(Scaleform::HashSetBase* self,
                               Scaleform::Render::ShapeMeshProvider* const& key)
{
    Scaleform::TableType* pTable = self->pTable;
    if (pTable == nullptr)
        return (unsigned __int64)-1;

    const unsigned __int8* pKeyBytes = (const unsigned __int8*)&key;
    unsigned __int64 remaining = 8;
    unsigned __int64 hash = 5381;
    do
    {
        hash = hash * 65599 + pKeyBytes[--remaining];
    } while (remaining != 0);

    unsigned __int64 hashIndex = hash & pTable->SizeMask;
    unsigned __int64 index = hashIndex;
    Scaleform::HashsetCachedNodeEntry* entry = &pTable->Entries[index];
    if (entry->NextInChain == (unsigned __int64)-2 || entry->HashValue != hashIndex)
    {
        index = (unsigned __int64)-1;
    }
    else
    {
        while (entry->HashValue != hashIndex || entry->Value.pObject != key)
        {
            index = entry->NextInChain;
            if (index == (unsigned __int64)-1)
            {
                index = (unsigned __int64)-1;
                break;
            }
            entry = &pTable->Entries[index];
        }
    }
    return index;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider

// @f4 0x1421efa20  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_bool_NoCaseKey {
struct String
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey
{
    const String* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);


struct HashSet
{
    TableType* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey(const NoCaseKey& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_FontMap(const NoCaseKey& key) const;
};

inline uint64_t AltHash(const NoCaseKey& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_FontMap(const NoCaseKey& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_bool_NoCaseKey

// @f4 0x1421efa90  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey {
struct String
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey
{
    const String* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);


struct HashSet
{
    TableType* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey(const NoCaseKey& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(const NoCaseKey& key) const;
};

inline uint64_t AltHash(const NoCaseKey& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey(const NoCaseKey& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_uint_NoCaseKey

// @f4 0x1421efb00  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_ResourceHandle {
struct String
{
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
        uint64_t GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    union DataDescUnion
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
    DataDescUnion u;
    DataDesc* GetData() const
    {
        DataDescUnion d;
        d.pData = u.pData;
        d.HeapTypeBits = (d.HeapTypeBits & ~(uint64_t)3);
        return d.pData;
    }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }
};

struct NoCaseKey
{
    const String* pStr;
};

uint64_t Scaleform_String_BernsteinHashFunctionCIS(const void* pdata, uint64_t size, uint64_t seed);


struct HashSet
{
    TableType* pTable;
    int64_t Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey(const NoCaseKey& key, uint64_t hashValue) const;
    int64_t Scaleform_HashSetBase_findIndexAlt_ResourceHandle(const NoCaseKey& key) const;
};

inline uint64_t AltHash(const NoCaseKey& key)
{
    return Scaleform_String_BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize(), 5381);
}

int64_t HashSet::Scaleform_HashSetBase_findIndexAlt_ResourceHandle(const NoCaseKey& key) const
{
    if (!pTable)
        return -1;
    uint64_t hashValue = AltHash(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_ResourceHandle

// @f4 0x1421efba0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_ResourceId {
namespace Scaleform {

class StringLH {
public:
    void* pData;
};

template <class T>
class FixedSizeHash {
public:
    static size_t SDBM_Hash(const void* dataIn, size_t size, size_t seed = 5381)
    {
        const unsigned char* data = static_cast<const unsigned char*>(dataIn);
        size_t h = seed;
        while (size > 0) {
            --size;
            h = (h << 16) + (h << 6) - h + static_cast<size_t>(data[size]);
        }
        return h;
    }

    size_t operator()(const T& data) const
    {
        return SDBM_Hash(&data, sizeof(T));
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    struct NodeAltHashF {
        template <class K>
        size_t operator()(const K& data) const
        {
            return HashF()(data);
        }
    };
};

template <class T, int SID>
struct AllocatorLH {
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    T Value;

    bool IsEmpty() const { return NextInChain == -2; }
    size_t GetCachedHash(size_t) const { return HashValue; }
};

namespace GFx {

class ResourceId {
public:
    unsigned long Id;

    bool operator==(const ResourceId& other) const
    {
        return Id == other.Id;
    }
};

}

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    const Entry& E(size_t index) const
    {
        return reinterpret_cast<const Entry*>(pTable + 1)[index];
    }

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
__int64 HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = AltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const Entry* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue)
        return -1;

    for (;;) {
        if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
            return index;

        index = e->NextInChain;
        if (index == -1)
            break;

        e = &E(static_cast<size_t>(index));
    }

    return -1;
}

typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > ResourceIdNode;
typedef HashSetBase<
    ResourceIdNode,
    ResourceIdNode::NodeHashF,
    ResourceIdNode::NodeAltHashF,
    AllocatorLH<GFx::ResourceId, 2>,
    HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>
> ResourceIdHashSetBase;

// src: PC_PDB_2019 0x1421efba0
template <>
template <>
__int64 ResourceIdHashSetBase::findIndexAlt<GFx::ResourceId>(const GFx::ResourceId& key) const
{
    if (pTable == 0)
        return -1;

    size_t hashValue = ResourceIdNode::NodeAltHashF()(key) & pTable->SizeMask;
    __int64 index = static_cast<__int64>(hashValue);
    const HashsetCachedNodeEntry<ResourceIdNode, ResourceIdNode::NodeHashF>* e = &E(static_cast<size_t>(index));
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != hashValue) {
        index = -1;
    } else {
        for (;;) {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value.First == key)
                break;

            index = e->NextInChain;
            if (index == -1) {
                index = -1;
                break;
            }

            e = &E(static_cast<size_t>(index));
        }
    }

    return index;
}

}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_ResourceId

// @f4 0x1421efc30  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_uint_FixedSizeHash {
struct Node {
    int64_t next;
    uint64_t key;
    uint32_t value;
    uint32_t unk14;
};

int64_t Scaleform_HashSetBase_findIndexCore_uint_FixedSizeHash(void** containerPtr, uint32_t* keyPtr, uint64_t hashValue)
{
    uint64_t* entries = (uint64_t*)*containerPtr;
    int64_t result = hashValue;

    Node* node = (Node*)&entries[(hashValue + 1) * 3 - 1];
    if (node->next != -2 && node->key == hashValue)
    {
        for (;;)
        {
            if (node->key == hashValue && node->value == *keyPtr)
                return result;

            int64_t next = node->next;
            if (next == -1)
                break;

            result = next;
            node = (Node*)&entries[(next + 1) * 3 - 1];
        }
    }

    return -1;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_uint_FixedSizeHash

// @f4 0x1421efc80  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ShapeMeshProvider {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ShapeMeshProvider;

struct HashNode
{
    intptr_t next;
    uintptr_t hash;
    ShapeMeshProvider* value;
    uint8_t unknown018[0x8];
};

struct HashTable
{
    uint8_t unknown000[0x10];
    HashNode entries[1];
};

class HashSetBase
{
public:
    int64_t findIndexCore(ShapeMeshProvider* const& key, uintptr_t hash) const;
    HashTable* table;
};

int64_t HashSetBase::findIndexCore(ShapeMeshProvider* const& key, uintptr_t hashValue) const
{
    HashTable* table = this->table;
    HashNode* entry = &table->entries[hashValue];
    uintptr_t index = hashValue;
    if (entry->next == -2 || entry->hash != hashValue)
        return -1;
    while (true)
    {
        if (entry->hash == hashValue && entry->value == key)
            return index;
        index = entry->next;
        if (index == -1)
            return -1;
        entry = &table->entries[index];
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ShapeMeshProvider

// @f4 0x1421efce0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorGH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		bool operator==(const NoCaseKey& strKey) const { return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0; }

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class U, class HashF> struct HashNode
	{
		C First;
		U Second;

		template <class K> bool operator==(const K& data) const { return First == data; }

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef HashNode<String, bool, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efce0 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorGH<bool, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey

// @f4 0x1421efd90  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef __int64 SPInt;

	template <class T, int SID> struct AllocatorLH
	{
	};

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			enum
			{
				Size_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
			};

			UPInt GetSize() const { return Size & ~((UPInt)1 << Size_LengthIsSizeShift); }

			UPInt Size;
			volatile int RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}
		UPInt GetSize() const { return GetData()->GetSize(); }
		const char* ToCStr() const { return GetData()->Data; }

		static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);
		static int CompareNoCase(const char* a, const char* b);

		struct NoCaseKey
		{
			const String* pStr;
		};

		struct NoCaseHashFunctor
		{
			UPInt operator()(const String& data) const
			{
				UPInt size = data.GetSize();
				const char* chars = data.ToCStr();
				return BernsteinHashFunctionCIS(chars, size);
			}
		};

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	// src: Scaleform 4 SDK (SF_StringHash.h)
	template <class U, class HashF> struct StringLH_HashNode
	{
		String First;
		U Second;

		template <class K> bool operator==(const K& key) const
		{
			return String::CompareNoCase(First.ToCStr(), key.pStr->ToCStr()) == 0;
		}

		struct NodeHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};

		struct NodeAltHashF
		{
			template <class K> UPInt operator()(const K& data) const { return HashF()(*data.pFirst); }
		};
	};

	// src: Scaleform 4 SDK (SF_Hash.h)
	template <class C, class HashF> class HashsetCachedNodeEntry
	{
	public:
		bool IsEmpty() const { return NextInChain == -2; }
		UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }

		SPInt NextInChain;
		UPInt HashValue;
		C Value;
	};

	template <class C, class HashF, class AltHashF, class Allocator, class Entry> class HashSetBase
	{
	public:
		struct TableType
		{
			UPInt EntryCount;
			UPInt SizeMask;
		};

		template <class K> SPInt findIndexCore(const K& key, UPInt hashValue) const
		{
			UPInt index = hashValue;
			const Entry* e = &E(index);

			if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
				return -1;

			while (1)
			{
				if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
				{
					return index;
				}

				index = e->NextInChain;
				if (index == (UPInt)-1)
					break;

				e = &E(index);
			}
			return -1;
		}

	private:
		const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

		TableType* pTable;
	};

	typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;

	// src: PC_PDB_2019 0x1421efd90 (Scaleform 4 GFx_MovieDef.cpp)
	template SPInt HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>,
		HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> >::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, UPInt hashValue) const;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey

// @f4 0x1421efe40  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey {
// src: PC_PDB_2019 0x1421efe40 (function name, class names)
// src: PDB 1.10.155 (member, parameter, helper and template names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, DataDesc with its Data member (the bytes before it are not read), NoCaseKey with its pStr member, DataDescUnion, the
    // members pData and HeapTypeBits, CompareNoCase, operator==, ToCStr, GetData): a counted string whose data
    // pointer carries the heap type in its low bits
    class String
    {
    public:
        struct DataDesc
        {
            unsigned char unknown000[0xc];
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        static int CompareNoCase(const char* str1, const char* str2);

        bool operator==(const NoCaseKey& strKey) const
        {
            return CompareNoCase(ToCStr(), strKey.pStr->ToCStr()) == 0;
        }

        // the low two bits carry the heap type and are cleared to reach the data
        DataDesc* GetData() const
        {
            DataDescUnion parts;
            parts.pData = pData;
            parts.HeapTypeBits = (parts.HeapTypeBits & ~static_cast<unsigned __int64>(3));
            return parts.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }

        struct NoCaseHashFunctor
        {
        };

    private:
        union DataDescUnion
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };

        union
        {
            DataDesc* pData;
            unsigned __int64 HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class and its base)
    class StringLH : public String
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (class and its layout); not read here
        class ResourceHandle
        {
        public:
            unsigned char unknown000[0x10];
        };
    }

    // src: PDB 1.10.155 (struct, members First and Second, the key-equality template, NodeHashF, NodeAltHashF)
    template <class T, class Hashing>
    struct StringLH_HashNode
    {
        template <class Probe>
        bool operator==(const Probe& other) const { return First == other; }

        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        StringLH First;
        T Second;
    };

    // src: PDB 1.10.155 (struct)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members NextInChain, HashValue and Value, IsEmpty, GetCachedHash)
    template <class Item, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Item Value;
    };

    // src: PDB 1.10.155 (members pTable, TableType with EntryCount and SizeMask, E, findIndexCore)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        TableType* pTable;

    private:
        // the entries follow the table's header
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Probe>
        __int64 findIndexCore(const Probe& key, unsigned __int64 hashValue) const;
    };

    typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceNode;

    template <>
    template <>
    __int64 HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                        AllocatorLH<GFx::ResourceHandle, 2>,
                        HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF> >
        ::findIndexCore<String::NoCaseKey>(const String::NoCaseKey& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const HashsetCachedNodeEntry<ResourceNode, ResourceNode::NodeHashF>* entry = &E(index);

        // an empty slot, or one taken by another chain, means the key is not there
        if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
        {
            return -1;
        }

        for (;;)
        {
            if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
            {
                return index;
            }

            index = entry->NextInChain;
            if (index == static_cast<unsigned __int64>(-1))
            {
                break;
            }

            entry = &E(index);
        }
        return -1;
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey

// @f4 0x1421effb0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ResourceId {
namespace Scaleform
{
namespace GFx
{
class Resource;
class ResourceLib;

class ResourceId
{
public:
    class HashOp
    {
    public:
        size_t operator()(const ResourceId& key) const
        {
            const size_t id = key.Id;
            return (id >> 8) ^ id;
        }
    };

    bool operator==(const ResourceId& key) const { return Id == key.Id; }

private:
    unsigned long Id;
};

class ResourceHandle
{
    Resource* pResource;
    ResourceLib* pLibrary;
};
}

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF
    {
        size_t operator()(const HashNode& node) const { return Hash()(node.First); }
    };

    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class T, int Stat>
struct AllocatorLH;

template <class Node, class Hash>
class HashsetNodeEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    size_t GetCachedHash(size_t mask) const { return Hash()(Value) & mask; }

    intptr_t NextInChain;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp> ResourceNode;
typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
typedef HashSetBase<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF,
                    AllocatorLH<GFx::ResourceId, 2>, ResourceEntry> ResourceHashSet;

// src: PC_PDB_2019 0x1421effb0
template <>
template <>
intptr_t ResourceHashSet::findIndexCore<GFx::ResourceId>(const GFx::ResourceId& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const ResourceEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != ResourceEntry::Empty &&
        entry->GetCachedHash(table->SizeMask) == hashValue)
    {
        for (;;)
        {
            if (entry->GetCachedHash(table->SizeMask) == hashValue && entry->Value.First == key)
                return index;

            index = entry->NextInChain;
            if (index == ResourceEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return ResourceEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ResourceId

// @f4 0x1421f0090  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH {
namespace Scaleform
{

class String
{
public:
    struct NoCaseHashFunctor
    {
        size_t operator()(const String& key) const
        {
            return static_cast<size_t>(key.HeapTypeBits);
        }
    };

    struct DataDesc
    {
        size_t Size;
        long RefCount;
        char Data[1];
    };

    const DataDesc* GetData() const
    {
        return reinterpret_cast<const DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

    const char* ToCStr() const { return GetData()->Data; }

    bool operator==(const String& other) const
    {
        return strcmp(ToCStr(), other.ToCStr()) == 0;
    }

private:
    uintptr_t HeapTypeBits;
};

class StringLH : public String
{
};

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    enum { Empty = -2, EndOfChain = -1 };

    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
private:
    template <class Key>
    intptr_t findIndexCore(const Key& key, size_t hashValue) const;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef HashsetCachedEntry<String, String::NoCaseHashFunctor> StringEntry;
typedef HashSetBase<String, String::NoCaseHashFunctor, String::NoCaseHashFunctor,
                    AllocatorGH<String, 2>, StringEntry> StringHashSet;

// src: PC_PDB_2019 0x1421f0090
template <>
template <>
intptr_t StringHashSet::findIndexCore<StringLH>(const StringLH& key, size_t hashValue) const
{
    TableType* table = pTable;
    intptr_t index = hashValue;
    const StringEntry* entry = &table->Entries()[index];

    if (entry->NextInChain != StringEntry::Empty && entry->HashValue == hashValue)
    {
        for (;;)
        {
            if (entry->HashValue == hashValue && entry->Value == key)
                return index;

            index = entry->NextInChain;
            if (index == StringEntry::EndOfChain)
                break;
            entry = &table->Entries()[index];
        }
    }

    return StringEntry::EndOfChain;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_StringLH

// @f4 0x1421f0210  Scaleform/kernel/sf_array.h:434
namespace ns_Scaleform_ArrayBase_ctor_MovieDataDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append_MovieDataDef(Object*, void*, void*);

void* Scaleform_ArrayBase_ctor_MovieDataDef(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = a->m18;
    Scaleform_ArrayDataDH_Append_MovieDataDef(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayBase_ctor_MovieDataDef

// @f4 0x1421f0270  Scaleform/kernel/sf_array.h:922
namespace ns_Scaleform_ArrayDH_ctor_MovieDataDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append_MovieDataDef(Object*, void*, void*);

void* Scaleform_ArrayDH_ctor_MovieDataDef(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = a->m18;
    Scaleform_ArrayDataDH_Append_MovieDataDef(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDH_ctor_MovieDataDef

// @f4 0x1421f0450  Scaleform/kernel/sf_array.h:290
namespace ns_Scaleform_ArrayDataDH_ctor_MovieDataDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void Scaleform_ArrayDataDH_Append_MovieDataDef(Object*, void*, void*);

void* Scaleform_ArrayDataDH_ctor_MovieDataDef(Object* apArg1, Object2* a)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = a->m18;
    Scaleform_ArrayDataDH_Append_MovieDataDef(apArg1, a->m0, a->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_ArrayDataDH_ctor_MovieDataDef

// @f4 0x1421f05f0  Scaleform/kernel/sf_hash.h:1147
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_ctor_GFx_MovieDef(uint64_t *self,uint64_t *src)
{
  int64_t value1;

  *self = *src;
  value1 = src[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  self[1] = src[1];
  return self;
}

// @f4 0x1421f0630  Scaleform/kernel/sf_hash.h:1148
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_ctor_Render_ShapeMeshProvider_Ptr_FixedSizeHash_NodeRef(uint64_t *self,uint64_t *src)
{
  int64_t *value1;
  int64_t value2;

  *self = *(uint64_t *)*src;
  value1 = (int64_t *)src[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  self[1] = *value1;
  return self;
}

// @f4 0x1421f0680  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_ResourceId_ResourceHandle_HashOp {
extern void Scaleform_GFx_Resource_AddRef(void*);

uint32_t * Scaleform_HashNode_ctor_GFx_ResourceId_ResourceHandle_HashOp(uint32_t *self,uint32_t *src)
{
  int value1;
  int64_t value2;

  *self = *src;
  value1 = src[2];
  self[2] = value1;
  value2 = *(int64_t *)(src + 4);
  *(int64_t *)(self + 4) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    Scaleform_GFx_Resource_AddRef((void*)value2);
  }
  return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_ResourceId_ResourceHandle_HashOp

// @f4 0x1421f06c0  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_ResourceId_ResourceHandle_HashOp_NodeRef {
extern void Scaleform_GFx_Resource_AddRef(void*);

uint32_t * Scaleform_HashNode_ctor_ResourceId_ResourceHandle_HashOp_NodeRef(uint32_t *self,uint64_t *src)
{
  int value1;
  int *value2;
  int64_t value3;

  *self = *(uint32_t *)*src;
  value2 = (int *)src[1];
  value1 = *value2;
  self[2] = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(self + 4) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    Scaleform_GFx_Resource_AddRef((void*)value3);
  }
  return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_ResourceId_ResourceHandle_HashOp_NodeRef

// @f4 0x1421f0700  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_GFx_ResourceId_StringLH_FixedSizeHash {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_HashNode_ctor_GFx_ResourceId_StringLH_FixedSizeHash(Object2* apArg1, Object* src)
{
    apArg1->m0 = src->m0;
    Scaleform_StringLH_CopyConstructHelper(&apArg1->m8, &src->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_GFx_ResourceId_StringLH_FixedSizeHash

// @f4 0x1421f0730  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_ResourceId_StringLH_FixedSizeHash_NodeRef {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint32_t * Scaleform_HashNode_ctor_ResourceId_StringLH_FixedSizeHash_NodeRef(uint32_t *self,uint64_t *src)
{
  *self = *(uint32_t *)*src;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(self + 2), (uint64_t)(src[1]));
  return self;
}
}   // namespace ns_Scaleform_HashNode_ctor_ResourceId_StringLH_FixedSizeHash_NodeRef

// @f4 0x1421f0760  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_String_bool {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor_SF_String(void*, void*);

void* Scaleform_HashNode_ctor_String_bool(Object2* apArg1, Object* src)
{
    Scaleform_String_ctor_SF_String(apArg1, src);
    apArg1->m8 = src->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_String_bool

// @f4 0x1421f0790  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_String_bool_NoCaseHashFunctor_NodeRef {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_ctor_SF_String(void*, void*);

void* Scaleform_HashNode_ctor_String_bool_NoCaseHashFunctor_NodeRef(Object3* apArg1, Object* src)
{
    Scaleform_String_ctor_SF_String(apArg1, src->m0);
    apArg1->m8 = src->m8->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_ctor_String_bool_NoCaseHashFunctor_NodeRef

// @f4 0x1421f08d0  Scaleform/kernel/sf_hash.h:153
namespace ns_Scaleform_HashsetCachedEntry_ctor_String {
// src: PC_PDB_2019 0x1421f08d0
// HashsetCachedEntry<String, NoCaseHashFunctor> copy constructor.
struct EntryStub {
	unsigned long long first;
	unsigned long long second;
	void *text;
};

void *Scaleform_String_ctor_SF_String(void *dst, const void *src);

EntryStub *Scaleform_HashsetCachedEntry_ctor_String(EntryStub *self, const EntryStub *e)
{
	self->first = e->first;
	self->second = e->second;
	Scaleform_String_ctor_SF_String(&self->text, &e->text);
	return self;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_String

// @f4 0x1421f0900  Scaleform/kernel/sf_hash.h:155
namespace ns_Scaleform_HashsetCachedEntry_ctor_String_NoCaseHashFunctor_int64 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

void Scaleform_String_ctor_SF_String(void*, void*, void*);

void* Scaleform_HashsetCachedEntry_ctor_String_NoCaseHashFunctor_int64(Object* apArg1, void* key, void* next)
{
    apArg1->m0 = next;
    Scaleform_String_ctor_SF_String(&apArg1->m10, key, next);
    return apArg1;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_String_NoCaseHashFunctor_int64

// @f4 0x1421f0920  Scaleform/kernel/sf_hash.h:1234
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_Render_ShapeMeshProvider_Ptr_int64(uint64_t *self,uint64_t *key,uint64_t next)
{
  int64_t value1;

  *self = next;
  self[2] = *key;
  value1 = key[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  self[3] = key[1];
  return self;
}

// @f4 0x1421f0970  Scaleform/kernel/sf_hash.h:1236
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_Render_ShapeMeshProvider_Ptr_NodeRef(uint64_t *self,uint64_t *keyRef,uint64_t next)
{
  int64_t *value1;
  int64_t value2;

  *self = next;
  self[2] = *(uint64_t *)*keyRef;
  value1 = (int64_t *)keyRef[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  self[3] = *value1;
  return self;
}

// @f4 0x1421f09c0  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_Render_GFx_MovieDef {
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_Render_ShapeMeshProvider_Ptr_FixedSizeHash(uint64_t *self,uint64_t *e)
{
  int64_t value1;

  *self = *e;
  self[1] = e[1];
  self[2] = e[2];
  value1 = e[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  self[3] = e[3];
  return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_Render_GFx_MovieDef

// @f4 0x1421f0a10  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_ResourceId_StringLH_FixedSizeHash_int64 {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_ResourceId_StringLH_int64(uint64_t *self,uint32_t *key,uint64_t next)
{
  *self = next;
  *(uint32_t *)(self + 2) = *key;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(self + 3), (uint64_t)(key + 2));
  return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_ResourceId_StringLH_FixedSizeHash_int64

// @f4 0x1421f0a40  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_ResourceId_StringLH_NodeRef {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);

uint64_t * Scaleform_HashsetCachedNodeEntry_ctor_ResourceId_StringLH_NodeRef(uint64_t *self,uint64_t *keyRef,uint64_t next)
{
  *self = next;
  *(uint32_t *)(self + 2) = *(uint32_t *)*keyRef;
  Scaleform_StringLH_CopyConstructHelper((uint64_t)(self + 3), (uint64_t)(keyRef[1]));
  return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_ResourceId_StringLH_NodeRef

// @f4 0x1421f0a70  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_GFx_MovieDef {
// addr: 0x1421f0a70
// src: reasoned struct copy with string helper

namespace Scaleform {
class String final {
    uint8_t pad[0x18];
};

struct Struct;

class StringLH final {
    uint8_t pad[0x18];
    friend struct Struct;
    private:
    void CopyConstructHelper(const String& other);
};

struct Struct {
    uint64_t a;
    uint64_t b;
    uint32_t c;
    uint32_t pad32;
    Scaleform::StringLH str;

    void Copy(const Struct& source) {
        a = source.a;
        b = source.b;
        c = source.c;
        str.CopyConstructHelper(reinterpret_cast<const Scaleform::String&>(source.str));
    }
};
}

extern "C" Scaleform::Struct* Scaleform_HashsetCachedNodeEntry_ctor_GFx_ResourceId_StringLH(Scaleform::Struct* self, const Scaleform::Struct* e)
{
    self->Copy(*e);
    return self;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_GFx_GFx_MovieDef

// @f4 0x1421f0ab0  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_bool_NoCaseHashFunctor_int64 {
// src: PC_PDB_2019 0x1421f0ab0
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: stores the chain link and copies the
// node (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringBoolNoCaseNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_bool_NoCaseHashFunctor_int64

// @f4 0x1421f0af0  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_bool_NoCaseHashFunctor_NodeRef {
namespace Scaleform {
class String { public: String(const String& src); uintptr_t HeapTypeBits; struct NoCaseHashFunctor {}; };
template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef { const C* pFirst; const U* pSecond; };
    struct NodeHashF {};
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    C First;
    U Second;
};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    HashsetCachedNodeEntry(const typename C::NodeRef& key, intptr_t next);
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
}

using namespace Scaleform;
typedef HashNode<String, bool, String::NoCaseHashFunctor> SBNode;

// src: PC_PDB_2019 0x1421f0af0
template <>
HashsetCachedNodeEntry<SBNode, SBNode::NodeHashF>::HashsetCachedNodeEntry(const SBNode::NodeRef& key, intptr_t next) : NextInChain(next), Value(key) {
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_String_bool_NoCaseHashFunctor_NodeRef

// @f4 0x1421f0b40  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_String_bool_NoCaseHashFunctor {
// src: PC_PDB_2019 0x1421f0b40
// Scaleform hash-set cached entry for a case-insensitive String -> bool node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

    String(const String& src);

private:
    void* pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringBoolNoCaseNode;

template <>
HashsetCachedNodeEntry<StringBoolNoCaseNode, StringBoolNoCaseNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_String_bool_NoCaseHashFunctor

// @f4 0x1421f0b90  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_uint_String_NoCaseHashFunctor_int64 {
namespace Scaleform {

class String
{
public:
    struct NoCaseHashFunctor {};
    uintptr_t pData;
};

class StringLH : public String
{
public:
    StringLH(const StringLH& src) { CopyConstructHelper(src); }
private:
    void CopyConstructHelper(const String& src);
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    StringLH First;
    C Second;
    StringLH_HashNode(const StringLH_HashNode& o) : First(o.First), Second(o.Second) {}
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, int64_t next);
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

// src: PC_PDB_2019 0x1421f0b90
template <class C, class H>
HashsetCachedNodeEntry<C, H>::HashsetCachedNodeEntry(const C& key, int64_t next)
    : NextInChain(next), Value(key)
{
}

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> Node;
template HashsetCachedNodeEntry<Node, Node::NodeHashF>::HashsetCachedNodeEntry(const Node&, int64_t);

}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_uint_String_NoCaseHashFunctor_int64

// @f4 0x1421f0bd0  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_uint_String_NoCaseHashFunctor_NodeRef {
// src: PC_PDB_2019 0x1421f0bd0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node, built from a node reference: stores
// the chain link and copies the referenced key and value (the cached hash value is filled in by the caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHUIntNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_uint_String_NoCaseHashFunctor_NodeRef

// @f4 0x1421f0c10  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_uint_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f0c10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> uint node: copy constructor (chain link, cached
// hash value and node).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> StringLHUIntNode;

template <>
HashsetCachedNodeEntry<StringLHUIntNode, StringLHUIntNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_uint_GFx_MovieDef

// @f4 0x1421f0c60  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_ResourceHandle_String_NoCaseHashFunctor_int64 {
// src: PC_PDB_2019 0x1421f0c60
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: stores the chain link and
// copies the node (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode& key, __int64 next)
    : NextInChain(next), Value(key)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_ResourceHandle_String_NoCaseHashFunctor_int64

// @f4 0x1421f0cb0  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_ResourceHandle_String_NoCaseHashFunctor_NodeRef {
// src: PC_PDB_2019 0x1421f0cb0
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node, built from a node reference: stores
// the chain link and copies the referenced key and value (a pointer handle adds a reference to its resource; the cached hash value is filled in by the
// caller).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const StringLHResourceNode::NodeRef& keyRef, __int64 next)
    : NextInChain(next), Value(keyRef)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_ResourceHandle_String_NoCaseHashFunctor_NodeRef

// @f4 0x1421f0d10  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f0d10
// Scaleform hash-set cached entry for a case-insensitive StringLH -> ResourceHandle node: copy constructor (chain link, cached
// hash value and node; a pointer handle adds a reference to its resource).

namespace Scaleform
{
class String
{
public:
    struct NoCaseHashFunctor
    {
    };

protected:
    void* pData;
};

class StringLH : public String
{
public:
    StringLH(const String& src) { CopyConstructHelper(src); }
    StringLH(const StringLH& src) { CopyConstructHelper(src); }

private:
    void CopyConstructHelper(const String& src);
};

namespace GFx
{
class Resource
{
public:
    void AddRef();
};

class ResourceHandle
{
public:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };

    ResourceHandle(const ResourceHandle& src)
    {
        HType = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }

    HandleType HType;
    Resource* pResource;
};
}

template <class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeRef
    {
        const String* pFirst;
        const U* pSecond;
    };

    StringLH_HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}

    StringLH First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, __int64 next);
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, __int64 next);
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> StringLHResourceNode;

template <>
HashsetCachedNodeEntry<StringLHResourceNode, StringLHResourceNode::NodeHashF>::HashsetCachedNodeEntry(
    const HashsetCachedNodeEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_StringLH_HashNode_GFx_GFx_MovieDef

// @f4 0x1421f0d70  Scaleform/kernel/sf_hash.h:1199
namespace ns_Scaleform_HashsetNodeEntry_ctor_ResourceId_ResourceHandle_HashOp_int64 {
namespace Scaleform {

namespace GFx {

class Resource {
public:
    void AddRef();
};

struct ResourceId {
    struct HashOp {};
    unsigned int id;
};

struct ResourceHandle {
    unsigned int kind;
    Resource* resource;
};

}  // namespace GFx

template <class K, class V, class H>
struct HashNode {
    struct NodeHashF {};
    K First;
    V Second;
};

template <class T, class F>
class HashsetNodeEntry {
public:
    HashsetNodeEntry(const T& key, long long next);

    long long NextInChain;
    T Value;
};

// src: PC_PDB_2019 0x1421f0d70
template <class T, class F>
HashsetNodeEntry<T, F>::HashsetNodeEntry(const T& key, long long next)
{
    NextInChain = next;
    Value.First.id = key.First.id;
    Value.Second.kind = key.Second.kind;
    Value.Second.resource = key.Second.resource;
    if (Value.Second.kind == 0 && Value.Second.resource != nullptr) {
        Value.Second.resource->AddRef();
    }
}

template class HashsetNodeEntry<HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>,
                                HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::NodeHashF>;

}  // namespace Scaleform
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_ResourceId_ResourceHandle_HashOp_int64

// @f4 0x1421f0db0  Scaleform/kernel/sf_hash.h:1201
namespace ns_Scaleform_HashsetNodeEntry_ctor_ResourceId_ResourceHandle_HashOp_NodeRef {
extern void Scaleform_GFx_Resource_AddRef(void*);

uint64_t * Scaleform_HashsetNodeEntry_ctor_ResourceId_ResourceHandle_HashOp_NodeRef(uint64_t *self,uint64_t *keyRef,uint64_t next)
{
  int value1;
  int *value2;
  int64_t value3;

  *self = next;
  *(uint32_t *)(self + 1) = *(uint32_t *)*keyRef;
  value2 = (int *)keyRef[1];
  value1 = *value2;
  *(int *)(self + 2) = value1;
  value3 = *(int64_t *)(value2 + 2);
  self[3] = value3;
  if ((value1 == 0) && (value3 != 0)) {
    Scaleform_GFx_Resource_AddRef((void*)value3);
  }
  return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_ResourceId_ResourceHandle_HashOp_NodeRef

// @f4 0x1421f0df0  Scaleform/kernel/sf_hash.h:1197
namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ResourceId_ResourceHandle_HashOp {
extern void Scaleform_GFx_Resource_AddRef(void*);

uint64_t * Scaleform_HashsetNodeEntry_ctor_GFx_ResourceId_ResourceHandle_HashOp(uint64_t *self,uint64_t *e)
{
  int value1;
  int64_t value2;

  *self = *e;
  *(uint32_t *)(self + 1) = *(uint32_t *)(e + 1);
  value1 = *(int *)(e + 2);
  *(int *)(self + 2) = value1;
  value2 = e[3];
  self[3] = value2;
  if ((value1 == 0) && (value2 != 0)) {
    Scaleform_GFx_Resource_AddRef((void*)value2);
  }
  return self;
}
}   // namespace ns_Scaleform_HashsetNodeEntry_ctor_GFx_ResourceId_ResourceHandle_HashOp

// @f4 0x1421f0ee0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_ctor(ObjectSlot* slot, void* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_ctor

// @f4 0x1421f0f40  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_ctor {
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_ctor(ObjectSlot* slot, void* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_ctor

// @f4 0x1421f0fa0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef_2 {
struct MeshProvider_RCImpl
{
    virtual void v0();
    virtual void AddRef();
};

struct ShapeMeshProvider
{
    virtual void v0();
    virtual void v1();
    char unk08[8];
    MeshProvider_RCImpl ref;
};

struct Ptr
{
    ShapeMeshProvider* pObject;
    Ptr* Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef_2(ShapeMeshProvider* pobj);
};

Ptr* Ptr::Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef_2(ShapeMeshProvider* pobj)
{
    if (pobj)
        pobj->ref.AddRef();
    pObject = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_ShapeMeshProvider_ctor_GFx_MovieDef_2

// @f4 0x1421f10e0  Scaleform/kernel/sf_stringhash.h:137
namespace ns_Scaleform_StringLH_HashNode_ctor_uint {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_StringLH_HashNode_ctor_uint(Object2* apArg1, Object* src)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1, src);
    apArg1->m8 = src->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_uint

// @f4 0x1421f1110  Scaleform/kernel/sf_stringhash.h:138
namespace ns_Scaleform_StringLH_HashNode_ctor_uint_NodeRef {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_StringLH_CopyConstructHelper(void*, void*);

void* Scaleform_StringLH_HashNode_ctor_uint_NodeRef(Object3* apArg1, Object* src)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1, src->m0);
    apArg1->m8 = src->m8->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_uint_NodeRef

// @f4 0x1421f1140  Scaleform/kernel/sf_stringhash.h:137
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_ResourceHandle {
extern void Scaleform_StringLH_CopyConstructHelper(void);
extern void Scaleform_GFx_Resource_AddRef(void*);

int64_t Scaleform_StringLH_HashNode_ctor_GFx(int64_t self,int64_t src)
{
  int value1;
  int64_t value2;

  Scaleform_StringLH_CopyConstructHelper();
  value1 = *(int *)(src + 8);
  *(int *)(self + 8) = value1;
  value2 = *(int64_t *)(src + 0x10);
  *(int64_t *)(self + 0x10) = value2;
  if ((value1 == 0) && (value2 != 0)) {
    Scaleform_GFx_Resource_AddRef((void*)value2);
  }
  return self;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_ResourceHandle

// @f4 0x1421f1180  Scaleform/kernel/sf_stringhash.h:138
namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_ResourceHandle_NodeRef {
extern void Scaleform_StringLH_CopyConstructHelper(uint64_t, uint64_t);
extern void Scaleform_GFx_Resource_AddRef(void*);

int64_t Scaleform_StringLH_HashNode_ctor_GFx_ResourceHandle_NodeRef(int64_t self,uint64_t *src)
{
  int value1;
  int *value2;
  int64_t value3;

  Scaleform_StringLH_CopyConstructHelper((uint64_t)(self), (uint64_t)(*src));
  value2 = (int *)src[1];
  value1 = *value2;
  *(int *)(self + 8) = value1;
  value3 = *(int64_t *)(value2 + 2);
  *(int64_t *)(self + 0x10) = value3;
  if ((value1 == 0) && (value3 != 0)) {
    Scaleform_GFx_Resource_AddRef((void*)value3);
  }
  return self;
}
}   // namespace ns_Scaleform_StringLH_HashNode_ctor_GFx_ResourceHandle_NodeRef

// @f4 0x1421f1550  Scaleform/gfx/GFx_ShapeSwf.h:165
// Base constructor of the object.
void Scaleform_GFx_ShapeDataBase_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_ConstShapeNoStyles_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_ConstShapeNoStyles_ctor(ConstructedObject* object)
{
    Scaleform_GFx_ShapeDataBase_ctor(object);
    object->vtable = &Scaleform_GFx_ConstShapeNoStyles_vftable;
    return object;
}

// @f4 0x1421f1760  Scaleform/gfx/GFx_MovieDef.h:1791
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_ctor {
// src: PC_PDB_2019 0x1421f1760
// Scaleform GFx place-object record: the unpacked placement of one character.

extern const unsigned char Scaleform_GFx_GFxPlaceObjectUnpacked_vftable[];

namespace Scaleform {
namespace Render {

class FilterSet;

// Color transform of an unpacked character (32 bytes).
class Cxform
{
public:
    Cxform();
    ~Cxform();

    float Values[8];
};

// 2x4 component matrix.
struct Matrix2x4
{
    float M[2][4];
};

// Intrusive pointer to a reference-counted object.
template <class T>
class Ptr
{
public:
    T* pObject;
};

}

namespace GFx {

struct ResourceId
{
    unsigned int Id;
};

struct CharPosInfoFlags
{
    unsigned short Flags;
};

// src: PDB 1.10.155
class __declspec(align(16)) CharPosInfo
{
public:
    CharPosInfo()
        : ColorTransform()
    {
        Matrix_1.M[0][0] = 1.0f;
        Matrix_1.M[0][1] = 0.0f;
        Matrix_1.M[0][2] = 0.0f;
        Matrix_1.M[0][3] = 0.0f;
        Matrix_1.M[1][0] = 0.0f;
        Matrix_1.M[1][1] = 1.0f;
        Matrix_1.M[1][2] = 0.0f;
        Matrix_1.M[1][3] = 0.0f;
        pFilters.pObject = 0;
        CharacterId.Id = 0x40000;
    }

    Scaleform::Render::Cxform ColorTransform;                        // 00
    Scaleform::Render::Matrix2x4 Matrix_1;                           // 20
    Scaleform::Render::Ptr<Scaleform::Render::FilterSet> pFilters;   // 40
    float Ratio;                                                     // 48
    int Depth;                                                       // 4c
    ResourceId CharacterId;                                          // 50
    const char* ClassName;                                           // 58
    unsigned short ClipDepth;                                        // 60
    CharPosInfoFlags Flags;                                          // 62
    unsigned char BlendMode;                                         // 64
    unsigned char Visible;                                           // 65
};

// src: PDB 1.10.155
class GFxPlaceObjectBase
{
public:
    GFxPlaceObjectBase(void* apVftable)
        : pVftable(apVftable)
    {
    }

    void* pVftable;   // 00
};

class GFxPlaceObjectUnpacked : public GFxPlaceObjectBase
{
public:
    GFxPlaceObjectUnpacked();

    CharPosInfo Pos;   // 10
};

GFxPlaceObjectUnpacked::GFxPlaceObjectUnpacked()
    : GFxPlaceObjectBase((void*)Scaleform_GFx_GFxPlaceObjectUnpacked_vftable)
    , Pos()
{
    Pos.ClipDepth = 0;
    Pos.Flags.Flags = 0;
    Pos.Ratio = 0.0f;
    Pos.Depth = 0;
    Pos.ClassName = 0;
    Pos.BlendMode = 0;
    Pos.Visible = 1;
}

}
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_ctor

// @f4 0x1421f17d0  Scaleform/gfx/GFx_ImageCreator.h:119
namespace ns_Scaleform_GFx_ImageCreateExportInfo_ctor {
struct ImageCreateExportInfo;

struct ImageCreateExportInfo
{
    int Type; // +0x0
    uint8_t pad4[0x4];
    void* pHeap; // +0x8
    int Use; // +0x10
    int RUse; // +0x14
    void* pLog; // +0x18
    void* pFileOpener; // +0x20
    void* pIFHRegistry; // +0x28
    void* pMovie; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
};

void Scaleform_String_ctor_SF_String_2(void*, void*, int, int);

void* Scaleform_GFx_ImageCreateExportInfo_ctor(ImageCreateExportInfo* apArg1, void* heap, unsigned int imageUse, int resourceUse)
{
    apArg1->Type = 2;
    apArg1->pHeap = heap;
    apArg1->Use = imageUse;
    apArg1->RUse = resourceUse;
    apArg1->pLog = 0;
    apArg1->pFileOpener = 0;
    apArg1->pIFHRegistry = 0;
    apArg1->pMovie = 0;
    Scaleform_String_ctor_SF_String_2(&apArg1->m48, heap, imageUse, resourceUse);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ImageCreateExportInfo_ctor

// @f4 0x1421f1830  Scaleform/gfx/GFx_Loader.h:710
namespace ns_Scaleform_GFx_ProgressHandler_Info_ctor {
// src: PC_PDB_2019 0x1421f1830 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class Info
{
public:
    Info(Scaleform::String const&, unsigned int, unsigned int, unsigned int, unsigned int);

    Scaleform::String FileUrl;   // 00
    unsigned int BytesLoaded;   // 08
    unsigned int TotalBytes;   // 0C
    unsigned int FrameLoading;   // 10
    unsigned int TotalFrames;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::Info::Info(Scaleform::String const& fileUrl, unsigned int bytesLoaded, unsigned int totalBytes, unsigned int frameLoading, unsigned int totalFrames)
    : FileUrl(fileUrl), BytesLoaded((unsigned int)bytesLoaded), TotalBytes((unsigned int)totalBytes), FrameLoading((unsigned int)frameLoading), TotalFrames((unsigned int)totalFrames)
{
}
}   // namespace ns_Scaleform_GFx_ProgressHandler_Info_ctor

// @f4 0x1421f1d70  Scaleform/gfx/GFx_MovieDef.h:331
namespace ns_Scaleform_GFx_LoadUpdateSync_ctor {
struct LoadUpdateSync;

struct LoadUpdateSync
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    char pad11[0x27];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_LoadUpdateSync_vftable[];
void Scaleform_Mutex_ctor(void*, unsigned char, int);
void Scaleform_WaitCondition_ctor(void*);

void* Scaleform_GFx_LoadUpdateSync_ctor(LoadUpdateSync* apArg1)
{
    apArg1->m0 = Scaleform_RefCountImplCore_vftable;
    (&apArg1->m0)[0] = Scaleform_GFx_LoadUpdateSync_vftable;
    (&apArg1->m8)[0] = 1;
    Scaleform_Mutex_ctor(&apArg1->m10, 1, 0);
    Scaleform_WaitCondition_ctor(&apArg1->m38);
    apArg1->m40 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_ctor

// @f4 0x1421f1f90  Scaleform/gfx/GFx_MovieDef.cpp:119
namespace ns_Scaleform_GFx_MovieDataDef_ctor {
namespace Scaleform
{
struct AllocInfo;

class MemoryHeap
{
public:
    // src: CreateHeap parameter type and heap descriptor initialization.
    struct HeapDesc
    {
        unsigned Flags;
        size_t MinAlign;
        size_t Granularity;
        size_t Reserve;
        size_t Threshold;
        size_t Limit;
        size_t HeapId;
        size_t Arena;

        HeapDesc(unsigned flags, size_t minAlign, size_t granularity, size_t reserve,
                 size_t threshold, size_t limit, size_t heapId, size_t arena)
        {
            Flags = flags;
            MinAlign = minAlign;
            Limit = limit;
            Granularity = granularity;
            Reserve = reserve;
            Threshold = threshold;
            HeapId = heapId;
            Arena = arena;
        }
    };

    struct LimitHandler;
    virtual ~MemoryHeap();
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void GetHeapInfo(void*) const;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void AddRef();
    virtual void Release();
    virtual MemoryHeap* GetAllocHeap(const void*);
    virtual size_t GetUsableSize(const void*);
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void Free(void* memory);

    void ReleaseOnFree(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String
{
    // src: tagged string descriptor used by the string lifetime operations.
    struct DataDesc
    {
        size_t Size;
        std::atomic<long> RefCount;
        char Data[1];
    };

    uintptr_t HeapTypeBits;
    DataDesc* GetData() const
    {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~uintptr_t(3));
    }

public:
    String(const char*, const char*, const char*);
    void Release()
    {
        DataDesc* data = GetData();
        if (--data->RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
    }

    const char* ToCStr() const { return GetData()->Data; }
};

const char* GetShortFilename(const char* path);

class RefCountVImpl
{
public:
    void Release();
};

namespace GFx
{
class ResourceLibBase;

extern const void* const Scaleform_GFx_Resource_vftable[];
extern const void* const Scaleform_GFx_MovieDataDef_vftable_TimelineDef[];
extern const void* const Scaleform_GFx_MovieDataDef_vftable_ResourceReport[];

class Resource
{
protected:
    // src: resource dispatch, reference count and library initialized by the constructor.
    const void* const* ResourceVTable;
    struct AtomicValueBase
    {
        volatile long Value;

        AtomicValueBase() {}
    };

    struct AtomicRefCount : AtomicValueBase
    {
        AtomicRefCount() {}
        void SetValue(long count) { Value = count; }
    };

    AtomicRefCount RefCount;
    ResourceLibBase* pLib;

    Resource() : ResourceVTable(Scaleform_GFx_Resource_vftable)
    {
        RefCount.SetValue(1);
        pLib = 0;
    }
};

class TimelineDef : public Resource
{
protected:
    // src: the constructor uses the default internal resource ID.
    unsigned ResourceID;
    TimelineDef() : ResourceID(0x40000) {}
};

class ResourceReport
{
protected:
    const void* const* ReportVTable;

    ResourceReport(const void* const*& primaryTable, const void* const* primary,
                   const void* const* secondary)
    {
        primaryTable = primary;
        ReportVTable = secondary;
    }
};

class ResourceKey
{
    class KeyInterface;
    KeyInterface* pKeyInterface;
    void* hKeyData;

public:
    ResourceKey(const ResourceKey&);
};

template <class T>
class Ptr
{
    T* pObject;

public:
    Ptr() : pObject(0) {}
    void Pick(T* object)
    {
        if (pObject)
            pObject->Release();
        pObject = object;
    }
    T* GetPtr() const { return pObject; }
};

// src: PC_PDB_2019 0x1421f1f90
class MovieDataDef : public TimelineDef, public ResourceReport
{
public:
    enum MovieDataType
    {
        MovieDataType_Default
    };

    MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                 MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena);

private:
    // src: nested constructor symbol and allocation size.
    class LoadTaskData : public RefCountVImpl
    {
    public:
        LoadTaskData(MovieDataDef* movie, const char* url, MemoryHeap* heap) throw();
    };

    ResourceKey mResourceKey;
    MovieDataType MovieType;
    Ptr<LoadTaskData> pData;
};

// src: PC_PDB_2019 0x1421f1f90
MovieDataDef::MovieDataDef(const ResourceKey& creationKey, MovieDataType mtype, const char* purl,
                           MemoryHeap* pargHeap, bool debugHeap, unsigned __int64 memoryArena)
    : ResourceReport(ResourceVTable, Scaleform_GFx_MovieDataDef_vftable_TimelineDef, Scaleform_GFx_MovieDataDef_vftable_ResourceReport),
      mResourceKey(creationKey), MovieType(mtype)
{
    MemoryHeap* heap = pargHeap;
    if (!heap)
    {
        String heapName("MovieData \"", GetShortFilename(purl), "\"");
        MemoryHeap::HeapDesc desc(4 | (debugHeap ? 0x1000 : 0), 16, 8192, 0,
                                  size_t(-1), 0, 4, memoryArena);
        heap = Scaleform_Memory_pGlobalHeap->CreateHeap(heapName.ToCStr(), desc);
        heapName.Release();
    }

    void* memory = heap->Alloc(528);
    pData.Pick(memory ? new (memory) LoadTaskData(this, purl, heap) : 0);
    if (!pargHeap)
        heap->ReleaseOnFree(pData.GetPtr());
}
}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_ctor

// @f4 0x1421f2440  Scaleform/gfx/GFx_ResourceHandle.h:76
namespace ns_Scaleform_GFx_ResourceHandle_ctor_Resource {
struct ResourceHandle;

struct ResourceHandle
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void Scaleform_GFx_Resource_AddRef(void*, void*);

void* Scaleform_GFx_ResourceHandle_ctor_Resource(ResourceHandle* apArg1, void* presource)
{
    apArg1->m0 = 0;
    apArg1->m8 = presource;
    if (presource != 0)
    {
        Scaleform_GFx_Resource_AddRef(presource, presource);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceHandle_ctor_Resource

// @f4 0x1421f2480  Scaleform/gfx/GFx_MovieDef.h:770
struct TargetObject
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0xe4 - 0x08];
    int state;
    uint8_t unkE8[0x148 - 0xe8];
    CRITICAL_SECTION section;
};

struct Handle
{
    TargetObject* target;
};

Handle* Scaleform_GFx_MovieDataDef_LoadTaskData_ResourceLocker_ctor(Handle* handle, TargetObject* target)
{
    handle->target = 0;
    if (target->state < 2)
    {
        handle->target = target;
        EnterCriticalSection(&target->section);
    }
    return handle;
}

// @f4 0x1421f24e0
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_GFx_MovieDef {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* arg);
void Scaleform_ArrayDataDH_Append_MovieDataDef(void* dest, void* src, void* arg);

struct Source {
    uint64_t unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct SceneInfo {
    uint64_t Name_pData;
    void* Name_pHeap;
    uint32_t Offset;
    uint32_t NumFrames;
    uint64_t Labels_Data_Data;
    uint64_t Labels_Data_Size;
    uint64_t Labels_Data_Policy;
    uint64_t Labels_Data_pHeap;
};

SceneInfo* Scaleform_GFx_MovieDataDef_SceneInfo_ctor_GFx_MovieDef(SceneInfo* dest, Source* src)
{
    Scaleform_StringDH_CopyConstructHelper(dest, src, src->unk08);
    dest->Offset = src->unk10;
    dest->NumFrames = src->unk14;
    uint64_t* slot = &dest->Labels_Data_Data;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = src->unk30;
    Scaleform_ArrayDataDH_Append_MovieDataDef(&dest->Labels_Data_Data, src->unk18, src->unk20);
    return dest;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_GFx_MovieDef

// @f4 0x1421f2540  Scaleform/gfx/GFx_MovieDef.h:499
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_MemoryHeap {
struct SceneInfo;

struct SceneInfo
{
    uint8_t pad0[0x10];
    int Offset;
    int NumFrames;
    void* Labels_Data_Data;
    void* Labels_Data_Size;
    void* Labels_Data_Policy;
    void* Labels_Data_pHeap;
};

void Scaleform_StringDH_CopyConstructHelper(void*, void*, void*, int);

void* Scaleform_GFx_MovieDataDef_SceneInfo_ctor_MemoryHeap(SceneInfo* apArg1, void* heap, void* n, unsigned long off)
{
    Scaleform_StringDH_CopyConstructHelper(apArg1, n, heap, off);
    apArg1->Offset = off;
    (&apArg1->Offset)[1] = 0;
    (&apArg1->Labels_Data_Data)[0] = 0;
    (&apArg1->Labels_Data_Size)[0] = 0;
    (&apArg1->Labels_Data_Policy)[0] = 0;
    apArg1->Labels_Data_pHeap = heap;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_ctor_MemoryHeap

// @f4 0x1421f25a0  Scaleform/kernel/SF_String.h:456
namespace ns_Scaleform_StringLH_ctor_GFx_MovieDef {
void Scaleform_StringLH_CopyConstructHelper(void*);

void* Scaleform_StringLH_ctor_GFx_MovieDef(void* apArg1)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_ctor_GFx_MovieDef

// @f4 0x1421f25c0  Scaleform/kernel/SF_String.h:457
namespace ns_Scaleform_StringLH_ctor_String {
void Scaleform_StringLH_CopyConstructHelper(void*);

void* Scaleform_StringLH_ctor_String(void* apArg1)
{
    Scaleform_StringLH_CopyConstructHelper(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_ctor_String

// @f4 0x1421f25e0  Scaleform/gfx/GFx_Loader.h:726
namespace ns_Scaleform_GFx_ProgressHandler_TagInfo_ctor {
// src: PC_PDB_2019 0x1421f25e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
class String
{
public:
    String(Scaleform::String const&);
    ~String();

    uint8_t data[0x8];
};
}


namespace Scaleform {
namespace GFx {
namespace ProgressHandler {
class TagInfo
{
public:
    TagInfo(Scaleform::String const&, int, int, int, int);

    Scaleform::String FileUrl;   // 00
    int TagType;   // 08
    int TagOffset;   // 0C
    int TagLength;   // 10
    int TagDataOffset;   // 14
};
}
}
}


Scaleform::GFx::ProgressHandler::TagInfo::TagInfo(Scaleform::String const& fileUrl, int tagType, int tagOffset, int tagLength, int tagDataOffset)
    : FileUrl(fileUrl), TagType((int)tagType), TagOffset((int)tagOffset), TagLength((int)tagLength), TagDataOffset((int)tagDataOffset)
{
}
}   // namespace ns_Scaleform_GFx_ProgressHandler_TagInfo_ctor

// @f4 0x1421f26a0
namespace ns_Scaleform_Array_dtor_MovieDefImpl_264 {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_Array_dtor_MovieDefImpl_264(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_Array_dtor_MovieDefImpl_264

// @f4 0x1421f2750
namespace ns_Scaleform_ArrayBase_dtor_SceneInfo {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_SceneInfo(void*, void*);

void Scaleform_ArrayBase_dtor_SceneInfo(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_SceneInfo(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_SceneInfo

// @f4 0x1421f2780
namespace ns_Scaleform_ArrayBase_dtor_MovieDefImpl_AllocatorGH_264 {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_MovieDefImpl_264(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_MovieDefImpl_AllocatorGH_264

// @f4 0x1421f27f0
namespace ns_Scaleform_ArrayBase_dtor_Ptr_MovieDefImpl_264 {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
inline MemoryHeap& GetAllocator() { return *Scaleform_Memory_pGlobalHeap; }

namespace Scaleform { namespace GFx { class Resource { public: void Release(); }; } }

struct ArrayBase
{
    Scaleform::GFx::Resource** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase() throw();
};

// src: PC_PDB_2019 0x1421f27f0
ArrayBase::~ArrayBase() throw()
{
    Scaleform::GFx::Resource** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            (*p)->Release();
        p--;
    }
    GetAllocator().Free(Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_Ptr_MovieDefImpl_264

// @f4 0x1421f28b0
namespace ns_Scaleform_ArrayData_dtor_SceneInfo {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void DestroyArena();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_SceneInfo(void*, void*);

void Scaleform_ArrayData_dtor_SceneInfo(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_SceneInfo(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayData_dtor_SceneInfo

// @f4 0x1421f28e0
namespace ns_Scaleform_ArrayData_dtor_MovieDefImpl_AllocatorGH_264 {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayData_dtor_MovieDefImpl_264(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayData_dtor_MovieDefImpl_AllocatorGH_264

// @f4 0x1421f2950
namespace ns_Scaleform_ArrayData_dtor_Ptr_MovieDefImpl_264 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform::Memory::pGlobalHeap
namespace Scaleform {
namespace GFx {
class Resource { public: void Release(); };
class MovieDefImpl : public Resource {};
}
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* pObject;
};
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase() {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    ~ArrayData();
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1421f2950
template <>
ArrayData<Ptr<GFx::MovieDefImpl>, AllocatorLH<Ptr<GFx::MovieDefImpl>, 264>, ArrayDefaultPolicy>::~ArrayData() {
}
}   // namespace ns_Scaleform_ArrayData_dtor_Ptr_MovieDefImpl_264

// @f4 0x1421f29f0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_FrameLabelInfo {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct FrameLabelInfo
{
    void* allocation;
    uint8_t CreateArena[0x10];
};

struct ArrayDataBase
{
    FrameLabelInfo* elements;
    uint64_t count;
};

struct AllocationHeader
{
    uint8_t unknown000[8];
    long refCount;
};

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_FrameLabelInfo(ArrayDataBase* object)
{
    uint64_t count = object->count;
    FrameLabelInfo* current = object->elements + (count - 1);
    if (count != 0)
    {
        do
        {
            void* header = (void*)((uint64_t)current->allocation & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&((AllocationHeader*)header)->refCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(header);
            --count;
            --current;
        } while (count != 0);
    }
    Scaleform_Memory_pGlobalHeap->Free(object->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_FrameLabelInfo

// @f4 0x1421f2a70  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_SceneInfo {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_SceneInfo(void*, void*);

void Scaleform_ArrayDataBase_dtor_SceneInfo(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_SceneInfo(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_SceneInfo

// @f4 0x1421f2aa0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_MovieDefImpl_AllocatorGH_264 {
void Scaleform_GFx_Resource_Release(void* element);

struct PointerArray
{
    void** elements;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_MovieDefImpl_AllocatorGH_264(PointerArray* array)
{
    uint64_t remaining = array->count;
    void** current = array->elements + (remaining - 1);
    while (remaining != 0)
    {
        void* element = *current;
        if (element)
            Scaleform_GFx_Resource_Release(element);
        --current;
        --remaining;
    }
    if (array->elements)
        Scaleform_Memory_pGlobalHeap->unknown060(array->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_MovieDefImpl_AllocatorGH_264

// @f4 0x1421f2b10  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Ptr_MovieDefImpl_264 {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_ArrayDataBase_dtor_Ptr_MovieDefImpl_264(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Ptr_MovieDefImpl_264

// @f4 0x1421f2ba0
namespace ns_Scaleform_ArrayLH_dtor_MovieDataDef {
struct Object;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_SceneInfo(void*, void*);

void Scaleform_ArrayLH_dtor_MovieDataDef(Object* apArg1)
{
    Scaleform_ConstructorMov_DestructArray_SceneInfo(apArg1->m0, apArg1->m8);
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_MovieDataDef

// @f4 0x1421f2bd0
namespace ns_Scaleform_ArrayLH_dtor_MovieDefImpl {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_ArrayLH_dtor_MovieDefImpl(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_MovieDefImpl

// @f4 0x1421f2c30  Scaleform/kernel/sf_autoptr.h:43
namespace ns_Scaleform_AutoPtr_dtor_MovieDataDef {
// src: reasoned name unknown; kept as the placeholder (AutoPtr<ArrayLH<MovieDataDef::SceneInfo>>'s destructor).
// Deletes the owned scene array (destroying its elements and freeing its buffer) and clears the pointer.

struct LocalSceneInfo;

void Scaleform_ConstructorMov_DestructArray_SceneInfo(LocalSceneInfo* data, size_t count);   // ConstructorMov<SceneInfo>::DestructArray


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Scaleform's global heap

struct SceneArray
{
    ~SceneArray()
    {
        Scaleform_ConstructorMov_DestructArray_SceneInfo(Data, Size);
        Scaleform_Memory_pGlobalHeap->Free(Data);
    }

    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

    LocalSceneInfo* Data;
    size_t Size;
};

struct ScenesPtr
{
    void Scaleform_AutoPtr_dtor_MovieDataDef();

    SceneArray* pObject;
    bool Owner;
};

void ScenesPtr::Scaleform_AutoPtr_dtor_MovieDataDef()
{
    if (pObject)
    {
        if (Owner)
        {
            Owner = false;
            delete pObject;
        }
        pObject = 0;
    }
    Owner = false;
}
}   // namespace ns_Scaleform_AutoPtr_dtor_MovieDataDef

// @f4 0x1421f2d90  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_uint_FixedSizeHash {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};


struct LocalHashSet
{
    Entry& E(unsigned __int64 index) { return ((Entry*)(pTable + 1))[index]; }
    ~LocalHashSet()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType* pTable;
};

void Scaleform_HashSet_dtor_uint_FixedSizeHash(LocalHashSet* p)
{
    p->~LocalHashSet();
}
}   // namespace ns_Scaleform_HashSet_dtor_uint_FixedSizeHash

// @f4 0x1421f2e50  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_uint_FixedSizeHash {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class C>
struct FixedSizeHash {};

template <class C, class H>
struct HashsetCachedEntry
{
    bool IsEmpty() const { return NextInChain == (int64_t)-2; }
    void Clear() { NextInChain = (int64_t)-2; }

    int64_t NextInChain;        // 0x00
    uint64_t HashValue;         // 0x08
    C Value;                    // 0x10
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;    // 0x00
        uint64_t SizeMask;      // 0x08
    };

    ~HashSetBase();

    Entry& E(uint64_t index) const { return *(Entry*)((char*)pTable + sizeof(TableType) + index * sizeof(Entry)); }

    TableType* pTable;
};

// src: PC_PDB_2019 0x1421f2e50
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
HashSetBase<C, HashF, AltHashF, Allocator, Entry>::~HashSetBase()
{
    if (pTable)
    {
        for (uint64_t i = 0, n = pTable->SizeMask; i <= n; i++)
        {
            Entry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        Scaleform_Memory_pGlobalHeap->Free(pTable);
        pTable = 0;
    }
}

template class HashSetBase<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, AllocatorLH<unsigned int, 2>, HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >;

}
}   // namespace ns_Scaleform_HashSetBase_dtor_uint_FixedSizeHash

// @f4 0x1421f2eb0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ShapeMeshProvider {
struct MemoryHeap {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual __int64 Unk_0C(__int64);
};
typedef void (*Callback)(__int64);

extern __int64 Scaleform_Memory_pGlobalHeap;

__int64 Scaleform_HashSetBase_dtor_ShapeMeshProvider(__int64 obj)
{
    __int64 value;
    __int64 index;
    __int64 count;
    __int64 ptr;
    __int64 ptr2;
    __int64 result = *(__int64*)obj;
    if (result != 0) {
        value = *(__int64*)(result + 8);
        index = 0;
        count = value + 1;
        do {
            ptr = *(__int64*)obj;
            if (*(__int64*)(ptr + index + 16) != -2) {
                ptr2 = *(__int64*)(ptr + index + 40);
                if (ptr2 != 0) {
                    ((Callback)*(__int64*)((char*)*(__int64*)(ptr2 + 0x10) + 0x10))(ptr2 + 16);
                }
                *(__int64*)(ptr + index + 16) = -2;
            }
            index += 32;
            --count;
        } while (count != 0);
        result = ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Unk_0C(*(__int64*)obj);
        *(__int64*)obj = count;
    }
    return result;
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ShapeMeshProvider

// @f4 0x1421f2f40  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ResourceHandle_HashOp {
struct LocalMemoryManager;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint32_t handle;
    uint32_t unk24;
    void* object;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};


extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_dtor_HashOp(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    Scaleform_GFx_Resource_Release(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ResourceHandle_HashOp

// @f4 0x1421f2fd0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_StringLH {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f2fd0
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_StringLH

// @f4 0x1421f3070  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_String_bool {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedNodeEntry {};

class String
{
public:
    struct NoCaseHashFunctor {};
    struct DataDesc
    {
        uint64_t Size;
        volatile long RefCount;     // 0x08
    };

    ~String() throw()
    {
        DataDesc* d = (DataDesc*)(pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&d->RefCount) == 0)
            GlobalHeap::get().Free(d);
    }

    uintptr_t pData;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<String, bool, String::NoCaseHashFunctor> StringNode;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    StringNode value;     // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f3070
template <>
HashSetBase<StringNode, StringNode::NodeHashF, StringNode::NodeAltHashF,
            AllocatorGH<bool, 2>, HashsetCachedNodeEntry<StringNode, StringNode::NodeHashF> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_dtor_String_bool

// @f4 0x1421f3110  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_StringLH_HashNode_uint {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        __forceinline void Clear()
        {
            if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
        }

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f3110
    template <>
    HashT::~HashSetBase()
    {
        Clear();
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_StringLH_HashNode_uint

// @f4 0x1421f31b0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_StringLH_HashNode_ResourceHandle {
struct LocalMemoryManager;

class MemoryHeap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};


extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;


struct Slot {
    int64_t key;
    uint64_t unk08;
    RefCounted* ref;
    uint32_t flag;
    uint32_t unk1c;
    void* callback;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_dtor_StringLH_HashNode_ResourceHandle(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot& slot = (*self)->slots[index];
            if (slot.key == -2)
                continue;

            if (slot.flag == 0 && slot.callback)
                Scaleform_GFx_Resource_Release(slot.callback);

            RefCounted* ref = (RefCounted*)((uintptr_t)slot.ref & ~(uintptr_t)3);
            if (_InterlockedDecrement(&ref->refCount) == 0)
                ((MemoryHeap*)(*&Scaleform_Memory_pGlobalHeap))->unk60(ref);

            slot.key = -2;
        }
        ((MemoryHeap*)(*&Scaleform_Memory_pGlobalHeap))->unk60(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_StringLH_HashNode_ResourceHandle

// @f4 0x1421f3260  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry {
struct LocalMemoryManager;


class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;


struct Slot {
    int64_t key;
    uint64_t unk08;
    RefObject* obj;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

void Scaleform_HashSetBase_dtor_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry(Table** self)
{
    Table* table = *self;
    if (table)
    {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index)
        {
            Slot& slot = (*self)->slots[index];
            if (slot.key != -2)
            {
                RefObject* obj = (RefObject*)((uintptr_t)slot.obj & ~(uintptr_t)3);
                if (_InterlockedDecrement(&obj->refCount) == 0)
                    ((MemoryManager*)(*&Scaleform_Memory_pGlobalHeap))->Free(obj);
                slot.key = -2;
            }
        }
        if (*self)
            ((MemoryManager*)(*&Scaleform_Memory_pGlobalHeap))->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry

// @f4 0x1421f3300  Scaleform/kernel/sf_hash.h:976
namespace ns_Scaleform_HashSetLH_dtor_uint {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedEntry {};

template <class T> class FixedSizeHash {};

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    unsigned int value;
    unsigned int pad;
    int64_t pad2;
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase()
    {
        if (pTable)
        {
            uint64_t mask = pTable->sizeMask;
            for (uint64_t i = 0; i <= mask; ++i)
            {
                SetEntry& entry = pTable->entries[i];
                if (entry.nextInChain != -2)
                    entry.nextInChain = -2;
            }
            GlobalHeap::get().Free(pTable);
            pTable = 0;
        }
    }

    SetTable* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};

template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
public:
    ~HashSetLH();
};

// src: PC_PDB_2019 0x1421f3300
template <>
HashSetLH<unsigned int, FixedSizeHash<unsigned int>, FixedSizeHash<unsigned int>, 2,
          HashsetCachedEntry<unsigned int, FixedSizeHash<unsigned int> > >::~HashSetLH()
{
}

}
}   // namespace ns_Scaleform_HashSetLH_dtor_uint

// @f4 0x1421f34e0
namespace ns_Scaleform_StringLH_HashNode_dtor_ResourceHandle {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void Release();
};

}
}

struct RefCountNode
{
    uint8_t unknown000[8];
    long refCount;
};

struct HashNode
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint8_t unknown00c[4];
    Scaleform::GFx::Resource* resource;
};

class MemoryHeap
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* memory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_StringLH_HashNode_dtor_ResourceHandle(HashNode* object)
{
    if (object->unknown008 == 0)
    {
        Scaleform::GFx::Resource* resource = object->resource;
        if (resource != NULL)
            resource->Release();
    }
    RefCountNode* node = (RefCountNode*)(object->unknown000 & 0xfffffffffffffffcull);
    if (_InterlockedDecrement(&node->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060(node);
}
}   // namespace ns_Scaleform_StringLH_HashNode_dtor_ResourceHandle

// @f4 0x1421f3530  Scaleform/gfx/GFx_MovieDef.cpp:1877
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_dtor {
struct BindTaskData;
struct LoadUpdateSync;
struct Object3;
struct MemoryHeap;
struct Object5;

struct BindTaskData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x10];
    unsigned char m30; // +0x30
    uint8_t pad31[0x4f];
    void* m80; // +0x80
    unsigned __int64 m88; // +0x88
    uint8_t pad90[0x8];
    unsigned char m98; // +0x98
    uint8_t pad99[0x27];
    void* mc0; // +0xc0
    unsigned __int64 mc8; // +0xc8
    uint8_t padd0[0x8];
    unsigned char md8; // +0xd8
    uint8_t padd9[0xf];
    LoadUpdateSync* me8; // +0xe8
};

struct LoadUpdateSync
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object3
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object5
{
    void* m0; // +0x0
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_MovieDefImpl_BindTaskData_vftable[];
void* Scaleform_Mutex_DoLock(void*);
void* Scaleform_Mutex_Unlock(void*);
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_Lock_dtor(void*);
void* Scaleform_GFx_Resource_Release(void*);
void* Scaleform_GFx_ResourceBinding_dtor(void*);
void* Scaleform_GFx_ResourceBinding_Destroy(void*);
void* Scaleform_HashSetBase_dtor_ShapeMeshProvider(void*);

void Scaleform_GFx_MovieDefImpl_BindTaskData_dtor(BindTaskData* apArg1)
{
    apArg1->m0 = Scaleform_GFx_MovieDefImpl_BindTaskData_vftable;
    if (apArg1->me8 != 0)
    {
        Scaleform_Mutex_DoLock(&apArg1->me8->m10);
    }
    Scaleform_GFx_ResourceBinding_Destroy(&apArg1->m30);
    if (apArg1->me8 != 0)
    {
        Scaleform_Mutex_Unlock(&apArg1->me8->m10);
    }
    if (apArg1->me8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->me8);
    }
    Scaleform_HashSetBase_dtor_ShapeMeshProvider(&apArg1->md8);
    unsigned __int64 value7 = apArg1->mc8;
    void* value8 = (uint8_t*)apArg1->mc0 + (apArg1->mc8 - 1) * 8;
    Object3* cur = (Object3*)value8;
    unsigned __int64 cur2 = value7;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur->m0);
        }
        cur = (Object3*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->mc0);
    Scaleform_Lock_dtor(&apArg1->m98);
    void* value14 = (uint8_t*)apArg1->m80 + (apArg1->m88 - 1) * 8;
    unsigned __int64 value15 = apArg1->m88;
    Object5* cur3 = (Object5*)value14;
    unsigned __int64 cur4 = value15;
    while ((cur4) != 0)
    {
        if (cur3->m0 != 0)
        {
            Scaleform_GFx_Resource_Release(cur3->m0);
        }
        cur3 = (Object5*)((uint8_t*)cur3 - 0x8);
        cur4 = cur4 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m80);
    Scaleform_GFx_ResourceBinding_dtor(&apArg1->m30);
    if (apArg1->m18 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m18);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_dtor

// @f4 0x1421f3690  Scaleform/gfx/GFx_MovieDef.cpp:65
namespace ns_Scaleform_GFx_DataAllocator_dtor {
// src: PC_PDB_2019 0x1421f3690
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Holder
{
	char m_pad[0x10];
	void* m_pList;
};

// src: PC_PDB_2019 0x1421f3690
void FreeList(Holder* pC)
{
	while (pC->m_pList != 0)
	{
		void* pNext = *(void**)pC->m_pList;
		MemoryHeap& mgr = *Scaleform_Memory_pGlobalHeap;
		mgr.Free(pC->m_pList);
		pC->m_pList = pNext;
	}
}
}   // namespace ns_Scaleform_GFx_DataAllocator_dtor

// @f4 0x1421f3860
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_dtor {
struct LocalMemoryManager;
struct Object;

struct Block
{
    uint64_t unk00;
    long refCount;
};

struct GFxMovieDataDefFileKeyData
{
    uint8_t unk00[0x10];
    uint64_t FileName;
    void* pFileOpener;
    uint8_t unk20[0x8];
    void* pImageCreator;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_RefCountImplCore_dtor(Object*);

void Scaleform_GFx_GFxMovieDataDefFileKeyData_dtor(GFxMovieDataDefFileKeyData* owner)
{
    if (owner->pImageCreator != 0)
        Scaleform_RefCountImpl_Release(owner->pImageCreator);
    if (owner->pFileOpener != 0)
        Scaleform_RefCountImpl_Release(owner->pFileOpener);

    Block* block = (Block*)(owner->FileName & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(block);

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object*>(owner));
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_dtor

// @f4 0x1421f38c0
namespace ns_Scaleform_GFx_GFxMovieDefImplKey_dtor {
struct GFxMovieDefImplKey;

struct GFxMovieDefImplKey
{
    uint8_t pad0[0x10];
    void* pDataDef; // +0x10
    void* pBindStates; // +0x18
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_GFx_GFxMovieDefImplKey_dtor(GFxMovieDefImplKey* apArg1)
{
    if (apArg1->pBindStates != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pBindStates);
    }
    if (apArg1->pDataDef != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pDataDef);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKey_dtor

// @f4 0x1421f3910  Scaleform/gfx/GFx_MovieDef.h:1792
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_dtor {
struct GFxPlaceObjectUnpacked;

struct GFxPlaceObjectUnpacked
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* Pos_pFilters; // +0x50
};

extern unsigned char Scaleform_GFx_ExecuteTag_vftable[];
extern unsigned char Scaleform_GFx_GFxPlaceObjectUnpacked_vftable[];
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_GFxPlaceObjectUnpacked_dtor(GFxPlaceObjectUnpacked* apArg1)
{
    apArg1->m0 = Scaleform_GFx_GFxPlaceObjectUnpacked_vftable;
    if (apArg1->Pos_pFilters != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Pos_pFilters);
    }
    apArg1->m0 = Scaleform_GFx_ExecuteTag_vftable;
    return Scaleform_GFx_ExecuteTag_vftable;
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_dtor

// @f4 0x1421f3980
namespace ns_Scaleform_GFx_ImportData_dtor {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* refCounted);
};

struct ImportData
{
    uint8_t unknown000[0x18];
    void* target;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_ImportData(ImportData* object);

void Scaleform_GFx_ImportData_dtor(ImportData* object)
{
    void* target = object->target;
    uintptr_t alignedBits = (uintptr_t)target & ~(uintptr_t)3;
    if (_InterlockedDecrement((long*)(alignedBits + 8)) == 0)
        Scaleform_Memory_pGlobalHeap->unknown060((void*)alignedBits);
    Scaleform_ArrayDataBase_dtor_ImportData(object);
}
}   // namespace ns_Scaleform_GFx_ImportData_dtor

// @f4 0x1421f3d20
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_dtor {
struct LocalMemoryManager;
struct Object;

struct Node
{
    Node* next;
};

struct LoadTaskDataBase
{
    uint8_t unk00[0x20];
    Node* head;
};

class MemoryHeap
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void process(Node* node);
};

extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(Object*);

void Scaleform_GFx_MovieDataDef_LoadTaskDataBase_dtor(LoadTaskDataBase* container)
{
    while (container->head != 0)
    {
        Node* next = container->head->next;
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->process(container->head);
        container->head = next;
    }
    return Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object*>(container));
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_dtor

// @f4 0x1421f3d80  Scaleform/gfx/GFx_MovieDef.h:335
namespace ns_Scaleform_GFx_LoadUpdateSync_dtor {
extern void* Scaleform_GFx_LoadUpdateSync_vftable;

struct LoadUpdateSync {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t WC;
};

void Scaleform_WaitCondition_dtor(void* arg);
void Scaleform_Mutex_dtor(void* field);
void Scaleform_RefCountImplCore_dtor(LoadUpdateSync* object);

void Scaleform_GFx_LoadUpdateSync_dtor(LoadUpdateSync* object)
{
    void* vtable = &Scaleform_GFx_LoadUpdateSync_vftable;
    object->vtable = vtable;
    Scaleform_WaitCondition_dtor((char*)object + 0x38);
    Scaleform_Mutex_dtor(&object->unk10);
    Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_dtor

// @f4 0x1421f3f10  Scaleform/gfx/GFx_MovieDef.cpp:145
namespace ns_Scaleform_GFx_MovieDataDef_dtor {
struct MovieDataDef;
struct LoadTaskData;
struct KeyInterface;

struct MovieDataDef
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    KeyInterface* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x8];
    LoadTaskData* pData; // +0x40
};

struct LoadTaskData
{
    uint8_t pad0[0xe4];
    int me4; // +0xe4
    uint8_t pade8[0x4];
    unsigned char mec; // +0xec
};

struct KeyInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

extern unsigned char Scaleform_GFx_Resource_vftable[];
extern unsigned char Scaleform_GFx_ResourceReport_vftable[];
extern unsigned char Scaleform_GFx_MovieDataDef_vftable_TimelineDef[];
extern unsigned char Scaleform_GFx_MovieDataDef_vftable_ResourceReport[];
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_MovieDataDef_dtor(MovieDataDef* apArg1)
{
    apArg1->m0 = Scaleform_GFx_MovieDataDef_vftable_TimelineDef;
    apArg1->m20 = Scaleform_GFx_MovieDataDef_vftable_ResourceReport;
    if (apArg1->pData->me4 <= 1)
    {
        apArg1->pData->mec = 1;
    }
    if (apArg1->pData != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pData);
    }
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf2(apArg1->m30);
    }
    apArg1->m20 = Scaleform_GFx_ResourceReport_vftable;
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    return Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_dtor

// @f4 0x1421f3fa0  Scaleform/gfx/GFx_MovieDef.cpp:1211
namespace ns_Scaleform_GFx_MovieDefImpl_dtor {
struct MovieDefImpl;

struct MovieDefImpl
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* pBindData; // +0x38
};

extern unsigned char Scaleform_GFx_StateBag_vftable[];
extern unsigned char Scaleform_GFx_Resource_vftable[];
extern unsigned char Scaleform_GFx_MovieDefImpl_vftable_Resource[];
extern unsigned char Scaleform_GFx_MovieDefImpl_vftable_StateBag[];
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease(void*);

void* Scaleform_GFx_MovieDefImpl_dtor(MovieDefImpl* apArg1)
{
    apArg1->m0 = Scaleform_GFx_MovieDefImpl_vftable_Resource;
    apArg1->m18 = Scaleform_GFx_MovieDefImpl_vftable_StateBag;
    Scaleform_GFx_MovieDefImpl_BindTaskData_OnMovieDefRelease(apArg1->pBindData);
    if (apArg1->pBindData != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pBindData);
    }
    if (apArg1->m30 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m30);
    }
    if (apArg1->m28 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m28);
    }
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20);
    }
    apArg1->m18 = Scaleform_GFx_StateBag_vftable;
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    return Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_dtor

// @f4 0x1421f4080
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_dtor {
struct MemoryHeap
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Block
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SceneInfo
{
    uintptr_t tagged;
    uint8_t unk08[0x10];
    uint8_t sub18;
};

void Scaleform_ArrayDataBase_dtor_FrameLabelInfo(void* sub);

void Scaleform_GFx_MovieDataDef_SceneInfo_dtor(SceneInfo* owner)
{
    Scaleform_ArrayDataBase_dtor_FrameLabelInfo(&owner->sub18);

    Block* block = (Block*)(owner->tagged & ~(uintptr_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
        Scaleform_Memory_pGlobalHeap->unk60(block);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_dtor

// @f4 0x1421f40e0
namespace ns_Scaleform_GFx_TempBindData_dtor {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

struct Entry
{
    __int64 NextInChain;
    char rest[0x18 - 8];
    bool IsEmpty() const { return NextInChain == -2; }
    void Free() { NextInChain = -2; }
};


struct TempBindData
{
    Entry& E(unsigned __int64 index) { return ((Entry*)(pTable + 1))[index]; }
    ~TempBindData()
    {
        if (pTable)
        {
            for (unsigned __int64 i = 0, n = pTable->SizeMask; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }
    TableType* pTable;
};

void Scaleform_GFx_TempBindData_dtor(TempBindData* p)
{
    p->~TempBindData();
}
}   // namespace ns_Scaleform_GFx_TempBindData_dtor

// @f4 0x1421f4260  Scaleform/kernel/sf_autoptr.h:57
namespace ns_Scaleform_AutoPtr_operator_assign_MovieDataDef {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    Object2* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ConstructorMov_DestructArray_SceneInfo(void*, void*);

Object* Scaleform_AutoPtr_operator_assign_MovieDataDef(Object* apArg1, void* p)
{
    void* value4 = apArg1->m0;
    if (apArg1->m0 != p)
    {
        void* value3 = apArg1->m0;
        if (apArg1->m0 != 0)
        {
            void* value2 = apArg1->m0;
            if (apArg1->m8 != 0)
            {
                Object2* value = apArg1->m0;
                apArg1->m8 = 0;
                Scaleform_ConstructorMov_DestructArray_SceneInfo(value->m0, value->m8);
                Scaleform_Memory_pGlobalHeap->Free(value->m0);
                Scaleform_Memory_pGlobalHeap->Free(value);
                value2 = value;
            }
            value3 = value2;
        }
        apArg1->m0 = (Object2*)p;
        value4 = value3;
    }
    apArg1->m8 = (p != 0);
    return apArg1;
}
}   // namespace ns_Scaleform_AutoPtr_operator_assign_MovieDataDef

// @f4 0x1421f42e0
typedef void (*Callback1V)(uint64_t);

uint64_t * Scaleform_HashNode_operator_assign_GFx_MovieDef(uint64_t *self,uint64_t *argument2)
{
  int64_t value1;

  *self = *argument2;
  value1 = argument2[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 8)))((uint64_t)(value1 + 0x10));
  }
  value1 = self[1];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  self[1] = argument2[1];
  return self;
}

// @f4 0x1421f4340  Scaleform/kernel/sf_hash.h:1149
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashNode_operator_assign_Render_ShapeMeshProvider_Ptr_FixedSizeHash_NodeRef(uint64_t *self,uint64_t *src)
{
  int64_t *value1;
  int64_t value2;

  *self = *(uint64_t *)*src;
  value1 = (int64_t *)src[1];
  value2 = *value1;
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 8)))((uint64_t)(value2 + 0x10));
  }
  value2 = self[1];
  if (value2 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value2 + 0x10) + 0x10)))((uint64_t)(value2 + 0x10));
  }
  self[1] = *value1;
  return;
}

// @f4 0x1421f43a0
namespace ns_Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourceHandle_HashOp {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void Scaleform_GFx_Resource_AddRef(void*, Object*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourceHandle_HashOp(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            Scaleform_GFx_Resource_AddRef(apArg2->m10, apArg2);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_GFx_Resource_Release(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_GFx_ResourceId_ResourceHandle_HashOp

// @f4 0x1421f4400  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_ResourceId_ResourceHandle_HashOp_NodeRef {
// src: PC_PDB_2019 0x1421f4400
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

class ResourceId
{
public:
    class HashOp;
    ResourceId& operator=(const ResourceId& src) { Id = src.Id; return *this; }
    unsigned int Id;
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if (src.HType == RH_Pointer && src.pResource)
            src.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
    HandleType HType;
    union
    {
        Resource* pResource;
        unsigned int BindIndex;
    };
};

}

template <class C, class U, class HashF> struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
    C First;
    U Second;
};

template void HashNode<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp>::operator=(const NodeRef&);

}
}   // namespace ns_Scaleform_HashNode_operator_assign_ResourceId_ResourceHandle_HashOp_NodeRef

// @f4 0x1421f4460
namespace ns_Scaleform_HashNode_operator_assign_StringLH {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void* Scaleform_HashNode_operator_assign_StringLH(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    Scaleform_String_operator_assign_SF_String(&apArg1->m8, &apArg2->m8);
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_StringLH

// @f4 0x1421f44b0
namespace ns_Scaleform_HashNode_operator_assign_String_bool {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void* Scaleform_HashNode_operator_assign_String_bool(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_SF_String(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_String_bool

// @f4 0x1421f44e0  Scaleform/kernel/sf_hash.h:1149
namespace ns_Scaleform_HashNode_operator_assign_String_bool_NoCaseHashFunctor_NodeRef {
extern void Scaleform_String_operator_assign_SF_String(uint64_t, uint64_t);

void Scaleform_HashNode_operator_assign_String_bool_NoCaseHashFunctor_NodeRef(int64_t self,uint64_t *src)
{
  Scaleform_String_operator_assign_SF_String((uint64_t)(self), (uint64_t)(*src));
  *(uint8_t *)(self + 8) = *(uint8_t *)src[1];
  return;
}
}   // namespace ns_Scaleform_HashNode_operator_assign_String_bool_NoCaseHashFunctor_NodeRef

// @f4 0x1421f4510  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign {
// src: PC_PDB_2019 0x1421f4510
namespace Scaleform
{
	namespace GFx
	{
		namespace MovieDefImpl
		{
			class BindTaskData;
		}
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::MovieDefImpl::BindTaskData>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign

// @f4 0x1421f4550  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_BindTaskData_operator_assign_2

// @f4 0x1421f4590  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_MovieDef(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FileOpener_operator_assign_GFx_MovieDef

// @f4 0x1421f45d0  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_GFx_MovieDef(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_FilterSet_operator_assign_GFx_MovieDef

// @f4 0x1421f4610  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_GFx_MovieDef {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_GFx_MovieDef(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_FontLib_operator_assign_GFx_MovieDef

// @f4 0x1421f4650  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_MovieDef(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImageCreator_operator_assign_GFx_MovieDef

// @f4 0x1421f4690  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f4690
namespace Scaleform
{
	namespace GFx
	{
		class ImagePacker;
	}
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<GFx::ImagePacker>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef

// @f4 0x1421f46d0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef_2 {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_ImagePacker_operator_assign_GFx_MovieDef_2

// @f4 0x1421f4720  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_operator_assign_GFx_MovieDef {
// src: PC_PDB_2019 0x1421f4720
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDataDef_LoadTaskData_operator_assign_GFx_MovieDef

// @f4 0x1421f4760  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_operator_assign {
// src: PC_PDB_2019 0x1421f4760
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoadUpdateSync_operator_assign

// @f4 0x1421f47a0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_GFx_MovieDef(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_LoaderImpl_operator_assign_GFx_MovieDef

// @f4 0x1421f47e0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefBindStates_operator_assign

// @f4 0x1421f4820  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_GFx_MovieDef {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_Resource_AddRef(void*, void*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_GFx_MovieDef(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_GFx_Resource_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_Resource_operator_assign_GFx_MovieDef

// @f4 0x1421f4860
namespace ns_Scaleform_StringLH_HashNode_operator_assign_uint {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void* Scaleform_StringLH_HashNode_operator_assign_uint(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_SF_String(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_uint

// @f4 0x1421f4890  Scaleform/kernel/sf_stringhash.h:139
namespace ns_Scaleform_StringLH_HashNode_operator_assign_uint_NodeRef {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

void Scaleform_String_operator_assign_SF_String(void*, void*);

void* Scaleform_StringLH_HashNode_operator_assign_uint_NodeRef(Object3* apArg1, Object* src)
{
    Scaleform_String_operator_assign_SF_String(apArg1, src->m0);
    void* value = src->m8;
    apArg1->m8 = src->m8->m0;
    return value;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_uint_NodeRef

// @f4 0x1421f48c0
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_ResourceHandle {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void Scaleform_String_operator_assign_SF_String(void*, void*);
void Scaleform_GFx_Resource_AddRef(void*);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_StringLH_HashNode_operator_assign_GFx(Object2* apArg1, Object* apArg2)
{
    Scaleform_String_operator_assign_SF_String(apArg1, apArg2);
    if (apArg2->m8 == 0)
    {
        if (apArg2->m10 != 0)
        {
            Scaleform_GFx_Resource_AddRef(apArg2->m10);
        }
    }
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_GFx_Resource_Release(apArg1->m10);
        }
    }
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_ResourceHandle

// @f4 0x1421f4920  Scaleform/kernel/sf_stringhash.h:139
namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_ResourceHandle_NodeRef {
struct Source
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct Wrapper
{
    void* unk00;
    Source* source;
};

struct Target
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

void Scaleform_String_operator_assign_SF_String(Target* target, void* arg);
void Scaleform_GFx_Resource_AddRef(void* arg);
void Scaleform_GFx_Resource_Release(void* arg);

void Scaleform_StringLH_HashNode_operator_assign_GFx_ResourceHandle_NodeRef(Target* target, Wrapper* src)
{
    Scaleform_String_operator_assign_SF_String(target, src->unk00);

    Source* source = src->source;

    if (source->unk00 == 0 && source->unk08 != 0)
        Scaleform_GFx_Resource_AddRef(source->unk08);

    if (target->unk08 == 0 && target->unk10 != 0)
        Scaleform_GFx_Resource_Release(target->unk10);

    target->unk08 = source->unk00;
    target->unk10 = source->unk08;
}
}   // namespace ns_Scaleform_StringLH_HashNode_operator_assign_GFx_ResourceHandle_NodeRef

// @f4 0x1421f4980
namespace ns_Scaleform_GFx_CharPosInfo_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    void* m58; // +0x58
    unsigned short m60; // +0x60
    unsigned short m62; // +0x62
    unsigned char m64; // +0x64
    unsigned char m65; // +0x65
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_CharPosInfo_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->m2c = apArg2->m2c;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    if (apArg2->m40 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m40, apArg2);
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m40);
    }
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m4c = apArg2->m4c;
    apArg1->m50 = apArg2->m50;
    apArg1->m58 = apArg2->m58;
    apArg1->m60 = apArg2->m60;
    apArg1->m62 = apArg2->m62;
    apArg1->m64 = apArg2->m64;
    apArg1->m65 = apArg2->m65;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_CharPosInfo_operator_assign

// @f4 0x1421f4a50  Scaleform/gfx/GFx_LoaderImpl.h:102
namespace ns_Scaleform_GFx_ExporterInfoImpl_operator_assign {
namespace Scaleform {

typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct ArrayDefaultPolicy {
    size_t Capacity;
};

template <class T, int SID, class SizePolicy>
class Array {
public:
    T* Data;
    size_t Size;
    SizePolicy Policy;
};

class String {
public:
    void* pData;
};

namespace GFx {

struct FileTypeConstants {
    enum FileFormatType {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX
    };
};

struct ExporterInfo {
    FileTypeConstants::FileFormatType Format;
    const char* pPrefix;
    const char* pSWFName;
    UInt16 Version;
    UInt32 ExportFlags;
};

class ExporterInfoImpl {
public:
    const ExporterInfoImpl& operator=(const ExporterInfoImpl& src);

    void SetData(UInt16 version, FileTypeConstants::FileFormatType format, const char* pname, const char* pprefix,
                 UInt32 flags, const Array<unsigned long, 2, ArrayDefaultPolicy>* codeOffsets);

    ExporterInfo SI;
    String Prefix;
    String SWFName;
    Array<unsigned long, 2, ArrayDefaultPolicy> CodeOffsets;
};

// src: PC_PDB_2019 0x1421f4a50
const ExporterInfoImpl& ExporterInfoImpl::operator=(const ExporterInfoImpl& src) {
    SetData(src.SI.Version, src.SI.Format, src.SI.pSWFName, src.SI.pPrefix, src.SI.ExportFlags, 0);
    return *this;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ExporterInfoImpl_operator_assign

// @f4 0x1421f4aa0
namespace ns_Scaleform_GFx_MovieHeaderData_operator_assign {
// src: PC_PDB_2019 0x1421f4aa0 (declaration types; members are read and written at byte offsets)

void Scaleform_GFx_ExporterInfoImpl_SetData(uint8_t*, uint16_t, int32_t, uint8_t*, uint8_t*, uint32_t, uint8_t*);

uint8_t* Scaleform_GFx_MovieHeaderData_operator_assign(uint8_t* self, uint8_t* a1)
{
    float t0;
    float t1;
    float t2;
    *(uint32_t*)(self) = *(uint32_t*)(a1);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x2c) = *(uint32_t*)(a1 + 0x4);
    t0 = *(float*)(a1 + 0x1c);
    t1 = *(float*)(a1 + 0x18);
    t2 = *(float*)(a1 + 0x14);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x20) = *(uint32_t*)(a1 + 0x10);
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x1c) = t2;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x18) = t1;
    *(float*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x14) = t0;
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x10) = *(uint32_t*)(a1 + 0x20);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0xc) = *(uint32_t*)(a1 + 0x24);
    *(uint32_t*)((uint8_t*)(uint8_t*)((uint64_t)self + (uint64_t)0x30) - 0x8) = *(uint32_t*)(a1 + 0x28);
    Scaleform_GFx_ExporterInfoImpl_SetData((uint8_t*)((uint64_t)self + (uint64_t)0x30), (uint16_t)*(uint16_t*)(a1 + 0x48), (int32_t)*(uint32_t*)(a1 + 0x30), (uint8_t*)*(uint64_t*)(a1 + 0x40), (uint8_t*)*(uint64_t*)(a1 + 0x38), *(uint32_t*)(a1 + 0x4c), 0);
    return self;
}
}   // namespace ns_Scaleform_GFx_MovieHeaderData_operator_assign

// @f4 0x1421f4b20
namespace ns_Scaleform_StringLH_operator_assign {
void Scaleform_String_operator_assign_SF_String(void*);

void* Scaleform_StringLH_operator_assign(void* apArg1)
{
    Scaleform_String_operator_assign_SF_String(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_operator_assign

// @f4 0x1421f4e70  Scaleform/kernel/SF_String.h:394
namespace ns_Scaleform_String_operator_eq {
// src: PC_PDB_2019 0x1421f4e70

// The Scaleform string type is not part of the shared headers, so the pieces this comparison
// needs are declared here.

namespace Scaleform
{

// A reference-counted immutable string. The stored pointer is tagged: its low two bits name
// the heap the characters were allocated from, so the character data is reached by clearing
// them and stepping past the descriptor header.
class String
{
public:
    struct DataDesc
    {
        int RefCount;                     // 0x0
        int Length;                       // 0x4
        int Capacity;                     // 0x8
        char Data[1];                     // 0xc
    };

    // Comparison key that ignores case.
    struct NoCaseKey
    {
        const String* pStr;
    };

    bool operator==(const NoCaseKey& strKey) const;

    // Compares two null-terminated strings without regard to case.
    static int CompareNoCase(const char* a, const char* b);

    const char* GetData() const
    {
        return (const char*)(((unsigned __int64)HeapTypeBits & ~(unsigned __int64)3) + 0xc);
    }

private:
    union
    {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
};

// A string equals a case-insensitive key when the two character sequences compare equal.
bool String::operator==(const NoCaseKey& strKey) const
{
    const String& rhs = *strKey.pStr;
    return CompareNoCase(GetData(), (const char*)(((unsigned __int64)rhs.HeapTypeBits & ~(unsigned __int64)3) + 0xc)) == 0;
}

}  // namespace Scaleform
}   // namespace ns_Scaleform_String_operator_eq

// @f4 0x1421f55a0  Scaleform/kernel/sf_hash.h:94
namespace ns_Scaleform_FixedSizeHash_unsigned_int_operator_call {
namespace Scaleform {
namespace Render { class ShapeMeshProvider; }
template <class C>
class FixedSizeHash {
public:
    size_t operator()(const C& data) const;
};
}

// src: PC_PDB_2019 0x1421f55a0
template <>
size_t Scaleform::FixedSizeHash<Scaleform::Render::ShapeMeshProvider*>::operator()(Scaleform::Render::ShapeMeshProvider* const& data) const {
    const unsigned char* p = reinterpret_cast<const unsigned char*>(&data);
    size_t size = 4;
    size_t h = 5381;
    while (size > 0) {
        size--;
        h = (h * 65599) + p[size];
    }
    return h;
}
}   // namespace ns_Scaleform_FixedSizeHash_unsigned_int_operator_call

// @f4 0x1421f55d0  Scaleform/kernel/sf_hash.h:94
int64_t Scaleform_FixedSizeHash_Scaleform_Render_ShapeMeshProvider_operator_call(uint64_t self,int64_t data)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + data);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1421f5600  Scaleform/kernel/sf_hash.h:94
int64_t Scaleform_FixedSizeHash_Scaleform_GFx_ResourceId_operator_call(uint64_t self,int64_t data)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + data);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1421f5630  Scaleform/gfx/GFx_Resource.h:157
uint64_t Scaleform_GFx_ResourceId_HashOp_operator_call(void* unused, uint32_t* value)
{
    uint32_t v = *value;
    return (v >> 8) ^ (uint64_t)v;
}

// @f4 0x1421f5640  Scaleform/kernel/SF_String.h:421
namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_NoCaseKey {
namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseKey
        {
            const String* pStr;
        };

        struct NoCaseHashFunctor
        {
            unsigned __int64 operator()(const NoCaseKey& data) const;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                unsigned __int64 Bits;
            } u;
            u.Bits = HeapTypeBits & ~static_cast<unsigned __int64>(3);
            return u.pData;
        }
        const char* ToCStr() const { return GetData()->Data; }
        // src: PC_PDB_2019 0x142041380
        unsigned __int64 GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }

        // src: PC_PDB_2019 0x142124630
        static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed = 5381);

        unsigned __int64 HeapTypeBits;
    };
}

// src: PC_PDB_2019 0x1421f5640
unsigned __int64 Scaleform::String::NoCaseHashFunctor::operator()(const NoCaseKey& data) const
{
    return BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
}
}   // namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_NoCaseKey

// @f4 0x1421f5670  Scaleform/kernel/SF_String.h:416
namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_GFx_MovieDef {
void Scaleform_String_BernsteinHashFunctionCIS(void* data, uint64_t length, uint32_t seed);

void Scaleform_String_NoCaseHashFunctor_operator_call(void* unused, void** data)
{
    uint64_t value = (uint64_t)*data;
    uint64_t* block = (uint64_t*)((value & 0xfffffffffffffffcULL) + 0xc);
    uint64_t length = *(uint64_t*)((char*)block - 0xc) & 0x7fffffffffffffffULL;
    Scaleform_String_BernsteinHashFunctionCIS(block, length, 0x1505);
}
}   // namespace ns_Scaleform_String_NoCaseHashFunctor_operator_call_GFx_MovieDef

// @f4 0x1421f56c0
namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_MovieDataDef {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern int64_t * Scaleform_Memory_pGlobalHeap;
extern void Scaleform_ConstructorMov_DestructArray_SceneInfo(uint64_t, uint64_t);

uint64_t * Scaleform_ArrayLH_scalar_deleting_dtor_MovieDataDef(uint64_t *argument1,uint32_t argument2)
{
  Scaleform_ConstructorMov_DestructArray_SceneInfo((uint64_t)(*argument1), (uint64_t)(argument1[1]));
  ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(*argument1));
  if ((argument2 & 1) != 0) {
    ((Callback2V)(*(uint64_t *)(*Scaleform_Memory_pGlobalHeap + 0x60)))((uint64_t)(Scaleform_Memory_pGlobalHeap), (uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_ArrayLH_scalar_deleting_dtor_MovieDataDef

// @f4 0x1421f5710
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ShapeMeshProvider {
typedef void (*Callback1V)(uint64_t);
extern void operator_delete_BGSAIWorldLocation(uint64_t);

int64_t Scaleform_HashNode_scalar_deleting_dtor_ShapeMeshProvider(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  if ((argument2 & 1) != 0) {
    operator_delete_BGSAIWorldLocation((uint64_t)(argument1));
  }
  return argument1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ShapeMeshProvider

// @f4 0x1421f5750
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ResourceHandle {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void operator_delete_BGSAIWorldLocation(Object*);
void Scaleform_GFx_Resource_Release(void*, int);

Object* Scaleform_HashNode_scalar_deleting_dtor_ResourceHandle(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0)
    {
        if (apArg1->m10 != 0)
        {
            Scaleform_GFx_Resource_Release(apArg1->m10, apArg2);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_ResourceHandle

// @f4 0x1421f5790
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_StringLH {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void operator_delete_BGSAIWorldLocation(Object*);

Object* Scaleform_HashNode_scalar_deleting_dtor_StringLH(Object* apArg1, int apArg2)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m8) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_StringLH

// @f4 0x1421f57e0
namespace ns_Scaleform_HashNode_scalar_deleting_dtor_String_bool {
// src: reasoned
struct MemoryHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* Scaleform_HashNode_scalar_deleting_dtor_String_bool(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace ns_Scaleform_HashNode_scalar_deleting_dtor_String_bool

// @f4 0x1421f5830
namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_Resource_Release(void*, int);

void* Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor

// @f4 0x1421f5870
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieDefImpl {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MovieDefImpl(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieDefImpl

// @f4 0x1421f58b0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFxMovieDataDefFileKeyData {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFxMovieDataDefFileKeyData(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFxMovieDataDefFileKeyData

// @f4 0x1421f58f0
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFxMovieDefImplKey {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_GFxMovieDefImplKey(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_GFxMovieDefImplKey

// @f4 0x1421f5930
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieDataDef {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_MovieDataDef(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_MovieDataDef

// @f4 0x1421f5970
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_LoadUpdateSync {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_LoadUpdateSync(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_LoadUpdateSync

// @f4 0x1421f59b0
namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_264 {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_264(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_scalar_deleting_dtor_RefCountImpl_264

// @f4 0x1421f59f0
namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef {
// src: reasoned
struct MemoryHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
struct String {
    uint64_t HeapTypeBits;
};
String* Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef(String* self, unsigned int flags)
{
    DataDesc* d = (DataDesc*)(self->HeapTypeBits & ~(uint64_t)3);
    if (_InterlockedDecrement(reinterpret_cast<long*>(&d->RefCount)) == 0)
        Scaleform_Memory_pGlobalHeap->Free(d);
    if (flags & 1)
        operator delete(self);
    return self;
}
}   // namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_GFx_MovieDef

// @f4 0x1421f5a40
namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_ResourceHandle {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(Object2*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void operator_delete_BGSAIWorldLocation(Object*);
void Scaleform_GFx_Resource_Release(void*, int);

Object* Scaleform_StringLH_HashNode_scalar_deleting_dtor_ResourceHandle(Object* apArg1, int apArg2)
{
    if (apArg1->m8 == 0 && apArg1->m10 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m10, apArg2);
    }
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m0) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_StringLH_HashNode_scalar_deleting_dtor_ResourceHandle

// @f4 0x1421f5aa0
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_MovieDefImpl_BindTaskData_dtor(void*, int);

void* Scaleform_GFx_MovieDefImpl_BindTaskData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDefImpl_BindTaskData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_scalar_deleting_dtor

// @f4 0x1421f5ae0
namespace ns_Scaleform_GFx_CharacterDef_scalar_deleting_dtor {
struct CharacterDef;
struct MemoryHeap;

struct CharacterDef
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_Resource_vftable[];

void* Scaleform_GFx_CharacterDef_scalar_deleting_dtor(CharacterDef* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_scalar_deleting_dtor

// @f4 0x1421f5b20
namespace ns_Scaleform_GFx_ConstShapeNoStyles_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_GFx_ConstShapeNoStyles_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_scalar_deleting_dtor

// @f4 0x1421f5b60
namespace ns_Scaleform_GFx_FontDataUseNode_scalar_deleting_dtor {
struct FontDataUseNode;

struct FontDataUseNode
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_FontDataUseNode_scalar_deleting_dtor(FontDataUseNode* apArg1, int apArg2)
{
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FontDataUseNode_scalar_deleting_dtor

// @f4 0x1421f5ba0
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_scalar_deleting_dtor {
struct Object;


struct GFxMovieDataDefFileKeyData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t FileName;
    void* pFileOpener;
    uint64_t ModifyTime;
    void* pImageCreator;
};

struct MemoryHeap
{
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Free(void* ptr);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_RefCountImplCore_dtor(Object*);

GFxMovieDataDefFileKeyData* Scaleform_GFx_GFxMovieDataDefFileKeyData_scalar_deleting_dtor(GFxMovieDataDefFileKeyData* object, int flags)
{
    if (object->pImageCreator)
        Scaleform_RefCountImpl_Release(object->pImageCreator);
    if (object->pFileOpener)
        Scaleform_RefCountImpl_Release(object->pFileOpener);

    RefCounted* ref = (RefCounted*)(object->FileName & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&ref->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(ref);

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Object*>(object));

    if (flags & 1)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_scalar_deleting_dtor

// @f4 0x1421f5c20
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_ResourceKey_KeyInterface_vftable;

struct GFxMovieDataDefFileKeyInterface {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
GFxMovieDataDefFileKeyInterface *Scaleform_GFx_GFxMovieDataDefFileKeyInterface_scalar_deleting_dtor(GFxMovieDataDefFileKeyInterface *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_scalar_deleting_dtor

// @f4 0x1421f5c50
namespace ns_Scaleform_GFx_GFxMovieDefImplKey_scalar_deleting_dtor {
struct GFxMovieDefImplKey;
struct MemoryHeap;

struct GFxMovieDefImplKey
{
    uint8_t pad0[0x10];
    void* pDataDef; // +0x10
    void* pBindStates; // +0x18
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*, int);
void Scaleform_GFx_Resource_Release(void*);

void* Scaleform_GFx_GFxMovieDefImplKey_scalar_deleting_dtor(GFxMovieDefImplKey* apArg1, int apArg2)
{
    if (apArg1->pBindStates != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pBindStates, apArg2);
    }
    if (apArg1->pDataDef != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->pDataDef);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKey_scalar_deleting_dtor

// @f4 0x1421f5cb0
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_scalar_deleting_dtor {
struct GFxMovieDefImplKeyInterface;

struct GFxMovieDefImplKeyInterface
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceKey_KeyInterface_vftable[];
void operator_delete_BGSAIWorldLocation(GFxMovieDefImplKeyInterface*, unsigned char);

void* Scaleform_GFx_GFxMovieDefImplKeyInterface_scalar_deleting_dtor(GFxMovieDefImplKeyInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_scalar_deleting_dtor

// @f4 0x1421f5ce0
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_scalar_deleting_dtor {
struct GFxPlaceObjectUnpacked;

struct GFxPlaceObjectUnpacked
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    void* Pos_pFilters; // +0x50
};

extern unsigned char Scaleform_GFx_ExecuteTag_vftable[];
extern unsigned char Scaleform_GFx_GFxPlaceObjectUnpacked_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* Scaleform_GFx_GFxPlaceObjectUnpacked_scalar_deleting_dtor(GFxPlaceObjectUnpacked* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_GFxPlaceObjectUnpacked_vftable;
    if (apArg1->Pos_pFilters != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->Pos_pFilters, apArg2);
    }
    apArg1->m0 = Scaleform_GFx_ExecuteTag_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_scalar_deleting_dtor

// @f4 0x1421f5d30
namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_scalar_deleting_dtor {
struct ImagePackVisitor;

struct ImagePackVisitor
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_MovieDef_ResourceVisitor_vftable[];
void operator_delete_BGSAIWorldLocation(ImagePackVisitor*, unsigned char);

void* Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_scalar_deleting_dtor(ImagePackVisitor* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_MovieDef_ResourceVisitor_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_FinishBinding_ImagePackVisitor_scalar_deleting_dtor

// @f4 0x1421f5d60
namespace ns_Scaleform_GFx_ImportData_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct ImportData;
struct StringDataDesc;

struct ImportData
{
    uint8_t pad0[0x18];
    void* SourceUrl; // StringLH
};

struct StringDataDesc
{
    uint8_t pad0[0x8];
    long RefCount; // +0x8
};



extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* operator_delete_BGSAIWorldLocation(ImportData*);
void* Scaleform_ArrayDataBase_dtor_ImportData(ImportData*);

// src: PC_PDB_2019 0x1421f5d60 (Scaleform::GFx::ImportData scalar deleting destructor)
ImportData* ImportData_ScalarDeletingDestructor(ImportData* self, int flags)
{
    StringDataDesc* sub = (StringDataDesc*)(((unsigned __int64)self->SourceUrl) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->RefCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    Scaleform_ArrayDataBase_dtor_ImportData(self);
    if ((flags & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_ImportData_scalar_deleting_dtor

// @f4 0x1421f5db0
namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_scalar_deleting_dtor {
struct KeyInterface;

struct KeyInterface
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceKey_KeyInterface_vftable[];
void operator_delete_BGSAIWorldLocation(KeyInterface*, unsigned char);

void* Scaleform_GFx_ResourceKey_KeyInterface_scalar_deleting_dtor(KeyInterface* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceKey_KeyInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_scalar_deleting_dtor

// @f4 0x1421f5de0
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_MovieDataDef_LoadTaskData_dtor(void*, int);

void* Scaleform_GFx_MovieDataDef_LoadTaskData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_scalar_deleting_dtor

// @f4 0x1421f5e20
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_scalar_deleting_dtor {
// Scaleform::GFx::MovieDataDef::LoadTaskDataBase::`scalar deleting destructor'
// src: PDB 1.10.155

// Scaleform::Memory::pGlobalHeap: the heap the game frees its objects through.
extern void* Scaleform_Memory_pGlobalHeap;

// Scaleform::RefCountImplCore::~RefCountImplCore (PDB 1.10.155)
void Scaleform_RefCountImplCore_dtor(void* object);


inline MemoryHeap* GetGlobalHeap()
{
    return static_cast<MemoryHeap*>(Scaleform_Memory_pGlobalHeap);
}

// One entry of the task list the destructor tears down.
struct TaskNode {
    TaskNode* pNext;                            // +0x00
};

class LoadTaskDataBase {
public:
    void*     pVTable;                          // +0x00
    int32_t   refCount;                         // +0x08
    uint32_t  loadFlags;                        // +0x0c
    void*     pMovieDataDef;                    // +0x10
    void*     pLoaderImpl;                      // +0x18
    TaskNode* pTaskList;                        // +0x20
};

void* Scaleform_GFx_MovieDataDef_LoadTaskDataBase_scalar_deleting_dtor(LoadTaskDataBase* object, unsigned int flags)
{
    while (object->pTaskList)
    {
        TaskNode* pNext = object->pTaskList->pNext;
        GetGlobalHeap()->Free(object->pTaskList);
        object->pTaskList = pNext;
    }

    Scaleform_RefCountImplCore_dtor(object);

    if (flags & 1)
        GetGlobalHeap()->Free(object);

    return object;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskDataBase_scalar_deleting_dtor

// @f4 0x1421f5ea0
namespace ns_Scaleform_GFx_LoadUpdateSync_scalar_deleting_dtor {
struct MemoryManager;
struct Object;

extern void* Scaleform_GFx_LoadUpdateSync_vftable;
extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_WaitCondition_dtor(void* object);
void Scaleform_Mutex_dtor(void* object);
void Scaleform_RefCountImplCore_dtor(Object*);

struct LoadUpdateSync
{
    void* vtable;
    char unk08[0x08];
    char unk10[0x28];
    char unk38[0x08];
};

LoadUpdateSync* Scaleform_GFx_LoadUpdateSync_scalar_deleting_dtor(LoadUpdateSync* self, int flags)
{
    self->vtable = &Scaleform_GFx_LoadUpdateSync_vftable;
    Scaleform_WaitCondition_dtor(&self->unk38);
    Scaleform_Mutex_dtor(&self->unk10);
    Scaleform_RefCountImplCore_dtor((Object*)self);

    if (flags & 1)
    {
        void* manager = Scaleform_Memory_pGlobalHeap;
        void** vtbl = *(void***)manager;
        ((void(__fastcall*)(void*, LoadUpdateSync*))vtbl[0x60 / 8])(manager, self);
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_LoadUpdateSync_scalar_deleting_dtor

// @f4 0x1421f5f00
namespace ns_Scaleform_GFx_MovieBindProcess_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void DestroyArena();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_MovieBindProcess_dtor(void*, int);

void* Scaleform_GFx_MovieBindProcess_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieBindProcess_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_scalar_deleting_dtor

// @f4 0x1421f5f40
namespace ns_Scaleform_GFx_MovieDataDef_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_MovieDataDef_dtor(void*, int);

void* Scaleform_GFx_MovieDataDef_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDataDef_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_scalar_deleting_dtor

// @f4 0x1421f5f80
namespace ns_Scaleform_GFx_MovieDef_scalar_deleting_dtor {
struct MovieDef;
struct MemoryHeap;

struct MovieDef
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void DestroyArena();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_StateBag_vftable[];
extern unsigned char Scaleform_GFx_Resource_vftable[];

void* Scaleform_GFx_MovieDef_scalar_deleting_dtor(MovieDef* apArg1, unsigned char apArg2)
{
    apArg1->m18 = Scaleform_GFx_StateBag_vftable;
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDef_scalar_deleting_dtor

// @f4 0x1421f5fc0
namespace ns_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_MovieDefImpl_dtor(void*, int);

void* Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_MovieDefImpl_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_scalar_deleting_dtor

// @f4 0x1421f6000
namespace ns_Scaleform_GFx_PathAllocator_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_PathAllocator_dtor(void*, int);

void* Scaleform_GFx_PathAllocator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_PathAllocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_PathAllocator_scalar_deleting_dtor

// @f4 0x1421f6040
namespace ns_Scaleform_GFx_ResourceDataNode_scalar_deleting_dtor {
struct ResourceDataNode;
struct DataInterface;

struct ResourceDataNode
{
    DataInterface* m0; // +0x0
    void* m8; // +0x8
};

struct DataInterface
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
};

void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_GFx_ResourceDataNode_scalar_deleting_dtor(ResourceDataNode* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        apArg1->m0->vf2(apArg1->m8);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceDataNode_scalar_deleting_dtor

// @f4 0x1421f6080
namespace ns_Scaleform_GFx_ResourceReport_scalar_deleting_dtor {
struct ResourceReport;

struct ResourceReport
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_ResourceReport_vftable[];
void operator_delete_BGSAIWorldLocation(ResourceReport*, unsigned char);

void* Scaleform_GFx_ResourceReport_scalar_deleting_dtor(ResourceReport* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_ResourceReport_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_ResourceReport_scalar_deleting_dtor

// @f4 0x1421f60b0
namespace ns_Scaleform_GFx_MovieDef_ResourceVisitor_scalar_deleting_dtor {
struct ResourceVisitor;

struct ResourceVisitor
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_MovieDef_ResourceVisitor_vftable[];
void operator_delete_BGSAIWorldLocation(ResourceVisitor*, unsigned char);

void* Scaleform_GFx_MovieDef_ResourceVisitor_scalar_deleting_dtor(ResourceVisitor* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_MovieDef_ResourceVisitor_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDef_ResourceVisitor_scalar_deleting_dtor

// @f4 0x1421f60e0
namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_scalar_deleting_dtor {
struct SceneInfo;
struct Object2;
struct MemoryHeap;

struct SceneInfo
{
    void* Name_pData; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(Object2*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_ArrayDataBase_dtor_FrameLabelInfo(void*, int);

void* Scaleform_GFx_MovieDataDef_SceneInfo_scalar_deleting_dtor(SceneInfo* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_FrameLabelInfo(&apArg1->m18, apArg2);
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->Name_pData) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(sub);
    }
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_SceneInfo_scalar_deleting_dtor

// @f4 0x1421f6130
namespace ns_Scaleform_GFx_TempBindData_scalar_deleting_dtor {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void Free(void* apMem) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {

struct TempBindData {
    struct Entry {
        int64_t NextInChain;
        uint64_t First;
        uint64_t Second;
    };

    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
        Entry Entries[1];
    };

    TableType* pTable;

    void ClearTable() {
        if (pTable) {
            uint64_t n = pTable->SizeMask;
            for (uint64_t i = 0; i <= n; ++i) {
                if (pTable->Entries[i].NextInChain != -2) {
                    pTable->Entries[i].NextInChain = -2;
                }
            }
            Scaleform_Memory_pGlobalHeap->Free(pTable);
            pTable = 0;
        }
    }

    void* Scaleform_GFx_TempBindData_scalar_deleting_dtor(unsigned int auiFlags);
};

void* TempBindData::Scaleform_GFx_TempBindData_scalar_deleting_dtor(unsigned int auiFlags) {
    ClearTable();
    if (auiFlags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}

}
}
}   // namespace ns_Scaleform_GFx_TempBindData_scalar_deleting_dtor

// @f4 0x1421f61b0
namespace ns_Scaleform_GFx_TimelineDef_scalar_deleting_dtor {
struct TimelineDef;
struct MemoryHeap;

struct TimelineDef
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_Resource_vftable[];

void* Scaleform_GFx_TimelineDef_scalar_deleting_dtor(TimelineDef* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_Resource_vftable;
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_TimelineDef_scalar_deleting_dtor

// @f4 0x1421f61f0  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_ResourceId {
// src: PC_PDB_2019 0x1421f61f0

// Inserts one (key, value) reference into the set's bucket storage.
extern "C" void Scaleform_HashSetBase_add_ResourceId_HashOp(void* pthis, void* powner, void const* pNodeRef, unsigned __int64 hash);

namespace Scaleform
{
    namespace GFx
    {
        class ResourceId
        {
        public:
            // Hash value of a resource identifier.
            class HashOp
            {
            public:
                unsigned __int64 operator()(const ResourceId& key) const
                {
                    return (unsigned __int64)key.Id ^ ((unsigned __int64)key.Id >> 8);
                }
            };

            unsigned long Id;
        };

        class ResourceHandle
        {
        public:
            unsigned long HType;
            unsigned int  BindIndex;
        };
    }

    template <class T, int STAT>
    struct AllocatorLH
    {
    };

    template <class K, class V, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        // Non-owning pair of pointers to the key and the value of one node.
        struct NodeRef
        {
            NodeRef(const K* key, const V* value) : pKey(key), pValue(value) {}

            const K* pKey;
            const V* pValue;
        };
    };

    template <class Node, class NodeHashF>
    class HashsetNodeEntry
    {
    };

    template <class Node, class NodeHashF, class NodeAltHashF, class Allocator, class Entry>
    class HashSet
    {
    };

    template <class K, class V, class HashF, class Alloc, class Node, class Entry, class Set>
    class Hash
    {
    public:
        void Add(const K& key, const V& value)
        {
            typename Node::NodeRef e(&key, &value);
            Scaleform_HashSetBase_add_ResourceId_HashOp(this, this, &e, HashF()(key));
        }

    private:
        Set mHash;
    };

    typedef GFx::ResourceId     ResourceKey;
    typedef GFx::ResourceHandle ResourceValue;
    typedef AllocatorLH<ResourceKey, 2> ResourceAlloc;
    typedef HashNode<ResourceKey, ResourceValue, ResourceKey::HashOp> ResourceNode;
    typedef HashsetNodeEntry<ResourceNode, ResourceNode::NodeHashF> ResourceEntry;
    typedef HashSet<ResourceNode, ResourceNode::NodeHashF, ResourceNode::NodeAltHashF, ResourceAlloc, ResourceEntry> ResourceSet;
    typedef Hash<ResourceKey, ResourceValue, ResourceKey::HashOp, ResourceAlloc, ResourceNode, ResourceEntry, ResourceSet> ResourceHash;

    template void ResourceHash::Add(ResourceKey const&, ResourceValue const&);
}
}   // namespace ns_Scaleform_Hash_Add_ResourceId

// @f4 0x1421f6220  Scaleform/kernel/sf_hash.h:1300
namespace ns_Scaleform_Hash_Add_String {
struct String;
struct Object2;

struct String
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2(void*, void*, void*, void*);

void Scaleform_Hash_Add_String(void* apArg1, String* __restrict key, void* apArg3)
{
    void* __restrict value = key->m0;
    StackObj20 e;
    e.m0 = key;
    (&e.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_HashNode_String_bool_GFx_MovieDef_2(apArg1, apArg1, &e, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace ns_Scaleform_Hash_Add_String

// @f4 0x1421f6280  Scaleform/kernel/sf_stringhash.h:212
namespace ns_Scaleform_StringHashLH_Add_uint {
struct String;
struct Object2;

struct String
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef_2(void*, void*, void*, void*);

void Scaleform_StringHashLH_Add_uint(void* apArg1, String* __restrict key, void* apArg3)
{
    void* __restrict value = key->m0;
    StackObj20 e;
    e.m0 = key;
    (&e.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_StringLH_HashNode_uint_String_GFx_MovieDef_2(apArg1, apArg1, &e, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace ns_Scaleform_StringHashLH_Add_uint

// @f4 0x1421f62e0  Scaleform/kernel/sf_stringhash.h:212
namespace ns_Scaleform_StringHashLH_Add_GFx {
struct String;
struct Object2;

struct String
{
    void* m0;
};

struct Object2
{
    unsigned __int64 m0;
    uint8_t pad8[0x4u];
    unsigned char mc;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* Scaleform_String_BernsteinHashFunctionCIS(void*, unsigned __int64, int32_t) throw();
void* Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2(void*, void*, void*, void*);

void Scaleform_StringHashLH_Add_GFx(void* apArg1, String* __restrict key, void* apArg3)
{
    void* __restrict value = key->m0;
    StackObj20 e;
    e.m0 = key;
    (&e.m8)[0] = apArg3;
    Object2* sub = (Object2*)(0xfffffffffffffffc & ((unsigned __int64)value));
    Scaleform_HashSetBase_add_StringLH_HashNode_GFx_ResourceHandle_GFx_MovieDef_2(apArg1, apArg1, &e, (Scaleform_String_BernsteinHashFunctionCIS(&sub->mc, sub->m0 & 0x7fffffffffffffff, 0x1505)));
}
}   // namespace ns_Scaleform_StringHashLH_Add_GFx

// @f4 0x1421f6340  Scaleform/gfx/GFx_MovieDef.cpp:864
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddFrameName {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform {

class String
{
public:
    void* pData;
};

// Windows CRITICAL_SECTION wrapper.
class Lock
{
public:
    uint8_t criticalSection[40];

    void DoLock() { EnterCriticalSection(criticalSection); }
    void Unlock() { LeaveCriticalSection(criticalSection); }

    // Holds a lock for a scope that is released explicitly.
    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        void Release() { pLock->Unlock(); }
    };
};

// Case-insensitive string to frame index map.
class FrameLabelHash
{
public:
    void* pTable;

    void Scaleform_StringHashLH_SetCaseInsensitive_uint(const String& key, const unsigned int& value);
};

namespace GFx {

class LogState;

class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        virtual void AddFrameName(const String& name, LogState* plog);

        uint8_t baseData[0xe0];          // 0x08 LoadTaskDataBase and header fields
        unsigned int LoadingFrame;       // 0xe8
        uint8_t loadData[0xa4];          // 0xec resources, exports, bindings
        Lock FrameLabelsLock;            // 0x190
        uint8_t importData[0x38];        // 0x1b8 imports and font data
        FrameLabelHash FrameLabels;      // 0x1f0
    };
};

// src: PC_PDB_2019 0x1421f6340
void MovieDataDef::LoadTaskData::AddFrameName(const String& name, LogState* plog)
{
    (void)plog;
    Lock::Locker lock(&FrameLabelsLock);
    FrameLabels.Scaleform_StringHashLH_SetCaseInsensitive_uint(name, LoadingFrame);
    lock.Release();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddFrameName

// @f4 0x1421f63a0  Scaleform/gfx/GFx_MovieDef.cpp:819
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle {
namespace Scaleform {
class HashSetBase;
struct NodeRef;
}
uint8_t * Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle(uint8_t *self,uint8_t *a1,uint32_t *a3);
namespace Scaleform {
class HashSetBase {
public:
    void add(void *, Scaleform::NodeRef const &, unsigned __int64);
};
}

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

uint8_t * Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle(uint8_t *self,uint8_t *a1,uint32_t *rid)
{
    uint32_t v1;
    struct { uint8_t *v; } w_v2;
    struct { uint32_t *f0; uint8_t *f1; } m_s18;

    v1 = *(uint32_t *)(self + 0x140);
    *(uint32_t *)a1 = 1;
    *(uint32_t *)(a1 + 8) = v1;
    *(int *)(self + 0x140) = *(int *)(self + 0x140) + 1;
    w_v2.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v2.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    m_s18.f0 = rid;
    m_s18.f1 = a1;
    ((Scaleform::HashSetBase *)((uint8_t *)(self + 0x178)))->add((void *)((uint8_t *)(self + 0x178)), *(Scaleform::NodeRef const *)((uint8_t *)&m_s18.f0), (uint64_t)(*rid >> 8 ^ *rid));
    if (w_v2.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v2.v + 0x148));
    }
    return a1;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddNewResourceHandle

// @f4 0x1421f6450  Scaleform/gfx/GFx_MovieDef.cpp:1107
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_AddRef {
void Scaleform_RefCountImpl_AddRef(void*, void*);

void Scaleform_GFx_GFxMovieDataDefFileKeyInterface_AddRef(void* apArg1, void* hdata)
{
    Scaleform_RefCountImpl_AddRef(hdata, hdata);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_AddRef

// @f4 0x1421f6460  Scaleform/gfx/GFx_MovieDef.cpp:2295
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_AddRef {
void Scaleform_RefCountImpl_AddRef(void*, void*);

void Scaleform_GFx_GFxMovieDefImplKeyInterface_AddRef(void* apArg1, void* hdata)
{
    Scaleform_RefCountImpl_AddRef(hdata, hdata);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_AddRef

// @f4 0x1421f6470  Scaleform/gfx/GFx_MovieDef.cpp:811
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddResource {

struct ResourceId
{
    uint32_t mId;
};

struct LoadTaskData
{
    uint8_t pad0[0xe4];
    int32_t LoadState;
    uint8_t pade8[0x60];
    uint8_t ResourceLock;
    uint8_t pad149[0x2f];
    uint8_t Resources;
    void AddResource(ResourceId* rid, Resource* pres);
};

struct NodeRef
{
    ResourceId* m0;
    void* m8;
};

struct ResourceHandleNode
{
    int32_t m0;
    uint8_t pad4[0x4];
    void* m8;
};

extern "C" void (__stdcall *imp_EnterCriticalSection)(void*);
extern "C" void (__stdcall *imp_LeaveCriticalSection)(void*);

void* Scaleform_GFx_Resource_AddRef(void*);
void* Scaleform_GFx_Resource_Release(void*);
void* Scaleform_HashSetBase_add_ResourceId_HashOp(void*, void*, void*, uint64_t);

void LoadTaskData::AddResource(ResourceId* rid, Resource* pres)
{
    ResourceHandleNode resourceHandle;
    NodeRef nodeRef;
    LoadTaskData* lockedData = 0;

    if (LoadState < 2)
    {
        lockedData = this;
        imp_EnterCriticalSection(&ResourceLock);
    }

    resourceHandle.m0 = 0;
    resourceHandle.m8 = pres;

    if (pres != 0)
    {
        Scaleform_GFx_Resource_AddRef(pres);
    }

    nodeRef.m8 = &resourceHandle;
    uint32_t hash = rid->mId;
    nodeRef.m0 = rid;

    Scaleform_HashSetBase_add_ResourceId_HashOp(&Resources, &Resources, &nodeRef, (((uint64_t)hash) >> 8) ^ ((uint64_t)hash));

    if (resourceHandle.m0 == 0 && resourceHandle.m8 != 0)
    {
        Scaleform_GFx_Resource_Release(resourceHandle.m8);
    }

    if (lockedData != 0)
    {
        imp_LeaveCriticalSection(&lockedData->ResourceLock);
    }
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_AddResource

// @f4 0x1421f6530  Scaleform/gfx/GFx_MovieDef.cpp:1986
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_AddResourceImportMovie {
extern "C" {
    void Scaleform_GFx_Resource_AddRef(void* resource);
    void Scaleform_GFx_Resource_Release(void* resource);
    void Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_MovieDefImpl_264(void* arrayBase, const void* oldData, uint64_t newSize);
}

namespace Scaleform {
namespace GFx {

struct MovieDefImpl {
    char reserved[64];
};

struct MoviePtr {
    MovieDefImpl* object;

    MoviePtr(MovieDefImpl* p) : object(p) {
        if (object) Scaleform_GFx_Resource_AddRef(object);
    }
    MoviePtr(const MoviePtr& other) {
        if (other.object) Scaleform_GFx_Resource_AddRef(other.object);
        object = other.object;
    }
    ~MoviePtr() {
        if (object) Scaleform_GFx_Resource_Release(object);
    }
};

struct ImportArray {
    MoviePtr* data;
    uint64_t size;

    void PushBack(const MoviePtr& value) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_MovieDefImpl_264(this, &data, size + 1);
        MoviePtr* slot = &data[size - 1];
        if (slot) new (slot) MoviePtr(value);
    }
};

struct BindTaskData {
    char prefix[192];
    ImportArray ResourceImports;
    char suffix[256 - 192 - sizeof(ImportArray)];
};

} // namespace GFx
} // namespace Scaleform

void Scaleform_GFx_MovieDefImpl_BindTaskData_AddResourceImportMovie(Scaleform::GFx::BindTaskData* self, Scaleform::GFx::MovieDefImpl* pdefImpl) {
    self->ResourceImports.PushBack(pdefImpl);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_AddResourceImportMovie

// @f4 0x1421f6800  Scaleform/gfx/GFx_MovieDef.cpp:101
namespace ns_Scaleform_GFx_DataAllocator_AllocIndividual {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_GFx_DataAllocator_AllocIndividual(int64_t self,unsigned __int64 bytes)
{
  uint64_t *value1;

  value1 = (uint64_t *)
           ((Callback3R)(*(uint64_t *)(**(int64_t **)(self + 0x18) + 0x50)))((uint64_t)(*(int64_t **)(self + 0x18)), (uint64_t)(bytes + 8), (uint64_t)(0));
  if (value1 == (uint64_t *)0x0) {
    return (uint64_t *)0x0;
  }
  *value1 = *(uint64_t *)(self + 0x10);
  *(uint64_t **)(self + 0x10) = value1;
  return value1 + 1;
}
}   // namespace ns_Scaleform_GFx_DataAllocator_AllocIndividual

// @f4 0x1421f6b10  Scaleform/gfx/GFx_MovieDef.cpp:494
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_BeginSWFLoading {
struct LoadTaskData;

struct LoadTaskData
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
    uint8_t pad51[0x97];
    int me8; // +0xe8
    void BeginSWFLoading();
};

void Scaleform_GFx_MovieHeaderData_operator_assign(void*);
void Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(void*, int, int);

void LoadTaskData::BeginSWFLoading()
{
    Scaleform_GFx_MovieHeaderData_operator_assign(&m50);
    Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(this, me8, 1);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_BeginSWFLoading

// @f4 0x1421f77c0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_ShapeMeshProvider {
// Scaleform::HashSetBase<...>::setRawCapacity
void Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider(void* aSet, void* aMem, unsigned __int64 newCapacity);

struct ExpandTable  // src: PDB 1.10.155
{
    unsigned __int64 EntryCount;  // 0x00
    unsigned __int64 SizeMask;    // 0x08
};

struct ExpandHashSet  // src: PDB 1.10.155
{
    ExpandTable* pTable;  // 0x00
};

// Scaleform::HashSetBase<...>::CheckExpand  // src: PDB 1.10.155
void Scaleform_HashSetBase_CheckExpand_ShapeMeshProvider(ExpandHashSet* aSet, void* pmemAddr)
{
    ExpandTable* pTable = aSet->pTable;
    if (pTable == nullptr)
    {
        Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider(aSet, pmemAddr, 8);
        return;
    }
    unsigned __int64 sizeMask = pTable->SizeMask;
    if (5 * pTable->EntryCount > 4 * sizeMask + 4)
        Scaleform_HashSetBase_setRawCapacity_ShapeMeshProvider(aSet, pmemAddr, 2 * sizeMask + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_ShapeMeshProvider

// @f4 0x1421f7810  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_HashOp {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_HashOp(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_HashOp(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_HashOp(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_HashOp(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_HashOp

// @f4 0x1421f7860  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_StringLH {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_StringLH(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_StringLH(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_StringLH(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_StringLH(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_StringLH

// @f4 0x1421f78b0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_String_bool {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_String_bool(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_String_bool(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_String_bool(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_String_bool(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_String_bool

// @f4 0x1421f7900  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_StringLH_HashNode_uint {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_uint(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_StringLH_HashNode_uint(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_uint(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_uint(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_StringLH_HashNode_uint

// @f4 0x1421f7950  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_StringLH_HashNode_ResourceHandle {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_ResourceHandle(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_StringLH_HashNode_ResourceHandle(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_ResourceHandle(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_StringLH_HashNode_ResourceHandle(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_StringLH_HashNode_ResourceHandle

// @f4 0x1421f79a0  Scaleform/kernel/sf_hash.h:414
namespace ns_Scaleform_HashSetBase_CheckExpand_String_NoCaseHashFunctor_HashsetCachedEntry {
struct Data
{
    uint64_t count;
    uint64_t capacity;
};

struct Container
{
    Data* data;
};

void Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry(Container* object, void* context, uint64_t size);

void Scaleform_HashSetBase_CheckExpand_String_NoCaseHashFunctor_HashsetCachedEntry(Container* object, void* pmemAddr)
{
    Data* data = object->data;
    if (data == NULL)
    {
        Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry(object, pmemAddr, 8);
        return;
    }
    uint64_t capacity = data->capacity;
    uint64_t count = data->count;
    if (count * 5 <= capacity * 4 + 4)
        return;
    Scaleform_HashSetBase_setRawCapacity_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry(object, pmemAddr, capacity * 2 + 2);
}
}   // namespace ns_Scaleform_HashSetBase_CheckExpand_String_NoCaseHashFunctor_HashsetCachedEntry

// @f4 0x1421f79f0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ShapeMeshProvider {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, class H> class HashsetCachedNodeEntry {};
template <class T> struct FixedSizeHash {};

class RefCountBase
{
public:
    virtual ~RefCountBase();
    virtual void AddRef();
    virtual void Release();
};

namespace Render {

class MeshProviderBase { public: virtual void Slot0(); char pad[8]; };

class ShapeMeshProvider : public MeshProviderBase, public RefCountBase
{
};

}

template <class T>
class Ptr
{
public:
    ~Ptr() throw()
    {
        if (pObject)
            pObject->Release();
    }
    T* pObject;
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    C First;
    U Second;
};

typedef HashNode<Render::ShapeMeshProvider*, Ptr<Render::ShapeMeshProvider>, FixedSizeHash<Render::ShapeMeshProvider*> > ProviderNode;

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    ProviderNode value;   // 0x08
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void Clear();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x1421f79f0
template <>
void HashSetBase<ProviderNode, ProviderNode::NodeHashF, ProviderNode::NodeAltHashF,
                 AllocatorLH<Render::ShapeMeshProvider*, 2>, HashsetCachedNodeEntry<ProviderNode, ProviderNode::NodeHashF> >::Clear()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~HashNode();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::get().Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_Clear_ShapeMeshProvider

// @f4 0x1421f7a80  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_ResourceHandle_HashOp {
struct LocalMemoryManager;

class MemoryManager {
public:
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

struct Slot {
    int64_t key;
    uint64_t unk08;
    uint32_t handle;
    uint32_t unk24;
    void* object;
};

struct Table {
    uint64_t unk00;
    uint64_t lastIndex;
    Slot slots[1];
};

extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(void* object);

void Scaleform_HashSetBase_Clear_ResourceId(Table** self)
{
    Table* table = *self;
    if (table) {
        uint64_t last = table->lastIndex;
        for (uint64_t index = 0; index <= last; ++index) {
            Slot* slot = &(*self)->slots[index];
            if (slot->key != -2) {
                if (slot->handle == 0 && slot->object) {
                    Scaleform_GFx_Resource_Release(slot->object);
                }
                slot->key = -2;
            }
        }
        ((MemoryManager*)Scaleform_Memory_pGlobalHeap)->Free(*self);
        *self = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_ResourceHandle_HashOp

// @f4 0x1421f7b10  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_StringLH {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    namespace GFx
    {
        class ResourceId
        {
        public:
            unsigned Id;
        };
    }

    template <class C>
    class FixedSizeHash
    {
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        C First;
        U Second;
    };

    typedef HashNode<GFx::ResourceId, StringLH, FixedSizeHash<GFx::ResourceId> > NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<GFx::ResourceId, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7b10
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<GFx::ResourceId, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_StringLH

// @f4 0x1421f7bb0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_String_bool {
// src: PC_PDB_2019 0x1421f7bb0

namespace Scaleform
{
    typedef uint64_t UPInt;
    typedef int64_t SPInt;

    class MemoryHeap
    {
    public:
        virtual void VirtualSlot00();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual void Free(void* apMemory);
    };
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class Memory
    {
    public:
        static void Free(void* apMemory)
        {
            if (apMemory)
                Scaleform_Memory_pGlobalHeap->Free(apMemory);
        }
    };

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            volatile long RefCount;

            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }
        };

        DataDesc* GetData() const
        {
            return reinterpret_cast<DataDesc*>(HeapTypeData & ~static_cast<UPInt>(3));
        }

        ~String()
        {
            GetData()->Release();
        }

        struct NoCaseHashFunctor
        {
        };

        UPInt HeapTypeData;
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        C First;
        U Second;

        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };
    };

    template <class T, int StatId>
    struct AllocatorGH
    {
        static void Free(void* apMemory)
        {
            Memory::Free(apMemory);
        }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        C Value;

        bool IsEmpty() const
        {
            return NextInChain == -2;
        }

        void Clear()
        {
            Value.~C();
            NextInChain = -2;
        }
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return reinterpret_cast<Entry*>(pTable + 1)[index];
        }

        void Clear();

        TableType* pTable;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = NULL;
        }
    }

    typedef HashNode<String, bool, String::NoCaseHashFunctor> NoCaseBoolNode;
    template class HashSetBase<NoCaseBoolNode, NoCaseBoolNode::NodeHashF, NoCaseBoolNode::NodeAltHashF, AllocatorGH<bool, 2>,
        HashsetCachedNodeEntry<NoCaseBoolNode, NoCaseBoolNode::NodeHashF> >;
}
}   // namespace ns_Scaleform_HashSetBase_Clear_String_bool

// @f4 0x1421f7c50  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_StringLH_HashNode_uint {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            void Release()
            {
                const long old = _InterlockedExchangeAdd(reinterpret_cast<long*>(&RefCount), -1);
                if (old - 1 == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        struct NoCaseHashFunctor
        {
        };

        ~String() { GetData()->Release(); }
        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringLH : public String
    {
    };

    template <class C, class HashF>
    struct StringLH_HashNode
    {
        struct NodeHashF
        {
        };
        struct NodeAltHashF
        {
        };

        StringLH First;
        C Second;
    };

    template <class T, int SID>
    struct AllocatorLH
    {
        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    template <class C, class HashF>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }
        void Free()
        {
            Value.~C();
            NextInChain = -2;
        }

        SPInt NextInChain;
        UPInt HashValue;
        C Value;
    };

    template <class C, class HashF, class AltHashF, class Allocator, class Entry>
    class HashSetBase
    {
    public:
        ~HashSetBase();
        void Clear();

        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        Entry& E(UPInt index)
        {
            return *(((Entry*)(pTable + 1)) + index);
        }

        TableType* pTable;
    };

    typedef StringLH_HashNode<unsigned int, String::NoCaseHashFunctor> NodeT;
    typedef HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, AllocatorLH<unsigned int, 2>, HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> > HashT;

    // src: PC_PDB_2019 0x1421f7c50
    template <>
    void HashT::Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF>* e = &E(i);
                if (!e->IsEmpty())
                    e->Free();
            }
            AllocatorLH<unsigned int, 2>::Free(pTable);
            pTable = 0;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_StringLH_HashNode_uint

// @f4 0x1421f7da0  Scaleform/kernel/sf_hash.h:236
namespace ns_Scaleform_HashSetBase_Clear_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
};

struct StrData
{
    uintptr_t size;
    long refCount;
    void Release()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            GlobalHeap::get().Free(this);
    }
};

struct Str
{
    StrData* GetData() const { return (StrData*)(pData & ~(uintptr_t)3); }
    void Destroy() { GetData()->Release(); }
    uintptr_t pData;
};

struct Entry
{
    bool IsEmpty() const { return nextInChain == (int64_t)-2; }
    void Clear() { value.Destroy(); nextInChain = (int64_t)-2; }
    int64_t nextInChain;
    uint64_t hashValue;
    Str value;
};

struct Table
{
    uint64_t entryCount;
    uint64_t sizeMask;
    Entry entries[1];
};

class Set
{
public:
    void Scaleform_HashSetBase_Clear_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry();
    static void FreeTable(void* p)
    {
        if (p)
            GlobalHeap::get().Free(p);
    }

    Table* pTable;
};

// src: PC_PDB_2019 0x1421f7da0
void Set::Scaleform_HashSetBase_Clear_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            Entry& e = pTable->entries[i];
            if (!e.IsEmpty())
                e.Clear();
        }
        FreeTable(pTable);
        pTable = 0;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Clear_String_NoCaseHashFunctor_AllocatorGH_HashsetCachedEntry

// @f4 0x1421f7e50  Scaleform/kernel/sf_hash.h:166
namespace ns_Scaleform_HashsetCachedEntry_Clear_String {
struct MemoryManagerVtbl;

struct LocalMemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(LocalMemoryManager* self, void* block);
};

struct DataDesc
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    DataDesc* block;
};

extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedEntry_Clear_String(SharedHandle* handle)
{
    DataDesc* block = (DataDesc*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Clear_String

// @f4 0x1421f7e90  Scaleform/kernel/sf_hash.h:1244
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashsetCachedNodeEntry_Clear_ShapeMeshProvider(uint64_t *self)
{
  int64_t value1;

  value1 = self[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *self = 0xfffffffffffffffe;
  return;
}

// @f4 0x1421f7ec0  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_StringLH {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct RefCountedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_StringLH(SharedHandle* handle)
{
    RefCountedBlock* block = (RefCountedBlock*)(handle->unk18 & 0xFFFFFFFFFFFFFFFCull);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
    else
    {
        handle->unk00 = 0xFFFFFFFFFFFFFFFEull;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_StringLH

// @f4 0x1421f7f00  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_String_bool {
struct LocalMemoryManager;

struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct DataDesc
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    DataDesc* block;
};

extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_String_bool(SharedHandle* handle)
{
    DataDesc* block = (DataDesc*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        (*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<MemoryManager**>(&Scaleform_Memory_pGlobalHeap)), block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_String_bool

// @f4 0x1421f7f40  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_uint {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct DataDesc
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    DataDesc* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Clear_uint(SharedHandle* handle)
{
    DataDesc* block = (DataDesc*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_uint

// @f4 0x1421f7f80  Scaleform/kernel/sf_hash.h:1244
namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_ResourceHandle {
struct LocalMemoryManager;

struct RefBlock {
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t taggedRef;
    uint32_t unk18;
    uint32_t unk1c;
    void* unk20;
};

extern LocalMemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_GFx_Resource_Release(void* p);

void Scaleform_HashsetCachedNodeEntry_Clear_ResourceHandle(Holder* holder)
{
    if (holder->unk18 == 0 && holder->unk20 != 0)
        Scaleform_GFx_Resource_Release(holder->unk20);

    RefBlock* block = (RefBlock*)(holder->taggedRef & ~(uint64_t)3);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *(void***)mgr;
        ((void (*)(void*))vtable[12])(mgr);
    }

    holder->unk00 = 0xfffffffffffffffe;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Clear_ResourceHandle

// @f4 0x1421f7fd0  Scaleform/kernel/sf_hash.h:1209
namespace ns_Scaleform_HashsetNodeEntry_Clear_ResourceId {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

void Scaleform_GFx_Resource_Release(void* ptr);

void Scaleform_HashsetNodeEntry_Clear_ResourceId(RefCounted* object)
{
    if (object->unk10 == 0)
    {
        void* ptr = object->unk18;
        if (ptr != 0)
            Scaleform_GFx_Resource_Release(ptr);
        object->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        object->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Clear_ResourceId

// @f4 0x1421f8060  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Construct {
struct SceneInfo
{
    uint64_t Name_pData;
    void* Name_pHeap;
    uint32_t Offset;
    uint32_t NumFrames;
    void* Labels_Data_Data;
    void* Labels_Data_Size;
    uint64_t Labels_Data_Policy;
    void* Labels_Data_pHeap;
};

struct Dest
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};
void Scaleform_StringDH_CopyConstructHelper(void*,void*,void*);
void Scaleform_ArrayDataDH_Append_MovieDataDef(void* dest, void* src, void* count);

void Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Construct(Dest* p, SceneInfo* source)
{
    if (p == 0)
        return;

    Scaleform_StringDH_CopyConstructHelper(p, source, source->Name_pHeap);
    p->unk10 = source->Offset;
    p->unk14 = source->NumFrames;
    void** slot = &p->unk18;
    slot[0] = 0;
    slot[1] = 0;
    slot[2] = 0;
    slot[3] = source->Labels_Data_pHeap;
    Scaleform_ArrayDataDH_Append_MovieDataDef(slot, source->Labels_Data_Data, source->Labels_Data_Size);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Construct

// @f4 0x1421f80c0  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_MovieDefImpl {
void Scaleform_GFx_Resource_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct_MovieDefImpl(ReferenceHolder* p, ReferenceHolder* source)
{
    if (p == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_GFx_Resource_AddRef(value);
    p->unknown000 = source->unknown000;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_MovieDefImpl

// @f4 0x1421f8130  Scaleform/kernel/sf_allocator.h:352
namespace ns_Scaleform_ConstructorMov_ConstructArray_MovieDataDef {
void Scaleform_StringDH_CopyConstructHelper(void* dest, void* src, void* extra);

struct FrameLabelInfo
{
    uint64_t Name_pData;
    uint64_t Name_pHeap;
    uint32_t Number;
    uint32_t unk14;
};

void Scaleform_ConstructorMov_ConstructArray_MovieDataDef(FrameLabelInfo* p, uint64_t count, FrameLabelInfo* psource)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (p != 0)
        {
            Scaleform_StringDH_CopyConstructHelper(p, psource, *(void**)((uint8_t*)psource + 8));
            p->Number = psource->Number;
        }
        ++p;
        ++psource;
    }
}
}   // namespace ns_Scaleform_ConstructorMov_ConstructArray_MovieDataDef

// @f4 0x1421f8450  Scaleform/gfx/GFx_MovieDef.cpp:1149
namespace ns_Scaleform_GFx_MovieDataDef_CreateMovieFileKey {
struct MemoryManager;

struct Result;
struct Arg1;
struct Arg2;
struct Arg3;
struct Arg4;
struct Allocator;

extern MemoryManager* Scaleform_Memory_pGlobalHeap;
extern const char GFxMovieDataDefFileKeyInterface_Instance[];

void* Scaleform_GFx_GFxMovieDataDefFileKeyData_ctor(void* memory, Arg1* a1, Arg2* a2, Arg3* a3, Arg4* a4);
void Scaleform_GFx_ResourceKey_ctor_KeyInterface(Result* result, const char* name, void* value);
void Scaleform_RefCountImpl_Release(void* value);

Result* Scaleform_GFx_MovieDataDef_CreateMovieFileKey(Result* result, Arg1* pfilename, Arg2* modifyTime, Arg3* pfileOpener, Arg4* pimageCreator)
{
    Allocator* allocator = (*reinterpret_cast<Allocator**>(&Scaleform_Memory_pGlobalHeap));
    void* memory = (*(void* (__fastcall**)(Allocator*, int, int))(*reinterpret_cast<void***>(allocator) + 10))(allocator, 0x30, 0);
    void* value;
    if (memory)
        value = Scaleform_GFx_GFxMovieDataDefFileKeyData_ctor(memory, pfilename, modifyTime, pfileOpener, pimageCreator);
    else
        value = 0;

    Scaleform_GFx_ResourceKey_ctor_KeyInterface(result, GFxMovieDataDefFileKeyInterface_Instance, value);

    if (value)
        Scaleform_RefCountImpl_Release(value);

    return result;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_CreateMovieFileKey

// @f4 0x1421f84f0  Scaleform/gfx/GFx_MovieDef.cpp:2326
namespace ns_Scaleform_GFx_MovieDefImpl_CreateMovieKey {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10(int, int);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char GFxMovieDefImplKeyInterface_Instance[];
void Scaleform_RefCountImpl_Release(void*);
void Scaleform_GFx_ResourceKey_ctor_KeyInterface(void*, void*, void*);
void* Scaleform_GFx_GFxMovieDefImplKey_ctor(void*, void*, void*);

void* Scaleform_GFx_MovieDefImpl_CreateMovieKey(void* apArg1, void* pdataDef, void* pbindStates)
{
    void* result = Scaleform_Memory_pGlobalHeap->vf10(0 + 0x20, 0);
    void* value4;
    if (result != 0)
    {
        void* result2 = Scaleform_GFx_GFxMovieDefImplKey_ctor(result, pdataDef, pbindStates);
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_ResourceKey_ctor_KeyInterface(apArg1, GFxMovieDefImplKeyInterface_Instance, value4);
    if (value4 != 0)
    {
        Scaleform_RefCountImpl_Release(value4);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_CreateMovieKey

// @f4 0x1421f8570  Scaleform/gfx/GFx_ResourceHandle.h:452
namespace ns_Scaleform_GFx_ResourceData_CreateResource {
namespace Scaleform {

class MemoryHeap;

namespace GFx {

struct ResourceBindData;
class LoadStates;

class ResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface();
        virtual void AddRef(void* hdata) = 0;
        virtual void Release(void* hdata) = 0;
        virtual bool CreateResource(void* hdata, ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const = 0;
    };

    bool CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const;

    DataInterface* pInterface;
    void* hData;
};

// src: PC_PDB_2019 0x1421f8570
bool ResourceData::CreateResource(ResourceBindData* pbindData, LoadStates* plp, MemoryHeap* pheap) const {
    return pInterface ? pInterface->CreateResource(hData, pbindData, plp, pheap) : 0;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_ResourceData_CreateResource

// @f4 0x1421f85b0  Scaleform/gfx/GFx_CharacterDef.h:127
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_CharacterDef_DefPointTestLocal()
{
    return false;
}

// @f4 0x1421f85c0  Scaleform/kernel/sf_allocator.h:359
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_GFx_FontResource_Destruct() {
}

// @f4 0x1421f85d0  Scaleform/kernel/sf_allocator.h:359
// Empty stub: returns immediately without touching any state.
void Scaleform_ConstructorMov_Scaleform_GFx_TimelineDef_Frame_Destruct() {
}

// @f4 0x1421f85e0  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Destruct {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_ArrayDataBase_dtor_FrameLabelInfo(void* arr);
struct StrData { __int64 Size; long RefCount; };
struct SceneInfo { unsigned __int64 Name; unsigned __int64 Pad8; unsigned int Offset; unsigned int NumFrames; char Labels[16]; };
void Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Destruct(SceneInfo* p)
{
  Scaleform_ArrayDataBase_dtor_FrameLabelInfo(p->Labels);
  StrData* d = (StrData*)(p->Name & ~3ULL);
  if (_InterlockedDecrement(&d->RefCount) == 0)
    Scaleform_Memory_pGlobalHeap->Free(d);
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_MovieDataDef_SceneInfo_Destruct

// @f4 0x1421f8730  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_MovieDefImpl {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x1421f8730
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class Resource
        {
        public:
            virtual ~Resource();
            void Release();
        };
    }

    namespace GFx {
    class MovieDefImpl : public GFx::Resource
    {
    };
    }

    template void ConstructorMov<Ptr<GFx::MovieDefImpl> >::DestructArray(Ptr<GFx::MovieDefImpl>* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_MovieDefImpl

// @f4 0x1421f8780  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_String_DestructArray {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class String {
public:
    struct DataDesc {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void Release() {
            if (_InterlockedDecrement(&RefCount) == 0) {
                Scaleform_Memory_pGlobalHeap->Free(this);
            }
        }
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<unsigned __int64>(3));
    }

    ~String() {
        GetData()->Release();
    }
};

template <class T>
class ConstructorMov {
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

// src: PC_PDB_2019 0x1421f8780
template <>
void ConstructorMov<String>::DestructArray(String* p, unsigned __int64 count) {
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p) {
        p->~String();
    }
}

} // namespace Scaleform
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_String_DestructArray

// @f4 0x1421f87d0  Scaleform/gfx/GFx_MovieDef.cpp:2397
namespace ns_Scaleform_GFx_MovieDefImpl_DoesDirectlyImport {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::DoesDirectlyImport
// src: PC_PDB_2019 0x1421f87d0
namespace Scaleform {

typedef unsigned __int64 UPInt;

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr
{
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH
{
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    bool DoesDirectlyImport(const MovieDefImpl* import);

    class BindTaskData
    {
    public:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
private:
    char                    pad0[56];
    Ptr<BindTaskData>       pBindData;
};

bool MovieDefImpl::DoesDirectlyImport(const MovieDefImpl* import)
{
    Lock::Locker loc(&pBindData->ImportSourceLock);

    for (UPInt i = 0; i < pBindData->ImportSourceMovies.GetSize(); i++)
    {
        MovieDefImpl* pdef = pBindData->ImportSourceMovies[i];
        if (pdef == import)
            return true;
    }
    return false;
}

}

}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_DoesDirectlyImport

// @f4 0x1421f8a50  Scaleform/gfx/GFx_MovieDef.cpp:2839
namespace ns_Scaleform_GFx_GFxInitImportActions_Execute {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2 {
    char pad00[0x40];
    Leaf* pLeaf; // +0x40
};

struct Mid1 {
    char pad00[0x18];
    Mid2* pMid2; // +0x18
};

struct Target {
    char pad00[0x38];
    Mid1* pMid1; // +0x38
};

struct Mgr {
    char pad00[0x80];
    Target** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root {
    char pad00[0x38];
    Mgr* pMgr; // +0x38
};

struct Movie {
    virtual void v00(); virtual void ProcessEvent(); virtual void GetMatrix(); virtual void SetMatrix();
    virtual void GetMatrix3D(); virtual void SetMatrix3D(); virtual void GetProjectionMatrix3D(); virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D(); virtual void GetViewMatrix3D(); virtual void SetViewMatrix3D(); virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective(); virtual void UpdateTransform3D(); virtual void Has3D(); virtual void GetBlendMode();
    virtual void SetBlendMode(); virtual void GetRatio(); virtual void SetRatio(); virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists(); virtual void SetX(); virtual void GetX(); virtual void SetY();
    virtual void GetY(); virtual void SetZ(); virtual void GetZ(); virtual void SetXScale();
    virtual void GetXScale(); virtual void SetYScale(); virtual void GetYScale(); virtual void SetZScale();
    virtual void GetZScale(); virtual void SetRotation(); virtual void GetRotation(); virtual void SetXRotation();
    virtual void GetXRotation(); virtual void SetYRotation(); virtual void GetYRotation(); virtual void SetFOV();
    virtual void GetFOV(); virtual void SetFocalLength(); virtual void GetFocalLength(); virtual void SetProjectionCenter();
    virtual void GetProjectionCenter(); virtual void SetWidth(); virtual void GetWidth(); virtual void SetHeight();
    virtual void GetHeight(); virtual void GetMouseX(); virtual void GetMouseY(); virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag(); virtual void SetAcceptAnimMoves(); virtual void GetCacheAsBitmap(); virtual void SetCacheAsBitmap();
    virtual void SetFilters(); virtual void GetFilters(); virtual void SetVisible(); virtual void GetVisible();
    virtual void ForceShutdown(); virtual void GetBounds(); virtual void GetRectBounds(); virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity(); virtual void GetCharacterDef();
    virtual Root* GetRoot(); // +0x210
    virtual void GetFontManager(); virtual void GetTopParent(); virtual void GetRenderContainer(); virtual void Restart();
    virtual void AdvanceFrame(); virtual void OnEvent(); virtual void OnEventLoad(); virtual void OnUnloading();
    virtual void OnEventUnload(); virtual void GetLog(); virtual void IsVerboseAction(); virtual void IsUsedAsMask();
    virtual void SetStateChangeFlags(); virtual void GetStateChangeFlags(); virtual void GetType(); virtual void CreateNewInstanceName();
    virtual void GetDrawingContext(); virtual void DoDisplayCallback(); virtual void v2a8(); virtual void v2b0();
    virtual void IsTabable(); virtual void IsFocusRectEnabled(); virtual void IsFocusEnabled(); virtual void OnFocus();
    virtual void OnGettingKeyboardFocus(); virtual void OnLosingKeyboardFocus(); virtual void GetFocusRect(); virtual void CloneInternalData();
    virtual void SetPause(); virtual void OnKeyEvent(); virtual void OnCharEvent(); virtual void OnMouseWheelEvent();
    virtual void PropagateMouseEvent(); virtual void OnMouseEvent(); virtual void PropagateKeyEvent(); virtual void SetDisplayCallback();
    virtual void CheckAdvanceStatus(); virtual void PropagateNoAdvanceGlobalFlag(); virtual void PropagateNoAdvanceLocalFlag(); virtual void PropagateFocusGroupMask();
    virtual void GetCurrentFrame(); virtual void GetLabeledFrame(); virtual void GetFrameLabel(); virtual void GotoFrame();
    virtual void GetLoadingFrame(); virtual void ExecuteFrame0Events(); virtual void HasLooped(); virtual void SetPlayState();
    virtual void GetPlayState(); virtual void GetCursorType(); virtual void RemoveDisplayObject(); virtual void AddDisplayObject();
    virtual void OnTarget(Target* t); // +0x3b8
};

struct GFxInitImportActions {
    void* pad00;
    unsigned int ImportIndex; // +0x08

    void Execute(Movie* movie);
};

void GFxInitImportActions::Execute(Movie* m) {
    Root* root = m->GetRoot();
    Target* t = root->pMgr->GetAt(ImportIndex);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        m->OnTarget(t);
    }
}
}   // namespace ns_Scaleform_GFx_GFxInitImportActions_Execute

// @f4 0x1421f8b00  Scaleform/gfx/GFx_MovieDef.h:1651
extern uint64_t Scaleform_GFx_MovieBindProcess_BindNextFrame(uint64_t);

void Scaleform_GFx_MovieBindProcess_Execute(uint64_t self)
{
  int bindNextFrame;

  do {
    bindNextFrame = (int)Scaleform_GFx_MovieBindProcess_BindNextFrame((uint64_t)(self));
  } while (bindNextFrame == 1);
  return;
}

// @f4 0x1421f8b30  Scaleform/gfx/GFx_MovieDef.cpp:2849
namespace ns_Scaleform_GFx_GFxInitImportActions_ExecuteInContext {
extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
}

struct LockLocker {
    void* pCS;
    LockLocker(void* cs) : pCS(cs) { EnterCriticalSection(pCS); }
    ~LockLocker() { LeaveCriticalSection(pCS); }
};

struct Leaf {
    char pad00[0x1E8];
    int Count1E8; // +0x1E8
};

struct Mid2 {
    char pad00[0x40];
    Leaf* pLeaf; // +0x40
};

struct Mid1 {
    char pad00[0x18];
    Mid2* pMid2; // +0x18
};

struct Target {
    char pad00[0x38];
    Mid1* pMid1; // +0x38
};

struct Mgr {
    char pad00[0x80];
    Target** Data; // +0x80
    unsigned __int64 Size;   // +0x88
    unsigned __int64 pad90;
    char CritSec[0x28];      // +0x98

    Target* GetAt(unsigned int idx) {
        LockLocker lock(CritSec);
        if (idx >= Size) {
            return 0;
        }
        return Data[idx];
    }
};

struct Root {
    char pad00[0x38];
    Mgr* pMgr; // +0x38
};

struct Movie {
    virtual void v00(); virtual void ProcessEvent(); virtual void GetMatrix(); virtual void SetMatrix();
    virtual void GetMatrix3D(); virtual void SetMatrix3D(); virtual void GetProjectionMatrix3D(); virtual void SetProjectionMatrix3D();
    virtual void ClearProjectionMatrix3D(); virtual void GetViewMatrix3D(); virtual void SetViewMatrix3D(); virtual void ClearViewMatrix3D();
    virtual void UpdateViewAndPerspective(); virtual void UpdateTransform3D(); virtual void Has3D(); virtual void GetBlendMode();
    virtual void SetBlendMode(); virtual void GetRatio(); virtual void SetRatio(); virtual void SetScale9Grid();
    virtual void PropagateScale9GridExists(); virtual void SetX(); virtual void GetX(); virtual void SetY();
    virtual void GetY(); virtual void SetZ(); virtual void GetZ(); virtual void SetXScale();
    virtual void GetXScale(); virtual void SetYScale(); virtual void GetYScale(); virtual void SetZScale();
    virtual void GetZScale(); virtual void SetRotation(); virtual void GetRotation(); virtual void SetXRotation();
    virtual void GetXRotation(); virtual void SetYRotation(); virtual void GetYRotation(); virtual void SetFOV();
    virtual void GetFOV(); virtual void SetFocalLength(); virtual void GetFocalLength(); virtual void SetProjectionCenter();
    virtual void GetProjectionCenter(); virtual void SetWidth(); virtual void GetWidth(); virtual void SetHeight();
    virtual void GetHeight(); virtual void GetMouseX(); virtual void GetMouseY(); virtual void GetAcceptAnimMoves();
    virtual void GetContinueAnimationFlag(); virtual void SetAcceptAnimMoves(); virtual void GetCacheAsBitmap(); virtual void SetCacheAsBitmap();
    virtual void SetFilters(); virtual void GetFilters(); virtual void SetVisible(); virtual void GetVisible();
    virtual void ForceShutdown(); virtual void GetBounds(); virtual void GetRectBounds(); virtual void PointTestLocal();
    virtual void GetTopMostMouseEntity(); virtual void GetCharacterDef();
    virtual Target* GetRoot(); // +0x210
    virtual void GetFontManager(); virtual void GetTopParent(); virtual void GetRenderContainer(); virtual void Restart();
    virtual void AdvanceFrame(); virtual void OnEvent(); virtual void OnEventLoad(); virtual void OnUnloading();
    virtual void OnEventUnload(); virtual void GetLog(); virtual void IsVerboseAction(); virtual void IsUsedAsMask();
    virtual void SetStateChangeFlags(); virtual void GetStateChangeFlags(); virtual void GetType(); virtual void CreateNewInstanceName();
    virtual void GetDrawingContext(); virtual void DoDisplayCallback(); virtual void v2a8(); virtual void v2b0();
    virtual void IsTabable(); virtual void IsFocusRectEnabled(); virtual void IsFocusEnabled(); virtual void OnFocus();
    virtual void OnGettingKeyboardFocus(); virtual void OnLosingKeyboardFocus(); virtual void GetFocusRect(); virtual void CloneInternalData();
    virtual void SetPause(); virtual void OnKeyEvent(); virtual void OnCharEvent(); virtual void OnMouseWheelEvent();
    virtual void PropagateMouseEvent(); virtual void OnMouseEvent(); virtual void PropagateKeyEvent(); virtual void SetDisplayCallback();
    virtual void CheckAdvanceStatus(); virtual void PropagateNoAdvanceGlobalFlag(); virtual void PropagateNoAdvanceLocalFlag(); virtual void PropagateFocusGroupMask();
    virtual void GetCurrentFrame(); virtual void GetLabeledFrame(); virtual void GetFrameLabel(); virtual void GotoFrame();
    virtual void GetLoadingFrame(); virtual void ExecuteFrame0Events(); virtual void HasLooped(); virtual void SetPlayState();
    virtual void GetPlayState(); virtual void GetCursorType(); virtual void RemoveDisplayObject(); virtual void AddDisplayObject();
    virtual void OnTarget(Target* t); // +0x3b8
};

struct Action {
    void* pad00;
    unsigned int Idx; // +0x08

    void Execute(Movie* movie, Root* root, bool skipRoot);
};

void Action::Execute(Movie* m, Root* pbindDef, bool recursiveCheck) {
    Target* t = pbindDef->pMgr->GetAt(Idx);
    if (t && t->pMid1->pMid2->pLeaf->Count1E8 > 0) {
        if (!recursiveCheck || t != m->GetRoot()) {
            m->OnTarget(t);
        }
    }
}
}   // namespace ns_Scaleform_GFx_GFxInitImportActions_ExecuteInContext

// @f4 0x1421f8bf0  Scaleform/gfx/GFx_MovieDef.cpp:907
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource {
namespace Scaleform {
class String;
}
void Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource(uint8_t *self,uint8_t *a1,uint64_t a3,uint8_t *a4);
namespace Scaleform {
class String {
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const *, unsigned __int64, unsigned __int64);
};
}

void Scaleform_HashSetBase_Set_ResourceId_StringLH(uint8_t *, uint8_t *, uint8_t *);
int64_t Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey(uint8_t *, uint8_t *, uint64_t);
void Scaleform_StringHashLH_SetCaseInsensitive_GFx(uint8_t *, uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

void Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource(uint8_t *self,uint8_t *symbol,uint64_t rid,uint8_t *hres)
{
    uint64_t _Var1;
    int64_t noCaseKey;
    struct { uint8_t *v; } w_v3;
    uint8_t *this_00;
    uint8_t *home_8;
    struct { uint64_t f0; int64_t f1; } m_s28;

    w_v3.v = (uint8_t *)0x0;
    if (*(int *)(self + 0xe4) < 2) {
        w_v3.v = self;
        EnterCriticalSection((uint8_t *)(self + 0x148));
    }
    this_00 = (uint8_t *)(self + 0x180);
    Scaleform_StringHashLH_SetCaseInsensitive_GFx(this_00,symbol,hres);
    home_8 = symbol;
    if (*(int64_t *)this_00 != 0) {
        _Var1 = Scaleform::String::BernsteinHashFunctionCIS((void const *)((uint8_t *)((int64_t)(*(uint64_t *)symbol & 0xfffffffffffffffc) + 0xc)), *(uint64_t *)(*(uint64_t *)symbol & 0xfffffffffffffffc) & 0x7fffffffffffffff, 0x1505);
        noCaseKey = Scaleform_HashSetBase_findIndexCore_ResourceHandle_NoCaseKey (this_00,(uint8_t *)&home_8, *(uint64_t *)(*(int64_t *)this_00 + 8) & _Var1);
        if (noCaseKey >= 0) goto LAB;
    }
    this_00 = (uint8_t *)0x0;
    noCaseKey = 0;
LAB:
    m_s28.f1 = *(int64_t *)this_00 + (noCaseKey * 5 + 4) * 8;
    m_s28.f0 = rid;
    Scaleform_HashSetBase_Set_ResourceId_StringLH ((uint8_t *)(self + 0x188), (uint8_t *)(self + 0x188),(uint8_t *)&m_s28.f0);
    if (w_v3.v != (uint8_t *)0x0) {
        LeaveCriticalSection((uint8_t *)(w_v3.v + 0x148));
    }
    return;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_ExportResource

// @f4 0x1421f8cf0  Scaleform/kernel/sf_hash.h:1387
namespace ns_Scaleform_Hash_Find_ResourceId {
// Scaleform::Hash<GFx::ResourceId, GFx::ResourceHandle, GFx::ResourceId::HashOp, ...>::Find(const ResourceId& key) const
// src: PC_PDB_2019 0x1421f8cf0
struct ResourceId
{
    unsigned int Id;
};

// GFx::ResourceId::HashOp
struct LocalHashOp
{
    unsigned __int64 operator()(const ResourceId& id) const
    {
        unsigned __int64 v = id.Id;
        return (v >> 8) ^ v;
    }
};

struct Table
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct LocalHash;

struct ConstIterator
{
    const LocalHash* pHash;
    __int64 Index;
    ConstIterator(const LocalHash* h, __int64 i) : pHash(h), Index(i) {}
};

struct LocalHash
{
    Table* pTable;
    __int64 Scaleform_HashSetBase_findIndexCore_ResourceId(const ResourceId& key, unsigned __int64 hashValue) const; // HashSetBase::findIndexCore

    __int64 findIndex(const ResourceId& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = LocalHashOp()(key) & pTable->SizeMask;
        return Scaleform_HashSetBase_findIndexCore_ResourceId(key, hashValue);
    }
    ConstIterator Scaleform_Hash_Find_ResourceId(const ResourceId& key) const;
};

ConstIterator LocalHash::Scaleform_Hash_Find_ResourceId(const ResourceId& key) const
{
    __int64 index;
    const LocalHash* owner = this;
    if (!pTable || (index = Scaleform_HashSetBase_findIndexCore_ResourceId(key, LocalHashOp()(key) & pTable->SizeMask)) < 0) {
        owner = 0;
        index = 0;
    }
    return ConstIterator(owner, index);
}
}   // namespace ns_Scaleform_Hash_Find_ResourceId

// @f4 0x1421f8d50  Scaleform/kernel/sf_stringhash.h:69
namespace ns_Scaleform_StringHash_FindCaseInsensitive {
__int64 Scaleform_String_BernsteinHashFunctionCIS(__int64, __int64, int);
__int64 Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey(__int64, __int64, __int64);

__int64 Scaleform_StringHash_FindCaseInsensitive(__int64 obj, __int64 obj2, __int64 key)
{
    __int64 ptr;
    __int64 bernsteinHashFunctionCIS;
    __int64 noCaseKey;
    __int64 value = key;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)key & -4) + 12;
        bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS(ptr, *(__int64*)(ptr - 0xc) & 9223372036854775807, 5381);
        noCaseKey = Scaleform_HashSetBase_findIndexCore_bool_NoCaseKey(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & bernsteinHashFunctionCIS);
        if (noCaseKey >= 0) {
            *(__int64*)(obj2 + 8) = noCaseKey;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)(obj2 + 8) = 0;
    return obj2;
}
}   // namespace ns_Scaleform_StringHash_FindCaseInsensitive

// @f4 0x1421f8de0  Scaleform/kernel/sf_stringhash.h:330
namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_uint {
__int64 Scaleform_String_BernsteinHashFunctionCIS(__int64, __int64, int);
__int64 Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey(__int64, __int64, __int64);

__int64 Scaleform_StringHashLH_FindCaseInsensitive(__int64 obj, __int64 obj2, __int64 key)
{
    __int64 ptr;
    __int64 bernsteinHashFunctionCIS;
    __int64 noCaseKey;
    __int64 value = key;
    if (*(__int64*)obj != 0) {
        ptr = (*(__int64*)key & -4) + 12;
        bernsteinHashFunctionCIS = Scaleform_String_BernsteinHashFunctionCIS(ptr, *(__int64*)(ptr - 0xc) & 9223372036854775807, 5381);
        noCaseKey = Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey(obj, (__int64)&value, *(__int64*)((char*)*(__int64*)obj + 8) & bernsteinHashFunctionCIS);
        if (noCaseKey >= 0) {
            *(__int64*)(obj2 + 8) = noCaseKey;
            *(__int64*)obj2 = obj;
            return obj2;
        }
    }
    *(__int64*)obj2 = 0;
    *(__int64*)(obj2 + 8) = 0;
    return obj2;
}
}   // namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_uint

// @f4 0x1421f8e70  Scaleform/kernel/sf_stringhash.h:330
namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_GFx {
// src: PC_PDB_2019 0x1421f8e70
// Scaleform StringHashLH<GFx::ResourceHandle>::FindCaseInsensitive: hashes the key case-insensitively and looks it
// up in the hash set; returns an iterator at the entry, or the end iterator when it is missing.

namespace Scaleform
{
class String
{
public:
    struct DataDesc
    {
        size_t GetSize() const { return Size & 0x7fffffffffffffffULL; }

        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(size_t)3); }
    size_t GetSize() const { return GetData()->GetSize(); }
    const char* ToCStr() const { return GetData()->Data; }

    static size_t BernsteinHashFunctionCIS(const void* pdataIn, size_t size, size_t seed = 5381);

    struct NoCaseKey
    {
        NoCaseKey(const String& key) : pStr(&key) {}

        const String* pStr;
    };

    struct NoCaseHashFunctor
    {
    };

    size_t HeapTypeBits;
};

namespace GFx
{
class ResourceHandle
{
public:
    void* pResource;
};
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        size_t operator()(const K& data) const
        {
            return String::BernsteinHashFunctionCIS(data.pStr->ToCStr(), data.pStr->GetSize());
        }
    };

    String First;
    C Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;

    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;
    };

    struct Iterator
    {
        Iterator(const SelfType* h, intptr_t i) : pHash(h), Index(i) {}

        const SelfType* pHash;
        intptr_t Index;
    };

    template <class K>
    Iterator FindAlt(const K& key)
    {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }

    template <class K>
    intptr_t findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        size_t hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

private:
    template <class K>
    intptr_t findIndexCore(const K& key, size_t hashValue) const;

    TableType* pTable;
};

template <class U, int SID, class HashF, class HashNode, class Entry>
class StringHashLH
{
public:
    typedef HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, AllocatorLH<U, SID>,
                        Entry>
        Container;

    typename Container::Iterator FindCaseInsensitive(const String& key);

    Container mHash;
};

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> ResourceHashNode;
typedef HashsetCachedNodeEntry<ResourceHashNode, ResourceHashNode::NodeHashF> ResourceHashEntry;
typedef StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, ResourceHashNode,
                     ResourceHashEntry>
    ResourceStringHash;

template <>
ResourceStringHash::Container::Iterator ResourceStringHash::FindCaseInsensitive(const String& key)
{
    String::NoCaseKey ikey(key);
    return mHash.FindAlt(ikey);
}
}
}   // namespace ns_Scaleform_StringHashLH_FindCaseInsensitive_GFx

// @f4 0x1421f9170  Scaleform/kernel/sf_hash.h:172
namespace ns_Scaleform_HashsetCachedEntry_Free_String {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct DataDesc
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    DataDesc* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedEntry_Free_String(SharedHandle* handle)
{
    DataDesc* block = (DataDesc*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedEntry_Free_String

// @f4 0x1421f91b0  Scaleform/kernel/sf_hash.h:1250
typedef void (*Callback1V)(uint64_t);

void Scaleform_HashsetCachedNodeEntry_Free_ShapeMeshProvider(uint64_t *self)
{
  int64_t value1;

  value1 = self[3];
  if (value1 != 0) {
    ((Callback1V)(*(uint64_t *)(*(int64_t *)(value1 + 0x10) + 0x10)))((uint64_t)(value1 + 0x10));
  }
  *self = 0xfffffffffffffffe;
  return;
}

// @f4 0x1421f91e0  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_StringLH {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    __int64 m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object2*);
};


extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 names a HashsetCachedNodeEntry<HashNode<String, bool, ...>>::Free here, but that layout keeps the
// string at +0x10 while this body frees one at +0x18 (a shared folded body), so the placeholder stays
void Scaleform_HashsetCachedNodeEntry_Free_StringLH(Object* apArg1)
{
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(sub);
    }
    apArg1->m0 = -2;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_StringLH

// @f4 0x1421f9220  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_String_bool {

struct MemoryManagerVtbl;

struct LocalMemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(LocalMemoryManager* self, void* block);
};

struct DataDesc
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    DataDesc* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Free_String_bool(SharedHandle* handle)
{
    DataDesc* block = (DataDesc*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        (*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap))->vtbl->unk60((*reinterpret_cast<LocalMemoryManager**>(&Scaleform_Memory_pGlobalHeap)), block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_String_bool

// @f4 0x1421f9260  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_uint {
struct MemoryManagerVtbl;

struct MemoryManager
{
    MemoryManagerVtbl* vtbl;
};

struct MemoryManagerVtbl
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void (*unk60)(MemoryManager* self, void* block);
};

struct DataDesc
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedHandle
{
    uint64_t unk00;
    uint64_t unk08;
    DataDesc* block;
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashsetCachedNodeEntry_Free_uint(SharedHandle* handle)
{
    DataDesc* block = (DataDesc*)((uintptr_t)handle->block & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&block->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->vtbl->unk60(Scaleform_Memory_pGlobalHeap, block);
        handle->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        handle->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_uint

// @f4 0x1421f92a0  Scaleform/kernel/sf_hash.h:1250
namespace ns_Scaleform_HashsetCachedNodeEntry_Free_ResourceHandle {
// void Scaleform::HashsetCachedNodeEntry<StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor>, ...::NodeHashF>::Free()
// src: PC_PDB_2019 0x1421f92a0

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void Free(void* p) throw();
};


class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this); // Memory::pGlobalHeap
        }
    };
    union { DataDesc* pData; unsigned __int64 HeapTypeBits; };
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    ~String() { GetData()->Release(); }
};

namespace GFx {

class Resource
{
public:
    void Release() throw();
};

class ResourceHandle
{
public:
    enum HandleType { RH_Pointer, RH_Index };
    HandleType HType;
    Resource* pResource;
    ~ResourceHandle()
    {
        if (HType == RH_Pointer && pResource)
            pResource->Release();
    }
};

}

struct LocalStringLH_HashNode
{
    String First;
    GFx::ResourceHandle Second;
};

struct Entry
{
    __int64 NextInChain;
    unsigned __int64 HashValue;
    LocalStringLH_HashNode Value;
    void Scaleform_HashsetCachedNodeEntry_Free_ResourceHandle();
};

void Entry::Scaleform_HashsetCachedNodeEntry_Free_ResourceHandle()
{
    Value.~LocalStringLH_HashNode();
    NextInChain = -2;
}

}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_Free_ResourceHandle

// @f4 0x1421f92f0  Scaleform/kernel/sf_hash.h:1215
namespace ns_Scaleform_HashsetNodeEntry_Free_ResourceId {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
};

void Scaleform_GFx_Resource_Release(void* ptr);

void Scaleform_HashsetNodeEntry_Free_ResourceId(RefCounted* object)
{
    if (object->unk10 == 0)
    {
        void* ptr = object->unk18;
        if (ptr != 0)
            Scaleform_GFx_Resource_Release(ptr);
        object->unk00 = 0xfffffffffffffffe;
    }
    else
    {
        object->unk00 = 0xfffffffffffffffe;
    }
}
}   // namespace ns_Scaleform_HashsetNodeEntry_Free_ResourceId

// @f4 0x1421f9340  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_ShapeMeshProvider {
struct BSTArrayData
{
    void* data;
    uint32_t capacity;
};

struct Container
{
    BSTArrayData array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider(Container* container);

void* Scaleform_Hash_Get_ShapeMeshProvider(Container* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_ShapeMeshProvider(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_ShapeMeshProvider

// @f4 0x1421f9380  Scaleform/kernel/sf_hash.h:1349
namespace ns_Scaleform_Hash_Get_ResourceId {
struct BSTArrayData
{
    void* data;
    uint32_t capacity;
};

struct Container
{
    BSTArrayData array;
};

int64_t Scaleform_HashSetBase_findIndexAlt_ResourceId(Container* container);

void* Scaleform_Hash_Get_ResourceId(Container* container)
{
    int64_t index = Scaleform_HashSetBase_findIndexAlt_ResourceId(container);
    if (index >= 0)
    {
        void* pointer = (uint8_t*)container->array.data + ((index + 1) << 5);
        if (pointer != 0)
        {
            return (uint8_t*)pointer + 8;
        }
    }

    return 0;
}
}   // namespace ns_Scaleform_Hash_Get_ResourceId

// @f4 0x1421f93c0  Scaleform/gfx/GFx_Loader.h:1438
namespace ns_Scaleform_GFx_StateBag_GetAS2Support {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);

uint64_t * Scaleform_GFx_StateBag_GetAS2Support(int64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*argument1 + 0x18)))((uint64_t)(argument1), (uint64_t)(0x26));
  *argument2 = value1;
  return argument2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetAS2Support

// @f4 0x1421f93e0  Scaleform/gfx/GFx_Loader.h:1441
namespace ns_Scaleform_GFx_StateBag_GetAS3Support {
struct StateBag;
struct Object2;

struct StateBag
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void* vf3(int);
};

struct Object2
{
    void* m0; // +0x0
};


void* Scaleform_GFx_StateBag_GetAS3Support(StateBag* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->vf3(0x27);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_StateBag_GetAS3Support

// @f4 0x1421f94a0  Scaleform/gfx/GFx_MovieDef.h:1428
namespace ns_Scaleform_GFx_MovieDefImpl_GetBindDataHeap {
struct MovieDefImpl;
struct BindTaskData;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* m38; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* Scaleform_GFx_MovieDefImpl_GetBindDataHeap(MovieDefImpl* apArg1)
{
    return apArg1->m38->m10;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetBindDataHeap

// @f4 0x1421f94b0  Scaleform/gfx/GFx_MovieDef.h:1347
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindState {
// src: PC_PDB_2019 0x1421f94b0

namespace Scaleform
{
    namespace GFx
    {
        class MovieDefImpl
        {
        public:
            // The background binding task of a movie definition; only the bind state is read here.
            class BindTaskData
            {
            public:
                unsigned int GetBindState() const;

            private:
                uint8_t m_reserved[0xe0];
                volatile unsigned int BindState;
            };
        };

        // src: PC_PDB_2019 0x1421f94b0
        unsigned int MovieDefImpl::BindTaskData::GetBindState() const
        {
            return BindState;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindState

// @f4 0x1421f94c0  Scaleform/gfx/GFx_MovieDef.h:1630
namespace ns_Scaleform_GFx_MovieBindProcess_GetBindState {
struct MovieBindProcess;
struct BindTaskData;

struct MovieBindProcess
{
    uint8_t pad0[0x38];
    BindTaskData* pBindData; // +0x38
    int GetBindState();
};

struct BindTaskData
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int MovieBindProcess::GetBindState()
{
    return pBindData->me0;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_GetBindState

// @f4 0x1421f94d0  Scaleform/gfx/GFx_MovieDef.h:1632
namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateFlags {
struct MovieBindProcess;
struct BindTaskData;

struct MovieBindProcess
{
    uint8_t pad0[0x38];
    BindTaskData* pBindData; // +0x38
    int GetBindStateFlags();
};

struct BindTaskData
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int MovieBindProcess::GetBindStateFlags()
{
    return pBindData->me0 & 0xfffffff0;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateFlags

// @f4 0x1421f94e0  Scaleform/gfx/GFx_MovieDef.h:1631
namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateType {
struct MovieBindProcess;
struct BindTaskData;

struct MovieBindProcess
{
    uint8_t pad0[0x38];
    BindTaskData* pBindData; // +0x38
    int GetBindStateType();
};

struct BindTaskData
{
    uint8_t pad0[0xe0];
    int me0; // +0xe0
};


int MovieBindProcess::GetBindStateType()
{
    return pBindData->me0 & 0xf;
}
}   // namespace ns_Scaleform_GFx_MovieBindProcess_GetBindStateType

// @f4 0x1421f94f0  Scaleform/gfx/GFx_MovieDef.h:1352
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindUpdateSync {
struct BindTaskData;

struct BindTaskData
{
    uint8_t pad0[0xe8];
    void* me8; // +0xe8
    void* GetBindUpdateSync();
};


void* BindTaskData::GetBindUpdateSync()
{
    return me8;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetBindUpdateSync

// @f4 0x1421f9500  Scaleform/gfx/GFx_CharacterDef.h:131
namespace ns_Scaleform_GFx_CharacterDef_GetBoundsLocal {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_GFx_CharacterDef_GetBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_GetBoundsLocal

// @f4 0x1421f9510  Scaleform/kernel/sf_hash.h:162
namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_uint {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash_uint();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash_uint()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_uint

// @f4 0x1421f9520  Scaleform/kernel/sf_hash.h:162
namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_String {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedEntry_GetCachedHash_String();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedEntry_GetCachedHash_String()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedEntry_GetCachedHash_String

// @f4 0x1421f9530  Scaleform/kernel/sf_hash.h:1240
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_ShapeMeshProvider {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_ShapeMeshProvider();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_ShapeMeshProvider()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_ShapeMeshProvider

// @f4 0x1421f9540  Scaleform/kernel/sf_hash.h:1240
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_StringLH {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_StringLH();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_StringLH()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_StringLH

// @f4 0x1421f9550  Scaleform/kernel/sf_hash.h:1240
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_bool {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_bool();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_bool()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_bool

// @f4 0x1421f9560  Scaleform/kernel/sf_hash.h:1240
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_uint {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_uint();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_uint()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_uint

// @f4 0x1421f9570  Scaleform/kernel/sf_hash.h:1240
namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_ResourceHandle {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *Scaleform_HashsetCachedNodeEntry_GetCachedHash_ResourceHandle();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::Scaleform_HashsetCachedNodeEntry_GetCachedHash_ResourceHandle()
{
    return form;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_GetCachedHash_ResourceHandle

// @f4 0x1421f9580  Scaleform/kernel/sf_hash.h:1205
struct UnkObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t value;
};

uint64_t Scaleform_HashsetNodeEntry_GetCachedHash_GFx(UnkObject* obj, uint64_t mask)
{
    uint32_t value = obj->value;
    return ((uint64_t)value >> 8 ^ value) & mask;
}

// @f4 0x1421f95a0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_FontResource(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421f95b0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_TimelineDef(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421f95c0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_SceneInfo(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421f95d0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_Ptr_MovieDefImpl(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421f95e0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_Ptr_MovieDefImpl_AllocatorGH_264(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421f95f0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_Ptr_MovieDefImpl_AllocatorLH_264(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421f9600  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_String(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1421f9610  Scaleform/kernel/sf_stringhash.h:310
namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_uint {
// Scaleform::StringHashLH<unsigned int,2,String::NoCaseHashFunctor,...>::GetCaseInsensitive
// src: PC_PDB_2019 0x1421f9610
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        volatile int RefCount;
        char Data[1];
        unsigned __int64 GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFull; }
    };
    unsigned __int64 HeapTypeBits;
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(unsigned __int64)3); }
    const char* ToCStr() const { return GetData()->Data; }
    unsigned __int64 GetSize() const { return GetData()->GetSize(); }
    static unsigned __int64 BernsteinHashFunctionCIS(const void* pdataIn, unsigned __int64 size, unsigned __int64 seed = 5381);

    struct NoCaseKey
    {
        const String* pStr;
        NoCaseKey(const String& key) : pStr(&key) {}
    };
};

struct Node
{
    String First;
    unsigned int Second;
};

struct Entry
{
    __int64 NextInChain;
    unsigned __int64 HashValue;
    Node Value;
};

struct TableType
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    Entry Entries[1];
};

struct HashSet
{
    TableType* pTable;

    __int64 Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey(const String::NoCaseKey& key, unsigned __int64 hashValue) const; // findIndexCore<NoCaseKey>

    __int64 findIndexAlt(const String::NoCaseKey& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 h = String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), key.pStr->GetSize());
        unsigned __int64 mask = pTable->SizeMask;
        unsigned __int64 hashValue = mask & h;
        return Scaleform_HashSetBase_findIndexCore_uint_NoCaseKey(key, hashValue);
    }
    const Node* GetAlt(const String::NoCaseKey& key) const
    {
        __int64 index = findIndexAlt(key);
        if (index >= 0)
            return &pTable->Entries[index].Value;
        return 0;
    }
};

struct StringHash
{
    HashSet mHash;

    bool Scaleform_StringHashLH_GetCaseInsensitive(const String& key, unsigned int* pvalue) const
    {
        String::NoCaseKey ikey(key);
        const Node* p = mHash.GetAlt(ikey);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
};

bool (StringHash::*keep)(const String&, unsigned int*) const = &StringHash::Scaleform_StringHashLH_GetCaseInsensitive;

}
}   // namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_uint

// @f4 0x1421f96a0  Scaleform/kernel/sf_stringhash.h:310
namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_ResourceHandle {
namespace Scaleform {

namespace GFx {
class Resource { public: void AddRef(); void Release(); };
class ResourceHandle
{
public:
    enum HandleType { RH_Pointer = 0, RH_Index = 1 };
    ResourceHandle& operator=(const ResourceHandle& src)
    {
        if (src.HType == RH_Pointer && src.pResource)
            src.pResource->AddRef();
        if (HType == RH_Pointer && pResource)
            pResource->Release();
        HType = src.HType;
        pResource = src.pResource;
        return *this;
    }
    HandleType HType;
    union { unsigned BindIndex; Resource* pResource; };
};
}

class String
{
public:
    enum HeapType { HT_Global = 0, HT_Local = 1, HT_Dynamic = 2, HT_Mask = 3 };
    struct DataDesc
    {
        uint64_t GetSize() const { return Size & 0x7fffffffffffffffULL; }
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    struct NoCaseHashFunctor
    {
        uint64_t operator()(const String& data) const
        {
            uint64_t size = data.GetSize();
            return String::BernsteinHashFunctionCIS(data.ToCStr(), size);
        }
    };
    struct NoCaseKey { const String* pStr; };
    static uint64_t BernsteinHashFunctionCIS(const void* data, uint64_t size, uint64_t seed = 5381);
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(uint64_t)HT_Mask); }
    const char* ToCStr() const { return GetData()->Data; }
    uint64_t GetSize() const { return GetData()->GetSize(); }
    union
    {
        DataDesc* pData;
        uint64_t HeapTypeBits;
    };
};

class StringLH : public String {};

template <class C, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF
    {
        uint64_t operator()(const String::NoCaseKey& key) const
        {
            uint64_t size = key.pStr->GetSize();
            return String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
        }
    };
    StringLH First;
    C Second;
};

template <class C, class H>
class HashsetCachedNodeEntry
{
public:
    int64_t NextInChain;
    uint64_t HashValue;
    C Value;
};

template <class C, int Id>
struct AllocatorLH {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    struct EntryRef { int64_t NextInChain; uint64_t HashValue; C Value; };
    template <class K>
    const C* GetAlt(const K& key) const
    {
        int64_t index = findIndexAlt(key);
        if (index >= 0)
            return &((const EntryRef*)((const char*)pTable + 0x10))[index].Value;
        return 0;
    }

private:
    template <class K>
    int64_t findIndexAlt(const K& key) const;
    template <class K>
    int64_t findIndexCore(const K& key, uint64_t hashValue) const;

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
int64_t HashSetBase<C, HashF, AltHashF, Allocator, Entry>::findIndexAlt(const K& key) const
{
    if (!pTable)
        return -1;
    uint64_t size = key.pStr->GetSize();
    uint64_t hashValue = String::BernsteinHashFunctionCIS(key.pStr->ToCStr(), size);
    return findIndexCore(key, hashValue & pTable->SizeMask);
}

template <class C, int Id, class HashF, class Node, class Entry>
class StringHashLH
{
public:
    bool GetCaseInsensitive(const String& key, GFx::ResourceHandle* pvalue) const;
    HashSetBase<Node, typename Node::NodeHashF, typename Node::NodeAltHashF, AllocatorLH<C, Id>, Entry> mHash;
};

template <class C, int Id, class HashF, class Node, class Entry>
bool StringHashLH<C, Id, HashF, Node, Entry>::GetCaseInsensitive(const String& key, GFx::ResourceHandle* pvalue) const
{
    String::NoCaseKey ikey = { &key };
    const Node* p = mHash.GetAlt(ikey);
    if (p)
    {
        if (pvalue)
            *pvalue = p->Second;
        return true;
    }
    return false;
}

typedef StringLH_HashNode<GFx::ResourceHandle, String::NoCaseHashFunctor> Node;
// src: PC_PDB_2019 0x1421f96a0
template bool StringHashLH<GFx::ResourceHandle, 2, String::NoCaseHashFunctor, Node, HashsetCachedNodeEntry<Node, Node::NodeHashF> >::GetCaseInsensitive(const String&, GFx::ResourceHandle*) const;

}
}   // namespace ns_Scaleform_StringHashLH_GetCaseInsensitive_ResourceHandle

// @f4 0x1421f9bd0  Scaleform/gfx/GFx_MovieDef.cpp:2415
namespace ns_Scaleform_GFx_MovieDefImpl_GetExportedResourceIdByName {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421f9bd0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
template<class T>
class AtomicValueBase
{
public:
    T  Value;
};
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
{
};
template<class T>
class AtomicInt : public AtomicValueBase<T>
{
};
class Lock
{
    CRITICAL_SECTION cs;
public:
    inline void DoLock()    { ::EnterCriticalSection(&cs); }
    inline void Unlock()    { ::LeaveCriticalSection(&cs); }
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
inline int __cdecl SFstrcmp(const char* dest, const char* src)
{
    return strcmp(dest, src);
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    bool        operator == (const String& str) const
    {
        return (SFstrcmp(GetData()->Data, str.GetData()->Data)== 0);
    }
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
private:
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    typedef typename Container::Iterator        Iterator;
    inline Iterator        Begin()              { return mHash.Begin(); }
    inline Iterator        End()                { return mHash.End(); }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
class Cxform
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
    UInt32    Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask    = 0x0000FFFFu,
        IdType_Bit_TypeMask     = 0x0FFF0000u,
        IdType_Bit_SWF          = 0x00000,
        IdType_Bit_Static       = 0x10000,
        IdType_Bit_Export       = 0x20000,
        IdType_Bit_GenMask      = 0x30000,
        IdType_Bit_TypeShift    = 18,
        InvalidId               = (1 << IdType_Bit_TypeShift) | IdType_Bit_SWF
    };
    inline explicit ResourceId()                              { Id = InvalidId; }
    class HashOp
    {
    };
};
class FileTypeConstants
{
public:
    enum FileFormatType
    {
        File_Unopened,
        File_Unknown,
        File_SWF,
        File_GFX,
        File_JPEG   = 10,
        File_PNG    = 11,
        File_GIF    = 12,
        File_TGA    = 13,
        File_DDS    = 14,
        File_HDR    = 15,
        File_BMP    = 16,
        File_DIB    = 17,
        File_PFM    = 18,
        File_TIFF   = 19,
        File_WAVE   = 20,
        File_PVR    = 21,
        File_ETC    = 22,
        File_SIF    = 23,
        File_GXT    = 24,
        File_GTX    = 25,
        File_GNF    = 26,
        File_KTX    = 27,
        File_NextAvail,
        File_DDSBC       = 65533,
        File_MultiFormat = 65534,
        File_Original  = 65535
    };
};
class ResourceKey
{
public:
    typedef void*   KeyHandle;
    class KeyInterface
    {
    };
protected:
    KeyInterface* pKeyInterface;
    KeyHandle     hKeyData;
};
class ResourceLibBase : public RefCountBase<ResourceLibBase, Stat_Default_Mem>
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
private:
    AtomicInt<SInt32>  RefCount;
    ResourceLibBase* pLib;
public:
    virtual ~Resource();
};
class ResourceReport
{
public:
    virtual ~ResourceReport() ;
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
    ResourceId        Id;
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform { namespace GFx {
class ResourceHandle
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    struct NodeHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class FileOpenerBase : public State
{
};
class StateBag : public FileTypeConstants
{
protected:
    virtual StateBag* GetStateBagImpl() const ;
};
struct ExporterInfo
{
    FileTypeConstants::FileFormatType Format;
    const char*     pPrefix;
    const char*     pSWFName;
    UInt16          Version;
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class ExporterInfoImpl
{
    ExporterInfo SI;
    String Prefix;
    String SWFName;
public:
    Array<UInt32> CodeOffsets;
};
struct MovieHeaderData
{
    int                 Version;
    RectF               FrameRect;
    float               FPS;
    unsigned            FrameCount;
    unsigned            SWFFlags;
    ExporterInfoImpl    mExporterInfo;
};
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
class LoaderImpl : public RefCountBase<LoaderImpl, Stat_Default_Mem>, public StateBag, public LogBase<LoaderImpl>
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform { namespace Render {
class StateData
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDef : public Resource, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ImportData
{
};
struct ResourceDataNode
{
};
struct FontDataUseNode
{
};
struct FrameBindData
{
};
class DataAllocator
{
    struct Block
    {
    };
    UByte*          pCurrent;
    UPInt           BytesLeft;
    Block*          pAllocations;
    MemoryHeap*     pHeap;
};
class LoadUpdateSync : public RefCountBase<LoadUpdateSync, StatMD_Other_Mem>
{
};
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    ResourceKey         mResourceKey;
    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };
    MovieDataType       MovieType;
    struct DefBindingData
    {
        AtomicPtr<FrameBindData>    pFrameData;
        FrameBindData*              pFrameDataLast;
        AtomicPtr<ImportData>       pImports;
        ImportData*                 pImportsLast;
        AtomicPtr<FontDataUseNode>  pFonts;
        FontDataUseNode*            pFontsLast;
        AtomicPtr<ResourceDataNode> pResourceNodes;
        ResourceDataNode*           pResourceNodesLast;
    };
    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };
    class LoadTaskDataBase : public RefCountBase<LoadTaskDataBase, StatMD_Other_Mem>
    {
    protected:
        DataAllocator        TagMemAllocator;
        class PathAllocator* pPathAllocator;
    };
    typedef HashUncachedLH<
        ResourceId, ResourceHandle, ResourceId::HashOp>  ResourceHash;
    class LoadTaskData : public LoadTaskDataBase
    {
        friend class MovieDefImpl;
        Ptr<MemoryHeap>     pImageHeap;
        StringLH            FileURL;
        MovieHeaderData     Header;
        unsigned            FileAttributes;
        UByte*              pMetadata;
        unsigned            MetadataSize;
        MovieLoadState      LoadState;
        unsigned            LoadingFrame;
        bool       LoadingCanceled;
        unsigned            TagCount;
        Ptr<LoadUpdateSync> pFrameUpdate;
        DefBindingData      BindData;
        unsigned            ResIndexCounter;
        mutable Lock        ResourceLock;
        Ptr<MovieDef>       pExtMovieDef;
        ResourceHash        Resources;
        StringHashLH<ResourceHandle>                                Exports;
        HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> >    InvExports;
    public:
        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;
            ResourceLocker(const LoadTaskData* ploadData)
            {
                pLoadData = 0;
                if (ploadData->LoadState < LS_LoadFinished)
                {
                    pLoadData = ploadData;
                    pLoadData->ResourceLock.DoLock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };
    Ptr<LoadTaskData>  pData;
};
class  MovieDefBindStates : public RefCountBase<MovieDefBindStates, Stat_Default_Mem>
{
};
class MovieDefImpl : public MovieDef
{
public:
    Ptr<StateBagImpl>       pStateBag;
    Ptr<LoaderImpl>         pLoaderImpl;
    Ptr<MovieDefBindStates> pBindStates;
    class BindTaskData : public RefCountBase<BindTaskData, Stat_Default_Mem>
    {
        MemoryHeap*                 pHeap;
        Ptr<MovieDataDef>           pDataDef;
    public:
        MovieDataDef*       GetDataDef() const { return pDataDef; }
    };
    Ptr<BindTaskData>  pBindData;
    MovieDataDef*       GetDataDef() const          { return pBindData->GetDataDef(); }
    ResourceId              GetExportedResourceIdByName(const String& name) const;
};
}}
namespace Scaleform { namespace GFx {
ResourceId MovieDefImpl::GetExportedResourceIdByName(const String& name) const
{
    typedef HashLH<ResourceId, StringLH, FixedSizeHash<ResourceId> > THASH;
    MovieDataDef::LoadTaskData::ResourceLocker lock(GetDataDef()->pData);
    THASH::ConstIterator it = GetDataDef()->pData->InvExports.Begin();
    for(; it != GetDataDef()->pData->InvExports.End(); ++it)
    {
        if (it->Second == name)
            return it->First;
    }
    return ResourceId();
}
}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetExportedResourceIdByName

// @f4 0x1421f9d70  Scaleform/gfx/GFx_MovieDef.h:1480
int * Scaleform_GFx_MovieDefImpl_GetExporterInfo(int64_t self)
{
  int *value1;

  value1 = (int *)(*(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x38) + 0x18) + 0x40) + 0x80)
  ;
  if (*value1 == 0) {
    value1 = (int *)0x0;
  }
  return value1;
}

// @f4 0x1421f9d90  Scaleform/gfx/GFx_MovieDef.h:1491
namespace ns_Scaleform_GFx_MovieDefImpl_GetFileAttributesA {
struct MovieDefImpl;
struct BindTaskData;
struct MovieDataDef;
struct LoadTaskData;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* pBindData; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x18];
    MovieDataDef* m18; // +0x18
};

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* m40; // +0x40
};

struct LoadTaskData
{
    uint8_t pad0[0xd0];
    int md0; // +0xd0
};


int Scaleform_GFx_MovieDefImpl_GetFileAttributesA(MovieDefImpl* apArg1)
{
    return apArg1->pBindData->m18->m40->md0;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFileAttributesA

// @f4 0x1421f9db0  Scaleform/gfx/GFx_MovieDef.cpp:1137
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetFileURL {
// src: PC_PDB_2019 0x1421f9db0

namespace Scaleform
{
namespace GFx
{

// The key's stored file data: the URL is kept as a tagged offset at +0x10,
// whose low two bits are flags.
struct MovieDataFileKeyData
{
    unsigned char m_reserved00[0x10];
    uintptr_t     m_urlOffset;   // 0x10
};

// Inherits its vtable from ResourceKey::KeyInterface.
class GFxMovieDataDefFileKeyInterface
{
public:
    virtual const char* GetFileURL(void* hdata) const;
};

const char* GFxMovieDataDefFileKeyInterface::GetFileURL(void* hdata) const
{
    const MovieDataFileKeyData* pData = (const MovieDataFileKeyData*)hdata;
    return (const char*)((pData->m_urlOffset & ~(uintptr_t)3) + 0xc);
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetFileURL

// @f4 0x1421f9dc0  Scaleform/gfx/GFx_Resource.h:275
namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL();
};

int BGSActionData::Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ResourceKey_KeyInterface_GetFileURL

// @f4 0x1421f9dd0  Scaleform/gfx/GFx_MovieDef.h:1457
namespace ns_Scaleform_GFx_MovieDefImpl_GetFileURL {
// src: PC_PDB_2019 0x1421f9dd0

namespace Scaleform
{
namespace GFx
{
class MovieDefImpl
{
public:
    virtual const char* GetFileURL() const;
};
}
}

// The URL is a string handle reached through the movie's file objects; the
// character data starts after the handle's header. The class layout is not part
// of the shared headers.
const char* Scaleform::GFx::MovieDefImpl::GetFileURL() const
{
    unsigned long long handle = *(const unsigned long long*)((const char*)this + 0x38);
    handle = *(const unsigned long long*)(handle + 0x18);
    handle = *(const unsigned long long*)(handle + 0x40);
    handle = *(const unsigned long long*)(handle + 0x48);
    return (const char*)(handle & ~(unsigned long long)3) + 0xc;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFileURL

// @f4 0x1421f9df0  Scaleform/gfx/GFx_ShapeSwf.h:172
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ConstShapeNoStyles_GetFillStyle() {
}

// @f4 0x1421f9e00  Scaleform/gfx/GFx_ShapeSwf.h:167
namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount();
};

int BGSActionData::Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetFillStyleCount

// @f4 0x1421f9e10  Scaleform/gfx/GFx_MovieDef.h:731
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFont {
struct LoadTaskData;

struct LoadTaskData
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
    void* GetFirstFont();
};


void* LoadTaskData::GetFirstFont()
{
    return m120;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFont

// @f4 0x1421f9e20  Scaleform/gfx/GFx_MovieDef.h:908
namespace ns_Scaleform_GFx_MovieDataDef_GetFirstFont {
struct MovieDataDef;
struct LoadTaskData;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* pData; // +0x40
    void* GetFirstFont();
};

struct LoadTaskData
{
    uint8_t pad0[0x120];
    void* m120; // +0x120
};


void* MovieDataDef::GetFirstFont()
{
    return pData->m120;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFirstFont

// @f4 0x1421f9e30  Scaleform/gfx/GFx_MovieDef.h:730
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFrameBindData {
struct LoadTaskData;

struct LoadTaskData
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    void* GetFirstFrameBindData();
};


void* LoadTaskData::GetFirstFrameBindData()
{
    return m100;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstFrameBindData

// @f4 0x1421f9e40  Scaleform/gfx/GFx_MovieDef.h:732
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstImport {
struct LoadTaskData;

struct LoadTaskData
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
    void* GetFirstImport();
};


void* LoadTaskData::GetFirstImport()
{
    return m110;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFirstImport

// @f4 0x1421f9e50  Scaleform/gfx/GFx_MovieDef.h:909
namespace ns_Scaleform_GFx_MovieDataDef_GetFirstImport {
struct MovieDataDef;
struct LoadTaskData;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* m40; // +0x40
    void* GetFirstImport();
};

struct LoadTaskData
{
    uint8_t pad0[0x110];
    void* m110; // +0x110
};


void* MovieDataDef::GetFirstImport()
{
    return m40->m110;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFirstImport

// @f4 0x1421f9e60  Scaleform/gfx/GFx_MovieDef.h:1803
namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_GetFlags {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x72];
    unsigned short m72; // +0x72
};

struct Object2
{
    unsigned short m0; // +0x0
};


Object2* Scaleform_GFx_GFxPlaceObjectUnpacked_GetFlags(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m72;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_GFxPlaceObjectUnpacked_GetFlags

// @f4 0x1421f9e70  Scaleform/gfx/GFx_MovieDef.cpp:845
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFontData {
// src: PC_PDB_2019 0x1421f9e70
namespace Scaleform {
namespace Render { struct Font { char unk00[56]; }; }
namespace GFx { struct ResourceId { volatile unsigned long Id; }; }
}
struct FontNode {
    unsigned long Id;
    unsigned int unk04;
    Scaleform::Render::Font* pFont;
    void* unk10;
    FontNode* pNext;
};
    struct LoadTaskData { char unk00[0x120]; FontNode* pResources;
    Scaleform::Render::Font* GetFontData(const Scaleform::GFx::ResourceId* __restrict rid);
};
Scaleform::Render::Font* LoadTaskData::GetFontData(const Scaleform::GFx::ResourceId* __restrict rid)
{
    FontNode* p = pResources;
    while (p) {
        if (p->Id == rid->Id)
            return p->pFont;
        p = p->pNext;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetFontData

// @f4 0x1421f9ea0  Scaleform/gfx/GFx_MovieDef.h:1124
namespace ns_Scaleform_GFx_LoadStates_GetFontPackParams {
struct LoadStates;
struct MovieDefBindStates;

struct LoadStates
{
    uint8_t pad0[0x10];
    MovieDefBindStates* m10; // +0x10
    void* GetFontPackParams();
};

struct MovieDefBindStates
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* LoadStates::GetFontPackParams()
{
    return m10->m38;
}
}   // namespace ns_Scaleform_GFx_LoadStates_GetFontPackParams

// @f4 0x1421fa3f0  Scaleform/gfx/GFx_MovieDef.h:866
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameCount {
namespace Scaleform {

template <class C> class Ptr
{
public:
    C* pObject;
    C* operator->() const { return pObject; }
};

namespace GFx {

class MovieDataDef
{
public:
    // Load-time data shared by the movie definition; only the frame count is used here.
    class LoadTaskData
    {
    public:
        char         Unknown00[0x74];
        unsigned int FrameCount;     // offset 0x74
    };

    virtual ~MovieDataDef();
    virtual unsigned int GetFrameCount() const;

    char              Unknown08[0x38];
    Ptr<LoadTaskData> pData;         // offset 0x40
};

// src: PC_PDB_2019 0x1421fa3f0
// The frame count is read from the shared load data.
unsigned int MovieDataDef::GetFrameCount() const
{
    return pData->FrameCount;
}

} }
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameCount

// @f4 0x1421fa400  Scaleform/gfx/GFx_MovieDef.h:1450
namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameCount {
struct MovieDefImpl;
struct BindTaskData;
struct MovieDataDef;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* m38; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x18];
    MovieDataDef* pDataDef; // +0x18
};

struct MovieDataDef
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
};


void Scaleform_GFx_MovieDefImpl_GetFrameCount(MovieDefImpl* apArg1)
{
    apArg1->m38->pDataDef->vf10();
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameCount

// @f4 0x1421fa4a0  Scaleform/gfx/GFx_MovieDef.h:888
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabel {
struct MovieDataDef;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabel(void*);

void Scaleform_GFx_MovieDataDef_GetFrameLabel(MovieDataDef* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabel(apArg1->m40);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabel

// @f4 0x1421fa640  Scaleform/gfx/GFx_MovieDef.h:893
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabels {
struct MovieDataDef;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* pData; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabels(void*);

void Scaleform_GFx_MovieDataDef_GetFrameLabels(MovieDataDef* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetFrameLabels(apArg1->pData);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameLabels

// @f4 0x1421fa650  Scaleform/gfx/GFx_MovieDef.h:852
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRate {
struct LoadTaskData
{
    uint8_t unk00[0x70];
    float value;
};

struct MovieDataDef
{
    uint8_t unk00[0x40];
    LoadTaskData* inner;
    float GetFrameRate();
};

float MovieDataDef::GetFrameRate()
{
    return inner->value;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRate

// @f4 0x1421fa660  Scaleform/gfx/GFx_MovieDef.h:1451
namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRate {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct FrameRateSource
{
    uint8_t unknown000[0x70];
    float frameRate;
};

struct MovieDefData
{
    uint8_t unknown000[0x40];
    FrameRateSource* source;
};

struct FrameRateHolder
{
    uint8_t unknown000[0x18];
    MovieDefData* data;
};

struct MovieDefImpl
{
    uint8_t unknown000[0x38];
    FrameRateHolder* holder;
};

float Scaleform_GFx_MovieDefImpl_GetFrameRate(const MovieDefImpl* object)
{
    FrameRateHolder* holder = object->holder;
    MovieDefData* data = holder->data;
    FrameRateSource* source = data->source;
    return source->frameRate;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRate

// @f4 0x1421fa680  Scaleform/gfx/GFx_MovieDef.h:854
namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRect {
struct MovieDataDef;
struct LoadTaskData;
struct Object3;

struct MovieDataDef
{
    int8_t pad0[0x40];
    LoadTaskData* m40; // +0x40
    Object3* Scaleform_GFx_MovieDataDef_GetFrameRect(Object3* __restrict apArg2);
};

struct LoadTaskData
{
    char pad0[0x60];
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
    float m6c; // +0x6c
};

struct Object3
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
};


Object3* MovieDataDef::Scaleform_GFx_MovieDataDef_GetFrameRect(Object3* __restrict apArg2)
{
    LoadTaskData* __restrict value = this->m40;
    apArg2->m0 = this->m40->m60 * 0.05f;
    float value3 = value->m64;
    apArg2->m4 = 0.05f * value3;
    apArg2->m8 = (this->m40->m68 * 0.05f);
    auto t1 = value->m6c;
    apArg2->mc = t1 * 0.05f;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetFrameRect

// @f4 0x1421fa6d0  Scaleform/gfx/GFx_MovieDef.h:1452
namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRect {
// virtual Scaleform::Render::Rect<float> Scaleform::GFx::MovieDefImpl::GetFrameRect() const
// src: PC_PDB_2019 0x1421fa6d0
namespace Scaleform {
namespace Render {
template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}
};
}
namespace GFx {

inline float TwipsToPixels(float x) { return x * 0.05f; }
inline Render::Rect<float> TwipsToPixels(const Render::Rect<float>& r)
{
    return Render::Rect<float>(TwipsToPixels(r.x1), TwipsToPixels(r.y1), TwipsToPixels(r.x2), TwipsToPixels(r.y2));
}

class MovieDataDef
{
public:
    char pad[0x60];
    Render::Rect<float> FrameRect;
};

class MovieDataDefHolder
{
public:
    char pad[0x40];
    MovieDataDef* pData;
    const Render::Rect<float>& GetFrameRect() const { return pData->FrameRect; }
};

class BindData
{
public:
    char pad[0x18];
    MovieDataDefHolder* pDataDef;
};

class MovieDefImpl
{
public:
    virtual Render::Rect<float> GetFrameRect() const;
    char pad[0x30];
    BindData* pBindData;
};

// src: PC_PDB_2019 0x1421fa6d0
Render::Rect<float> MovieDefImpl::GetFrameRect() const
{
    return TwipsToPixels(pBindData->pDataDef->GetFrameRect());
}

}}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetFrameRect

// @f4 0x1421fa720  Scaleform/kernel/sf_hash.h:1160
int64_t Scaleform_HashNode_GetHash_Render(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 8;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + self);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1421fa750  Scaleform/kernel/sf_hash.h:1160
uint64_t Scaleform_HashNode_GetHash_ResourceHandle(uint32_t* value)
{
    uint32_t v = *value;
    return (uint64_t)v ^ ((uint64_t)v >> 8);
}

// @f4 0x1421fa760  Scaleform/kernel/sf_hash.h:1160
int64_t Scaleform_HashNode_GetHash_StringLH(int64_t self)
{
  int64_t value1;
  int64_t value2;
  int64_t value3;

  value2 = 0x1505;
  value3 = 4;
  do {
    value1 = value3 + -1;
    value3 = value3 + -1;
    value2 = value2 * 0x1003f + (uint64_t)*(uint8_t *)(value1 + self);
  } while (value3 != 0);
  return value2;
}

// @f4 0x1421fa790  Scaleform/kernel/sf_hash.h:1160
namespace ns_Scaleform_HashNode_GetHash_String {
// src: PC_PDB_2019 0x1421fa790
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashNode_GetHash_String

// @f4 0x1421fa7c0  Scaleform/kernel/sf_stringhash.h:150
namespace ns_Scaleform_StringLH_HashNode_GetHash_uint {
// src: PC_PDB_2019 0x1421fa7c0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_GetHash_uint

// @f4 0x1421fa7f0  Scaleform/kernel/sf_stringhash.h:150
namespace ns_Scaleform_StringLH_HashNode_GetHash_GFx {
// src: PC_PDB_2019 0x1421fa7f0
namespace Scaleform
{

class String
{
public:
    static unsigned __int64 BernsteinHashFunctionCIS(void const* pdataIn, unsigned __int64 size,
                                                     unsigned __int64 seed);
};

// The header a tagged string pointer points at: the length word's top field is
// a flag, and the characters follow the header.
struct StringHeader
{
    unsigned __int64 m_lengthAndFlags; // 0x00
    unsigned int m_flags;              // 0x08
    char m_chars[1];                   // 0x0c
};

class StringLH_HashNode
{
public:
    unsigned __int64 GetHash() const;

private:
    char const* m_pData; // 0x00: pointer with the low bits tagged
};

// Hashes the node's string with the case-insensitive Bernstein function.
unsigned __int64 StringLH_HashNode::GetHash() const
{
    StringHeader const* pHeader = reinterpret_cast<StringHeader const*>(
        reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(3));
    return String::BernsteinHashFunctionCIS(pHeader->m_chars,
                                            pHeader->m_lengthAndFlags & 0x7FFFFFFFFFFFFFFFULL, 5381);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_StringLH_HashNode_GetHash_GFx

// @f4 0x1421fa820  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_Render {
namespace Scaleform {
namespace GFx {
struct ResourceId {
    uint8_t data[8];
};
}
struct StringLH;
template<class T> struct FixedSizeHash;
template<class A, class B, class C> struct HashNode {
    struct NodeRef {
        const A* pFirst;
        const B* pSecond;
        unsigned __int64 GetHash() const;
    };
};
}

unsigned __int64 Scaleform::HashNode<Scaleform::GFx::ResourceId,Scaleform::StringLH,Scaleform::FixedSizeHash<Scaleform::GFx::ResourceId> >::NodeRef::GetHash() const
{
    int64_t index;
    uint64_t hash;
    index = 8;
    hash = 0x1505u;
    do {
        --index;
        hash = 0x1003f * hash + (((const uint8_t*)pFirst)[index]);
    } while (index);
    return hash;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_Render

// @f4 0x1421fa850  Scaleform/kernel/sf_hash.h:1141
uint64_t Scaleform_HashNode_NodeRef_GetHash_ResourceHandle(uint32_t** handle)
{
    uint32_t value = **handle;
    return (value >> 8) ^ value;
}

// @f4 0x1421fa860  Scaleform/kernel/sf_hash.h:1141
struct StringStub
{
    const char* m_data;
};

// djb2-style hash over the four bytes of a string field (multiplier 0x1003f, seed 0x1505).
unsigned __int64 Scaleform_HashNode_NodeRef_GetHash_StringLH(const StringStub& str)
{
    unsigned __int64 length = 4;
    unsigned __int64 hash = 0x1505;
    const char* data = str.m_data;
    do
    {
        --length;
        unsigned char ch = data[length];
        hash = hash * 0x1003f + ch;
    } while (length);
    return hash;
}

// @f4 0x1421fa890  Scaleform/kernel/sf_hash.h:1141
namespace ns_Scaleform_HashNode_NodeRef_GetHash_String {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef long             SInt32;

    class String
    {
    public:
        // Set when GetLength() == GetSize() for this string.
        static const UPInt Flag_LengthIsSize = (UPInt)1 << (sizeof(UPInt) * 8 - 1);

        enum HeapType
        {
            HT_Global  = 0,
            HT_Local   = 1,
            HT_Dynamic = 2,
            HT_Mask    = 3
        };

        struct DataDesc
        {
            UPInt           Size;
            volatile SInt32 RefCount;
            char            Data[1];

            UPInt GetSize() const { return Size & ~(UPInt)String::Flag_LengthIsSize; }
        };

        // The heap type of the string lives in the low bits of the data pointer.
        union
        {
            DataDesc* pData;
            UPInt     HeapTypeBits;
        };

        DataDesc* GetData() const
        {
            union
            {
                DataDesc* pData;
                UPInt     HeapTypeBits;
            } desc;

            desc.pData = pData;
            desc.HeapTypeBits &= ~(UPInt)HT_Mask;
            return desc.pData;
        }

        const char* ToCStr() const  { return GetData()->Data; }
        UPInt       GetSize() const { return GetData()->GetSize(); }

        static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

        struct NoCaseHashFunctor
        {
            UPInt operator()(const String& data) const
            {
                UPInt size = data.GetSize();
                return String::BernsteinHashFunctionCIS(data.ToCStr(), size);
            }
        };
    };

    template <class C, class U, class HashF>
    struct HashNode
    {
        typedef HashNode<C, U, HashF> SelfType;

        C First;
        U Second;

        struct NodeRef
        {
            const C* pFirst;
            const U* pSecond;

            NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
            NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) { }

            // src: PC_PDB_2019 0x1421fa890
            UPInt GetHash() const { return HashF()(*pFirst); }
        };
    };

    template struct HashNode<String, bool, String::NoCaseHashFunctor>::NodeRef;
}
}   // namespace ns_Scaleform_HashNode_NodeRef_GetHash_String

// @f4 0x1421fa8c0  Scaleform/kernel/sf_stringhash.h:131
namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_uint {
struct StringData {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct String {
    volatile int64_t tagged;
    String(const String& rhs_) { tagged = rhs_.tagged; }
    String() {}
};

struct StringHolder {
    String* value;
    uint64_t Scaleform_StringLH_HashNode_NodeRef_GetHash_uint();
    __forceinline StringHolder& operator=(const StringHolder& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder::Scaleform_StringLH_HashNode_NodeRef_GetHash_uint()
{
    String* tagged;
    tagged = (&this->value)[0];
    union { StringData* data; unsigned char pad_1[8]; }; data = (StringData*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(Scaleform_String_BernsteinHashFunctionCIS((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_uint

// @f4 0x1421fa8f0  Scaleform/kernel/sf_stringhash.h:131
namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx {
struct StringData {
    volatile uint64_t info;
    uint16_t unk08;
    uint16_t unk08_hi;
    char text[0x1];
};

struct String {
    volatile int64_t tagged;
    String(const String& rhs_) { tagged = rhs_.tagged; }
    String() {}
};

struct StringHolder {
    String* value;
    uint64_t Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx();
    __forceinline StringHolder& operator=(const StringHolder& rhs_) { value = rhs_.value; return *this; }
};

extern "C" uint64_t Scaleform_String_BernsteinHashFunctionCIS(const char* text, uint64_t info, int);

template<class T> inline T QLoad(const T& v) { return v; }

uint64_t StringHolder::Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx()
{
    String* tagged;
    tagged = (&this->value)[0];
    union { StringData* data; unsigned char pad_1[8]; }; data = (StringData*)((QLoad(tagged->tagged)) & ~3ULL);
    return (uint64_t)(Scaleform_String_BernsteinHashFunctionCIS((&data->text)[0], (((&data->info))[0]) & 0x7fffffffffffffffULL, 0x1505));
}
}   // namespace ns_Scaleform_StringLH_HashNode_NodeRef_GetHash_GFx

// @f4 0x1421fa920  Scaleform/gfx/GFx_MovieDef.cpp:1090
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_GetHashCode {
struct GFxMovieDataDefFileKeyData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t FileName;
    uint64_t pFileOpener;
    uint64_t ModifyTime;
    uint64_t pImageCreator;
    uint64_t GetHashCode();
};

uint64_t Scaleform_String_BernsteinHashFunction(const void* data, uint64_t length, uint32_t seed);

uint64_t GFxMovieDataDefFileKeyData::GetHashCode()
{
    uint64_t ptr = FileName & ~(uint64_t)3;
    uint64_t length = *(uint64_t*)ptr & 0x7fffffffffffffffULL;
    uint64_t hash = Scaleform_String_BernsteinHashFunction((const void*)(ptr + 0xc), length, 0x1505);

    uint64_t h = pFileOpener;
    h ^= pImageCreator;
    h >>= 7;
    h ^= ModifyTime;
    h ^= pFileOpener;
    h ^= pImageCreator;
    h ^= hash;
    return h;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyData_GetHashCode

// @f4 0x1421fa980  Scaleform/gfx/GFx_MovieDef.cpp:1123
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetHashCode {
struct HashSource
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t Scaleform_String_BernsteinHashFunction(const void* data, uint64_t length, uint32_t seed);

uint64_t Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetHashCode(void* unused, HashSource* hdata)
{
    uint64_t* block = (uint64_t*)(hdata->unk10 & 0xfffffffffffffffcULL);
    uint64_t length = *block & 0x7fffffffffffffffULL;
    const void* data = (const uint8_t*)block + 0xc;

    uint64_t hash = Scaleform_String_BernsteinHashFunction(data, length, 0x1505);

    uint64_t result = hdata->unk18 ^ hdata->unk28;
    result >>= 7;
    result ^= hdata->unk20;
    result ^= hdata->unk18;
    result ^= hdata->unk28;
    result ^= hash;
    return result;
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetHashCode

// @f4 0x1421fa9e0  Scaleform/gfx/GFx_MovieDef.cpp:2277
uint64_t Scaleform_GFx_GFxMovieDefImplKey_GetHashCode(int64_t self)
{
  int64_t value1;

  value1 = *(int64_t *)(self + 0x18);
  return *(uint64_t *)(self + 0x10) ^
         ((*(uint64_t *)(self + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}

// @f4 0x1421faa50  Scaleform/gfx/GFx_MovieDef.cpp:2308
uint64_t Scaleform_GFx_GFxMovieDefImplKeyInterface_GetHashCode(uint64_t self,int64_t hdata)
{
  int64_t value1;

  value1 = *(int64_t *)(hdata + 0x18);
  return *(uint64_t *)(hdata + 0x10) ^
         ((*(uint64_t *)(hdata + 0x10) ^ *(uint64_t *)(value1 + 0x10) ^
          *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
          ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48)) >> 7) ^ *(uint64_t *)(value1 + 0x10) ^
         *(uint64_t *)(value1 + 0x18) ^ *(uint64_t *)(value1 + 0x20) ^ *(uint64_t *)(value1 + 0x30)
         ^ *(uint64_t *)(value1 + 0x38) ^ *(uint64_t *)(value1 + 0x40) ^
         *(uint64_t *)(value1 + 0x48);
}

// @f4 0x1421fab30  Scaleform/gfx/GFx_MovieDef.h:1454
namespace ns_Scaleform_GFx_MovieDefImpl_GetHeight {
struct LoadTaskData
{
    char pad00[0x64];
    float low;
    char pad68[4];
    float high;
};

struct MovieDataDef
{
    char pad00[0x40];
    LoadTaskData* inner;
};

struct BindTaskData
{
    char pad00[0x18];
    MovieDataDef* middle;
};

struct MovieDefImpl
{
    char pad00[0x38];
    BindTaskData* outer;
};

extern float real_3d4ccccd;

float Scaleform_GFx_MovieDefImpl_GetHeight(MovieDefImpl* root)
{
    LoadTaskData* inner = root->outer->middle->inner;
    return ceilf((inner->high - inner->low) * real_3d4ccccd);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetHeight

// @f4 0x1421fab60  Scaleform/gfx/GFx_MovieDef.cpp:474
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap {
namespace Scaleform {
class MemoryHeap {
public:
    struct HeapDesc {
        unsigned Flags;
        size_t MinAlign, Granularity, Reserve, Threshold, Limit, HeapId;
        void* Arena;
        HeapDesc() { Arena=0; Flags=4; MinAlign=32; Granularity=4096; Reserve=0; Threshold=~size_t(0); Limit=0; HeapId=5; }
    };
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Release();
};
namespace GFx { class MovieDataDef { public: class LoadTaskData {
    char loadState[0x38];
    MemoryHeap* pHeap;
    MemoryHeap* pImageHeap;
public:
    MemoryHeap* GetImageHeap();
}; };
// src: PC_PDB_2019 0x1421fab60
MemoryHeap* MovieDataDef::LoadTaskData::GetImageHeap() {
    if (!pImageHeap) {
        MemoryHeap::HeapDesc desc;
        MemoryHeap* heap = pHeap->CreateHeap("_Images", desc);
        if (pImageHeap) pImageHeap->Release();
        pImageHeap = heap;
    }
    return pImageHeap;
}
} }
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap

// @f4 0x1421fac00  Scaleform/gfx/GFx_MovieDef.h:1429
namespace ns_Scaleform_GFx_MovieDefImpl_GetImageHeap {
struct MovieDefImpl;
struct BindTaskData;
struct MovieDataDef;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* m38; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x18];
    MovieDataDef* pDataDef; // +0x18
};

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* pData; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap(void*);

void Scaleform_GFx_MovieDefImpl_GetImageHeap(MovieDefImpl* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetImageHeap(apArg1->m38->pDataDef->pData);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetImageHeap

// @f4 0x1421fac20  Scaleform/gfx/GFx_MovieDef.cpp:1976
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetImportSourceMovie {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp, MovieDefImpl::BindTaskData::GetImportSourceMovie
// src: PC_PDB_2019 0x1421fac20
struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class MovieDefImpl;

template<class T> class Ptr {
public:
    T* pObject;
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
};

template<class T, int Shift, class Policy> class ArrayLH {
public:
    T*    Data;
    UPInt Size;
    UPInt Policy;
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i) const { return Data[i]; }
};

class ArrayDefaultPolicy {};

class MovieDefImpl
{
public:
    class BindTaskData
    {
    public:
        MovieDefImpl* GetImportSourceMovie(unsigned importIndex);
    private:
        char          Unused0[128];
        ArrayLH<Ptr<MovieDefImpl>, 264, ArrayDefaultPolicy> ImportSourceMovies;
        Lock          ImportSourceLock;
        char          Unused1[64];
    };
};

MovieDefImpl* MovieDefImpl::BindTaskData::GetImportSourceMovie(unsigned importIndex)
{
    Lock::Locker loc(&ImportSourceLock);
    if (importIndex >= ImportSourceMovies.GetSize())
        return 0;
    return ImportSourceMovies[importIndex];
}

}

}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetImportSourceMovie

// @f4 0x1421fac80  Scaleform/gfx/GFx_MovieDef.cpp:1026
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize {
struct CRITICAL_SECTION
{
    void* DebugInfo;                                        // +0x00
    long LockCount;                                         // +0x08
    long RecursionCount;                                    // +0x0C
    void* OwningThread;                                     // +0x10
    void* LockSemaphore;                                    // +0x18
    unsigned __int64 SpinCount;                             // +0x20
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

class CriticalSectionGuard
{
public:
    explicit CriticalSectionGuard(CRITICAL_SECTION& rLock) : m_pLock(&rLock) { EnterCriticalSection(m_pLock); }
    ~CriticalSectionGuard() { LeaveCriticalSection(m_pLock); }

private:
    CRITICAL_SECTION* m_pLock;
};

namespace Scaleform
{
namespace GFx
{
class MovieDataDef
{
public:
    class LoadTaskData
    {
    public:
        unsigned int GetInitActionListSize() const;

        unsigned char m_pad_0000[0x190];                    // +0x000
        mutable CRITICAL_SECTION m_Lock;                    // +0x190
        unsigned char m_pad_01B8[0x1D8 - 0x1B8];            // +0x1B8
        unsigned int m_uiInitActionListSize;                // +0x1D8
    };
};
}
}

// src: PC_PDB_2019 0x1421fac80
unsigned int Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActionListSize() const
{
    CriticalSectionGuard kGuard(m_Lock);

    return m_uiInitActionListSize;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActionListSize

// @f4 0x1421facc0  Scaleform/gfx/GFx_MovieDef.cpp:1016
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions {
#define WIN32_LEAN_AND_MEAN

namespace Scaleform {
    struct Lock {
        CRITICAL_SECTION cs;

        struct Locker {
            Locker(Lock* lock) throw() : pLock(lock) {
                EnterCriticalSection(&pLock->cs);
            }
            ~Locker() throw() {
                LeaveCriticalSection(&pLock->cs);
            }
            Lock* pLock;
        };
    };

    struct ArrayDefaultPolicy {};

    template <class T, int SID, class Policy>
    class ArrayLH {
    public:
        T* Data;
        uint64_t Size;
        uint64_t Capacity;
    };

    namespace GFx {
        class ExecuteTag;

        struct TimelineDef {
            struct Frame {
                Frame& operator=(const Frame& rhs) {
                    pTagPtrList = rhs.pTagPtrList;
                    TagCount = rhs.TagCount;
                    return *this;
                }
                ExecuteTag** pTagPtrList;
                unsigned int TagCount;
            };
        };

        class MovieDataDef {
        public:
            class LoadTaskData {
            public:
                bool GetInitActions(TimelineDef::Frame* pframe, int frameNumber) const;

                uint8_t pad0[400];
                mutable Lock PlaylistLock;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> Playlist;
                ArrayLH<TimelineDef::Frame, 2, ArrayDefaultPolicy> InitActionList;
            };
        };
    }
}

// src: PC_PDB_2019 0x1421facc0
bool Scaleform::GFx::MovieDataDef::LoadTaskData::GetInitActions(
    TimelineDef::Frame* pframe,
    int frameNumber) const
{
    Lock::Locker lock(&PlaylistLock);
    if (static_cast<unsigned int>(frameNumber) >= InitActionList.Size) {
        return false;
    }
    *pframe = InitActionList.Data[frameNumber];
    return true;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x1421fad40  Scaleform/gfx/GFx_MovieDef.h:926
namespace ns_Scaleform_GFx_MovieDataDef_GetInitActions {
struct MovieDataDef;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* pData; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions(void*);

void Scaleform_GFx_MovieDataDef_GetInitActions(MovieDataDef* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetInitActions(apArg1->pData);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetInitActions

// @f4 0x1421fad50  Scaleform/gfx/GFx_MovieDef.h:941
namespace ns_Scaleform_GFx_MovieDataDef_GetKey {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void Scaleform_GFx_ResourceKey_ctor(void*, void*);

void* Scaleform_GFx_MovieDataDef_GetKey(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_ResourceKey_ctor(apArg2, &apArg1->m28);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetKey

// @f4 0x1421fad70  Scaleform/gfx/GFx_MovieDef.h:1566
namespace ns_Scaleform_GFx_MovieDefImpl_GetKey {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    Object2* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void Scaleform_GFx_MovieDefImpl_CreateMovieKey(void*, void*, void*);

void* Scaleform_GFx_MovieDefImpl_GetKey(Object* apArg1, void* apArg2)
{
    Scaleform_GFx_MovieDefImpl_CreateMovieKey(apArg2, apArg1->m38->m18, apArg1->m30);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetKey

// @f4 0x1421fadc0  Scaleform/gfx/GFx_MovieDef.cpp:1117
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetKeyType {
// src: PC_PDB_2019 0x1421fadc0

namespace Scaleform {
namespace GFx {
namespace ResourceKey {

enum KeyType {
    KEY_TYPE_2 = 2
};

} // namespace ResourceKey

class GFxMovieDefImplKeyInterface {
public:
    virtual ResourceKey::KeyType GetKeyType(void* hdata) const;
};

ResourceKey::KeyType GFxMovieDefImplKeyInterface::GetKeyType(void* hdata) const {
    return ResourceKey::KEY_TYPE_2;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_GetKeyType

// @f4 0x1421fadd0  Scaleform/gfx/GFx_MovieDef.cpp:2303
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_GFx_GFxMovieDefImplKeyInterface_GetKeyType()
{
    return 1;
}

// @f4 0x1421fae70  Scaleform/gfx/GFx_MovieDef.h:884
namespace ns_Scaleform_GFx_MovieDataDef_GetLabeledFrame {
struct MovieDataDef;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* pData; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetLabeledFrame(void*);

void Scaleform_GFx_MovieDataDef_GetLabeledFrame(MovieDataDef* apArg1)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetLabeledFrame(apArg1->pData);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetLabeledFrame

// @f4 0x1421fae80  Scaleform/gfx/GFx_MovieDef.h:1427
namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadDataHeap {
struct MovieDefImpl;
struct BindTaskData;
struct MovieDataDef;
struct LoadTaskData;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* m38; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x18];
    MovieDataDef* m18; // +0x18
};

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* m40; // +0x40
};

struct LoadTaskData
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* Scaleform_GFx_MovieDefImpl_GetLoadDataHeap(MovieDefImpl* apArg1)
{
    return apArg1->m38->m18->m40->m38;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadDataHeap

// @f4 0x1421faea0  Scaleform/gfx/GFx_MovieDef.h:1364
namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetLoadingFrame {
namespace Scaleform
{
    class MemoryHeap;

    template<class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    template<class T>
    struct ArrayLHStandIn
    {
        T*     Data;
        size_t Size;
        size_t Capacity;
    };

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Lock
    {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };

    namespace GFx
    {
        class MovieDataDef;
        class LoadUpdateSync;

        class ResourceBinding
        {
        public:
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
        };

        class MovieDefImpl
        {
        public:
            class BindTaskData : public RefCountImplCore
            {
            public:
                unsigned GetLoadingFrame() const;

                MemoryHeap*                      pHeap;
                Ptr<MovieDataDef>                pDataDef;
                MovieDefImpl*                    pDefImpl_Unsafe;
                unsigned                         LoadFlags;
                ResourceBinding                  ResourceBinding;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ImportSourceMovies;
                Lock                             ImportSourceLock;
                ArrayLHStandIn<Ptr<MovieDefImpl> > ResourceImports;
                void*                            BoundShapeMeshProviders;
                volatile unsigned                BindState;
                Ptr<LoadUpdateSync>              pBindUpdate;
                volatile unsigned                BindingFrame;
                volatile unsigned long           BytesLoaded;
                volatile bool                    BindingCanceled;
            };
        };

        // src: PC_PDB_2019 0x1421faea0
        unsigned MovieDefImpl::BindTaskData::GetLoadingFrame() const
        {
            return BindingFrame;
        }
    }
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_BindTaskData_GetLoadingFrame

// @f4 0x1421faeb0  Scaleform/gfx/GFx_MovieDef.h:858
namespace ns_Scaleform_GFx_MovieDataDef_GetLoadingFrame {
struct MovieDataDef;
struct LoadTaskData;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* pData; // +0x40
};

struct LoadTaskData
{
    uint8_t pad0[0xe8];
    int me8; // +0xe8
};


int Scaleform_GFx_MovieDataDef_GetLoadingFrame(MovieDataDef* apArg1)
{
    return apArg1->pData->me8;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetLoadingFrame

// @f4 0x1421faec0  Scaleform/gfx/GFx_MovieDef.h:1460
namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadingFrame {
struct MovieDefImpl;
struct BindTaskData;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* m38; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0xf0];
    int BindingFrame; // +0xf0
};


int Scaleform_GFx_MovieDefImpl_GetLoadingFrame(MovieDefImpl* apArg1)
{
    return apArg1->m38->BindingFrame;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetLoadingFrame

// @f4 0x1421faed0  Scaleform/gfx/GFx_MovieDef.cpp:787
uint32_t Scaleform_GFx_MovieDataDef_LoadTaskData_GetMetadata(int64_t self,int64_t pbuff,uint32_t buffSize)
{
  uint32_t value1;

  if (pbuff == 0) {
    return *(uint32_t *)(self + 0xe0);
  }
  value1 = *(uint32_t *)(self + 0xe0);
  if (buffSize < *(uint32_t *)(self + 0xe0)) {
    value1 = buffSize;
  }
  if (*(int64_t *)(self + 0xd8) != 0) {
    memcpy((void *)(pbuff), (const void *)(*(int64_t *)(self + 0xd8)), (size_t)(value1));
  }
  return value1;
}

// @f4 0x1421faf20  Scaleform/gfx/GFx_MovieDef.h:879
uint32_t Scaleform_GFx_MovieDataDef_GetMetadata(int64_t self,int64_t pbuff,uint32_t buffSize)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(self + 0x40);
  if (pbuff == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (buffSize < *(uint32_t *)(value1 + 0xe0)) {
    value2 = buffSize;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(pbuff), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}

// @f4 0x1421faf70  Scaleform/gfx/GFx_MovieDef.h:1490
uint32_t Scaleform_GFx_MovieDefImpl_GetMetadata(int64_t self,int64_t pbuff,uint32_t buffSize)
{
  int64_t value1;
  uint32_t value2;

  value1 = *(int64_t *)(*(int64_t *)(*(int64_t *)(self + 0x38) + 0x18) + 0x40);
  if (pbuff == 0) {
    return *(uint32_t *)(value1 + 0xe0);
  }
  value2 = *(uint32_t *)(value1 + 0xe0);
  if (buffSize < *(uint32_t *)(value1 + 0xe0)) {
    value2 = buffSize;
  }
  if (*(int64_t *)(value1 + 0xd8) != 0) {
    memcpy((void *)(pbuff), (const void *)(*(int64_t *)(value1 + 0xd8)), (size_t)(value2));
  }
  return value2;
}

// @f4 0x1421fafd0  Scaleform/gfx/GFx_MovieDef.h:1430
namespace ns_Scaleform_GFx_MovieDefImpl_GetMovieDataResource {
struct MovieDefImpl;
struct BindTaskData;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* pBindData; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x18];
    void* pDataDef; // +0x18
};


void* Scaleform_GFx_MovieDefImpl_GetMovieDataResource(MovieDefImpl* apArg1)
{
    return apArg1->pBindData->pDataDef;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetMovieDataResource

// @f4 0x1421fb050  Scaleform/gfx/GFx_MovieDef.cpp:2410
namespace ns_Scaleform_GFx_MovieDefImpl_GetNameOfExportedResource {
extern "C" {
extern void (__stdcall* imp_EnterCriticalSection)(void* criticalSection);
extern void (__stdcall* imp_LeaveCriticalSection)(void* criticalSection);
}

namespace Scaleform { namespace GFx { struct ResourceId; struct ExportTable; } }
int64_t Scaleform_HashSetBase_findIndexAlt_ResourceId(const Scaleform::GFx::ExportTable* exportsByResourceId, const Scaleform::GFx::ResourceId& rid);

namespace Scaleform {

struct String {
    void* pData;
};

namespace GFx {

struct ResourceId {
    uint32_t Id;

    ResourceId(const ResourceId& other) : Id(other.Id) {}
};

struct ExportEntry {
    int64_t nextInChain;
    String name;
    ResourceId id;
    uint32_t hashValue;
    uint64_t reserved;
};

struct ExportTable {
    ExportEntry* pTable;
};


struct ResourceLock {
    uint8_t criticalSection[0x28];
};

struct LoadTaskData {
    uint8_t unknown00[0xe4];
    int32_t loadState;
    uint8_t unknownE8[0x60];
    ResourceLock resourceLock;     // 0x148
    uint8_t unknown170[0x18];
    ExportTable exportsByResourceId; // 0x188

    const String* GetNameOfExportedResource(const ResourceId& rid) const
    {
        int64_t index = Scaleform_HashSetBase_findIndexAlt_ResourceId(&exportsByResourceId, rid);
        if (index >= 0) {
            ExportEntry* entry = &exportsByResourceId.pTable[index + 1];
            if (entry) {
                return &entry->name;
            }
        }
        return 0;
    }
};

struct ResourceLocker {
    LoadTaskData* pLockedData;

    void Enter(LoadTaskData* data)
    {
        pLockedData = 0;
        if (data->loadState < 2) {
            pLockedData = data;
            imp_EnterCriticalSection(&data->resourceLock);
        }
    }

    void Leave()
    {
        if (pLockedData) {
            imp_LeaveCriticalSection(&pLockedData->resourceLock);
        }
    }
};

struct MovieDataDef {
    uint8_t unknown00[0x40];
    LoadTaskData* pData;
};

struct MovieDefBindStates {
    uint8_t unknown00[0x18];
    MovieDataDef* pDataDef;
};

struct MovieDefImpl {
    uint8_t unknown00[0x38];
    MovieDefBindStates* pBindData;

    const String* GetNameOfExportedResource(ResourceId rid) const;
};

// src: PC_PDB_2019 0x1421fb050
const String* MovieDefImpl::GetNameOfExportedResource(ResourceId rid) const
{
    ResourceLocker locker;
    locker.Enter(pBindData->pDataDef->pData);
    const String* name = pBindData->pDataDef->pData->GetNameOfExportedResource(rid);
    locker.Leave();
    return name;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetNameOfExportedResource

// @f4 0x1421fb120  Scaleform/gfx/GFx_MovieDef.cpp:1002
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);

namespace Scaleform {

class Lock
{
public:
    void DoLock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }

    uint64_t cs[5];

    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace GFx {

class ExecuteTag;

namespace TimelineDef {
struct Frame
{
    ExecuteTag** pTagPtrList;
    unsigned int TagCount;

    Frame(const Frame& other) : pTagPtrList(other.pTagPtrList), TagCount(other.TagCount) {}
};
}

namespace MovieDataDef {

enum MovieLoadState
{
    LS_Uninitialized,
    LS_LoadingFrames,
    LS_LoadFinished,
    LS_LoadCanceled,
    LS_LoadError
};

class LoadTaskData
{
public:
    TimelineDef::Frame const GetPlaylist(int frameNumber) const;

    uint8_t baseAndHeader[0xe4];
    MovieLoadState LoadState;
    uint8_t loadingFields[0x190 - 0xe8];
    mutable Lock PlaylistLock;
    TimelineDef::Frame* PlaylistData;
    uint64_t PlaylistSize;
    uint64_t PlaylistPolicy;
};

// src: PC_PDB_2019 0x1421fb120
TimelineDef::Frame const LoadTaskData::GetPlaylist(int frameNumber) const
{
    if (LoadState >= LS_LoadFinished)
        return PlaylistData[frameNumber];
    Lock::Locker guard(&PlaylistLock);
    return PlaylistData[frameNumber];
}

}
}
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist

// @f4 0x1421fb1c0  Scaleform/gfx/GFx_MovieDef.h:923
namespace ns_Scaleform_GFx_MovieDataDef_GetPlaylist {
struct MovieDataDef;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist(void*, void*);

void* Scaleform_GFx_MovieDataDef_GetPlaylist(MovieDataDef* apArg1, void* apArg2)
{
    Scaleform_GFx_MovieDataDef_LoadTaskData_GetPlaylist(apArg1->m40, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetPlaylist

// @f4 0x1421fb2c0  Scaleform/gfx/GFx_CharacterDef.h:134
namespace ns_Scaleform_GFx_CharacterDef_GetRectBoundsLocal {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object* Scaleform_GFx_CharacterDef_GetRectBoundsLocal(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    apArg2->m8 = 0;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_GetRectBoundsLocal

// @f4 0x1421fb2d0  Scaleform/gfx/GFx_MovieDef.h:1134
namespace ns_Scaleform_GFx_LoadStates_GetRelativePath {
namespace Scaleform {

class String {
public:
    void* pData;
};

namespace GFx {

class LoadStates {
public:
    const String& GetRelativePath() const;   // src: PC_PDB_2019 0x1421fb2d0
private:
    char reserved[0x68];
    String RelativePath;
};

const String& LoadStates::GetRelativePath() const {
    return RelativePath;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoadStates_GetRelativePath

// @f4 0x1421fb5e0  Scaleform/gfx/GFx_MovieDef.h:947
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceHeap {
struct MovieDataDef;
struct Object2;

struct MovieDataDef
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x38];
    void* m38; // +0x38
};


void* Scaleform_GFx_MovieDataDef_GetResourceHeap(MovieDataDef* apArg1)
{
    return apArg1->m20->m38;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceHeap

// @f4 0x1421fb5f0  Scaleform/gfx/GFx_Resource.h:490
namespace ns_Scaleform_GFx_ResourceReport_GetResourceHeap {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ResourceReport_GetResourceHeap();
};

int BGSActionData::Scaleform_GFx_ResourceReport_GetResourceHeap() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ResourceReport_GetResourceHeap

// @f4 0x1421fb600  Scaleform/gfx/GFx_MovieDef.cpp:1159
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceName {
// addr: 0x1421fb600
// src: reasoned from disassembly and shared symbol map

namespace Scaleform {

    const char* GetShortFilename(const char* name);

    union DataDescUnion {
        void* pData;
        unsigned __int64 HeapTypeBits;
    };

    struct DataDesc {
        char pad[0xc];
        char Data[1];
    };

    class String final {
    public:
        String(const char* text);

        inline DataDesc* GetData() const
        {
            DataDescUnion u;
            u.pData = pData;
            u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)3);
            return (DataDesc*)u.pData;
        }

        const char* ToCStr() const { return GetData()->Data; }

        void* pData;
    };

    namespace GFx {

        struct LoadTaskData {
            const char* GetFileURL() const { return FileURL.ToCStr(); }

            char pad[0x48];
            String FileURL;
        };

        class MovieDataDef {
        public:
            virtual String Scaleform_GFx_MovieDataDef_GetResourceName() const;
            const char* GetFileURL() const { return pData->GetFileURL(); }

            char pad[0x18];
            LoadTaskData* pData;
        };

        String MovieDataDef::Scaleform_GFx_MovieDataDef_GetResourceName() const
        {
            return String(GetShortFilename(GetFileURL()));
        }

    }

}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceName

// @f4 0x1421fb640  Scaleform/gfx/GFx_Resource.h:489
namespace ns_Scaleform_GFx_ResourceReport_GetResourceName {
void Scaleform_String_ctor_SF_String_2(void*, void*);

void* Scaleform_GFx_ResourceReport_GetResourceName(void* apArg1, void* apArg2)
{
    Scaleform_String_ctor_SF_String_2(apArg2, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_ResourceReport_GetResourceName

// @f4 0x1421fb660  Scaleform/gfx/GFx_MovieDef.h:945
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceReport {
struct MovieDataDef;

struct MovieDataDef
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


void* Scaleform_GFx_MovieDataDef_GetResourceReport(MovieDataDef* apArg1)
{
    if (apArg1 != 0)
    {
        return &apArg1->m20;
    }
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceReport

// @f4 0x1421fb670  Scaleform/gfx/GFx_MovieDef.h:942
namespace ns_Scaleform_GFx_MovieDataDef_GetResourceTypeCode {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int GetResourceTypeCode() const; };
// src: PC_PDB_2019 0x1421fb670
unsigned int MovieDefImpl::GetResourceTypeCode() const { return 0x8000; }
} }
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetResourceTypeCode

// @f4 0x1421fb680  Scaleform/gfx/GFx_MovieDef.h:1567
namespace ns_Scaleform_GFx_MovieDefImpl_GetResourceTypeCode {
namespace Scaleform { namespace GFx {
class MovieDefImpl { public: virtual unsigned int GetResourceTypeCode() const; };
// src: PC_PDB_2019 0x1421fb680
unsigned int MovieDefImpl::GetResourceTypeCode() const { return 0x300; }
} }
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetResourceTypeCode

// @f4 0x1421fb690  Scaleform/gfx/GFx_Resource.h:470
namespace ns_Scaleform_GFx_Resource_GetResourceUse {
struct Resource;

struct Resource
{
    virtual void vf0();
    virtual void GetKey();
    virtual unsigned char GetResourceTypeCode();
    int GetResourceUse();
};


int Resource::GetResourceUse()
{
    return GetResourceTypeCode();
}
}   // namespace ns_Scaleform_GFx_Resource_GetResourceUse

// @f4 0x1421fb6b0  Scaleform/gfx/GFx_MovieDef.h:859
namespace ns_Scaleform_GFx_MovieDataDef_GetSWFFlags {
struct MovieDataDef;
struct LoadTaskData;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* pData; // +0x40
};

struct LoadTaskData
{
    uint8_t pad0[0x78];
    int Header_SWFFlags; // +0x78
};


int Scaleform_GFx_MovieDataDef_GetSWFFlags(MovieDataDef* apArg1)
{
    return apArg1->pData->Header_SWFFlags;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetSWFFlags

// @f4 0x1421fb6c0  Scaleform/gfx/GFx_MovieDef.h:1456
namespace ns_Scaleform_GFx_MovieDefImpl_GetSWFFlags {
struct MovieDefImpl;
struct BindTaskData;
struct MovieDataDef;

struct MovieDefImpl
{
    uint8_t pad0[0x38];
    BindTaskData* m38; // +0x38
};

struct BindTaskData
{
    uint8_t pad0[0x18];
    MovieDataDef* pDataDef; // +0x18
};

struct MovieDataDef
{
    virtual void vf0();
    virtual void GetKey();
    virtual void GetResourceTypeCode();
    virtual void GetResourceReport();
    virtual void GetType();
    virtual void Display();
    virtual void DefPointTestLocal();
    virtual void GetBoundsLocal();
    virtual void GetRectBoundsLocal();
    virtual void GetVersion();
    virtual void GetFrameCount();
    virtual void GetPlaylist();
    virtual void GetInitActions();
    virtual void GetLabeledFrame();
    virtual void GetFrameLabel();
    virtual void GetFrameLabels();
    virtual void GetLoadingFrame();
    virtual void GetSWFFlags();
};


void Scaleform_GFx_MovieDefImpl_GetSWFFlags(MovieDefImpl* apArg1)
{
    apArg1->m38->pDataDef->GetSWFFlags();
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetSWFFlags

// @f4 0x1421fb6e0  Scaleform/gfx/GFx_MovieDef.cpp:992
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef {
struct SceneInfo
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    SceneInfo* entries;
    uint64_t count;
};

struct LoadTaskData
{
    uint8_t unknown000[0x200];
    ArrayData* Scenes_pObject;
    SceneInfo* GetScene(uint64_t index);
};

SceneInfo* LoadTaskData::GetScene(uint64_t index)
{
    ArrayData* data = Scenes_pObject;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef

// @f4 0x1421fb700  Scaleform/gfx/GFx_MovieDef.cpp:973
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef_2 {
struct SceneInfo
{
    uint8_t unknown000[0x38];
};

struct ArrayData
{
    SceneInfo* entries;
    uint64_t count;
};

struct LoadTaskData
{
    uint8_t unknown000[0x200];
    ArrayData* Scenes_pObject;
    SceneInfo* GetScene(uint64_t index);
};

SceneInfo* LoadTaskData::GetScene(uint64_t index)
{
    ArrayData* data = Scenes_pObject;
    if (data != NULL && index < data->count)
        return data->entries + index;
    return NULL;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScene_GFx_MovieDef_2

// @f4 0x1421fb720  Scaleform/gfx/GFx_MovieDef.cpp:997
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef {
struct LoadTaskData;
struct Object2;
struct Object3;

struct LoadTaskData
{
    uint8_t pad0[0x200];
    Object2* Scenes_pObject; // +0x200
    void* GetScenes(Object3* apArg2);
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* LoadTaskData::GetScenes(Object3* count)
{
    if (Scenes_pObject != 0)
    {
        count->m0 = Scenes_pObject->m8;
        return Scenes_pObject->m0;
    }
    count->m0 = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef

// @f4 0x1421fb750  Scaleform/gfx/GFx_MovieDef.cpp:980
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef_2 {
struct LoadTaskData;
struct Object2;
struct Object3;

struct LoadTaskData
{
    uint8_t pad0[0x200];
    Object2* Scenes_pObject; // +0x200
    void* GetScenes(Object3* apArg2);
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void* LoadTaskData::GetScenes(Object3* count)
{
    if (Scenes_pObject != 0)
    {
        count->m0 = Scenes_pObject->m8;
        return Scenes_pObject->m0;
    }
    count->m0 = 0;
    return 0;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef_2

// @f4 0x1421fb8f0  Scaleform/gfx/GFx_MovieDef.h:1486
namespace ns_Scaleform_GFx_MovieDefImpl_GetStateBagImpl {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace GFx {

class StateBag
{
public:
    uint8_t unknown000[0x10];
};

class StateBagBase
{
public:
    uint8_t unknown000[0x10];
};

class StateBagImpl : public StateBagBase, public StateBag
{
};

class MovieDef
{
public:
    uint8_t unknown000[8];
};

class MovieDefImpl : public MovieDef
{
public:
    StateBagImpl* pStateBag;
};

}
}

Scaleform::GFx::StateBag* Scaleform_GFx_MovieDefImpl_GetStateBagImpl(const Scaleform::GFx::MovieDefImpl* object)
{
    Scaleform::GFx::StateBagImpl* stateBag = object->pStateBag;
    if (stateBag != NULL)
        return stateBag;
    return NULL;
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetStateBagImpl

// @f4 0x1421fb900  Scaleform/gfx/GFx_MovieDef.h:948
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_MovieDataDef_GetStats() {
}

// @f4 0x1421fb910  Scaleform/gfx/GFx_Resource.h:491
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ResourceReport_GetStats() {
}

// @f4 0x1421fb920  Scaleform/gfx/GFx_ShapeSwf.h:179
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyle() {
}

// @f4 0x1421fb930  Scaleform/gfx/GFx_ShapeSwf.h:168
namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount();
};

int BGSActionData::Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_ConstShapeNoStyles_GetStrokeStyleCount

// @f4 0x1421fb940  Scaleform/gfx/GFx_MovieDef.h:804
int Scaleform_GFx_MovieDataDef_GetType()
{
    return 2;
}

// @f4 0x1421fb950  Scaleform/gfx/GFx_CharacterDef.h:137
namespace ns_Scaleform_GFx_CharacterDef_GetVersion {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_CharacterDef_GetVersion();
};

int BGSActionData::Scaleform_GFx_CharacterDef_GetVersion() {
    return 0;
}
}   // namespace ns_Scaleform_GFx_CharacterDef_GetVersion

// @f4 0x1421fb960  Scaleform/gfx/GFx_MovieDef.h:857
namespace ns_Scaleform_GFx_MovieDataDef_GetVersion {
struct MovieDataDef;
struct LoadTaskData;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* pData; // +0x40
};

struct LoadTaskData
{
    uint8_t pad0[0x54];
    int Header_Version; // +0x54
};


int Scaleform_GFx_MovieDataDef_GetVersion(MovieDataDef* apArg1)
{
    return apArg1->pData->Header_Version;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetVersion

// @f4 0x1421fb970  Scaleform/gfx/GFx_MovieDef.h:1455
namespace ns_Scaleform_GFx_MovieDefImpl_GetVersion {
struct MovieDataDef
{
    void** vtable;
};

struct BindTaskData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pHeap;
    MovieDataDef* pDataDef;
};

struct MovieDefImpl
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pLib;
    uint64_t unk18;
    uint64_t pStateBag;
    uint64_t pLoaderImpl;
    uint64_t pBindStates;
    BindTaskData* pBindData;
};

void Scaleform_GFx_MovieDefImpl_GetVersion(MovieDefImpl* outer)
{
    MovieDataDef* inner = outer->pBindData->pDataDef;
    ((void (*)(MovieDataDef*))inner->vtable[9])(inner);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetVersion

// @f4 0x1421fb980  Scaleform/gfx/GFx_MovieDef.h:855
namespace ns_Scaleform_GFx_MovieDataDef_GetWidth {
extern float real_3d4ccccd;

struct LoadTaskData
{
    char pad00[0x60];
    float Header_FrameRect_x1;
    char pad64[4];
    float Header_FrameRect_x2;
};

struct MovieDataDef
{
    char pad00[0x40];
    LoadTaskData* pData;
    float GetWidth();
};

float MovieDataDef::GetWidth()
{
    LoadTaskData* inner = pData;
    return ceilf((inner->Header_FrameRect_x2 - inner->Header_FrameRect_x1) * real_3d4ccccd);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_GetWidth

// @f4 0x1421fb9a0  Scaleform/gfx/GFx_MovieDef.h:1453
namespace ns_Scaleform_GFx_MovieDefImpl_GetWidth {
struct LoadTaskData
{
    char pad00[0x60];
    float Header_FrameRect_x1;
    char pad64[4];
    float Header_FrameRect_x2;
};

struct MovieDataDef
{
    char pad00[0x40];
    LoadTaskData* pData;
};

struct BindTaskData
{
    char pad00[0x18];
    MovieDataDef* pDataDef;
};

struct MovieDefImpl
{
    char pad00[0x38];
    BindTaskData* pBindData;
};

extern float real_3d4ccccd;

float Scaleform_GFx_MovieDefImpl_GetWidth(MovieDefImpl* outer)
{
    LoadTaskData* inner = outer->pBindData->pDataDef->pData;
    float span = inner->Header_FrameRect_x2 - inner->Header_FrameRect_x1;
    return ceilf(span * real_3d4ccccd);
}
}   // namespace ns_Scaleform_GFx_MovieDefImpl_GetWidth

// @f4 0x1421fb9d0  Scaleform/gfx/GFx_MovieDef.h:757
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_HasInitActions {
struct LoadTaskData;

struct LoadTaskData
{
    uint8_t pad0[0x1e8];
    int InitActionsCnt; // +0x1e8
    bool HasInitActions();
};


bool LoadTaskData::HasInitActions()
{
    return (InitActionsCnt > 0);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_HasInitActions

// @f4 0x1421fb9e0  Scaleform/gfx/GFx_MovieDef.h:925
namespace ns_Scaleform_GFx_MovieDataDef_HasInitActions {
struct MovieDataDef;
struct LoadTaskData;

struct MovieDataDef
{
    uint8_t pad0[0x40];
    LoadTaskData* pData; // +0x40
    bool HasInitActions();
};

struct LoadTaskData
{
    uint8_t pad0[0x1e8];
    int InitActionsCnt; // +0x1e8
};


bool MovieDataDef::HasInitActions()
{
    return (pData->InitActionsCnt > 0);
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_HasInitActions

// @f4 0x1421fb9f0  Scaleform/gfx/GFx_PlayerImpl.h:598
struct MovieImpl;
struct ASMovieRootBase;

struct MovieImpl
{
    uint8_t pad0[0x18];
    ASMovieRootBase* pASMovieRoot; // +0x18
    void Init();
};

struct ASMovieRootBase
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void MovieImpl::Init()
{
    pASMovieRoot->vf17();
}

// @f4 0x1421fba00  Scaleform/gfx/GFx_ButtonDef.h:134
// Empty stub: returns immediately without touching any state.
void Scaleform_GFx_ButtonDef_InitEmptyButtonDef() {
}

// @f4 0x1421fba10  Scaleform/gfx/GFx_MovieDef.cpp:373
namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_InitEmptyMovieDef {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void Scaleform_ArrayData_Resize_TimelineDef_Frame(uint64_t, uint64_t);
extern void Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_MovieDataDef_LoadTaskData_InitEmptyMovieDef(int64_t self)
{
  EnterCriticalSection((void *)(self + 400));
  Scaleform_ArrayData_Resize_TimelineDef_Frame((uint64_t)(self + 0x1b8), (uint64_t)(*(uint32_t *)(self + 0x74)));
  Scaleform_ArrayData_Resize_TimelineDef_Frame((uint64_t)(self + 0x1d0), (uint64_t)(*(uint32_t *)(self + 0x74)));
  *(uint32_t *)(self + 0x1e8) = 0;
  LeaveCriticalSection((void *)(self + 400));
  Scaleform_GFx_MovieDataDef_LoadTaskData_UpdateLoadState((uint64_t)(self), (uint64_t)(*(uint32_t *)(self + 0x74)), (uint64_t)(2));
  return;
}
}   // namespace ns_Scaleform_GFx_MovieDataDef_LoadTaskData_InitEmptyMovieDef

// @f4 0x1421fbf40  Scaleform/gfx/GFx_MovieDef.cpp:1129
namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_KeyEquals {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {

class GFxResourceKey
{
public:
    void* pKeyInterface;
    void* pKeyData;
};

// A string handle whose payload sits at +0xc behind two tag bits.
class String
{
public:
    const char* ToCStr() const
    {
        return (const char*)(((uintptr_t)pData & ~(uintptr_t)3) + 0xc);
    }

    const void* pData;
};

struct FileKey
{
    void* pUnk00;      // +0x00
    void* pUnk08;      // +0x08
    String Filename;   // +0x10
    uint64_t fileSize; // +0x18
    uint64_t unk20;    // +0x20
    uint64_t modTime;  // +0x28
};

class GFxMovieDataDefFileKeyInterface
{
public:
    bool KeyEquals(const FileKey* pkey, const GFxResourceKey& key) const;
};

bool GFxMovieDataDefFileKeyInterface::KeyEquals(const FileKey* hdata, const GFxResourceKey& other) const
{
    if (this != other.pKeyInterface)
        return false;
    const FileKey* pother = (const FileKey*)other.pKeyData;
    return hdata->fileSize == pother->fileSize &&
           hdata->modTime == pother->modTime &&
           hdata->unk20 == pother->unk20 &&
           strcmp(hdata->Filename.ToCStr(), pother->Filename.ToCStr()) == 0;
}

}
}
}   // namespace ns_Scaleform_GFx_GFxMovieDataDefFileKeyInterface_KeyEquals

// @f4 0x1421fbfb0  Scaleform/gfx/GFx_MovieDef.cpp:2313
namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_KeyEquals {
struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct ResourceKey {
    void* pKeyInterface;
    Node* hKeyData;
};

static inline bool InnerEqual(const Node* a, const Node* b)
{
    return a->unk10 == b->unk10
        && a->unk18 == b->unk18
        && a->unk20 == b->unk20
        && a->unk30 == b->unk30
        && a->unk38 == b->unk38
        && a->unk40 == b->unk40
        && a->unk48 == b->unk48;
}

bool Scaleform_GFx_GFxMovieDefImplKeyInterface_KeyEquals(void* key, Node* hdata, ResourceKey* other)
{
    if (key != other->pKeyInterface)
        return false;

    Node* node = other->hKeyData;
    return hdata->unk10 == node->unk10
        && InnerEqual((Node*)hdata->unk18, (Node*)node->unk18);
}
}   // namespace ns_Scaleform_GFx_GFxMovieDefImplKeyInterface_KeyEquals

// @f4 0x1421fc020  Scaleform/kernel/SF_Atomic.h:722
// Scaleform_AtomicOps_unsigned_int_Load_Acquire: reads a 32-bit value at the object's first field and
// returns it.
int Scaleform_AtomicOps_unsigned_int_Load_Acquire(int* self)
{
    return *self;
}

// @f4 0x1421fc030  Scaleform/kernel/SF_Atomic.h:722
struct Obj
{
    void* f;
};

void* Scaleform_AtomicOps_Scaleform_GFx_FontDataUseNode_Load_Acquire(Obj* p)
{
    return p->f;
}
