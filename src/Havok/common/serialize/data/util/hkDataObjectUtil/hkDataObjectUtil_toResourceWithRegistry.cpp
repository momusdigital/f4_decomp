#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "types/hkClass.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkResource.h"
#include "types/hkDataObjectImpl.h"




// src: PC_PDB_2019 0x14193f120
class hkPackfileData : public hkResource
{
public:
    explicit hkPackfileData(const hkClassNameRegistry* classReg);
    void setContentsWithName(void* contents, const char* className);

    static void* operator new(hk_size_t)
    {
        // The full resource includes the packfile's allocation and object tables.
        const int packfileDataSize = 0xa8;
        return hkMemoryRouter::getInstance().heap().blockAlloc(packfileDataSize);
    }
};

// src: PC_PDB_2019 0x1417db840
class hkDataObject
{
public:
    bool isNull() const { return m_impl == 0; }

private:
    hkDataObjectImpl* m_impl;
};


template <>
struct hkMapOperations<hkDataObject_Handle>
{
    static unsigned hash(hkDataObject_Handle key, unsigned mod);
    static void invalidate(hkDataObject_Handle& key);
    static hkBool32 isValid(hkDataObject_Handle key);
    static hkBool32 equal(hkDataObject_Handle a, hkDataObject_Handle b);
};

// src: PC_PDB_2019 0x1417dc3e0
class Copier
{
public:
    __forceinline Copier(const hkClassNameRegistry* classReg, unsigned int flags, unsigned int destroyOnCopy)
        : m_classReg(classReg), m_flags(flags), m_destroyOnCopy(destroyOnCopy)
    {
    }

    ~Copier();
    hkVariant deepCopyToNative(const hkDataObject& src);
    void finishAndTrackObjectsInPackfile(hkPackfileData* packfile);

    __forceinline hkPackfileData* toPackfile(const hkDataObject& src)
    {
        if (src.isNull()) {
            return 0;
        }

        m_packfile.setAndDontIncrementRefCount(new hkPackfileData(m_classReg));
        const hkVariant root = deepCopyToNative(src);
        if (root.m_object) {
            if (const hkClass* rootClass = root.m_class) {
                finishAndTrackObjectsInPackfile(m_packfile);
                m_packfile->setContentsWithName(root.m_object, rootClass->getName());

                hkPackfileData* result = m_packfile;
                result->addReference();
                m_packfile = 0;
                return result;
            }
        }

        m_packfile = 0;
        return 0;
    }

private:
    // src: reasoned from the copy and pointer patch operations
    struct PointerPatch
    {
        void** m_location;
        const hkClass* m_class;
    };

    struct PointerPatches
    {
        struct Value
        {
            PointerPatch m_patch;
            int m_next;
        };

        PointerPatches() : m_firstFree(-1) {}

        hkArray<Value> m_values;
        hkMap<hkDataObject_Handle, int> m_indices;
        int m_firstFree;
    };

    struct LiveObjectInfo
    {
        hkVariant m_object;
        int m_refCount;
    };

    hkArray<hkDataObject_Handle> m_todo;
    PointerPatches m_pointerPatches;
    hkMap<hkDataObject_Handle, LiveObjectInfo> m_liveObjects;
    hkArray<hkDataObject_Handle> m_done;
    hkArray<void*> m_allocations;
    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_packfile;
    unsigned int m_flags;
    unsigned int m_destroyOnCopy;
};

namespace hkDataObjectUtil
{
// src: PC_PDB_2019 0x1417db840
hkResource* toResourceWithRegistry(const hkDataObject& src, const hkClassNameRegistry* classReg,
                                   unsigned int destroyOnCopy)
{
    Copier copier(classReg, 0, destroyOnCopy);
    return copier.toPackfile(src);
}
}
