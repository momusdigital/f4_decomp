// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileReader in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkSubString.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkDataClass.h"
#include "types/hkDataClassImpl.h"
#include "types/hkParserBuffer.h"
#include "types/hkStreamReader.h"
#include "types/hkXmlLexAnalyzer.h"
#include "types/hkDataWorld.h"
#include "types/hkStridedBasicArray.h"

// @f4 0x1417ed050  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:142
namespace ns_Reader_dtor_hkXmlTagfileReader {
class Dummy;

template <typename Ops, typename Alloc>
struct hkCachedHashMap {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkUint8 m_pad[8];
    ~hkCachedHashMap();
    Dummy* getIterator() const;
    hkBool isValid(Dummy* it) const;
    Dummy* getNext(Dummy* it) const;
    hkUlong getKey(Dummy* it) const;
    hkUlong getValue(Dummy* it) const;
    void clear();
};

namespace hkString {
    void strFree(char* s, hkMemoryAllocator& a);
}

struct hkDataObjectImpl {
    virtual ~hkDataObjectImpl();
    hkUint16 m_externalCount;
    hkUint16 m_pad;
    hkUint32 m_count;
};

class hkDataObject {
public:
    hkDataObjectImpl* m_impl;
    ~hkDataObject() {
        hkDataObjectImpl* p = m_impl;
        if (p) {
            p->m_externalCount--;
            if (--p->m_count == 0) {
                delete p;
            }
        }
    }
};

struct StringPool {
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
    __forceinline ~StringPool() {
        for (Dummy* it = m_map.getIterator(); ; it = m_map.getNext(it)) {
            hkBool valid = m_map.isValid(it);
            if (!valid) break;
            hkString::strFree((char*)m_map.getKey(it), hkContainerHeapAllocator::s_alloc);
        }
        m_map.clear();
    }
};

struct hkXmlStreamParser {
    hkUint8 m_pad[0xb8];
    virtual ~hkXmlStreamParser();
};

struct PendingEntry {
    hkUint8 m_pad[0x28];
};

extern "C" void ReferenceInfo_dtor(PendingEntry* p);

struct XmlTagfileReader {
    hkXmlStreamParser m_parser;
    hkArray<void*> m_a1;
    hkArray<void*> m_a2;
    hkUint64 m_padE0;
    StringPool m_stringCache;
    hkArray<void*> m_a3;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_pendingMap;
    hkArray<hkDataObject> m_objects;

    ~XmlTagfileReader();
};

XmlTagfileReader::~XmlTagfileReader() {
    for (Dummy* it = m_pendingMap.getIterator(); ; it = m_pendingMap.getNext(it)) {
        hkBool valid = m_pendingMap.isValid(it);
        if (!valid) break;
        PendingEntry* p = (PendingEntry*)m_pendingMap.getValue(it);
        if (p) {
            ReferenceInfo_dtor(p);
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PendingEntry));
        }
    }
}
}   // namespace ns_Reader_dtor_hkXmlTagfileReader

// @f4 0x1417ed640  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:1118
namespace ns_Reader_readHeader_hkXmlTagfile {
struct hkSubString
{
    hkSubString() : begin(0), end(0) {}

    const char* begin;
    const char* end;
    hkBool operator==(const char* text) const;
};

class hkXmlStreamParser
{
public:
    enum Token { ProcessingInstruction, StartElement };   // src: reasoned names (0: the <?xml ?> block, 1: an opening tag)
    Token advance();
    Token _skipWhiteSpace();   // 0x1417edaf0 (the map files Reader::_skipWhiteSpace at the same address)
    hkSubString getBlockName() const;
    hkResult getValue(const char* name, hkSubString& value) const;
    hkResult getIntAttribute(const char* name, int& value) const;
    template <class T>
    hkResult getIntListAttribute(const char* name, hkArray<T>& values) const;
};

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

namespace hkXmlTagfile
{
    struct Header
    {
        int m_version;
        hkStringPtr m_sdkVersion;
        int m_maxpredicate;
        hkArray<unsigned short> m_truePredicates;
    };
}

namespace
{
class Reader
{
public:
    hkResult readHeader(hkXmlTagfile::Header& out);

private:
    hkXmlStreamParser parser;
};

// src: PC_PDB_2019 0x1417ed640
hkResult Reader::readHeader(hkXmlTagfile::Header& out)
{
    parser.advance();
    if (parser._skipWhiteSpace() == hkXmlStreamParser::ProcessingInstruction)
        parser.advance();

    if (parser._skipWhiteSpace() != hkXmlStreamParser::StartElement ||
        !(parser.getBlockName() == "hktagfile") ||
        parser.getIntAttribute("version", out.m_version) == HK_FAILURE)
        return HK_FAILURE;

    switch (out.m_version)
    {
    case 1:
    case 2:
        {
            hkSubString sdkVersionStr;
            if (parser.getValue("sdkversion", sdkVersionStr) == HK_SUCCESS)
            {
                const char* begin = sdkVersionStr.begin;
                out.m_sdkVersion.set(begin + 1, static_cast<int>(sdkVersionStr.end - begin) - 2);
            }

            if (out.m_version >= 2 &&
                (parser.getIntAttribute("maxpredicate", out.m_maxpredicate) != HK_SUCCESS ||
                 parser.getIntListAttribute("predicates", out.m_truePredicates) == HK_FAILURE))
                return HK_FAILURE;
            return HK_SUCCESS;
        }
    default:
        {
            char assertBuf[512]; // Diagnostic text buffer.
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unrecognised tagfile version " << out.m_version;
            hkError_messageWarning(0x23c6037f, assertBuf, "Tagfile\\Xml\\hkXmlTagfileReader.cpp", 1178);
        }
        return HK_FAILURE;
    }
}
}
}   // namespace ns_Reader_readHeader_hkXmlTagfile

