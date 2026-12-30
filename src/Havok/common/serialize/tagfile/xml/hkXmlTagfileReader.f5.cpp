// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileReader in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkDataArray.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataClass_MemberInfo.h"
#include "types/hkDataObject_Value.h"

// @f4 0x1417ed300  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:1187
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_NULL")
namespace ns_Reader_parseRoot {
// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp:1170 + PC_PDB_2019 0x1417ed300
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

#ifndef HK_NULL
#define HK_NULL 0
#endif

// src: PC_PDB_2019 0x1416ddfb0 (hkError::messageWarning)
int __cdecl hkError_messageWarning(int id, const char* description, const char* file, int line);

template<class T0, class T1> class hkStringMap;
class hkParserBuffer;
class hkStreamReader;
class hkXmlLexAnalyzer;
class hkXmlStreamParser;

// src: Havok 2014.1.0 Common/Base/Container/StringMap/hkCachedHashMap.h
template<> class hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>
{
public:
    struct Elem;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;
};

// src: Havok 2014.1.0 Common/Base/Container/StringMap/hkStringMap.h
template<class T0, class T1> class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;
};

// src: Havok 2014.1.0 Common/Base/Container/SubString/hkSubString.h:18
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    hkBool operator==(const hkSubString& rhs) const;
    __forceinline hkBool operator!=(const hkSubString& rhs) const { return !(*this == rhs); }
    __forceinline hkBool operator!=(const char* rhs) const { return !(*this == rhs); }

    const char* m_start;
    const char* m_end;
};

// src: Havok 2014.1.0 Common/Serialize/Util/Xml/hkParserBuffer.h
class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer();
    int m_bufferStart;
    int m_lexemeStart;
    char* m_pos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
    hkStreamReader* m_reader;
    int m_row;
    int m_col;
};

// src: Havok 2014.1.0 Common/Serialize/Util/Xml/hkXmlLexAnalyzer.h
class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    virtual ~hkXmlLexAnalyzer();
    hkParserBuffer m_buffer;
    int m_state;
};

// src: Havok 2014.1.0 Common/Serialize/Util/Xml/hkXmlStreamParser.h
class hkXmlStreamParser : public hkReferencedObject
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

    struct SubString
    {
        int m_start;
        int m_end;
    };

    virtual ~hkXmlStreamParser();
    hkXmlStreamParser::Token advance();
    hkSubString getBlockName() const;
    hkResult getIntAttribute(const char* key, int& valueOut) const;

    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;
    hkArray<const char*, hkContainerHeapAllocator> m_keys;
    hkArray<char, hkContainerHeapAllocator> m_keyStorage;
    hkXmlLexAnalyzer m_lex;
    hkArray<hkXmlStreamParser::SubString, hkContainerHeapAllocator> m_lexemes;
    hkXmlStreamParser::Token m_token;
};

// src: Havok 2014.1.0 Common/Base/System/Io/Reader/hkStreamReader.h
class hkStreamReader : public hkReferencedObject
{
public:
};

// src: Havok 2014.1.0 Common/Serialize/TypeManager/hkTypeManager.h
class hkTypeManager
{
public:
    struct Type;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectDeclarations.h
class hkDataObject;
class hkDataClass;
class hkDataWorld;
class hkDataObjectImpl;
class hkDataClassImpl;

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;



// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObjectImpl.h:23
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

class hkDataClassImpl : public hkDataRefCounted
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;
    virtual const hkDataWorld* getWorld() const = 0;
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
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObject.h + hkDataObject.inl
class hkDataClass
{
public:
    struct Cinfo;
    typedef hkDataClass_MemberInfo MemberInfo;

    __forceinline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    __forceinline ~hkDataClass() {}

private:
    hkDataClassImpl* m_impl;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObject.h:102 + hkDataObject.inl:80
class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Iterator Iterator;
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Handle Handle;

    __forceinline hkDataObject() : m_impl(HK_NULL) {}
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
    __forceinline void operator=(const hkDataObject& o)
    {
        if (o.m_impl)
        {
            o.m_impl->addExternalReference();
        }
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
        m_impl = o.m_impl;
    }
    __forceinline ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

private:
    hkDataObjectImpl* m_impl;
};

// src: Havok 2014.1.0 Common/Serialize/Data/hkDataObject.h:432
class hkDataWorld : public hkReferencedObject
{
public:
    enum DataWorldType
    {
        TYPE_NATIVE,
        TYPE_DICTIONARY
    };

