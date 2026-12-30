#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"
#include "shared/hkTypeInfo.h"

// src: Havok 2013.2 hkBaseDefs.h
#define HK_NULL 0
#define hkSizeOf(A) int(sizeof(A))

class hkClassMember;
class hkRelocationInfo;
template<typename T, typename A> class hkStorageStringMap;


// src: Havok 2013.2 hkAttributes.h
struct hkPostFinishAttribute
{
    void (*m_postFinishFunction)(void*);
};

// src: Havok 2013.2 hkVtableClassRegistry.h
class hkVtableClassRegistry : public hkReferencedObject
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
};

// src: Havok 2013.2 hkTypeInfoRegistry.h
class hkTypeInfoRegistry : public hkReferencedObject
{
public:
    virtual void registerTypeInfo(const hkTypeInfo* info);
    virtual const hkTypeInfo* finishLoadedObject(void* obj, const char* className) const;
    virtual const hkTypeInfo* cleanupLoadedObject(void* obj, const char* className) const;
    virtual void merge(const hkTypeInfoRegistry& mergeFrom);
    virtual const hkTypeInfo* getTypeInfo(const char* typeName) const;
};

// src: Havok 2013.2 hkStructureLayout.h
class hkStructureLayout
{
public:
    struct LayoutRules
    {
        hkUint8 m_bytesInPointer;
        hkUint8 m_littleEndian;
        hkUint8 m_reusePaddingOptimization;
        hkUint8 m_emptyBaseClassOptimization;
    };
    hkStructureLayout(const LayoutRules& rules);
    LayoutRules m_rules;
};

// hkStructureLayout::HostLayoutRules
extern const hkStructureLayout::LayoutRules hkStructureLayout_HostLayoutRules;

// src: Havok 2013.2 hkRelocationInfo.h
class hkRelocationInfo
{
public:
    hkRelocationInfo()
        : m_pool(HK_NULL)
    {
    }
    ~hkRelocationInfo();

    struct Local
    {
        int m_fromOffset;
        int m_toOffset;
    };
    struct Global
    {
        int m_fromOffset;
        void* m_toAddress;
        const hkClass* m_toClass;
        hkUint32 m_related;
    };
    struct Finish
    {
        int m_fromOffset;
        const char* m_className;
    };
    struct Import
    {
        int m_fromOffset;
        const char* m_identifier;
    };

    hkArray<Local> m_local;
    hkArray<Global> m_global;
    hkArray<Finish> m_finish;
    hkArray<Import> m_imports;
    hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: Havok 2013.2 hkObjectCopier.h
class hkObjectCopier : public hkReferencedObject
{
public:
    enum ObjectCopierFlagBits
    {
        FLAG_NONE = 0x0,
        FLAG_APPLY_DEFAULT_IF_SERIALIZE_IGNORED = 0x1,
        FLAG_RESPECT_SERIALIZE_IGNORED = 0x2,
    };
    typedef hkFlags<ObjectCopierFlagBits, hkUint32> ObjectCopierFlags;

    hkObjectCopier(const hkStructureLayout& layoutIn, const hkStructureLayout& layoutOut, ObjectCopierFlags flags = FLAG_NONE);
    virtual ~hkObjectCopier();
    virtual hkResult copyObject(const void* dataIn, const hkClass& klassIn,
        hkStreamWriter* dataOut, const hkClass& klassOut, hkRelocationInfo& reloc);

protected:
    virtual hkBool32 areMembersCompatible(const hkClassMember& src, const hkClassMember& dst);

private:
    virtual const hkClass* lookupClass(const hkClass& klass);

protected:
    hkStructureLayout m_layoutIn;
    hkStructureLayout m_layoutOut;
    ObjectCopierFlags m_flags;
    hkBool m_byteSwap;
};

// src: Havok 2013.2 hkDeepCopier.h
namespace hkDeepCopier
{
    typedef hkPointerMap<const void*, void*> CopyFromOriginal;

    void* deepCopy(const void* dataIn,
        const hkClass& klassIn,
        CopyFromOriginal* previousCopies,
        hkVtableClassRegistry* vtableClassRegistry,
        hkTypeInfoRegistry* loadedObjectRegistry,
        hkObjectCopier::ObjectCopierFlags flags);
}

// src: Havok 2013.2 hkDeepCopier.cpp
namespace
{
    struct Copy
    {
        Copy(int f, void* o, const hkClass* c) : copyOffset(f), original(o), klass(c) { }
        int copyOffset;
        void* original;
        const hkClass* klass;
    };

