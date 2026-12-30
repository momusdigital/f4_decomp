// Functions of Havok/common/serialize/data/util/hkDataObjectUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkDataObject.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkPackfileData.h"
#include "types/hkClass.h"

// @f4 0x1417dbb30  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:474
namespace ns_hkDataObjectUtil_toObjectWithRegistry {
class hkObjectResource;
class hkTypeInfoRegistry;


// Copier (hkDataObjectUtil.cpp): turns an hkDataObject tree into native objects.
struct Copier
{
	__forceinline Copier(const hkClassNameRegistry* classReg, hkBool32 destroyOnCopy)
		: m_doneObjectIndex(-1), m_classReg(classReg), m_vtableReg(0), m_pass(1), m_destroyOnCopy(destroyOnCopy)
	{
	}
	~Copier();

	hkObjectResource* toObject(const hkDataObject& src, const hkTypeInfoRegistry* typeReg);

	hkArray<void*> m_allocations;
	hkArray<void*> m_pendingObjects;
	hkPointerMap<const void*, void*> m_copyFromOriginal;
	int m_doneObjectIndex;
	hkPointerMap<const void*, int> m_classIndexFromName;
	hkArray<void*> m_exports;
	hkArray<void*> m_imports;
	hkRefPtr<const hkClassNameRegistry> m_classReg;
	hkPackfileData* m_vtableReg;
	int m_pass;
	hkBool32 m_destroyOnCopy;
};

// Havok 2014.1 hkDataObjectUtil.h
namespace hkDataObjectUtil
{
	hkObjectResource* __cdecl toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy);
}

// src: PC_PDB_2019 0x1417dbb30
hkObjectResource* __cdecl hkDataObjectUtil::toObjectWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg, const hkTypeInfoRegistry* typeReg, hkBool32 destroyOnCopy)
{
	Copier copier(classReg, destroyOnCopy);
	return copier.toObject(src, typeReg);
}
}   // namespace ns_hkDataObjectUtil_toObjectWithRegistry

// @f4 0x1417dbe90  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:698
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDataObjectUtil_getExtraStorageSize {
// src: Havok 2014 SDK Common/Serialize/Data/Util/hkDataObjectUtil.h (declaration), hkDataObject.inl, hkDataObjectImpl.h, hkBaseDefs.h:372 (HK_NEXT_MULTIPLE_OF), hkRelArrayUtil.h:42; shape and class layouts from PDB (PC_PDB_2019 1.10.155)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataObject_Value;
class hkDataArray;



// hkDataObjectImpl.h:23-52
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const { ++m_count; }
    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
    void addExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
        addReference();
    }
    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        removeReference();
    }
    mutable unsigned int m_memSizeAndExternalCount;   // 0x8
    mutable int m_count;                              // 0xc
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void* getType() const = 0;                // slot 1
    virtual void clear() = 0;                         // slot 2
    virtual void reserve(int n) = 0;                  // slot 3
    virtual void setSize(int size) = 0;               // slot 4
    virtual int getSize() const = 0;                  // slot 5 (+0x28)
};

// hkDataObject.h: hkDataObject_Value
class hkDataObject_Value
{
public:
    hkDataArray asArray() const;
    hkDataObjectImpl* m_impl;
    hkDataObject_MemberHandle m_handle;
};

class hkDataArray
{
public:
    explicit hkDataArray(hkDataArrayImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    ~hkDataArray()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }
    int getSize() const { return m_impl->getSize(); }
    hkDataArrayImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void getHandle();
    virtual void getClass();
    virtual hkDataObject_Value accessByName(const char* name) = 0;   // slot 3 (+0x18)
    virtual void hasMember();
    virtual void getMemberIterator();
    virtual void isValid();
    virtual void getNextMember();
    virtual void getMemberName();
    virtual void getMemberValue();
    virtual hkDataArrayImpl* asArray(hkDataObject_MemberHandle handle) = 0;   // slot 10 (+0x50)
};

inline hkDataArray hkDataObject_Value::asArray() const
{
    return hkDataArray(m_impl->asArray(m_handle));
}

class hkDataObject
{
public:
    hkDataObject_Value operator[](const char* name) const { return m_impl->accessByName(name); }
    hkDataObjectImpl* m_impl;
};

// HK_NEXT_MULTIPLE_OF (hkBaseDefs.h:372) written out at its one use below