// @f4 0x1417ed900  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:200
namespace ns_Reader_getString {
// src: PC_PDB_2019 0x1417ed900
// `anonymous namespace'::Reader::_getString(hkSubString const& text)
// Returns the interned copy of the text, adding it to the reader's string cache the first time.

// src: PDB 1.10.155
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: PDB 1.10.155 - hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: PDB 1.10.155
struct hkResult
{
    int m_error;
};

// src: PDB 1.10.155 - hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
struct hkStringCache
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    void* m_ops;
};

extern hkResult& hkArrayUtil_reserve(hkResult& result, hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
extern char* hkString_strNcpy(char* dest, const char* src, int count);
extern char* hkString_strDup_hkMemoryAllocator(const char* str, hkMemoryAllocator& alloc);
extern void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(void* map, const char* key);
extern void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(void* map, void* key);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* map, void* key, int value);
extern char* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void* map, char* isValidOut, void* key);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(void* map, void* key, int value);

// src: PDB 1.10.155
struct Reader
{
    char m_pad0[0xE8];
    hkStringCache m_stringCache;
};

// src: PDB 1.10.155 - hkInplaceArray<char, 128, hkContainerHeapAllocator>
struct hkCharBuffer
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
    char m_storage[128];

    hkCharBuffer()
    {
        m_data = m_storage;
        m_size = 0;
        m_capacityAndFlags = (int)0x80000000 | 128;
    }

    ~hkCharBuffer()
    {
        m_size = 0;
        if ((m_capacityAndFlags & (int)0x80000000) == 0)
        {
            hkMemoryAllocator* alloc = &hkContainerHeapAllocator_s_alloc;
            alloc->bufFree(m_data, m_capacityAndFlags & 0x3FFFFFFF);
        }
    }

    void reserve(int n, hkResult& result)
    {
        if (n > (m_capacityAndFlags & 0x3FFFFFFF))
        {
            int doubled = 2 * (m_capacityAndFlags & 0x3FFFFFFF);
            int newSize = (n < doubled) ? doubled : n;
            hkArrayUtil_reserve(result, hkContainerHeapAllocator_s_alloc, this, newSize, 1);
        }
    }
};

const char* Reader_getString(Reader* self, const hkSubString& text)
{
    hkCharBuffer buffer;
    union
    {
        hkResult reserveResult;
        char isValidResult;
    } scratch;
    int len = (int)(text.m_end - text.m_start);
    int n = len + 1;

    if (n > 128)
    {
        buffer.reserve(n, scratch.reserveResult);
    }

    buffer.m_size = n;
    hkString_strNcpy(buffer.m_data, text.m_start, len);
    buffer.m_data[len] = 0;

    char* str = buffer.m_data;
    void* key = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(&self->m_stringCache, str);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(&self->m_stringCache, &scratch.isValidResult, key);

    char* result;
    if (!scratch.isValidResult)
    {
        result = hkString_strDup_hkMemoryAllocator(str, hkContainerHeapAllocator_s_alloc);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&self->m_stringCache, result, 1);
    }
    else
    {
        result = (char*)hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(&self->m_stringCache, key);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&self->m_stringCache, key, 1);
    }

    return result;
}
}   // namespace ns_Reader_getString

// @f4 0x1417edbc0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:314
namespace ns_Reader_parseClassDefinition {
struct hkSubString {
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* s) const;
};

class hkTypeManager {
public:
    struct Type {};
    Type* makeArray(Type* t);
    Type* makeTuple(Type* t, int count);
};

struct CinfoMember {
    const char* m_name;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

struct ClassCinfo {
    const char* m_name;
    int m_version;
    int m_padC;
    const char* m_parent;
    hkArray<CinfoMember> m_members;
};

class hkDataWorld {
public:
    virtual ~hkDataWorld();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void newClass(const ClassCinfo& cinfo);
    virtual void newObject();
    virtual void newArray();
    virtual void getType();
    virtual void getContents();
    virtual void findAllClasses();
    virtual void* findClass(const char* name) const;
    virtual void findObject();
    virtual hkTypeManager* getTypeManager();
};

class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_EOF = 0,
        TOKEN_TEXT = 1,
        TOKEN_START_ELEMENT = 2,
        TOKEN_END_ELEMENT = 3
    };
    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkResult getIntAttribute(const char* name, int& out) const;
};

class Reader : public hkXmlStreamParser {
public:
    hkUint8 m_pad0[0xb8];
    hkDataWorld* m_world;

    hkResult readClass();
};

extern "C" void Reader_pushBlock(Reader* self);
extern "C" const char* Reader_getAttribute(Reader* self, const char* attr);
extern "C" hkTypeManager::Type* Reader_getType(Reader* self, const char* typeName, const char* className);
extern "C" hkBool* Reader_getBoolAttribute(Reader* self, hkBool* out, const char* attr, int def);
extern "C" hkResult* Reader_popBlock(Reader* self, hkResult* out);

static __forceinline hkResult callEnd(Reader* self) {
    hkResult r;
    return *Reader_popBlock(self, &r);
}