    // At the end of each allocated block, a list of TypeInfoStore's is stored, followed by the size of the list.
    struct TypeInfoStore
    {
        const hkTypeInfo* m_typeInfo;
        void* m_pointer;
    };
}

// src: PC_PDB_2019 0x1418e10b0
// src: Havok 2013.2 hkDeepCopier.cpp:37
void* hkDeepCopier::deepCopy(const void* dataIn,
                             const hkClass& klassIn,
                             hkDeepCopier::CopyFromOriginal* previousCopies,
                             hkVtableClassRegistry* vtableClassRegistry,
                             hkTypeInfoRegistry* loadedObjectRegistry,
                             hkObjectCopier::ObjectCopierFlags flags)
{
    hkArray<char> buffer;
    hkOstream out(buffer);

    hkRelocationInfo relocations;
    hkArray<hkVariant> todo;
    hkPointerMap<void*, int> onTodoList;
    {
        hkVariant v;
        v.m_object = const_cast<void*>(dataIn);
        v.m_class = &klassIn;
        todo.pushBack(v);
        onTodoList.insert(v.m_object, 1);
    }

    hkPointerMap<void*, int> offsetFromOriginal; // copies in the current buffer
    hkArray<Copy> copiesMade;

    hkObjectCopier copier(hkStructureLayout_HostLayoutRules, hkStructureLayout_HostLayoutRules, flags);

    for (int todoIndex = 0; todoIndex < todo.getSize(); ++todoIndex)
    {
        void* oldObject = todo[todoIndex].m_object;
        const hkClass* klass = todo[todoIndex].m_class;

        offsetFromOriginal.insert(oldObject, buffer.getSize());
        int origNumGlobals = relocations.m_global.getSize();

        // look up the base class

        if (klass->hasVtable())
        {
            const hkClass* actualKlass = vtableClassRegistry->getClassFromVirtualInstance(oldObject);
            klass = actualKlass;
        }

        copiesMade.pushBack(Copy(buffer.getSize(), oldObject, klass));
        copier.copyObject(oldObject, *klass, out.getStreamWriter(), *klass, relocations);

        for (int i = origNumGlobals; i < relocations.m_global.getSize(); ++i)
        {
            void* obj = relocations.m_global[i].m_toAddress;

            // nulls may be in the relocation list
            if (obj != HK_NULL && relocations.m_global[i].m_toClass != HK_NULL)
            {
                hkVariant v;
                v.m_object = obj;
                v.m_class = relocations.m_global[i].m_toClass;

                void* previous = previousCopies ? previousCopies->getWithDefault(v.m_object, HK_NULL) : HK_NULL;
                if (previous)
                {
                    relocations.m_global[i].m_toAddress = previous;
                }
                else if (onTodoList.getWithDefault(v.m_object, 0) == 0)
                {
                    todo.pushBack(v);
                    onTodoList.insert(v.m_object, 1);
                }
            }
        }
    }


    if (buffer.getSize())
    {
        int extraSize = hkSizeOf(hkInt32);
        if (loadedObjectRegistry != HK_NULL)
        {
            // Need to reserve extra space to store the object destructors
            extraSize += copiesMade.getSize() * hkSizeOf(TypeInfoStore);
        }

        char* versioned = hkAllocate<char>(buffer.getSize() + extraSize, HK_MEMORY_CLASS_EXPORT);
        TypeInfoStore* objectList = reinterpret_cast<TypeInfoStore*>(hkAddByteOffset(versioned, buffer.getSize()));
        hkString::memCpy(versioned, buffer.begin(), buffer.getSize());

        hkArray<hkRelocationInfo::Local>& local = relocations.m_local;
        for (int localIndex = 0; localIndex < local.getSize(); ++localIndex)
        {
            *(void**)(versioned + local[localIndex].m_fromOffset) = versioned + local[localIndex].m_toOffset;
        }

        hkArray<hkRelocationInfo::Global>& global = relocations.m_global;
        for (int globalIndex = 0; globalIndex < global.getSize(); ++globalIndex)
        {
            void* porig = global[globalIndex].m_toAddress;
            void* pnew = porig;
            int off = offsetFromOriginal.getWithDefault(porig, -1);
            if (off != -1)
            {
                pnew = versioned + off;
            }
            void* from = versioned + global[globalIndex].m_fromOffset;
            *(void**)(from) = pnew;
        }

        if (previousCopies != HK_NULL)
        {
            for (int i = 0; i < copiesMade.getSize(); ++i)
            {
                const Copy& c = copiesMade[i];
                previousCopies->insert(c.original, versioned + c.copyOffset);
            }
        }

        // finish the new copies (set up vtable, etc)

        if (loadedObjectRegistry != HK_NULL)
        {
            // call finishing constructor
            for (int i = 0; i < copiesMade.getSize(); ++i)
            {
                const Copy& c = copiesMade[i];
                loadedObjectRegistry->finishLoadedObject(versioned + c.copyOffset, c.klass->getName());
                // Store the typeinfo and object pointer for each one so they can be destructed properly later
                objectList[i].m_typeInfo = loadedObjectRegistry->getTypeInfo(c.klass->getName());
                objectList[i].m_pointer = versioned + c.copyOffset;
            }

            // call post finish
            for (int i = 0; i < copiesMade.getSize(); ++i)
            {
                const Copy& c = copiesMade[i];
                // Call post finish constructor if it exists
                const hkVariant* attr = c.klass->getAttribute("hk.PostFinish");
                if (attr != HK_NULL)
                {
                    const hkPostFinishAttribute* postFinishAttr = reinterpret_cast<hkPostFinishAttribute*>(attr->m_object);
                    postFinishAttr->m_postFinishFunction(versioned + c.copyOffset);
                }
            }

            // Write in the list size
            *reinterpret_cast<hkInt32*>(&objectList[copiesMade.getSize()]) = copiesMade.getSize();
        }
        else
        {
            // Store zero so it is known not to try and destruct anything
            *reinterpret_cast<hkInt32*>(objectList) = 0;
        }
        return versioned;
    }
    return HK_NULL;
}