namespace hkRelArrayUtil { enum { RELARRAY_ALIGNMENT = 16 }; }   // hkRelArrayUtil.h:42 (HK_REAL_ALIGNMENT)

namespace hkDataObjectUtil
{
    int getExtraStorageSize(const hkClass* klass, const hkDataObject& obj);
}

int hkDataObjectUtil::getExtraStorageSize(const hkClass* klass, const hkDataObject& obj)
{
    int totalReturn = 0;
    for (int i = 0; i < klass->getNumMembers(); i++)
    {
        const hkClassMember& member = klass->getMember(i);
        if (member.getType() == hkClassMember::TYPE_RELARRAY)
        {
            hkDataArray objArray(obj[member.getName()].asArray());
            totalReturn += ( ((objArray.getSize() * member.getArrayMemberSize()) + ((hkRelArrayUtil::RELARRAY_ALIGNMENT)-1)) & (~((hkRelArrayUtil::RELARRAY_ALIGNMENT)+(objArray.getSize() * member.getArrayMemberSize())*0-1)) );
        }
    }
    return totalReturn;
}
}   // namespace ns_hkDataObjectUtil_getExtraStorageSize
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417dc3e0  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:104
namespace ns_Copier_ctor {


template <class K, class V>
class hkSerializeMultiMap
{
public:
    hkSerializeMultiMap() : m_freeChainStart(-1) {}

    hkArray<V> m_valueChain;
    hkMap<K, int> m_indexMap;
    int m_freeChainStart;
};

struct Copier
{
    struct PointerPatch
    {
        void* a;
        void* b;
    };
    struct LiveObjectInfo
    {
        void* a;
    };

    Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy);

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch> m_pointerPatchesFromHandle;
    hkMap<hkDataObject_Handle, LiveObjectInfo> m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    unsigned int m_allocatedOnHeap;
    unsigned int m_destroyOnCopy;
};

// src: PC_PDB_2019 0x1417dc3e0
Copier::Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy)
    : m_classReg(creg), m_allocatedOnHeap(allocatedOnHeap), m_destroyOnCopy(destroyOnCopy)
{
}
}   // namespace ns_Copier_ctor

// @f4 0x1417dd550  Havok/common/serialize/data/util/hkDataObjectUtil.cpp:338
namespace ns_Copier_deepCopyToNative {
struct hkDataObject_Handle {
    void *p0, *p1;
    hkDataObject_Handle() : p0(0), p1(0) {}
};
class hkDataWorld;
class hkDataRefCounted {
public:
    virtual ~hkDataRefCounted();
    unsigned short m_externalCount, m_memSize;
    int m_count;
    void removeExternalReference() {
        --m_externalCount;
        if (!--m_count) delete this;
    }
};
class hkDataClassImpl : public hkDataRefCounted {
public:
    virtual const hkDataWorld *getWorld() const = 0;
};
class hkDataObjectImpl : public hkDataRefCounted {
public:
    virtual hkDataObject_Handle getHandle() const = 0;
    virtual const hkDataClassImpl *getClass() const = 0;
    virtual void member3() = 0;
    virtual void member4() = 0;
    virtual void member5() = 0;
    virtual void member6() = 0;
    virtual void member7() = 0;
    virtual void member8() = 0;
    virtual void member9() = 0;
    virtual void member10() = 0;
    virtual void member11() = 0;
    virtual void member12() = 0;
    virtual void member13() = 0;
    virtual void member14() = 0;
    virtual void member15() = 0;
    virtual void member16() = 0;
    virtual void member17() = 0;
    virtual void member18() = 0;
    virtual void member19() = 0;
    virtual void member20() = 0;
    virtual void member21() = 0;
    virtual void member22() = 0;
    virtual void member23() = 0;
    virtual void member24() = 0;
    virtual void member25() = 0;
    virtual void member26() = 0;
    virtual void member27() = 0;
    virtual void destroyMembers() = 0;
};
class hkDataObject {
public:
    hkDataObjectImpl *m_impl;
    ~hkDataObject() { if (m_impl) m_impl->removeExternalReference(); }
    hkDataObject_Handle getHandle() const {
        hkDataObject_Handle none;
        return m_impl ? m_impl->getHandle() : none;
    }
};
class hkDataWorld : public hkReferencedObject {
public:
    virtual void newClass() = 0;
    virtual void newObject() = 0;
    virtual void newArray() = 0;
    virtual void getType() = 0;
    virtual void getContents() = 0;
    virtual void findAllClasses() = 0;
    virtual void findClass() = 0;
    virtual hkDataObject findObject(const hkDataObject_Handle &) const = 0;
};

class hkClassNameRegistry;
class hkDataObjectToNative {
public:
    struct CopyInfoOut {
        struct Patch { hkDataObject_Handle handle; void* addr; hkBool isVariant, isOwning; };
        struct Allocation { void* m_object; int m_size; };
        hkArray<Patch, hkContainerTempAllocator> m_patches;
        hkArray<Allocation, hkContainerTempAllocator> m_allocations;
    };
    hkDataObjectToNative(void* classReg, int flags) : m_classReg(classReg), m_flags(flags) {}
    hkVariant allocateObject(const hkDataObject& obj, CopyInfoOut& info);
    hkResult fillNativeMembers(void* dst, const hkDataObject& src, CopyInfoOut& info);
private:
    void* m_classReg;
    int m_flags;
};

extern void hkSerializeMultiMap_clear_hkDataObject_Handle(void *self);
extern void hkMapBase_clear_Copier(void *self);

struct Copier {
    struct PointerPatch { void* m_addr; hkBool m_isVariant, m_isOwning; };
    struct LiveObjectInfo { hkVariant m_variant; int m_refCount, m_size; };
    struct Pending { PointerPatch value; int next; };
    struct LivePair { hkDataObject_Handle key; LiveObjectInfo value; };
    hkArray<hkDataObject_Handle> m_todos;
    struct { Pending* nodes; char index[32]; } m_pointerPatchesFromHandle;
    struct { LivePair* entries; int size, mask; } m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    void* m_classReg;
    hkPackfileData* m_trackedData;
    unsigned m_allocatedOnHeap, m_destroyOnCopy;
    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
    void markAsDone(const hkDataObject_Handle& handle, hkVariant& v, int objectSize);
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& info);
    hkVariant deepCopyToNative(const hkDataObject& obj);
};

