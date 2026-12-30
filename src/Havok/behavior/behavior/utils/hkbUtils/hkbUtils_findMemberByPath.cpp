#include "hkPlanarPrelude.h"
#include "types/hkClass.h"


class hkVtableClassRegistry
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void registerVtable();
    virtual void getClassFromVtable();
    virtual const hkClass* getClassFromVirtualInstance(const void* object) const;
};

class hkBuiltinTypeRegistry
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getTypeInfoRegistry();
    virtual void getClassNameRegistry();
    virtual hkVtableClassRegistry* getVtableClassRegistry();
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;
const hkClass* hkClassMember_getStructClass(const hkClassMember* member);

static __forceinline const char* parsePathSegment(const char* path, int& nameLength, int& index)
{
    const char* colon = 0;
    const char* end = path;
    while (*end && *end != '/')
    {
        if (*end == ':')
        {
            colon = end;
        }
        ++end;
    }

    if (colon)
    {
        index = hkString::atoi(colon + 1, 0);
        nameLength = int(colon - path);
    }
    else
    {
        index = 0;
        nameLength = int(end - path); // Q14: length computed in each branch
    }

    const char* next = 0; // Q14: assigned in two steps, not a ternary
    if (*end)
    {
        next = end + 1;
    }
    return next;
}

static __forceinline void* getVectorComponent(void* vector, const char* name, hkClassMember::Type& typeOut)
{
    if (!name)
    {
        typeOut = hkClassMember::TYPE_VECTOR4;
        return vector;
    }
    int component = 0;
    switch (*name)
    {
    case 'w': component = 3; break;
    case 'x': component = 0; break;
    case 'y': component = 1; break;
    case 'z': component = 2; break;
    }
    typeOut = hkClassMember::TYPE_REAL;
    return static_cast<hkReal*>(vector) + component;
}

class hkbUtils
{
public:
    static void* findMemberByPath(void* rootObject, const char* memberPath, hkClassMember::Type& memberTypeOut, const hkClass*& memberClassOut, const hkClassMember*& memberOut, hkArray<char, hkContainerHeapAllocator>*& arrayOut);
};

// src: PC_PDB_2019 0x141882810
// Q14: rootObject and memberPath are advanced in place; a local copy changes the stack layout
void* hkbUtils::findMemberByPath(void* rootObject, const char* memberPath, hkClassMember::Type& memberTypeOut, const hkClass*& memberClassOut, const hkClassMember*& memberOut, hkArray<char, hkContainerHeapAllocator>*& arrayOut)
{
    const hkClass* klass = 0;

    int index;

    while (memberPath)
    {
        if (!klass || klass->hasVtable())
        {
            klass = hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance(rootObject);
        }

        const char* path = memberPath;
        int nameLength;
        memberPath = parsePathSegment(path, nameLength, index);

        const int numMembers = klass->getNumMembers();
        for (int i = 0; i < numMembers; ++i)
        {
            const hkClassMember& member = klass->getMember(i);
            memberOut = &member;
            if (hkString::strNcmp(path, member.getName(), nameLength) != 0 || member.getName()[nameLength] != 0)
            {
                continue;
            }

            rootObject = static_cast<char*>(rootObject) + member.getOffset();

            if (member.getType() == hkClassMember::TYPE_ARRAY)
            {
                arrayOut = static_cast<hkArray<char, hkContainerHeapAllocator>*>(rootObject);
                switch (member.getSubType())
                {
                case hkClassMember::TYPE_STRUCT:
                    {
                        char* data = *static_cast<char**>(rootObject); // Q14: temporary loads the data pointer before the call
                        rootObject = data + member.getArrayMemberSize() * index;
                    }
                    klass = hkClassMember_getStructClass(&member);
                    break;
                case hkClassMember::TYPE_POINTER:
                    {
                        void** element = *static_cast<void***>(rootObject) + index;
                        if (!memberPath)
                        {
                            memberTypeOut = hkClassMember::TYPE_POINTER;
                            memberClassOut = hkClassMember_getStructClass(&member);
                            return element;
                        }
                        rootObject = *element;
                        klass = hkClassMember_getStructClass(&member);
                    }
                    break;
                case hkClassMember::TYPE_VECTOR4: // Q14: array cases list VECTOR4 before QUATERNION to match block order
                    {
                        char* element = (*static_cast<char***>(rootObject))[index * 16]; // reads a pointer at stride 16 * sizeof(void*), as the game does
                        memberClassOut = 0;
                        return getVectorComponent(element, memberPath, memberTypeOut);
                    }
                case hkClassMember::TYPE_QUATERNION:
                    {
                        char* element = (*static_cast<char***>(rootObject))[index * 16];
                        memberClassOut = 0;
                        if (!memberPath)
                        {
                            memberTypeOut = hkClassMember::TYPE_QUATERNION;
                            return element;
                        }
                        memberPath += 4;
                        return getVectorComponent(element, memberPath, memberTypeOut);
                    }
                default:
                    memberTypeOut = member.getSubType();
                    memberClassOut = 0;
                    {
                        char* data = *static_cast<char**>(rootObject); // Q14: temporary loads the data pointer before the call
                        return data + member.getArrayMemberSize() * index;
                    }
                }
            }
            else
            {
                const int cArraySize = member.getCstyleArraySize();
                if (cArraySize && index)
                {
                    rootObject = static_cast<char*>(rootObject) + member.getSizeInBytes() / cArraySize * index;
                }

                switch (member.getType())
                {
                case hkClassMember::TYPE_STRUCT:
                    klass = hkClassMember_getStructClass(&member);
                    break;
                case hkClassMember::TYPE_POINTER:
                    if (!memberPath)
                    {
                        memberTypeOut = hkClassMember::TYPE_POINTER;
                        memberClassOut = hkClassMember_getStructClass(&member);
                        return rootObject;
                    }
                    rootObject = *static_cast<void**>(rootObject);
                    klass = hkClassMember_getStructClass(&member);
                    break;
                case hkClassMember::TYPE_QUATERNION:
                    {
                        memberClassOut = 0;
                        if (!memberPath)
                        {
                            memberTypeOut = hkClassMember::TYPE_QUATERNION;
                            return rootObject;
                        }
                        memberPath += 4;
                        return getVectorComponent(rootObject, memberPath, memberTypeOut);
                    }
                case hkClassMember::TYPE_VECTOR4:
                    {
                        memberClassOut = 0;
                        return getVectorComponent(rootObject, memberPath, memberTypeOut);
                    }
                default:
                    memberTypeOut = member.getType();
                    memberClassOut = member.getClass();
                    return rootObject;
                }
            }
            break;
        }
    }

    memberTypeOut = hkClassMember::TYPE_VOID;
    memberClassOut = 0;
    memberOut = 0;
    return 0;
}