hkResult Reader::readClass() {
    Reader_pushBlock(this);
    const char* name = Reader_getAttribute(this, "name");
    if (!name) {
        return HK_FAILURE;
    }

    int version = 0;
    getIntAttribute("version", version);
    const char* parent = Reader_getAttribute(this, "parent");

    ClassCinfo cinfo;
    cinfo.m_name = name;
    cinfo.m_version = version;
    cinfo.m_parent = parent;

    hkTypeManager* tm = m_world->getTypeManager();
    advance();
    while (_skipWhiteSpace() == TOKEN_START_ELEMENT) {
        if (!(getBlockName() == "member")) {
            break;
        }
        const char* mname = Reader_getAttribute(this, "name");
        const char* mtype = Reader_getAttribute(this, "type");
        const char* mclass = Reader_getAttribute(this, "class");
        if (!mname || !mtype) {
            return HK_FAILURE;
        }
        hkTypeManager::Type* t = Reader_getType(this, mtype, mclass);
        if (!t) {
            return HK_FAILURE;
        }
        hkBool isArr;
        if (*Reader_getBoolAttribute(this, &isArr, "array", 0)) {
            t = tm->makeArray(t);
        }
        int tupleCount = 0;
        getIntAttribute("count", tupleCount);
        if (tupleCount > 0) {
            t = tm->makeTuple(t, tupleCount);
        }
        CinfoMember& m = cinfo.m_members.expandOne();
        m.m_name = mname;
        m.m_type = t;
        m.m_valuePtr = 0;
        if (mclass) {
            m_world->findClass(mclass);
        }
        advance();
    }

    if (callEnd(this) == HK_FAILURE) {
        return HK_FAILURE;
    }
    advance();
    m_world->newClass(cinfo);
    return HK_SUCCESS;
}
}   // namespace ns_Reader_parseClassDefinition

// @f4 0x1417ee0b0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:754
namespace ns_Reader_parseMemberValue {
// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (hkDataRefCounted; refcount fields at +8 and +0xC,
// released through the virtual destructor)
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();

    void addExternalReference()
    {
        ++m_externalCount;
        ++m_count;
    }

    void removeExternalReference()
    {
        --m_externalCount;
        if (--m_count == 0)
            delete this;
    }

    hkUint16 m_externalCount;
    int m_count;
};

class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataObject;
class hkDataArray;
class hkDataObject_Value;
struct hkSubString;
struct _hkDataObject_MemberHandle;

// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (virtual order; the assign overloads sit at the
// slots the game calls: +0x80, +0x90, +0xa0, +0xa8 and +0xb8)
class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual void getHandle();
    virtual void getClass();
    virtual hkDataObject_Value accessByName(const char* name);
    virtual void hasMember();
    virtual void getMemberIterator();
    virtual void isValid();
    virtual void getNextMember();
    virtual void getMemberName();
    virtual void getMemberValue();
    virtual hkDataArrayImpl* asArray(const _hkDataObject_MemberHandle* handle);
    virtual void asString();
    virtual void asInt();
    virtual void asObject();
    virtual void asVec();
    virtual void asReal();
    virtual void assign(const _hkDataObject_MemberHandle* handle, const hkDataObject_Value& value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataObjectImpl* value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkDataArrayImpl* value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, const char* value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, float value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, hkHalf value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, const float* values, int count);
    virtual void assign(const _hkDataObject_MemberHandle* handle, int value);
    virtual void assign(const _hkDataObject_MemberHandle* handle, __int64 value);
};

// src: Havok 2014.1.0 SDK, hkDataObjectImpl.h (hkDataArrayImpl; setSize at +0x20)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize(int size);
};

// src: Havok 2014.1.0 SDK, hkDataObject.h (hkDataWorld; newArray at +0x30, findClass at +0x50)
struct hkDataClass_MemberInfo;
class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void newClass();
    virtual void newObject();
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, const _hkDataObject_MemberHandle* handle, const hkDataClass_MemberInfo& minfo) const;
    virtual void getType();
    virtual void getContents();
    virtual void findAllClasses();
    virtual hkDataClassImpl* findClass(const char* name) const;
};

// src: Havok 2014.1.0 SDK, hkTypeManager.h
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        hkBool isVec() const
        {
            return isTuple() && m_parent->isReal() &&
                (m_extra.m_size == 4 || m_extra.m_size == 8 || m_extra.m_size == 12 || m_extra.m_size == 16);
        }
        hkBool isArray() const { return m_subType == SUB_TYPE_ARRAY; }
        hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        SubType getSubType() const { return m_subType; }

        SubType m_subType;
        Type* m_parent;
        union
        {
            const char* m_name;
            int m_size;
        } m_extra;
    };
};

// hkTypeManager::Type::getTupleSize (src: PDB 1.10.155 0x141935b60)
int hkTypeManager_Type_getTupleSize(const hkTypeManager::Type* type);
// hkTypeManager::Type::getTypeName (src: PDB 1.10.155 0x141935b80)
const char* hkTypeManager_Type_getTypeName(const hkTypeManager::Type* type);

// src: PDB 1.10.155, hkDataClass_MemberInfo layout
struct hkDataClass_MemberInfo
{
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

// src: Havok 2014.1.0 SDK, hkDataObject.h / hkDataObject.inl
class hkDataObject_Value
{
public:
    void operator=(__int64 value)
    {
        m_impl->assign(m_handle, value);
    }

    void operator=(float value)
    {
        m_impl->assign(m_handle, value);
    }

    void operator=(const char* value)
    {
        m_impl->assign(m_handle, value);
    }

    void operator=(const hkDataObject& value);

    void setVec(const float* values, int count)
    {
        m_impl->assign(m_handle, values, count);
    }

    hkDataArray asArray() const;

    hkDataObjectImpl* m_impl;
    const _hkDataObject_MemberHandle* m_handle;
};

class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataObject()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    void operator=(const hkDataObject& other)
    {
        hkDataObjectImpl* impl = other.m_impl;
        if (impl)
            impl->addExternalReference();
        if (m_impl)
            m_impl->removeExternalReference();
        m_impl = impl;
    }

    hkDataObject_Value operator[](const char* name)
    {
        return m_impl->accessByName(name);
    }

    hkDataObjectImpl* getImplementation() { return m_impl; }

