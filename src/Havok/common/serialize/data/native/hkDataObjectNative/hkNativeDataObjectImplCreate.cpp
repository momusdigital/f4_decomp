#include "hkPlanarPrelude.h"
#include "types/hkClass.h"
#include "types/hkDataClassNative.h"



class hkDataWorldNative {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void newClass() = 0;
    virtual void newObject() = 0;
    virtual void newArray() = 0;
    virtual void getType() = 0;
    virtual void getContents() = 0;
    virtual void findAllClasses() = 0;
    virtual hkDataClassNative* findClass(const char* name) const = 0;
};

extern int hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkClassAccessor {
public:
    void* m_ptr[2];
    hkClassAccessor(hkVariant& v);
};

class hkDataObjectImpl : public hkBaseObject {
public:
    static void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    static void operator delete(void* p, size_t nbytes) {
        hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes));
    }
    hkUint32 m_memSizeAndRefCount;
    int m_externalCount;
    hkDataObjectImpl() : m_memSizeAndRefCount(0xffff0000), m_externalCount(0) {}
};

class hkDataObjectNative : public hkDataObjectImpl {
public:
    hkClassAccessor m_accessor;
    hkDataWorldNative* m_world;
    hkBool m_isRefOwned;

    hkDataObjectNative(hkVariant& v, hkDataWorldNative* w, hkBool isRefOwned)
        : m_accessor(v), m_world(w), m_isRefOwned(isRefOwned) {}
};

// src: PC_PDB_2019 0x1417d9230
hkDataObjectNative* hkNativeDataObjectImplCreate(hkVariant& v, hkDataWorldNative* w, hkBool isRefOwned) {
    if (v.m_class) {
        hkDataClassNative* cls = w->findClass(v.m_class->getName());
        if (cls) {
            v.m_class = cls->m_class;
        } else {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, 512);
                const char* name = v.m_class->getName();
                ostr << "Ignore object at 0x" << v.m_object << ". Class '" << name << "' is not registered in the provided hkDataWorldNative.";
                hkError_messageWarning(0x1800473a, assertBuf, "Data\\Native\\hkDataObjectNative.cpp", 0x326);
            }
            v.m_object = 0;
            v.m_class = 0;
        }
    }
    return new hkDataObjectNative(v, w, isRefOwned);
}
