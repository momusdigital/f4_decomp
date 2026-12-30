// hkDataWorldDict: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDataWorld.h"
#include "types/hkTypeManager.h"

struct _hkDataObject_MemberHandle;
class hkClass;
class hkDataArrayImpl;
class hkDataClass;
class hkDataClassImpl;
struct hkDataClass_MemberInfo;
class hkDataObject;
class hkDataObjectImpl;
struct hkDataObject_Handle;
class hkDataWorld;
class hkMemoryAllocator;
class hkTypeManager;

class hkDataWorldDict : public hkDataWorld
{
public:
    virtual ~hkDataWorldDict();
    virtual hkDataObject getContents() const;
    virtual hkDataArrayImpl *newArray(hkDataObject &, const _hkDataObject_MemberHandle *, const hkDataClass_MemberInfo &) const;
    virtual hkDataObjectImpl *newObject(const hkDataClass &, bool) const;
    virtual hkDataClassImpl *findClass(const char *) const;
    hkDataClassImpl *wrapClass(const hkClass &);
    virtual hkDataClassImpl *copyClassFromWorld(const char *, const hkDataWorld &);
    virtual void renameClass(hkDataClass &, const char *);
    virtual void removeClass(hkDataClass &);
    virtual void setClassVersion(hkDataClass &, int);
    virtual void setClassParent(hkDataClass &, hkDataClass &);
    virtual void addClassMember(hkDataClass &, const char *, void *, const void *);
    virtual void renameClassMember(hkDataClass &, const char *, const char *);
    virtual void removeClassMember(hkDataClass &, const char *);
    virtual void setClassMemberDefault(hkDataClass &, const char *, const void *);
    virtual hkDataObject findObject(const hkDataObject_Handle &) const;
    virtual void castObject(hkDataObject &, const hkDataClass &);
    virtual hkTypeManager &getTypeManager();

    void *m_tracker;   // hkDataWorldDict::ObjectTracker *, 0x10
    hkMemoryAllocator *m_allocator;   // 0x18
    hkTypeManager m_typeManager;   // 0x20
};   // 0x120