    hkDataObjectImpl* m_impl;
};

template <typename T>
class hkDataRefOwner
{
public:
    hkDataRefOwner(T* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    ~hkDataRefOwner()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }

    T* m_impl;
};

// src: Havok 2014.1.0 SDK, hkDataObject.h / hkDataObject.inl
class hkDataArray
{
public:
    hkDataArray() {}
    hkDataArray(hkDataArrayImpl* impl) : m_impl(impl) {}

    void setSize(int size)
    {
        m_impl->setSize(size);
    }

    hkDataArrayImpl* getImplementation() { return m_impl; }

    hkDataArrayImpl* m_impl;
};


class hkDataArrayRetainer
{
public:
    hkDataArrayRetainer(hkDataArrayImpl* impl, hkDataArray& arr) : m_impl(impl)
    {
        arr.m_impl = m_impl;
        if (m_impl)
            m_impl->addExternalReference();
    }
    ~hkDataArrayRetainer()
    {
        if (m_impl)
            m_impl->removeExternalReference();
    }
    hkDataArrayImpl* m_impl;
};

inline void hkDataObject_Value::operator=(const hkDataObject& value)
{
    m_impl->assign(m_handle, const_cast<hkDataObject&>(value).getImplementation());
}

inline hkDataArray hkDataObject_Value::asArray() const
{
    return hkDataArray(m_impl->asArray(m_handle));
}

// the "int" name string (src: the integer case of this function)
extern const char str_int[];

// src: Havok 2014.1.0 SDK, hkXmlStreamParser.h (token at +0xb0)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_QBLOCK,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT,
        TOKEN_WHITESPACE,
        TOKEN_ERROR,
        TOKEN_EOF
    };

    Token advance();
    hkSubString getBlockName() const;
    hkResult getIntAttribute(const char* name, int& value) const;
    hkBool hasAttribute(const char* name) const;
    Token getToken() const { return m_token; }

    virtual ~hkXmlStreamParser();

    uint8_t unknown008[0xA8];
    Token m_token;
};

// src: Havok 2014.1.0 SDK, hkDataObject.h (hkSubString)
struct hkSubString
{
    const char* m_start;
    const char* m_end;
    hkBool operator==(const char* text) const;
};


namespace
{
class Reader
{
public:
    hkResult _parseMemberValue(const hkDataClass_MemberInfo& minfo, hkDataObject_Value& valueOut);

protected:
    hkResult _parseRealVector(float* values, int count);
    void _pushBlock();
    hkResult _popBlock();
    hkResult _parseArrayItems(int count, hkDataArray& arr);
    hkResult _parseInt(const char* name, __int64& value);
    hkResult _parseReal(const char* name, float& value);
    hkResult _parseAndCreateObject(const hkDataClassImpl* klass, hkDataObject& objOut);
    hkResult _parseString(const char*& strOut);

    template <typename TValue>
    hkResult _parseObjectReferenceImpl(TValue& valueOut);

    hkResult _parseObjectReference(hkDataObject_Value& valueOut) { return _parseObjectReferenceImpl(valueOut); }

    hkXmlStreamParser m_parser;
    hkDataWorld* m_world;
};

// src: PC_PDB_2019 0x1417ee0b0
hkResult Reader::_parseMemberValue(const hkDataClass_MemberInfo& minfo, hkDataObject_Value& valueOut)
{
    const hkTypeManager::Type* type = minfo.m_type;
    if (type->isTuple())
    {
        hkResult res;
        int size = hkTypeManager_Type_getTupleSize(type);
        if (type->isVec())
        {
            float r[16];
            if (_parseRealVector(r, size) != HK_SUCCESS)
                return HK_FAILURE;
            valueOut.setVec(r, size);
            return HK_SUCCESS;
        }

        if (m_parser.hasAttribute("size"))
        {
            res = m_parser.getIntAttribute("size", size);
            if (res != HK_SUCCESS)
                return res;
            if (size != hkTypeManager_Type_getTupleSize(type))
                return HK_FAILURE;
        }

        hkDataObject obj(valueOut.m_impl);
        hkDataArray arr;
        hkDataArrayRetainer arrOwner(obj[minfo.m_name].asArray().getImplementation(), arr);

        if (m_parser.getToken() != hkXmlStreamParser::TOKEN_BLOCK_START || !(m_parser.getBlockName() == "tuple"))
            return HK_FAILURE;

        _pushBlock();
        m_parser.advance();

        res = _parseArrayItems(hkTypeManager_Type_getTupleSize(type), arr);
        if (res != HK_SUCCESS)
            return res;

        return _popBlock();
    }
    else if (type->isArray())
    {
        int size;
        hkResult res = m_parser.getIntAttribute("size", size);
        if (res != HK_SUCCESS)
            return res;

        hkDataObject obj(valueOut.m_impl);
        hkDataObject_Value value = obj[minfo.m_name];
        hkDataArray arr(m_world->newArray(obj, value.m_handle, minfo));
        hkDataRefOwner<hkDataArrayImpl> arrOwner(arr.getImplementation());

        arrOwner.m_impl->setSize(size);

        _pushBlock();
        m_parser.advance();

        if (_parseArrayItems(size, arr) != HK_SUCCESS)
            return HK_FAILURE;

        return _popBlock();
    }

    switch (type->getSubType())
    {
    case hkTypeManager::SUB_TYPE_BYTE:
    {
        __int64 i;
        hkResult res = _parseInt("byte", i);
        if (res != HK_SUCCESS)
            return res;
        valueOut = i;
        break;
    }
    case hkTypeManager::SUB_TYPE_INT:
    {
        __int64 i;
        hkResult res = _parseInt(str_int, i);
        if (res != HK_SUCCESS)
            return res;
        valueOut = i;
        break;
    }
    case hkTypeManager::SUB_TYPE_REAL:
    {
        float v;
        hkResult res = _parseReal("real", v);
        if (res != HK_SUCCESS)
            return res;
        valueOut = v;
        break;
    }
    case hkTypeManager::SUB_TYPE_CLASS:
    {
        hkDataClassImpl* cls = m_world->findClass(hkTypeManager_Type_getTypeName(type));
        if (!cls)
            return HK_FAILURE;

        hkDataObject obj;
        hkResult res = _parseAndCreateObject(cls, obj);
        if (res != HK_SUCCESS)
            return res;
        valueOut = obj;
        break;
    }
    case hkTypeManager::SUB_TYPE_POINTER:
        return _parseObjectReference(valueOut);
    case hkTypeManager::SUB_TYPE_CSTRING:
    {
        const char* s;
        hkResult res = _parseString(s);
        if (res != HK_SUCCESS)
            return HK_FAILURE;
        valueOut = s;
        break;
    }
    default:
        return HK_FAILURE;
    }

    return HK_SUCCESS;
}
}
}   // namespace ns_Reader_parseMemberValue

