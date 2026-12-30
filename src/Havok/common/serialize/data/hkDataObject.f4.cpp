// Functions of Havok/common/serialize/data/hkDataObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataClass.h"

// @f4 0x1419387c0  Havok/common/serialize/data/hkDataObject.cpp:95
namespace ns_hkDataWorld_addClassMemberTypeExpression {
// Havok data world: adds a class member whose type is given as a type expression.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;





// src: Havok (class name)
class hkTypeManager {
public:
    // src: Havok (class name)
    struct Type;

    // src: PC_PDB_2019 0x141936b50
    Type* parseTypeExpression(const char* expr);
};

// src: Havok (class name)

extern const char str_C[];  // "{"
extern const char str_empty_32[];  // "}"

// src: Havok (class name)
class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void newClass();
    virtual void newObject();
    virtual void newArray();
    virtual void getType();
    virtual void getContents();
    virtual void findAllClasses();
    virtual void findClass();
    virtual void findObject();
    virtual hkTypeManager& getTypeManager();  // src: Havok
    virtual void renameClass();
    virtual void removeClass();
    virtual void setClassVersion();
    virtual void setClassParent();
    // src: PC_PDB_2019 0x141938720
    virtual void addClassMember(hkDataClass& klass, const char* name, hkTypeManager::Type* type, const void* valuePtr);

    // src: PC_PDB_2019 0x1419387c0
    void addClassMemberTypeExpression(hkDataClass& klass, const char* name, const char* expr, const char* className, const void* valuePtr);
};

// src: PC_PDB_2019 0x1419387c0
void hkDataWorld::addClassMemberTypeExpression(hkDataClass& klass, const char* name, const char* expr, const char* className, const void* valuePtr)
{
    hkTypeManager& typeManager = getTypeManager();
    hkTypeManager::Type* type;
    if (className) {
        hkStringBuf work;
        work.append(expr);
        work.append(str_C);
        work.append(className);
        work.append(str_empty_32);
        type = typeManager.parseTypeExpression(work.cString());
    } else {
        type = typeManager.parseTypeExpression(expr);
    }
    if (type) {
        addClassMember(klass, name, type, valuePtr);
    }
}
}   // namespace ns_hkDataWorld_addClassMemberTypeExpression
