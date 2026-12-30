// hkNativePackfileUtils::loadInPlace (0x14174a6d0)
// src: Havok 2013.2 Source/Common/Serialize/Util/hkNativePackfileUtils.cpp:454 (body)
// src: PC_PDB_2019 0x14174a6d0 (names: packfileData, dataSize, userRegistry, errOut, postFinishObjects, inSectionAddresses;
//      unit hkNativePackfileUtils.obj built with HK_DISABLE_MATH_CONSTRUCTORS)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"
#include "types/hkClassNameRegistry.h"
#include "shared/hkTypeInfo.h"
#include "types/hkClass.h"

class hkPackfileSectionHeader;
struct PackfileObjectEntry;
class hkTypeInfoRegistry;
class hkVtableClassRegistry;

// src: Havok 2014.1.0 Source/Common/Base/Container/LocalArray/hkLocalArray.h (hkLocalArray)
template <typename T>
class hkLocalArray : public hkArray<T>
{
    public:
        __forceinline hkLocalArray(int capacity)
            : m_initialCapacity(capacity)
        {
            this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
            this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
            m_localMemory = this->m_data;
        }

        __forceinline hkBool wasReallocated() const
        {
            return m_localMemory != this->m_data;
        }

        __forceinline ~hkLocalArray()
        {
            if (wasReallocated() != true)
            {
                hkArray<T>::clear();
            }
            hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
        }

        T* m_localMemory;
        int m_initialCapacity;
};

// src: Havok 2013.2 Source/Common/Serialize/Packfile/Binary/hkPackfileSectionHeader.h (hkPackfileSectionHeader)
class hkPackfileSectionHeader
{
    public:
        int getGlobalSize() const
        {
            return m_virtualFixupsOffset - m_globalFixupsOffset;
        }

        int getFinishSize() const
        {
            return m_exportsOffset - m_virtualFixupsOffset;
        }

        char m_sectionTag[19];
        char m_nullByte;
        hkInt32 m_absoluteDataStart;
        hkInt32 m_localFixupsOffset;
        hkInt32 m_globalFixupsOffset;
        hkInt32 m_virtualFixupsOffset;
        hkInt32 m_exportsOffset;
        hkInt32 m_importsOffset;
        hkInt32 m_endOffset;
        hkInt32 m_pad[4];
};

// src: Havok 2013.2 Source/Common/Serialize/Packfile/Binary/hkPackfileHeader.h; offsets from PC_PDB_2019 (hklayout)
class hkPackfileHeader
{
    public:
        hkPackfileSectionHeader* getSectionHeader(void* packfileData, int i) const;

        hkInt32 m_magic[2];
        hkInt32 m_userTag;
        hkInt32 m_fileVersion;
        hkUint8 m_layoutRules[4];
        hkInt32 m_numSections;
        hkInt32 m_contentsSectionIndex;
        hkInt32 m_contentsSectionOffset;
        hkInt32 m_contentsClassNameSectionIndex;
        hkInt32 m_contentsClassNameSectionOffset;
        char m_contentsVersion[16];
        hkInt32 m_flags;
        hkUint16 m_maxpredicate;
        hkUint16 m_predicateArraySizePlusPadding;
};


// src: Havok 2013.2 Source/Common/Base/Reflection/Attributes/hkAttributes.h (hkPostFinishAttribute)
struct hkPostFinishAttribute
{
    void (__cdecl *m_postFinishFunction)(void*);
};

// src: Havok 2013.2 Source/Common/Serialize/Util/hkBuiltinTypeRegistry.h (hkBuiltinTypeRegistry)
class hkBuiltinTypeRegistry : public hkReferencedObject
{
    public:
        virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
        inline hkTypeInfoRegistry* getLoadedObjectRegistry() { return getTypeInfoRegistry(); }
        virtual hkClassNameRegistry* getClassNameRegistry() = 0;
        virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
        virtual void addType(const hkTypeInfo* info, const hkClass* klass);
        virtual void reinitialize() = 0;

        // src: Havok 2013.2 Source/Common/Base/Object/hkSingleton.h (hkSingleton<T>::getInstance, inherited in the SDK)
        static inline hkBuiltinTypeRegistry& getInstance();
};
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;   // hkSingleton<hkBuiltinTypeRegistry>::s_instance (unbound in the kit)

inline hkBuiltinTypeRegistry& hkBuiltinTypeRegistry::getInstance()
{
    return *hkSingleton_hkBuiltinTypeRegistry_s_instance;
}

namespace hkNativePackfileUtils
{
    hkResult __cdecl validatePackfileHeader(const void* packfileData, const char** errOut);
    void* __cdecl loadInPlace(void* packfileData, int dataSize, const hkTypeInfoRegistry* userRegistry, const char** errOut);
}

namespace hkString
{
    int __cdecl strCmp(const char* s1, const char* s2);
}