// @f4 0x1417ee780  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:657
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Reader_parseArrayItems {
// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp + PC_PDB_2019 0x1417ee780
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkStringMap;
class hkXmlStreamParser;

// Havok/common/base/container/stringmap/hkcachedhashmap.h:14  (size 0x18)
template<> class hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
public:
    struct Elem;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};

// Havok/common/base/container/stringmap/hkstringmap.h:36  (size 0x18)
template<class T0, class T1> class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x0
};



// Havok/common/serialize/util/xml/hkxmlstreamparser.h:18  (size 0xb8)
class hkXmlStreamParser : public hkReferencedObject
{
public:
    struct SubString;
    // src: Havok 2013.2 Common/Serialize/Util/Xml/hkXmlStreamParser.h:23
    enum Token
    {
        TOKEN_QBLOCK,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT,
        TOKEN_WHITESPACE,
        TOKEN_ERROR,
        TOKEN_EOF
    };
    // Havok/common/serialize/util/xml/hkxmlstreamparser.h:86  (size 0x8)
    struct SubString
    {
        int m_start;   // 0x0
        int m_end;   // 0x4
    };
    virtual ~hkXmlStreamParser();   // slot 0 (+0x0)
    hkXmlStreamParser::Token advance();   // callee 0x141941f10
    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;   // 0x10
    hkArray<char const *, hkContainerHeapAllocator> m_keys;   // 0x28
    hkArray<char, hkContainerHeapAllocator> m_keyStorage;   // 0x38
    hkXmlLexAnalyzer m_lex;   // 0x48
    hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator> m_lexemes;   // 0xa0
    hkXmlStreamParser::Token m_token;   // 0xb0
};


// src: Havok 2013.2 Common/Serialize/TypeManager/hkTypeManager.h
class hkTypeManager
{
public:
    enum SubType
    {
        SUB_TYPE_INVALID,
        SUB_TYPE_VOID,
        SUB_TYPE_BYTE,
        SUB_TYPE_REAL,
        SUB_TYPE_INT,
        SUB_TYPE_CSTRING,
        SUB_TYPE_CLASS,
        SUB_TYPE_POINTER,
        SUB_TYPE_ARRAY,
        SUB_TYPE_TUPLE,
        SUB_TYPE_COUNT_OF
    };

    struct Type
    {
        __forceinline hkBool isTuple() const { return m_subType == SUB_TYPE_TUPLE; }
        __forceinline hkBool isVec() const
        {
            return (isTuple() &&
                    m_parent->isReal() &&
                    (m_size == 4 ||
                     m_size == 8 ||
                     m_size == 12 ||
                     m_size == 16));
        }
        __forceinline hkBool isByte() const { return m_subType == SUB_TYPE_BYTE; }
        __forceinline hkBool isReal() const { return m_subType == SUB_TYPE_REAL; }
        __forceinline int getTupleSize() const;
        __forceinline SubType getSubType() const { return m_subType; }

        SubType m_subType;   // 0x0
        Type* m_parent;      // 0x8
        int m_size;          // 0x10 (tuple size in hkTypeManager::Type::m_extra)
    };
};

