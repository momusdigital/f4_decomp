#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkDataWorld.h"
#include "types/hkStreamReader.h"

class hkDataClassImpl;
class hkDataRefCounted {
  public:
    virtual ~hkDataRefCounted();
    union {
        mutable hkUint32 m_memSizeAndExternalCount;
        struct {
            mutable hkUint16 m_externalCount, m_memSize;
        };
    };
    mutable int m_count;
    void addReference() const { ++m_count; }
    void removeReference() const {
        if (!--m_count)
            delete this;
    }
    void addExternalReference() const {
        ++m_externalCount;
        addReference();
    }
    void removeExternalReference() const {
        --m_externalCount;
        removeReference();
    }
};
class hkDataObjectImpl : public hkDataRefCounted {};
class hkDataObject {
  public:
    hkDataObjectImpl *m_impl;
    hkDataObject(hkDataObjectImpl *impl = 0) : m_impl(impl) {
        if (impl)
            impl->addExternalReference();
    }
    hkDataObject(const hkDataObject &obj) : m_impl(obj.m_impl) {
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataObject() {
        if (m_impl)
            m_impl->removeExternalReference();
    }
};

class hkIArchive : public hkReferencedObject {
    hkStreamReader *m_streamReader;
    hkBool m_byteSwap;

  public:
    void readArrayGeneric(void *, int, int);
    template <class T> __forceinline T read() {
        T value;
        readArrayGeneric(&value, sizeof(T), 1);
        return value;
    }
};
namespace hkBinaryTagfile {
enum TagType {
    TAG_INVALID = -1,
    TAG_FILE_INFO = 1,
    TAG_METADATA,
    TAG_OBJECT,
    TAG_OBJECT_REMEMBER,
    TAG_OBJECT_BACKREF,
    TAG_OBJECT_NULL,
    TAG_FILE_END
};
}

extern char *const HK_TAG_STRING_LIST[];
extern char str_empty[];
extern const char str_Unrecognised_tagfile_version[], str_Tagfile_Binary_hkBinaryTagfileReader_cpp[], str_This_does_not_look_like_a_binary_tagfile[];
// The string table uses the out-of-line array append specialization.
template <> void hkArrayBase<char *>::_append(hkMemoryAllocator &, char *const *, int);
extern int hkError_messageWarning(int id, const char *description, const char *file, int line);

namespace {
class Reader {
  public:
    int m_version;
    hkIArchive m_archive;
    hkDataWorld *m_world;
    int m_headerFlags;
    hkArray<hkDataClassImpl *> m_classes;
    hkArray<char *> m_strings;
    int m_numPreviousStrings;
    hkArray<hkDataObjectImpl *> m_rememberedObjects;

    const char *readString();
    hkResult readClass();
    hkDataObject readObjectTopLevel(hkBinaryTagfile::TagType, const hkDataClassImpl *);
    hkDataObject readObjectTree();

    __forceinline int readInt() {
        unsigned byte = m_archive.read<hkUint8>();
        int negative = byte & 1;
        unsigned magnitude = (byte & ~128u) >> 1;
        int shift = 6;
        while (byte & 128) {
            byte = m_archive.read<hkUint8>();
            magnitude |= (byte & ~128u) << shift;
            shift += 7;
        }
        return negative ? -static_cast<int>(magnitude) : static_cast<int>(magnitude);
    }
};

// src: PC_PDB_2019 0x1417e76e0
hkDataObject Reader::readObjectTree() {
    using namespace hkBinaryTagfile;
    hkUint32 magic0 = m_archive.read<hkUint32>();
    hkUint32 magic1 = m_archive.read<hkUint32>();
    if (magic0 != 0xcab00d1e || magic1 != 0xd011face) {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << str_This_does_not_look_like_a_binary_tagfile;
            hkError_messageWarning(0x2ab6036f, assertBuf, str_Tagfile_Binary_hkBinaryTagfileReader_cpp, 806);
        }
        return hkDataObject();
    }
    for (TagType tag = static_cast<TagType>(readInt()); tag != TAG_INVALID;
         tag = static_cast<TagType>(readInt())) {
        switch (tag) {
        case TAG_FILE_INFO:
            m_version = readInt();
            switch (m_version) {
            case 0:
                break;
            case 1:
                if (readInt() != 1)
                    return hkDataObject();
                m_strings.clear();
                m_strings.pushBack(str_empty);
                m_strings.pushBack(0);
                m_strings.append(HK_TAG_STRING_LIST, 1752);
                m_numPreviousStrings = 1754;
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                m_rememberedObjects.pushBack(0);
                if (m_version >= 4)
                    readString();
                if (m_version >= 5) {
                    m_archive.read<hkUint16>();
                    int numSections = m_archive.read<hkUint16>();
                    for (int i = 0; i < numSections; ++i)
                        m_archive.read<hkUint16>();
                }
                break;
            default: {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << str_Unrecognised_tagfile_version << m_version;
                hkError_messageWarning(0x2ab6036f, assertBuf, str_Tagfile_Binary_hkBinaryTagfileReader_cpp, 872);
            }
                return hkDataObject();
            }
            break;
        case TAG_METADATA:
            if (readClass() != HK_FAILURE)
                break;
            return hkDataObject();
        case TAG_OBJECT:
        case TAG_OBJECT_REMEMBER:
        case TAG_OBJECT_NULL: {
            hkDataObject o = readObjectTopLevel(tag, 0);
            if (m_version < 2) {
                // The reference counts belong to the implementation, separate from the local handle.
                hkDataObjectImpl *__restrict impl = o.m_impl;
                return hkDataObject(impl);
            }
            break;
        }
        case TAG_FILE_END:
            return m_rememberedObjects[1];
        default:
            return hkDataObject();
        }
    }
    return hkDataObject();
}
}
