// src: rebuilt from the listing and PDB layouts; hkDataRefCounted from Havok 2014 SDK Common/Serialize/Data/hkDataObjectImpl.h:23-71 (fields/ctor), hkDataWorld virtual order from hkDataObject.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"
#include "shared/hkDataClass.h"
#include "shared/hkDataObject.h"

class hkDataClassImpl;
class hkDataObjectImpl;
class hkDataWorld;
class hkDataWorldNative;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    hkDataRefCounted() : m_memSizeAndExternalCount(0xffff0000), m_count(0) {}
    mutable hkUint32 m_memSizeAndExternalCount;
    mutable hkInt32 m_count;
};

class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const { return 0; }
};

class hkDataWorld : public hkReferencedObject
{
public:
    virtual void newClass() = 0;
    virtual void newObject() const = 0;
    virtual void newArray() const = 0;
    virtual void getType() const = 0;
    virtual void getContents() const = 0;
    virtual void findAllClasses() const = 0;
    virtual void findClass() const = 0;
    virtual void findObject() const = 0;
    virtual void getTypeManager() = 0;
    virtual void renameClass();
    virtual void removeClass();
    virtual void setClassVersion();
    virtual void setClassParent();
    virtual void addClassMember();
    virtual void setClassMemberDefault();
    virtual void renameClassMember();
    virtual void removeClassMember();
    virtual void findObjectsByBaseClass() const;
    virtual void findObjectsByExactClass() const;
    virtual void castObject();
    virtual void copyClassFromWorld();
};

class hkDataWorldNative : public hkDataWorld
{
public:
    virtual void* getTypeFromMemberType(hkClassMember::Type mtype, hkClassMember::Type stype, const hkClass* klass, int count) throw();
};

class hkDataArrayNative : public hkDataArrayImpl
{
public:
    hkDataArrayNative(hkDataWorldNative* world, void* address, int arraySize, int elementStride,
                      hkClassMember::Type type, hkClassMember::Type subType, const hkClass* klass, int tupleCount) throw()
        : m_world(world), m_address(address), m_arraySize(arraySize), m_elementStride(elementStride),
          m_nativeType(type), m_nativeSubType(subType), m_class(klass), m_tupleCount(tupleCount), m_arrayObject(0)
    {
        m_dataType = world->getTypeFromMemberType(type, subType, klass, tupleCount);
    }
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const;

    typedef void hkTypeManager_Type;
    hkDataWorldNative* m_world;   // 0x10
    void* m_address;   // 0x18
    int m_arraySize;   // 0x20
    int m_elementStride;   // 0x24
    hkClassMember::Type m_nativeType;   // 0x28
    hkClassMember::Type m_nativeSubType;   // 0x2c
    const hkClass* m_class;   // 0x30
    hkTypeManager_Type* m_dataType;   // 0x38
    int m_tupleCount;   // 0x40
    void* m_arrayObject;   // 0x48
    void* operator new(size_t n) throw() { return hkMemoryRouter::getInstance().heap().blockAlloc((int)n); }
};

hkDataArrayImpl* hkDataArrayNative::swizzleObjectMember(const char* name) const
{
    const hkClassMember* mem = m_class->getMemberByName(name);
    void* addr = (char*)m_address + mem->getOffset();
    hkClassMember::Type type = mem->getType();
    return new hkDataArrayNative(m_world, addr, m_arraySize, m_elementStride, type, mem->getSubType(), mem->getClass(), mem->getCstyleArraySize());
}