extern "C" int __cdecl hkTypeManager_Type_getTupleSize(const hkTypeManager::Type*);
__forceinline int hkTypeManager::Type::getTupleSize() const { return hkTypeManager_Type_getTupleSize(this); }

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectDeclarations.h
class hkDataObject;
class hkDataArray;
class hkDataObjectImpl;
class hkDataArrayImpl;
class hkDataClassImpl;

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;
class hkDataArray_Value;

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    void addReference() const
    {
        ++m_count;
    }
    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }
    void addExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) + 1) & 0xFFFF);
        addReference();
    }
    void removeExternalReference() const
    {
        m_memSizeAndExternalCount = (m_memSizeAndExternalCount & 0xFFFF0000) | (((m_memSizeAndExternalCount & 0xFFFF) - 1) & 0xFFFF);
        removeReference();
    }
    mutable hkUint32 m_memSizeAndExternalCount;
    mutable hkInt32 m_count;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataArrayImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Type Type;

    virtual Type getType() const = 0;
    virtual void clear() = 0;
    virtual void reserve(int n) = 0;
    virtual void setSize(int size) = 0;
    virtual int getSize() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual hkDataWorld* getWorld() const = 0;
    virtual hkResult asStridedBasicArray(hkStridedBasicArray& arrOut) = 0;
    virtual int getUnderlyingIntegerSize() const = 0;
    virtual hkDataArrayImpl* swizzleObjectMember(const char* name) const = 0;
    virtual const hkReal* asVec(int index) const = 0;
    virtual void setVec(int index, const hkReal* val) = 0;
    virtual const char* asString(int index) const = 0;
    virtual void setString(int index, const char* val) = 0;
    virtual hkReal asReal(int index) const = 0;
    virtual void setReal(int index, hkReal val) = 0;
    virtual int asInt(int index) const = 0;
    virtual void setInt(int index, int val) = 0;
    virtual hkInt64 asInt64(int index) const = 0;
    virtual void setInt64(int index, hkInt64 val) = 0;
    virtual hkDataObjectImpl* asObject(int index) const = 0;
    virtual void setObject(int index, hkDataObjectImpl* val) = 0;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    virtual const hkDataWorld* getWorld() const = 0;
    virtual const char* getName() const = 0;
    virtual int getVersion() const = 0;
    virtual hkDataClassImpl* getParent() const = 0;
    virtual hkBool isSuperClass(const hkDataClassImpl* k) const = 0;
    virtual int getNumDeclaredMembers() const = 0;
    virtual void getDeclaredMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getDeclaredMemberIndexByName(const char* name) const = 0;
    virtual int getNumMembers() const = 0;
    virtual void getMemberInfo(int i, MemberInfo& info) const = 0;
    virtual int getMemberIndexByName(const char* name) const = 0;
    virtual void getAllMemberInfo(hkArrayBase<MemberInfo>& infos) const = 0;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h
class hkDataObject_Value
{
public:
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Type Type;

    hkDataObject_Value(hkDataObjectImpl* impl, MemberHandle handle) : m_impl(impl), m_handle(handle) {}
    hkDataObjectImpl* m_impl;
    MemberHandle m_handle;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    typedef hkDataObject_Iterator Iterator;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Handle Handle;
    typedef hkDataObject_Value Value;

    virtual Handle getHandle() const = 0;
    virtual const hkDataClassImpl* getClass() const = 0;
    virtual Value accessByName(const char* name) = 0;
};


class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Iterator Iterator;
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Handle Handle;

    __forceinline hkDataObject() : m_impl(0) {}
    __forceinline hkDataObject(hkDataObjectImpl* i) : m_impl(i)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline hkDataObject(const hkDataObject& o) : m_impl(o.m_impl)
    {
        if (m_impl)
        {
            m_impl->addExternalReference();
        }
    }
    __forceinline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    inline Value operator[](const char* name) { return m_impl->accessByName(name); }
    inline hkDataObjectImpl* getImplementation() { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

class hkDataArray_Value
{
public:
    typedef hkDataObject_Type Type;

    __forceinline hkDataObject asObject() const
    {
        return hkDataObject(m_impl->asObject(m_index));
    }
    __forceinline void setVec(const hkReal* ra, int nreal)
    {
        m_impl->setVec(m_index, ra);
    }
    __forceinline void operator=(const char* s)
    {
        m_impl->setString(m_index, s);
    }

private:
    friend class hkDataArray;
    hkDataArray_Value(hkDataArrayImpl* impl, int idx) : m_impl(impl), m_index(idx) {}
    hkDataArrayImpl* m_impl;
    int m_index;
};

class hkDataArray
{
public:
    typedef hkDataObject::Type Type;
    typedef hkDataArray_Value Value;

    __forceinline Value operator[](int i)
    {
        return Value(m_impl, i);
    }
    __forceinline Type getType() const
    {
        return m_impl->getType();
    }

private:
    hkDataArrayImpl* m_impl;
};

namespace
{

struct ReferenceInfo;

struct Reader
{
    typedef hkXmlStreamParser::Token Token;

protected:
    template <typename T>
    hkResult _parseObjectReferenceImpl(T& valueOut);

    Token _skipWhiteSpace();
    hkResult _parseArrayItems(int numElems, hkDataArray& arr);
    hkResult _parseRealVector(hkReal* out, int numReal);
    hkResult _parseString(const char*& stringOut);
    hkResult _parseObjectReference(hkDataArray::Value& valueOut) { return _parseObjectReferenceImpl(valueOut); }
    hkResult _parseObject(hkDataObject& obj);
    hkResult _parseIntArray(const char* blockName, hkDataArray& arr);
    hkResult _parseRealArray(const char* blockName, hkDataArray& arr);

    hkXmlStreamParser m_parser;                                     // 0x000
    hkDataWorld* m_world;                                           // 0x0b8
    hkArray<hkDataClassImpl*> m_classes;                            // 0x0c0
    hkArray<char*> m_prevStrings;                                   // 0x0d0
    int m_numPrevStringsStatic;                                     // 0x0e0
    hkStringMap<int, hkContainerHeapAllocator> m_stringMap;         // 0x0e8
    hkArray<const char*> m_blockStack;                              // 0x100
    hkStringMap<ReferenceInfo*, hkContainerHeapAllocator> m_referenceMap; // 0x110
    hkArray<hkDataObject> m_tmpObjects;                             // 0x128
};

// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp:655 + PC_PDB_2019 0x1417ee780
hkResult Reader::_parseArrayItems(int numElems, hkDataArray& arr)
{
    hkDataObject::Type type = arr.getType();
    switch (type->getSubType())
    {
        case hkTypeManager::SUB_TYPE_BYTE:
        case hkTypeManager::SUB_TYPE_INT:
        {
            const char* blockName = type->isByte() ? "byte" : "int";
            return _parseIntArray(blockName, arr);
        }
        case hkTypeManager::SUB_TYPE_REAL:
        {
            return _parseRealArray("real", arr);
        }
        case hkTypeManager::SUB_TYPE_TUPLE:
        {
            if (type->isVec())
            {
                const int numReals = type->getTupleSize();
                hkInplaceArray<hkReal, 16> r;
                r.setSize(numReals);

                for (int i = 0; i < numElems; i++)
                {
                    _skipWhiteSpace();
                    if (_parseRealVector(r.begin(), numReals) != HK_SUCCESS)
                    {
                        return HK_FAILURE;
                    }
                    arr[i].setVec(r.begin(), numReals);
                }
                break;
            }

            break;
        }
        case hkTypeManager::SUB_TYPE_CSTRING:
        {
            for (int i = 0; i < numElems; ++i)
            {
                _skipWhiteSpace();
                const char* s;
                if (_parseString(s) != HK_SUCCESS)
                {
                    return HK_FAILURE;
                }
                arr[i] = s;
            }
            break;
        }
        case hkTypeManager::SUB_TYPE_CLASS:
        {
            for (int i = 0; i < numElems; ++i)
            {
                _skipWhiteSpace();

                {
                    hkDataObject obj = arr[i].asObject();

                    m_tmpObjects.pushBack(obj);

                    hkResult res = _parseObject(obj);
                    if (res != HK_SUCCESS)
                    {
                        return res;
                    }
                }
            }
            break;
        }
        case hkTypeManager::SUB_TYPE_POINTER:
        {
            for (int i = 0; i < numElems; ++i)
            {
                hkDataArray::Value value = arr[i];
                hkResult res = _parseObjectReference(value);   // Q14: named local colors return slot into [rbp+0x7f]
            }
            break;
        }
        default:
        {
            return HK_FAILURE;
        }
    }

    _skipWhiteSpace();
    return HK_SUCCESS;
}

}
}   // namespace ns_Reader_parseArrayItems
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417eebf0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:516
namespace ns_Reader_parseString {
struct hkSubString
{
    const char* m_start;
    const char* m_end;