// src: PC_PDB_2019 0x1417dd550
hkVariant Copier::deepCopyToNative(const hkDataObject& topObj) {
    const hkDataWorld* world = topObj.m_impl->getClass()->getWorld();
    hkDataObjectToNative::CopyInfoOut infoOut;
    hkDataObjectToNative copyToNative(m_classReg, m_allocatedOnHeap);
    infoOut.m_patches.reserve(32);
    hkVariant contents = {0, 0};
    {
        PointerPatch patch = {&contents, true, true};
        resolvePointer(patch, topObj.getHandle());
    }
    while (m_todos.getSize()) {
        hkDataObject_Handle curItem = m_todos.back();
        if (!curItem.p0) {
            m_todos.popBack();
            m_copyStack.popBack();
            continue;
        }
        m_copyStack.pushBack(curItem);
        m_todos.back() = hkDataObject_Handle();
        hkDataObject dataObj = world->findObject(curItem);
        hkVariant native = copyToNative.allocateObject(dataObj, infoOut);
        if (!native.m_object) {
            hkSerializeMultiMap_clear_hkDataObject_Handle(&m_pointerPatchesFromHandle);
            m_todos.clear();
            hkMapBase_clear_Copier(&m_liveInfoFromHandle);
            hkVariant none = {0, 0};
            return none;
        }
        int size = -1;
        hkDataObjectToNative::CopyInfoOut::Allocation& last = infoOut.m_allocations[infoOut.m_allocations.getSize() - 1];
        if (last.m_object == native.m_object) size = last.m_size;
        markAsDone(curItem, native, size);
        copyToNative.fillNativeMembers(native.m_object, dataObj, infoOut);
        if (processPointersAndAllocations(infoOut) != HK_SUCCESS) {
            hkSerializeMultiMap_clear_hkDataObject_Handle(&m_pointerPatchesFromHandle);
            m_todos.clear();
            hkMapBase_clear_Copier(&m_liveInfoFromHandle);
            hkVariant none = {0, 0};
            return none;
        }
        infoOut.m_allocations.clear();
        infoOut.m_patches.clear();
        if (m_destroyOnCopy) dataObj.m_impl->destroyMembers();
    }
    return contents;
}
}   // namespace ns_Copier_deepCopyToNative