// The three same-unit static helpers, with their Havok 2013.2 parameter lists (hkNativePackfileUtils.cpp:229-277);
// called by address because the shared map's decorated names spell other parameter types.
void __cdecl applyLocalFixups(const hkPackfileSectionHeader& inSection, hkPackfileSectionHeader& outSection,
    int outCurOffset, const void* packfileData, void* outBuffer);                                       // _applyLocalFixups
void __cdecl applyGlobalFixups(const hkPackfileSectionHeader& inSection, hkPackfileSectionHeader& outSection,
    const void* packfileData, void* outBuffer, const hkArrayBase<hkPackfileSectionHeader*>& outSectionAddresses);   // _applyGlobalFixups
void __cdecl applyVirtualFixups(const hkPackfileSectionHeader& inSection, hkPackfileSectionHeader& outSection,
    const void* packfileData, void* outBuffer, const hkArrayBase<hkPackfileSectionHeader*>& outSectionAddresses,
    hkArray<PackfileObjectEntry>* map, const hkTypeInfoRegistry* finishRegistry, const hkClassNameRegistry* classNameRegistry,
    hkArray<hkVariant>& postFinishObjects);                                                              // _applyVirtualFixups

void* __cdecl hkNativePackfileUtils::loadInPlace(void* packfileData, int dataSize, const hkTypeInfoRegistry* userRegistry, const char** errOut)
{
    if (errOut)
    {
        *errOut = 0;
    }

    // Validate the header
    if (validatePackfileHeader(packfileData, errOut) != HK_SUCCESS)
    {
        return 0;
    }

    hkPackfileHeader* packfileHeader = static_cast<hkPackfileHeader*>(packfileData);

    if (packfileHeader->m_flags & 1)
    {
        return 0;
    }
    packfileHeader->m_flags |= 1;

    // init and fill buffer
    int outputContentsOffset = -1;

    hkLocalArray<hkPackfileSectionHeader*> inSectionAddresses(packfileHeader->m_numSections);
    for (int sectionIndex = 0; sectionIndex < packfileHeader->m_numSections; ++sectionIndex)
    {
        hkPackfileSectionHeader& inSection = *packfileHeader->getSectionHeader(packfileData, sectionIndex);
        inSectionAddresses.pushBack(&inSection);
    }

    // process sections data and initialize with data only
    for (int sectionIndex = 0; sectionIndex < packfileHeader->m_numSections; ++sectionIndex)
    {
        hkPackfileSectionHeader& inSection = *inSectionAddresses[sectionIndex];
        const int outCurOffset = inSection.m_absoluteDataStart;

        if ((hkString::strCmp(inSection.m_sectionTag, "__types__") == 0) && inSection.m_endOffset > 0)
        {
            // HK_WARN_ONCE compiles to nothing in this build
        }
        if (sectionIndex == packfileHeader->m_contentsSectionIndex)
        {
            outputContentsOffset = outCurOffset + packfileHeader->m_contentsSectionOffset;
        }

        applyLocalFixups(inSection, inSection, outCurOffset, packfileData, packfileData);
    }

    // apply global fixups now to objects
    for (int sectionIndex = 0; sectionIndex < packfileHeader->m_numSections; ++sectionIndex)
    {
        hkPackfileSectionHeader& inSection = *inSectionAddresses[sectionIndex];
        if (inSection.getGlobalSize())
        {
            applyGlobalFixups(inSection, inSection, packfileData, packfileData, inSectionAddresses);
        }
    }

    const hkTypeInfoRegistry* finishRegistry = userRegistry != 0
        ? userRegistry
        : hkBuiltinTypeRegistry::getInstance().getLoadedObjectRegistry();
    const hkClassNameRegistry* classRegistry = hkBuiltinTypeRegistry::getInstance().getClassNameRegistry();

    // finish objects
    hkArray<hkVariant> postFinishObjects;
    for (int sectionIndex = 0; sectionIndex < packfileHeader->m_numSections; ++sectionIndex)
    {
        hkPackfileSectionHeader& inSection = *inSectionAddresses[sectionIndex];
        if (inSection.getFinishSize())
        {
            applyVirtualFixups(inSection, inSection, packfileData, packfileData,
                inSectionAddresses, 0, finishRegistry, classRegistry, postFinishObjects);
        }
    }

    // Apply any post finish functions
    for (int i = 0; i < postFinishObjects.getSize(); ++i)
    {
        void* ptr = postFinishObjects[i].m_object;
        const hkClass& klass = *postFinishObjects[i].m_class;
        const hkVariant* attr = klass.getAttribute("hk.PostFinish");
        const hkPostFinishAttribute* postFinishAttr = reinterpret_cast<hkPostFinishAttribute*>(attr->m_object);
        postFinishAttr->m_postFinishFunction(ptr);
    }

    return hkAddByteOffset(packfileData, outputContentsOffset);
}