    __forceinline hkSubString() {}
    __forceinline hkSubString(const char* start, const char* end) : m_start(start), m_end(end) {}
    __forceinline hkSubString(const hkStringBuf& buf) : m_start(buf.cString()), m_end(buf.cString() + buf.getLength()) {}
    hkSubString(const char* s);
    hkBool operator==(const char* s) const;
    hkBool operator!=(const char* s) const;
    __forceinline int length() const { return static_cast<int>(m_end - m_start); }
};


template <typename OPS, typename ALLOC = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    hkCachedHashMap(OPS ops = OPS());
    ~hkCachedHashMap();

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    hkUlong getKey(Iterator it) const;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong val;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>* map,
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Iterator it,
    hkUlong val);

class hkXmlStreamParser : public hkReferencedObject
{
public:
    enum Token
    {
        TOKEN_EOF = 0,
        TOKEN_BLOCK_START = 1,
        TOKEN_BLOCK_START_END = 2,
        TOKEN_BLOCK_END = 3,
        TOKEN_TEXT = 4,
        TOKEN_WHITESPACE = 5,
        TOKEN_ERROR = 6
    };

    virtual ~hkXmlStreamParser();

    Token advance();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    __forceinline Token getToken() const { return m_token; }

    static hkBool __cdecl needsDecode(const hkSubString& s);
    static hkResult __cdecl decodeString(const hkSubString& s, hkStringBuf& out);

public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_entities;
    hkArray<void*> m_unknown1;
    hkArray<char> m_unknown2;
    char m_lex[0x58];
    hkArray<hkSubString> m_attrs;
    Token m_token;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    __forceinline Iterator findKey(const char* key) const
    {
        return m_map.findKey(reinterpret_cast<hkUlong>(key));
    }
    __forceinline hkBool isValid(Iterator it) const
    {
        return m_map.isValid(it);
    }
    __forceinline const char* getKey(Iterator it) const
    {
        return reinterpret_cast<const char*>(m_map.getKey(it));
    }
    __forceinline void setValue(Iterator it, V val)
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_map, it, static_cast<hkUlong>(val));
    }
    __forceinline void insert(const char* key, V val)
    {
        m_map.insert(reinterpret_cast<hkUlong>(key), static_cast<hkUlong>(val));
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStorageStringMap : public hkStringMap<V, Allocator>
{
public:
    __forceinline const char* insert(const char* key, V val)
    {
        typename hkStringMap<V, Allocator>::Iterator it = this->findKey(key);
        if (this->isValid(it) == false)
        {
            key = hkString::strDup(key, Allocator::s_alloc);
            hkStringMap<V, Allocator>::insert(key, val);
        }
        else
        {
            key = this->getKey(it);
            this->setValue(it, val);
        }
        return key;
    }
};

namespace
{
    class Reader
    {
    protected:
        void _pushBlock();
        hkResult _popBlock();
        hkResult _parseString(const char*& stringOut);

        hkXmlStreamParser m_parser;
        char m_readerPad[0x30];
        hkStorageStringMap<int> m_stringMap;
        hkArray<const char*> m_blockStack;
    };

    // src: PC_PDB_2019 0x1417eebf0
    hkResult Reader::_parseString(const char*& stringOut)
    {
        stringOut = 0;

        hkSubString blockName = m_parser.getBlockName();
        if (blockName == "null")
        {
            m_parser.advance();
            return HK_SUCCESS;
        }
        if (!(blockName == "string"))
        {
            return HK_FAILURE;
        }

        if (m_parser.getToken() == hkXmlStreamParser::TOKEN_BLOCK_START_END)
        {
            m_parser.advance();
            stringOut = "";
            return HK_SUCCESS;
        }
        if (m_parser.getToken() != hkXmlStreamParser::TOKEN_BLOCK_START)
        {
            return HK_FAILURE;
        }

        _pushBlock();
        hkXmlStreamParser::Token tok = m_parser.advance();
        if (tok == hkXmlStreamParser::TOKEN_BLOCK_END)
        {
            stringOut = "";
            return _popBlock();
        }

        hkStringBuf buf;
        while (tok == hkXmlStreamParser::TOKEN_TEXT || tok == hkXmlStreamParser::TOKEN_WHITESPACE)
        {
            hkSubString lexeme = m_parser.getLexeme();
            buf.append(lexeme.m_start, lexeme.length());
            tok = m_parser.advance();
        }

        if (hkXmlStreamParser::needsDecode(buf))
        {
            hkStringBuf decodeBuf;
            hkXmlStreamParser::decodeString(buf, decodeBuf);
            buf = decodeBuf;
        }

        stringOut = m_stringMap.insert(buf.cString(), 1);
        return _popBlock();
    }
}
}   // namespace ns_Reader_parseString

