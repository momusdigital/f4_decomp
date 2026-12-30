#include "hkPlanarPrelude.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkClass.h"
#include "types/hkPackfileSectionHeader.h"
#include "types/hkPackfileHeader.h"

class hkTypeInfoRegistry;


struct hkBuiltinTypeRegistry {
    virtual ~hkBuiltinTypeRegistry();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual const hkTypeInfoRegistry* getLoadedObjectRegistry() const;
    virtual const hkClassNameRegistry* getClassNameRegistry() const;
};


extern "C" const hkPackfileSectionHeader* hkPackfileHeader_getSectionHeader(const void* hdr, const void* buf, int sectionIndex);


struct PackfileObjectEntry;

void _applyLocalFixups(const hkPackfileSectionHeader& sh, int* buf, int offset, char* base0, char* base1);
void _applyGlobalFixups(hkPackfileSectionHeader& sh0, hkPackfileSectionHeader& sh1, char* base0, char* base1, hkPackfileSectionHeader*** sections);
void _applyVirtualFixups(const hkPackfileSectionHeader& sh0, const hkPackfileSectionHeader& sh1, const char* base0, char* base1,
                         const hkArray<const hkPackfileSectionHeader*, hkContainerHeapAllocator>& sections,
                         hkArray<PackfileObjectEntry, hkContainerHeapAllocator>* objects,
                         const hkTypeInfoRegistry* typeReg,
                         const hkClassNameRegistry* classReg,
                         hkArray<hkVariant, hkContainerHeapAllocator>& postFinish);

extern "C" void copySection(const hkPackfileSectionHeader* srcSh, hkPackfileSectionHeader* dstSh, int offset, const void* srcBuf, void* dstBuf, int srcSize, int dstSize);

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    T* m_initialBuf;
    int m_initialCapacity;

    inline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        if (capacity) {
            this->m_data = (T*)hkMemoryRouter::getInstance().stack().fastBlockAlloc((capacity * (int)sizeof(T) + 0x7f) & ~0x7f);
        } else {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | (int)0x80000000;
        m_initialBuf = this->m_data;
    }
    inline ~hkLocalArray() {
        T* p = m_initialBuf;
        if (p == this->m_data) {
            this->m_size = 0;
        }
        int sz = (m_initialCapacity * (int)sizeof(T) + 0x7f) & ~0x7f;
        hkMemoryRouter::getInstance().stack().fastBlockFree(p, sz);
    }
};

struct OutPackfileBuf {
    hkUint32 m_magic;
    int m_contentsOffset;
    hkArray<PackfileObjectEntry> m_objects;
    hkArray<hkPackfileSectionHeader> m_sections;
    void* m_pad28;
};

extern "C" hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

extern "C" void* hkNativePackfileUtils_load_2(const void* packfileData, int packfileSize, OutPackfileBuf* outBuffer, int outBufferSize, const hkTypeInfoRegistry* userRegistry) {
    const hkPackfileHeader* header = (const hkPackfileHeader*)packfileData;
    outBuffer->m_magic = 0xd5109142;

    new (&outBuffer->m_sections) hkArray<hkPackfileSectionHeader>(
        (hkPackfileSectionHeader*)((char*)outBuffer + 0x30), header->m_numSections, header->m_numSections);

    int offset = 0x30 + header->m_numSections * (int)sizeof(hkPackfileSectionHeader);
    hkLocalArray<hkPackfileSectionHeader*> outSectionAddresses(header->m_numSections);
    hkArray<hkPackfileSectionHeader>& secArr = outBuffer->m_sections;
    for (int i = 0; i < secArr.getSize(); ++i) {
        outSectionAddresses.pushBack(&secArr[i]);
    }

    for (int i = 0; i < header->m_numSections; ++i) {
        const hkPackfileSectionHeader* srcSh = hkPackfileHeader_getSectionHeader(header, packfileData, i);
        hkPackfileSectionHeader* dstSh = &secArr[i];
        copySection(srcSh, dstSh, offset, packfileData, outBuffer, packfileSize, outBufferSize);
        if (i == header->m_contentsSectionIndex) {
            outBuffer->m_contentsOffset = header->m_contentsSectionOffset + offset;
        }
        _applyLocalFixups(*srcSh, (int*)dstSh, offset, (char*)packfileData, (char*)outBuffer);
        offset += dstSh->m_endOffset;
    }

    for (int i = 0; i < header->m_numSections; ++i) {
        const hkPackfileSectionHeader* srcSh = hkPackfileHeader_getSectionHeader(header, packfileData, i);
        if (srcSh->m_virtualFixupsOffset - srcSh->m_globalFixupsOffset) {
            _applyGlobalFixups(*(hkPackfileSectionHeader*)srcSh, secArr[i], (char*)packfileData, (char*)outBuffer, (hkPackfileSectionHeader***)&outSectionAddresses);
        }
    }

    new (&outBuffer->m_objects) hkArray<PackfileObjectEntry>(
        (PackfileObjectEntry*)((char*)outBuffer + offset), 0, outBufferSize - offset);

    if (!userRegistry) {
        userRegistry = hkSingleton_hkBuiltinTypeRegistry_s_instance->getLoadedObjectRegistry();
    }
    const hkClassNameRegistry* classReg = hkSingleton_hkBuiltinTypeRegistry_s_instance->getClassNameRegistry();
    outBuffer->m_pad28 = 0;

    hkArray<hkVariant> postFinishObjects;
    for (int i = 0; i < header->m_numSections; ++i) {
        const hkPackfileSectionHeader* srcSh = hkPackfileHeader_getSectionHeader(header, packfileData, i);
        if (srcSh->m_exportsOffset - srcSh->m_virtualFixupsOffset) {
            _applyVirtualFixups(*srcSh, secArr[i], (const char*)packfileData, (char*)outBuffer,
                                *(const hkArray<const hkPackfileSectionHeader*>*)&outSectionAddresses,
                                &outBuffer->m_objects, userRegistry, classReg, postFinishObjects);
        }
    }

    for (int i = 0; i < postFinishObjects.getSize(); ++i) {
        hkVariant v = postFinishObjects[i];
        const hkVariant* attr = v.m_class->getAttribute("hk.PostFinish");
        typedef void (*PostFinishFn)(void*);
        (*(PostFinishFn*)attr->m_object)(v.m_object);
    }

    return (char*)outBuffer + outBuffer->m_contentsOffset;
}