    virtual hkDataClassImpl* newClass(const hkDataClass::Cinfo& cinfo) = 0;
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching = false) const = 0;
    virtual hkDataArrayImpl* newArray(hkDataObject& obj, hkDataObject::MemberHandle handle, const hkDataClass::MemberInfo& minfo) const = 0;
    virtual hkEnum<DataWorldType, hkInt32> getType() const = 0;
    virtual hkDataObject getContents() const = 0;
    virtual void findAllClasses(hkArray<hkDataClassImpl*>::Temp& classesOut) const = 0;
    virtual hkDataClassImpl* findClass(const char* name) const = 0;
};

namespace
{

struct ReferenceInfo;

struct Reader
{
    typedef hkXmlStreamParser::Token Token;

    hkResult parseRoot(hkDataObject& objOut);

protected:
    void _pushBlock();
    hkResult _popBlock();
    const char* _getAttribute(const char* key);
    Token _skipWhiteSpace();
    hkResult _parseClassDefinition();
    hkResult _parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut); // src: PC_PDB_2019 0x1417eeee0 (Reader::_parseAndCreateObject)
    hkResult _parseObject(hkDataObject& obj);
    hkResult _setReferencedObject(const char* id, hkDataObject& obj);
    hkResult _fixUpReferences();

    hkXmlStreamParser m_parser;
    hkDataWorld* m_world;
};

// @f4-second-body 0x1417eeee0
// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp:997 + PC_PDB_2019 0x1417eeee0
hkResult Reader::_parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut)
{
    if (klassImpl == HK_NULL)
    {
        const char* typeName = _getAttribute("type");

        if (!typeName)
        {
            return HK_FAILURE;
        }

        klassImpl = m_world->findClass(typeName);
        if (!klassImpl)
        {
            return HK_FAILURE;
        }
    }

    const char* id = _getAttribute("id");

    hkDataClass klass(const_cast<hkDataClassImpl*>(klassImpl));
    hkDataObject obj = m_world->newObject(klass);

    hkResult res = _parseObject(obj);
    if (res != HK_SUCCESS)
    {
        return res;
    }

    if (id)
    {
        res = _setReferencedObject(id, obj);
        if (res != HK_SUCCESS)
        {
            return res;
        }
    }

    objOut = obj;
    return HK_SUCCESS;
}

// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp:1170 + PC_PDB_2019 0x1417ed300
hkResult Reader::parseRoot(hkDataObject& objOut)
{
    Token tok = m_parser.advance();

    // Skip any white space
    tok = _skipWhiteSpace();
    // If its header
    if (tok == hkXmlStreamParser::TOKEN_QBLOCK)
    {
        tok = m_parser.advance();
    }

    // Skip any whitespace
    tok = _skipWhiteSpace();

    if (tok != hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Didn't find the root 'hktagfile' block";
            hkError_messageWarning(0xfeed00aa, assertBuf, "Tagfile\\Xml\\hkXmlTagfileReader.cpp", 1203);
        }
        return HK_FAILURE;
    }

    if (m_parser.getBlockName() != "hktagfile")
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Expecting 'hktagfile' block";
            hkError_messageWarning(0xfeed00aa, assertBuf, "Tagfile\\Xml\\hkXmlTagfileReader.cpp", 1209);
        }
        return HK_FAILURE;
    }

    int version = 0;
    m_parser.getIntAttribute("version", version);

    _pushBlock();

    tok = m_parser.advance();
    while (true)
    {
        tok = _skipWhiteSpace();

        if (tok != hkXmlStreamParser::TOKEN_BLOCK_START || m_parser.getBlockName() != "class")
        {
            break;
        }

        // We have a class definition
        _parseClassDefinition();
    }

    hkDataObject obj(HK_NULL);
    hkBool firstObj = true;

    while (true)
    {
        // Skip white space
        tok = _skipWhiteSpace();

        if (tok != hkXmlStreamParser::TOKEN_BLOCK_START && tok != hkXmlStreamParser::TOKEN_BLOCK_START_END)
        {
            break;
        }

        hkDataObject curObj;
        hkResult res = _parseAndCreateObject(HK_NULL, curObj);
        if (res == HK_FAILURE)
        {
            // Couldn't read it
            return HK_FAILURE;
        }

        if (firstObj)
        {
            obj = curObj;
            firstObj = true;
        }
    }

    if (_popBlock() != HK_SUCCESS)
    {
        return HK_FAILURE;
    }

    tok = _skipWhiteSpace();
    if (tok != hkXmlStreamParser::TOKEN_EOF)
    {
        return HK_FAILURE;
    }

    {
        hkResult res = _fixUpReferences();
        if (res != HK_SUCCESS)
        {
            return res;
        }
    }

    objOut = obj;
    // Return the object
    return HK_SUCCESS;
}

} // anonymous
}   // namespace ns_Reader_parseRoot
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_NULL")