// @f4 0x1417ef4c0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:1097
namespace ns_Reader_fixUpReferences {

// src: PC_PDB_2019 (hkCachedHashMap<OPS, Allocator>: string-keyed map with cached hashes)
template <typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
	typedef class Dummy* Iterator;

	Iterator getIterator() const;
	Iterator getNext(Iterator it) const;
	hkUlong getValue(Iterator it) const;
	hkBool isValid(Iterator it) const;
};

// src: Havok (hkStringMap<V>: typed wrapper over the cached hash map)
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
	typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

	Iterator getIterator() const { return m_map.getIterator(); }
	Iterator getNext(Iterator i) const { return m_map.getNext(i); }
	V getValue(Iterator i) const { return (V)m_map.getValue(i); }
	hkBool isValid(Iterator i) const { return m_map.isValid(i); }

	hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok (hkDataRefCounted: external handle count and total count)
class hkDataRefCounted
{
public:
	virtual ~hkDataRefCounted();

	void addExternalReference()
	{
		++m_externalCount;
		++m_count;
	}

	void removeExternalReference()
	{
		--m_externalCount;
		if (--m_count == 0)
		{
			delete this;
		}
	}

	hkUint16 m_externalCount;  // 08
	int m_count;              // 0C
};

// src: Havok (hkDataObjectImpl; slot 22 assigns an object to a member)
class hkDataObjectImpl : public hkDataRefCounted
{
public:
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void assign(int aMember, hkDataObjectImpl* apValue);
};

// src: Havok (hkDataArrayImpl; slot 23 sets an object element)
class hkDataArrayImpl : public hkDataRefCounted
{
public:
		virtual void VirtualSlot01();
		virtual void VirtualSlot02();
		virtual void VirtualSlot03();
		virtual void VirtualSlot04();
		virtual void VirtualSlot05();
		virtual void VirtualSlot06();
		virtual void VirtualSlot07();
		virtual void VirtualSlot08();
		virtual void VirtualSlot09();
		virtual void VirtualSlot10();
		virtual void VirtualSlot11();
		virtual void VirtualSlot12();
		virtual void VirtualSlot13();
		virtual void VirtualSlot14();
		virtual void VirtualSlot15();
		virtual void VirtualSlot16();
		virtual void VirtualSlot17();
		virtual void VirtualSlot18();
		virtual void VirtualSlot19();
		virtual void VirtualSlot20();
		virtual void VirtualSlot21();
		virtual void VirtualSlot22();
		virtual void setObject(hkUlong aIndex, hkDataObjectImpl* apValue);
};

// src: Havok (hkDataObject: handle holding an external reference)
class hkDataObject
{
public:
	explicit hkDataObject(hkDataObjectImpl* apImpl) : m_impl(apImpl)
	{
		if (m_impl)
		{
			m_impl->addExternalReference();
		}
	}

	~hkDataObject()
	{
		if (m_impl)
		{
			m_impl->removeExternalReference();
		}
	}

	hkDataObjectImpl* getImpl() const { return m_impl; }

	hkDataObjectImpl* m_impl;
};

namespace
{
	// src: Havok (hkXmlTagfileReader.cpp Reader: objects referenced by id before they were read)
	class Reader
	{
	public:
		struct MemberRef
		{
			hkDataObjectImpl* m_owner;  // 00
			int m_member;               // 08
		};

		struct ArrayRef
		{
			hkDataArrayImpl* m_array;  // 00
			hkUlong m_index;           // 08
		};

		struct Pending
		{
			hkDataObjectImpl* m_object;      // 00
			hkArray<MemberRef> m_memberRefs; // 08
			hkArray<ArrayRef> m_arrayRefs;   // 18
		};

		hkResult _fixUpReferences();

		char m_reader[0x110];
		hkStringMap<Pending*> m_pendingFromId;  // 110
	};

	// src: PC_PDB_2019 0x1417ef4c0
	hkResult Reader::_fixUpReferences()
	{
		for (hkStringMap<Pending*>::Iterator it = m_pendingFromId.getIterator();
			m_pendingFromId.isValid(it); it = m_pendingFromId.getNext(it))
		{
			Pending* pending = m_pendingFromId.getValue(it);
			if (!pending->m_object)
			{
				return HK_FAILURE;
			}
			for (int i = 0; i < pending->m_memberRefs.getSize(); ++i)
			{
				hkDataObject obj(pending->m_object);
				const MemberRef& ref = pending->m_memberRefs[i];
				ref.m_owner->assign(ref.m_member, obj.getImpl());
			}
			for (int i = 0; i < pending->m_arrayRefs.getSize(); ++i)
			{
				const ArrayRef& ref = pending->m_arrayRefs[i];
				ref.m_array->setObject(ref.m_index, pending->m_object);
			}
		}
		return HK_SUCCESS;
	}
}
}   // namespace ns_Reader_fixUpReferences
