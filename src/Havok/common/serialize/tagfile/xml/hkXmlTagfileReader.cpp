// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileReader in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/AllocatorVtable.h"
#include "shared/ByteBuffer.h"
#include "shared/ValueBuffer.h"
#include "shared/hkCachedHashMap.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkSubString.h"
#include "shared/Scratch.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkDataClassImpl.h"
#include "types/hkTypeManager.h"
#include "types/hkDataArrayImpl.h"
#include "types/hkDataArray.h"
#include "types/hkDataArray_Value.h"

// @f4 0x1417ecdb0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:1289
namespace ns_hkXmlTagfileReader_load {
void Reader_ctor_hkXmlTagfileReader(__int64, __int64, __int64);
void Reader_dtor_hkXmlTagfileReader(__int64);
void Reader_parseRoot(__int64, __int64, __int64);

struct hkDataRefCounted {
    virtual void s0(int);
    uint16_t sizeAndFlags;
    uint16_t other;
    volatile int32_t refs;
};

__int64 hkXmlTagfileReader_load(__int64 a0, __int64 a1, __int64 stream, __int64 world)
{
    struct { __int64 q[2]; } obj;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1036;
    unsigned int v1037;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1054;
    __int64 v1068;
    __int64 reader[39];

    v1002 = stream;
    v1003 = a1;
    v1004 = (__int64)reader;
    v1005 = v1002;
    v1006 = world;
    Reader_ctor_hkXmlTagfileReader(v1004, v1005, v1006);
    v1020 = (__int64)(&obj);
    v1021 = (__int64)((char*)&obj + 8);
    v1022 = (__int64)reader;
    *(__int64*)((char*)&obj) = 0;
    Reader_parseRoot(v1022, v1021, v1020);
    v1036 = *(__int64*)((char*)&obj);
    if (*(int*)((char*)&obj + 8) != 0) {
        *(__int64*)(v1003) = 0;
        if (v1036 == 0) goto L;
        v1037 = 65535;
        *(unsigned short*)(v1036 + 8) += (unsigned short)v1037;
        if (--(*(int*)(v1036 + 12)) != 0) goto L;
    } else {
        *(__int64*)(v1003) = v1036;
        if (v1036 == 0) goto L;
        int c = ((hkDataRefCounted*)v1036)->refs;
        ((hkDataRefCounted*)v1036)->refs = c;
        if (c != 0) goto L;
    }
    v1039 = *(__int64*)(v1036);
    v1040 = 1;
    ((hkDataRefCounted*)(v1036))->s0((int)v1040);
L:
    v1054 = (__int64)reader;
    Reader_dtor_hkXmlTagfileReader(v1054);
    v1068 = v1003;
    return v1068;
}
}   // namespace ns_hkXmlTagfileReader_load

// @f4 0x1417ece50  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:1303
extern void Reader_ctor_hkXmlTagfileReader(uint64_t, uint64_t, uint64_t);
extern void Reader_dtor_hkXmlTagfileReader(uint64_t);
extern void Reader_readHeader_hkXmlTagfile(uint64_t, uint64_t, uint64_t);

uint64_t hkXmlTagfileReader_readHeader(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  uint8_t buffer148 [320];

  Reader_ctor_hkXmlTagfileReader((uint64_t)(buffer148), (uint64_t)(argument3), (uint64_t)(0));
  Reader_readHeader_hkXmlTagfile((uint64_t)(buffer148), (uint64_t)(argument2), (uint64_t)(argument4));
  Reader_dtor_hkXmlTagfileReader((uint64_t)(buffer148));
  return argument2;
}

// @f4 0x1417eceb0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:131
namespace ns_Reader_ctor_hkXmlTagfileReader {
class hkStreamReader;
class hkDataWorld;

extern const unsigned char str_empty[];
extern const char str_0000[];
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* allocator, void* array, int elementSize);
int hkString_strLen(const char* text);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* map, hkStringMapOperations operations);

const char* Reader_getString(void* reader, const hkSubString* text);
void hkXmlStreamParser_ctor(void* parser, hkStreamReader* reader);

class hkXmlStreamParser
{
public:
    explicit hkXmlStreamParser(hkStreamReader* reader)
    {
        hkXmlStreamParser_ctor(this, reader);
    }

private:
    char m_parserStorage[0xb8];
};

struct ReaderArray
{
    const void** m_data;
    int m_size;
    int m_capacityAndFlags;

    ReaderArray() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}

    void pushBack(const void* value)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 8);
        }
        m_data[m_size++] = value;
    }
};

struct ReaderStringMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;

    ReaderStringMap()
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, hkStringMapOperations());
    }
};

namespace
{
    class Reader
    {
    public:
        Reader(hkStreamReader* sr, hkDataWorld* cont);

    private:
        hkXmlStreamParser m_parser;
        hkDataWorld* m_dataWorld;
        ReaderArray m_scopeStack;
        ReaderArray m_parseStack;
        int m_depth;
        ReaderStringMap m_nameMap;
        ReaderArray m_values;
        ReaderStringMap m_dataMap;
        ReaderArray m_stringStack;
        const char* m_currentString;
    };

    // src: PC_PDB_2019 0x1417eceb0
    Reader::Reader(hkStreamReader* sr, hkDataWorld* cont)
        : m_parser(sr),
          m_dataWorld(cont),
          m_scopeStack(),
          m_parseStack(),
          m_depth(0),
          m_nameMap(),
          m_values(),
          m_dataMap(),
          m_stringStack()
    {
        m_scopeStack.pushBack(nullptr);
        m_parseStack.pushBack(str_empty);
        m_parseStack.pushBack(nullptr);
        m_depth = 2;

        hkSubString text;
        const char* start = str_0000;
        text.m_start = start;
        text.m_end = start + hkString_strLen(start);
        m_currentString = Reader_getString(this, &text);
    }
}
}   // namespace ns_Reader_ctor_hkXmlTagfileReader

// @f4 0x1417ed800  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:284
namespace ns_Reader_pushBlock {
struct Reader;
struct Object2;

struct Reader
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object2*, int);
void* Reader_getString(void*, void*);
void* hkXmlStreamParser_getBlockName(void*, void*);

void* Reader_pushBlock(Reader* apArg1)
{
    unsigned char tmp[16];
    void* result = hkXmlStreamParser_getBlockName(apArg1, tmp);
    void* result2 = Reader_getString(apArg1, result);
    Object2* sub = (Object2*)&apArg1->m100;
    if (sub->m8 == (sub->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, sub, 8);
    }
    void* value5 = sub->m0;
    ((void**)sub->m0)[(__int64)sub->m8] = result2;
    ++sub->m8;
    return value5;
}
}   // namespace ns_Reader_pushBlock

// @f4 0x1417ed870  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:290
namespace ns_Reader_popBlock {
struct SubString
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Parser
{
    int status;
    uint8_t unk04[0xfc];
    uint64_t* blocks;
    int blockCount;
};

int Reader_skipWhiteSpace(Parser* parser);
SubString* hkXmlStreamParser_getBlockName(Parser* parser, SubString* out);
uint64_t Reader_getString(Parser* parser, const SubString* name);
int hkXmlStreamParser_advance(Parser* parser);

Parser* Reader_popBlock(Parser* parser, Parser* result)
{
    Reader_skipWhiteSpace(parser);

    SubString name;
    SubString* blockName = hkXmlStreamParser_getBlockName(parser, &name);
    uint64_t value = Reader_getString(parser, blockName);

    int* __restrict countPtr = &parser->blockCount;
    if (*countPtr <= 0)
    {
        result->status = 1;
        return result;
    }

    if (value != parser->blocks[parser->blockCount - 1])
    {
        result->status = 1;
        return result;
    }

    hkXmlStreamParser_advance(parser);
    --parser->blockCount;
    result->status = 0;
    return result;
}
}   // namespace ns_Reader_popBlock

// @f4 0x1417eda70  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:918
namespace ns_Reader_getAttribute {
struct hkSubString {
    hkSubString() : m_start(0), m_end(0) {}
    int length() const { return int(m_end - m_start); }
    const char* m_start;
    const char* m_end;
};
class hkXmlStreamParser {
public:
    hkResult getValue(const char* key, hkSubString& valueOut) const;
};
struct Reader { hkXmlStreamParser m_parser; };
const char* Reader_getString(Reader* apReader, const hkSubString& arString);   // (anonymous namespace)::Reader::_getString

// (anonymous namespace)::Reader::_getAttribute(const char* key)
const char* Reader_getAttribute(Reader* apReader, const char* key) {
    hkSubString value;
    if (apReader->m_parser.getValue(key, value).m_enum == 0) {
        if (value.length() >= 2 && value.m_start[0] == '"' && value.m_end[-1] == '"') {
            value.m_start++;
            value.m_end--;
            return Reader_getString(apReader, value);
        }
    }
    return 0;
}
}   // namespace ns_Reader_getAttribute

// @f4 0x1417edaf0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:958
namespace ns_Reader_skipWhiteSpace {
class hkXmlStreamParser {
public:
    enum Token {
        TOKEN_INVALID = 0,
        TOKEN_OPEN = 1,
        TOKEN_CLOSE = 2,
        TOKEN_NAME = 3,
        TOKEN_VALUE = 4,
        TOKEN_WHITESPACE = 5,
        TOKEN_END = 6
    };

    Token advance();
    Token _skipWhiteSpace();

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8;
    Token m_token;
};

// src: PC_PDB_2019 0x1417edaf0
hkXmlStreamParser::Token hkXmlStreamParser::_skipWhiteSpace()
{
    Token token = m_token;
    while (token == TOKEN_WHITESPACE)
        token = advance();
    return token;
}
}   // namespace ns_Reader_skipWhiteSpace

// @f4 0x1417edb20  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:937
namespace ns_Reader_getBoolAttribute {
struct hkSubString {
public:
 const char* m_start;const char* m_end;
 hkSubString():m_start(0),m_end(0){}
 hkBool operator==(const char*)const;
};
class hkXmlStreamParser {public:hkResult getValue(const char*,hkSubString&)const;};
class Reader {
 hkXmlStreamParser m_parser;
protected:hkBool _getBoolAttribute(const char*,hkBool);
};
// src: PC_PDB_2019 0x1417edb20
hkBool Reader::_getBoolAttribute(const char* key,hkBool defaultValue) {
 hkSubString value;
 if(m_parser.getValue(key,value)==HK_SUCCESS){
  if(value=="\"true\"")return true;
  if(value=="\"false\"")return false;
 }
 return defaultValue;
}
}   // namespace ns_Reader_getBoolAttribute

// @f4 0x1417ede90  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:213
namespace ns_Reader_getType {
namespace hkString
{
    int strCmp(const char* a, const char* b);  // src: PC_PDB_2019 0x141654840
    int strNcmp(const char* a, const char* b, int count);  // src: PC_PDB_2019 0x141654870
    int atoi(const char* text, int base);  // src: PC_PDB_2019 0x141654a60
}

// src: PC_PDB_2019 0x141936050
class hkTypeManager
{
public:
    // src: PC_PDB_2019 hkTypeManager::Type
    struct Type;

    Type* addClass(const char* className);  // src: PC_PDB_2019 0x141936050
    Type* makePointer(Type* type);  // src: PC_PDB_2019 0x1419368c0
    Type* makeTuple(Type* type, int count);  // src: PC_PDB_2019 0x141936920

    char pad0[0x18];
    Type* m_builtInTypes[10];
};

class hkDataWorld
{
public:
    virtual void unk00();
    virtual void unk08();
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
    virtual hkTypeManager* getTypeManager();
};

inline bool isNumber(const char* text)
{
    while (*text)
    {
        if (*text < '0' || *text > '9')
        {
            break;
        }
        ++text;
    }
    return *text == 0;
}

namespace
{
// src: PC_PDB_2019 0x1417ede90
class Reader
{
protected:
    hkTypeManager::Type* _getType(const char* name, const char* className);

public:
    char pad0[0xb8];
    hkDataWorld* unkB8;
};

// src: PC_PDB_2019 0x1417ede90
hkTypeManager::Type* Reader::_getType(const char* name, const char* className)
{
    hkTypeManager* manager = unkB8->getTypeManager();
    switch (name[0])
    {
    case 'b':
        if (hkString::strCmp(name, "byte") == 0)
        {
            return manager->m_builtInTypes[2];
        }
        break;
    case 'i':
        if (hkString::strCmp(name, "int") == 0)
        {
            return manager->m_builtInTypes[4];
        }
        break;
    case 'r':
        if (hkString::strCmp(name, "real") == 0)
        {
            return manager->m_builtInTypes[3];
        }
        if (hkString::strCmp(name, "ref") == 0)
        {
            return manager->makePointer(manager->addClass(className));
        }
        break;
    case 's':
        if (hkString::strCmp(name, "string") == 0)
        {
            return manager->m_builtInTypes[5];
        }
        if (hkString::strCmp(name, "struct") == 0)
        {
            return manager->addClass(className);
        }
        break;
    case 'v':
        if (hkString::strCmp(name, "void") == 0)
        {
            return manager->m_builtInTypes[1];
        }
        if (hkString::strNcmp(name, "vec", 3) == 0)
        {
            if (isNumber(name + 3))
            {
                return manager->makeTuple(manager->m_builtInTypes[3], hkString::atoi(name + 3, 0));
            }
        }
        break;
    }
    return 0;
}
}
}   // namespace ns_Reader_getType

// @f4 0x1417ee5e0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:410
namespace ns_Reader_parseInt {
struct Reader;
struct Object2;
struct Object3;

struct Reader
{
    uint8_t pad0[0xb0];
    int mb0;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    int m0;
};

extern "C" void* hkXmlStreamParser_getBlockName(Reader*, void*) throw();
extern "C" Object2* hkSubString_operator_eq_char(void*, void*, void*) throw();
extern "C" void* Reader_pushBlock(Reader*) throw();
extern "C" void* hkXmlStreamParser_advance(Reader*) throw();
extern "C" int Reader_skipWhiteSpace(Reader*) throw();
extern "C" void* hkXmlStreamParser_getLexeme(Reader*, void*) throw();
extern "C" void* hkXmlStreamParser_parseInt(void*, void*, void*) throw();
extern "C" void* Reader_popBlock(Reader*, Object3*) throw();

void* Reader_parseInt(Reader* apThis, Object3* blockName, void* valueOut, void* apArg1)
{
    unsigned char tmp[24];
    char tmp2;
    int res;
    if (apThis->mb0 == 1)
    {
        void* result = hkXmlStreamParser_getBlockName(apThis, tmp);
        Object2* result2 = hkSubString_operator_eq_char(result, &tmp2, valueOut);
        if (result2->m0 != 0)
        {
            Reader_pushBlock(apThis);
            hkXmlStreamParser_advance(apThis);
            int result5 = Reader_skipWhiteSpace(apThis);
            if (result5 == 4)
            {
                void* result6 = hkXmlStreamParser_getLexeme(apThis, tmp);
                hkXmlStreamParser_parseInt(&res, result6, apArg1);
                if (res != 0)
                {
                    blockName->m0 = res;
                    return blockName;
                }
                hkXmlStreamParser_advance(apThis);
                Reader_popBlock(apThis, blockName);
                return blockName;
            }
        }
    }
    blockName->m0 = 1;
    return blockName;
}
}   // namespace ns_Reader_parseInt

// @f4 0x1417ee6b0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:437
namespace ns_Reader_parseReal {
struct hkSubString
{
    const char* m_start;
    const char* m_end;
    class hkBool operator==(const char* s) const;
};


struct hkResult
{
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(Enum e) : m_enum(e) {}
    bool operator==(Enum e) const { return m_enum == e; }
    bool operator!=(Enum e) const { return m_enum != e; }
    Enum m_enum;
};

class hkXmlStreamParser
{
public:
    enum Token { TOKEN_NONE = 0, TOKEN_BLOCK_START = 1, TOKEN_TEXT = 4 };
    Token advance();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& s, float& out);

    char pad00[0xb0];
    Token m_token;              // 0xb0
};

namespace {

class Reader : public hkXmlStreamParser
{
public:
    hkResult _parseReal(const char* blockName, float& valueOut);
    void Reader_pushBlock();                       // _pushBlock
    hkResult Reader_popBlock();                   // _popBlock
    Token Reader_skipWhiteSpace();                      // _skipWhiteSpace
};

// src: PC_PDB_2019 0x1417ee6b0
hkResult Reader::_parseReal(const char* blockName, float& valueOut)
{
    if (m_token != TOKEN_BLOCK_START || !(getBlockName() == blockName))
        return hkResult::HK_FAILURE;
    Reader_pushBlock();
    advance();
    if (Reader_skipWhiteSpace() != TOKEN_TEXT)
        return hkResult::HK_FAILURE;
    hkResult res = parseReal(getLexeme(), valueOut);
    if (res != hkResult::HK_SUCCESS)
        return res;
    advance();
    return Reader_popBlock();
}

}
}   // namespace ns_Reader_parseReal

// @f4 0x1417eeb40  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:488

void Reader_pushBlock(void* object);
void hkXmlStreamParser_advance(void* object);
int Reader_skipWhiteSpace(void* object);
void hkXmlStreamParser_getLexeme(void* object, uint64_t* value);
void hkXmlStreamParser_parseReal(int* result, uint64_t* value, uint64_t* input);
void Reader_popBlock(void* object, int* result);

int* Reader_parseRealVector(void* object, int* result, int* values, int count)
{
    Reader_pushBlock(object);
    hkXmlStreamParser_advance(object);

    for (int index = 0; index < count; ++index)
    {
        if (Reader_skipWhiteSpace(object) != 4)
        {
            *result = 1;
            return result;
        }

        Scratch scratch;
        hkXmlStreamParser_getLexeme(object, (uint64_t*)&scratch);

        int status;
        hkXmlStreamParser_parseReal(&status, (uint64_t*)&scratch, (uint64_t*)&values[index]);
        if (status != 0)
        {
            *result = status;
            return result;
        }

        hkXmlStreamParser_advance(object);
    }

    Reader_popBlock(object, result);
    return result;
}

// @f4 0x1417eeee0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:999
namespace ns_Reader_parseAndCreateObject {
// src: reasoned names for the two reference counts and their operations
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() throw();

    void addReference() const
    {
        ++m_refCount;
    }

    void removeReference() const throw()
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    void addExternalReference() const
    {
        ++m_externalCount;
        addReference();
    }

    void removeExternalReference() const throw()
    {
        --m_externalCount;
        removeReference();
    }

private:
    mutable uint16_t m_externalCount;
    mutable int m_refCount;
};


class hkDataObjectImpl : public hkDataRefCounted
{
};

// src: reasoned name for the class implementation handle
class hkDataClass
{
public:
    explicit hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}

private:
    const hkDataClassImpl* m_impl;
};

// src: PC_PDB_2019 0x1417eeee0
class hkDataObject
{
public:
    explicit hkDataObject(hkDataObjectImpl* impl) : m_impl(impl) {}

    hkDataObjectImpl* m_impl;
};

// src: reasoned name for the local external reference held while parsing
class ScopedObjectReference
{
public:
    explicit ScopedObjectReference(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl) {
            m_impl->addExternalReference();
        }
    }

    ~ScopedObjectReference() throw()
    {
        if (m_impl) {
            m_impl->removeExternalReference();
        }
    }

private:
    hkDataObjectImpl* m_impl;
};


// src: reasoned declarations from the data world virtual interface
class hkDataWorld
{
public:
    virtual ~hkDataWorld();
    virtual int getType() const;
    virtual hkTypeManager& getTypeManager();
    virtual hkDataObject getContents() const;
    virtual hkDataClassImpl* newClass(const hkDataClass& klass);
    virtual hkDataObjectImpl* newObject(const hkDataClass& klass, bool createdDuringPatching) const;
    virtual void newArray();
    virtual hkDataClassImpl* copyClassFromWorld(const char* name, const hkDataWorld& world);
    virtual void findObject();
    virtual void findAllClasses();
    virtual hkDataClassImpl* findClass(const char* name) const;
};

extern const char str_type[]; // src: STRING "type"
extern const char str_id[];
extern "C" const char* Reader_getAttribute(void* reader, const char* name);
extern "C" hkResult* Reader_parseObject(void* reader, hkResult* result, const hkDataObject& obj);
extern "C" hkResult* Reader_setReferencedObject(void* reader, hkResult* result, const char* id, const hkDataObject& obj);

namespace
{
class Reader
{
public:
    hkResult _parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut);

private:
    // src: reasoned layout for the data world member
    uintptr_t m_unk00;
    uintptr_t m_unk08;
    uintptr_t m_unk10;
    uintptr_t m_unk18;
    uintptr_t m_unk20;
    uintptr_t m_unk28;
    uintptr_t m_unk30;
    uintptr_t m_unk38;
    uintptr_t m_unk40;
    uintptr_t m_unk48;
    uintptr_t m_unk50;
    uintptr_t m_unk58;
    uintptr_t m_unk60;
    uintptr_t m_unk68;
    uintptr_t m_unk70;
    uintptr_t m_unk78;
    uintptr_t m_unk80;
    uintptr_t m_unk88;
    uintptr_t m_unk90;
    uintptr_t m_unk98;
    uintptr_t m_unka0;
    uintptr_t m_unka8;
    uintptr_t m_unkb0;
    hkDataWorld* m_world;
};

// src: PC_PDB_2019 0x1417eeee0
hkResult Reader::_parseAndCreateObject(const hkDataClassImpl* klassImpl, hkDataObject& objOut)
{
    if (!klassImpl) {
        const char* type = Reader_getAttribute(this, str_type);
        if (!type) {
            return HK_FAILURE;
        }
        klassImpl = m_world->findClass(type);
        if (!klassImpl) {
            return HK_FAILURE;
        }
    }

    const char* id = Reader_getAttribute(this, str_id);
    hkDataClass klass(klassImpl);
    hkDataObjectImpl* impl = m_world->newObject(klass, false);
    const hkDataObject obj(impl);
    ScopedObjectReference reference(impl);

    hkResult res;
    Reader_parseObject(this, &res, obj);
    hkResult result = res;
    if (result != HK_SUCCESS) {
        return result;
    }
    if (id) {
        result = *Reader_setReferencedObject(this, &res, id, obj);
        if (result != HK_SUCCESS) {
            return result;
        }
    }

    if (impl) {
        impl->addExternalReference();
    }
    if (objOut.m_impl) {
        objOut.m_impl->removeExternalReference();
    }
    objOut.m_impl = impl;
    return HK_SUCCESS;
}
}
}   // namespace ns_Reader_parseAndCreateObject

// @f4 0x1417ef040  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:1044
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_Reader_parseObject {
// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp + PC_PDB_2019 0x1417ef040
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkStringMap;
class hkParserBuffer;
class hkStreamReader;
class hkXmlLexAnalyzer;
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
template<> class hkStringMap<int, hkContainerHeapAllocator>
{
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;   // 0x0
};

// Havok/common/serialize/util/xml/hkparserbuffer.h:18  (size 0x40)
class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer();   // slot 0 (+0x0)
    int m_bufferStart;   // 0x10
    int m_lexemeStart;   // 0x14
    char* m_pos;   // 0x18
    hkArray<char, hkContainerHeapAllocator> m_buffer;   // 0x20
    hkStreamReader* m_reader;   // 0x30
    int m_row;   // 0x38
    int m_col;   // 0x3c
};

// Havok/common/serialize/util/xml/hkxmllexanalyzer.h:13  (size 0x58)
class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    virtual ~hkXmlLexAnalyzer();   // slot 0 (+0x0)
    hkParserBuffer m_buffer;   // 0x10
    int m_state;   // 0x50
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

// Havok/common/base/system/io/reader/hkstreamreader.h:20  (size 0x10)
class hkStreamReader : public hkReferencedObject
{
public:
};

// src: Havok 2013.2 Common/Serialize/TypeManager/hkTypeManager.h
class hkTypeManager
{
public:
    struct Type;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectDeclarations.h
class hkDataObject;
class hkDataClass;
class hkDataWorld;
class hkDataObjectImpl;
class hkDataClassImpl;

struct _hkDataObject_MemberHandle;
typedef const _hkDataObject_MemberHandle* hkDataObject_MemberHandle;
typedef int hkDataObject_Iterator;
typedef hkTypeManager::Type* hkDataObject_Type;

class hkDataObject_Value;

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}
    const char* m_name;
    const hkDataClassImpl* m_owner;
    hkTypeManager::Type* m_type;
    const void* m_valuePtr;
};

// src: Havok 2013.2 Common/Serialize/Data/hkDataObjectImpl.h
class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted();
    mutable hkUint16 m_memSize;
    mutable hkInt16 m_externalCount;
    mutable hkInt32 m_count;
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

class hkDataClass
{
public:
    typedef hkDataClass_MemberInfo MemberInfo;

    inline hkDataClass(hkDataClassImpl* impl) : m_impl(impl) {}
    inline ~hkDataClass() {}

    inline void getMemberInfo(int i, MemberInfo& info) const { m_impl->getMemberInfo(i, info); }
    inline int getMemberIndexByName(const char* name) const { return m_impl->getMemberIndexByName(name); }

private:
    hkDataClassImpl* m_impl;
};

class hkDataObject
{
public:
    typedef hkDataObject_Type Type;
    typedef hkDataObject_MemberHandle MemberHandle;
    typedef hkDataObject_Iterator Iterator;
    typedef hkDataObject_Value Value;
    typedef hkDataObject_Handle Handle;

    inline Value operator[](const char* name) { return m_impl->accessByName(name); }
    inline hkDataObjectImpl* getImplementation() { return m_impl; }

private:
    hkDataObjectImpl* m_impl;
};

namespace
{

struct Reader
{
    typedef hkXmlStreamParser::Token Token;

protected:
    void _pushBlock();
    hkResult _popBlock();
    const char* _getAttribute(const char* key);
    Token _skipWhiteSpace();
    hkResult _parseMemberValue(const hkDataClass::MemberInfo& minfo, hkDataObject::Value& valueOut);
    hkResult _parseObject(hkDataObject& obj);

    hkXmlStreamParser m_parser;
};

// src: Havok 2013.2 Common/Serialize/Tagfile/Xml/hkXmlTagfileReader.cpp:1042 + PC_PDB_2019 0x1417ef040
hkResult Reader::_parseObject(hkDataObject& obj)
{
    _pushBlock();

    hkDataClass klass(const_cast<hkDataClassImpl*>(obj.getImplementation()->getClass()));

    Token tok = m_parser.advance();
    while (true)
    {
        tok = _skipWhiteSpace();

        if (tok != hkXmlStreamParser::TOKEN_BLOCK_START)
        {
            break;
        }

        const char* memberName = _getAttribute("name");
        if (!memberName)
        {
            return HK_FAILURE;
        }

        int memberIndex = klass.getMemberIndexByName(memberName);
        if (memberIndex < 0)
        {
            return HK_FAILURE;
        }

        hkDataClass::MemberInfo memberInfo;
        klass.getMemberInfo(memberIndex, memberInfo);

        hkDataObject::Value value = obj[memberInfo.m_name];
        hkResult res = _parseMemberValue(memberInfo, value);
        if (res != HK_SUCCESS)
        {
            return res;
        }
    }

    if (_popBlock() != HK_SUCCESS)
    {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}

}
}   // namespace ns_Reader_parseObject
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417ef170  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:576
namespace ns_Reader_parseIntArray {
struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint32_t mode;
};

struct hkDataArrayImpl
{
    virtual void unk00();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual int getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void asInt();
    virtual void setInt();
    virtual void asInt64();
    virtual void setInt64(int index, void* value);
};

struct TempValue
{
    uint64_t unk00;
    uint64_t unk08;
};
int Reader_skipWhiteSpace(void*);
void Reader_parseInt(Context* self, int* status, void* tag, void** value);
void hkXmlStreamParser_getLexeme(void*,uint64_t*);
void hkXmlStreamParser_parseInt(int* status, TempValue* tmp, void** value);
void hkXmlStreamParser_advance(void*);

int* Reader_parseIntArray(Context* self, int* result, void* blockName, hkDataArrayImpl** target)
{
    int count = (*target)->getSize();
    int status;
    int res;
    void* out;
    void* out2;
    TempValue lexeme;

    for (int index = 0; index < count; ++index)
    {
        Reader_skipWhiteSpace(self);
        if (self->mode == 1)
        {
            Reader_parseInt(self, &status, blockName, &out);
            if (status != 0)
            {
                *result = status;
                return result;
            }
            (*target)->setInt64(index, out);
        }
        else if (self->mode == 4)
        {
            hkXmlStreamParser_getLexeme(self, (uint64_t*)&lexeme);
            hkXmlStreamParser_parseInt(&res, &lexeme, &out2);
            if (res != 0)
            {
                *result = res;
                return result;
            }
            (*target)->setInt64(index, out2);
            hkXmlStreamParser_advance(self);
        }
        else
        {
            *result = 1;
            return result;
        }
    }

    *result = 0;
    return result;
}
}   // namespace ns_Reader_parseIntArray

// @f4 0x1417ef290  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:618
namespace ns_Reader_parseRealArray {
// Havok result code. The copy constructor keeps the type out of registers, as in the tagfile reader.
struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    hkResult(Enum value = HK_FAILURE) : m_enum(value) {}
    hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};


struct hkXmlStreamParser {
    enum Token { TOKEN_END = 0, TOKEN_REAL = 1, TOKEN_STRING = 4 };
    Token _skipWhiteSpace();
    Token advance();
    hkSubString getLexeme() const;
    static hkResult parseReal(const hkSubString& text, float& value);

    char m_state[0xb0];
    Token m_token;
};



namespace {

class Reader : public hkXmlStreamParser {
public:
    hkResult _parseRealArray(const char* blockName, hkDataArray& arr);
    hkResult _parseReal(const char* blockName, float& value);
};

// src: PC_PDB_2019 0x1417ef290
hkResult Reader::_parseRealArray(const char* blockName, hkDataArray& arr) {
    const int count = arr.m_impl->getSize();
    for (int i = 0; i < count; ++i) {
        _skipWhiteSpace();
        if (m_token == TOKEN_REAL) {
            float v;
            hkResult res = _parseReal(blockName, v);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, v);
        } else if (m_token == TOKEN_STRING) {
            float v;
            hkResult res = hkXmlStreamParser::parseReal(getLexeme(), v);
            if (res.m_enum != hkResult::HK_SUCCESS)
                return res;
            arr.m_impl->setReal(i, v);
            advance();
        } else {
            return hkResult(hkResult::HK_FAILURE);
        }
    }
    return hkResult(hkResult::HK_SUCCESS);
}

}  // namespace
}   // namespace ns_Reader_parseRealArray

// @f4 0x1417ef3c0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:986
namespace ns_Reader_setReferencedObject {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

Object* Reader_requireReferenceInfo(void*, void*, void*, void*);

void* Reader_setReferencedObject(void* apArg1, Object2* apArg2, void* id, Object3* obj)
{
    Object* result = Reader_requireReferenceInfo(apArg1, id, id, obj);
    if (result->m0 != 0)
    {
        apArg2->m0 = 1;
        return apArg2;
    }
    void* value2 = obj->m0;
    apArg2->m0 = 0;
    result->m0 = value2;
    return apArg2;
}
}   // namespace ns_Reader_setReferencedObject

// @f4 0x1417ef420  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:973
namespace ns_Reader_requireReferenceInfo {
struct ReferenceInfo
{
    uint64_t m_object;
    uint64_t m_arrayRefs_m_data;
    uint32_t m_arrayRefs_m_size;
    uint32_t m_arrayRefs_m_capacityAndFlags;
    uint64_t m_objectRefs_m_data;
    uint32_t m_objectRefs_m_size;
    uint32_t m_objectRefs_m_capacityAndFlags;
};

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    uint8_t pad0[0x110];
};

struct hkContainerHeapAllocatorVTable
{
    uint8_t pad0[8];
    void* allocate;
};

struct hkContainerHeapAllocatorHolder
{
    hkContainerHeapAllocatorVTable* vtable;
};

struct ThreadHeap
{
    uint8_t pad0[0x58];
    hkContainerHeapAllocatorHolder* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

extern "C" uint64_t hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(const hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, uint64_t defaultValue);
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, uint64_t key, ReferenceInfo* value);

namespace
{
struct Reader
{
    ReferenceInfo* _requireReferenceInfo(const char* key);
};
}

// src: PC_PDB_2019 0x1417ef420
ReferenceInfo* Reader::_requireReferenceInfo(const char* key)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map = (hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator*)(this + 0x110);
    uint64_t hashedKey = (uint64_t)key;
    ReferenceInfo* info = (ReferenceInfo*)hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(map, hashedKey, 0);
    if (info != 0)
        return info;

    ThreadHeap* heap = (ThreadHeap*)((void* (__stdcall*)(unsigned long))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    info = (ReferenceInfo*)((void* (__stdcall*)(void*, size_t))heap->allocator->vtable->allocate)(heap->allocator, 0x28);
    if (info != 0)
    {
        info->m_object = 0;
        (&info->m_arrayRefs_m_data)[0] = 0;
        info->m_arrayRefs_m_size = 0;
        info->m_arrayRefs_m_capacityAndFlags = 0x80000000;
        info->m_objectRefs_m_data = 0;
        info->m_objectRefs_m_size = 0;
        info->m_objectRefs_m_capacityAndFlags = 0x80000000;
    }
    else
    {
        info = 0;
    }
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(map, hashedKey, info);
    return info;
}
}   // namespace ns_Reader_requireReferenceInfo

// @f4 0x1417ef610  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:153
namespace ns_Reader_parseObjectReferenceImpl_hkDataArray_Value {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)(this + 0xb0); }
};


// src: PC_PDB_2019 (hkDataArray_Value)
struct hkDataArray_Value
{
    hkDataArrayImpl* m_impl;
    int m_index;

    void setNull() { m_impl->setObject(m_index, 0); }
};

struct ReferenceInfo
{
    void* m_object;
    hkArray<hkDataArray_Value> m_arrayRefs;
};

extern const char str_Actor[16];
extern const char str_null_at_10[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataArray_Value& valueOut);

    void _pushBlock();
    hkResult _popBlock();
    const char* _getString(const hkSubString& str);
    ReferenceInfo& Reader_requireReferenceInfo(const char* id);
    const char* GetNullId() const { return *(const char* const*)(this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef610
hkResult Reader::_parseObjectReferenceImpl(hkDataArray_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == str_Actor + 0x10)
        {
            _pushBlock();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = _getString(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = Reader_requireReferenceInfo(id);
                    union { hkDataArray_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return _popBlock();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == str_null_at_10 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace ns_Reader_parseObjectReferenceImpl_hkDataArray_Value

// @f4 0x1417ef7b0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:153
namespace ns_Reader_parseObjectReferenceImpl_hkDataObject_Value {
// src: PC_PDB_2019 (hkSubString)
struct hkSubString
{
    hkBool operator==(const char* rhs) const;
    const char* m_start;
    const char* m_end;
};

// src: PC_PDB_2019 (hkXmlStreamParser)
class hkXmlStreamParser
{
public:
    enum Token
    {
        TOKEN_ERROR,
        TOKEN_BLOCK_START,
        TOKEN_BLOCK_START_END,
        TOKEN_BLOCK_END,
        TOKEN_TEXT
    };

    Token advance();
    Token _skipWhiteSpace();
    hkSubString getBlockName() const;
    hkSubString getLexeme() const;
    Token getToken() const { return *(const Token*)(this + 0xb0); }
};

class hkDataArrayImpl
{
public:
    virtual ~hkDataArrayImpl();
    virtual void getType();
    virtual void clear();
    virtual void reserve();
    virtual void setSize();
    virtual void getSize();
    virtual void getClass();
    virtual void getWorld();
    virtual void asStridedBasicArray();
    virtual void getUnderlyingIntegerSize();
    virtual void swizzleObjectMember();
    virtual void asVec();
    virtual void setVec();
    virtual void asString();
    virtual void setString();
    virtual void asReal();
    virtual void setReal();
    virtual void setHandle(const void* handle, void* obj);
};

// src: PC_PDB_2019 (hkDataObject_Value)
struct hkDataObject_Value
{
    hkDataArrayImpl* m_impl;
    const void* m_handle;

    void setNull() { m_impl->setHandle(m_handle, 0); }
};

struct ReferenceInfo
{
    char m_padding[0x18];
    hkArray<hkDataObject_Value> m_arrayRefs;
};

extern const char str_Actor[16];
extern const char str_null_at_10[16];

// The tagfile XML reader.  src: PC_PDB_2019 (`anonymous namespace'::Reader)
class Reader
{
public:
    hkResult _parseObjectReferenceImpl(hkDataObject_Value& valueOut);

    void _pushBlock();
    hkResult _popBlock();
    const char* _getString(const hkSubString& str);
    ReferenceInfo& Reader_requireReferenceInfo(const char* id);
    const char* GetNullId() const { return *(const char* const*)(this + 0x138); }

    hkXmlStreamParser m_parser;
};

// src: PC_PDB_2019 0x1417ef7b0
hkResult Reader::_parseObjectReferenceImpl(hkDataObject_Value& valueOut)
{
    m_parser._skipWhiteSpace();
    hkXmlStreamParser::Token tok = m_parser.getToken();
    if (tok == hkXmlStreamParser::TOKEN_BLOCK_START)
    {
        if (m_parser.getBlockName() == str_Actor + 0x10)
        {
            _pushBlock();
            m_parser.advance();
            if (m_parser._skipWhiteSpace() == hkXmlStreamParser::TOKEN_TEXT)
            {
                const char* id = _getString(m_parser.getLexeme());
                if (id == GetNullId())
                    valueOut.setNull();
                else
                {
                    ReferenceInfo& info = Reader_requireReferenceInfo(id);
                    union { hkDataObject_Value v; __m128 m; } copy;
                    copy.v = valueOut;
                    info.m_arrayRefs.pushBack(copy.v);
                }
                m_parser.advance();
                m_parser._skipWhiteSpace();
                return _popBlock();
            }
        }
    }
    else if (tok == hkXmlStreamParser::TOKEN_BLOCK_START_END)
    {
        if (m_parser.getBlockName() == str_null_at_10 + 0x10)
        {
            valueOut.setNull();
            return HK_SUCCESS;
        }
    }
    return HK_FAILURE;
}
}   // namespace ns_Reader_parseObjectReferenceImpl_hkDataObject_Value

// @f4 0x1417ef990  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkDataObject {
struct hkDataRefCounted
{
    virtual void unk00(int flags) = 0;

    uint16_t counter;
    int32_t m_count;
};

void hkArrayUtil_destruct_hkDataObject(hkDataRefCounted** t, uint32_t n)
{
    int64_t index = (int64_t)((int32_t)n - 1);
    if (index >= 0) {
        for (;;) {
            hkDataRefCounted* item = t[index];
            if (item != 0) {
                item->counter = (uint16_t)(item->counter - 1);
                int32_t remaining = item->m_count - 1;
                item->m_count = remaining;
                if (remaining == 0)
                    item->unk00(1);
            }
            --index;
            if (index < 0)
                break;
        }
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkDataObject

// @f4 0x1417ef9f0  Havok/common/serialize/util/xml/hkXmlStreamParser.inl:11
namespace ns_hkXmlStreamParser_getIntListAttribute_unsigned_short {
class hkXmlStreamParser {
public:
    hkResult getValue(const char* name, hkSubString& out) const;
    static hkResult parseInt(const hkSubString& s, hkInt64& out);

    hkResult getIntListAttribute(const char* name, hkArray<hkUint16>& out) const;
};

hkResult hkXmlStreamParser::getIntListAttribute(const char* key, hkArray<hkUint16>& out) const {
    hkSubString subString;
    subString.m_start = 0;
    subString.m_end = 0;
    if (getValue(key, subString) != HK_SUCCESS) {
        return HK_FAILURE;
    }
    if (*subString.m_start != '"' || *(subString.m_end - 1) != '"') {
        return HK_FAILURE;
    }
    subString.m_start++;
    subString.m_end--;
    const char* cur = subString.m_start;
    while (cur < subString.m_end) {
        const char* end = cur;
        while (end != subString.m_end && *end != ',') {
            ++end;
        }
        hkSubString substr;
        substr.m_start = cur;
        substr.m_end = end;
        hkInt64 valueOut;
        if (parseInt(substr, valueOut) == HK_FAILURE) {
            return HK_FAILURE;
        }
        out.pushBack((hkUint16)valueOut);
        cur = end + 1;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkXmlStreamParser_getIntListAttribute_unsigned_short

// @f4 0x1417efbd0
namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_ctor {
// src: REASONED - default constructor of hkStringMap<ReferenceInfo*, hkContainerHeapAllocator>,
// whose element type lives in an anonymous namespace and therefore has no shareable name.

struct hkContainerHeapAllocator
{
};

class hkReferenceInfo
{
};

template<class T, class Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap();
};

template<class T, class Alloc>
hkStringMap<T, Alloc>::hkStringMap()
    : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations())
{
}

template class hkStringMap<hkReferenceInfo *, hkContainerHeapAllocator>;
}   // namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_ctor

// @f4 0x1417efbf0  Havok/common/base/container/stringmap/hkstringmap.h:48

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* pThis, hkStringMapOperations operations);

void* hkStringMap_ReferenceInfo_hkContainerHeapAllocator_ctor(void* pThis)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(pThis, hkStringMapOperations());
    return pThis;
}

// @f4 0x1417efc60  Havok/common/base/container/substring/hkSubString.inl:11
namespace ns_hkSubString_ctor {
struct hkSubString {
    const uint8_t* m_start;
    const uint8_t* m_end;
};

int hkString_strLen(const uint8_t* data);

hkSubString* hkSubString_ctor(hkSubString* range, const uint8_t* cur)
{
    range->m_start = cur;
    int length = hkString_strLen(cur);
    range->m_end = cur + length;
    return range;
}
}   // namespace ns_hkSubString_ctor

// @f4 0x1417efcd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkXmlTagfileReader {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efcd0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_dtor_hkXmlTagfileReader

// @f4 0x1417efd30  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkXmlStreamParser_SubString_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efd30)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkXmlStreamParser_SubString_hkContainerHeapAllocator_dtor

// @f4 0x1417efd90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1417efd90
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkDataRefCounted
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_count;
};

class RefPtr
{
public:
	hkDataRefCounted* m_p;

	~RefPtr()
	{
		hkDataRefCounted* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_count == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1417efd90
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<RefPtr, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_dtor

// @f4 0x1417efe50  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_char_128_hkContainerHeapAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkInplaceArray_char_128_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_char_128_hkContainerHeapAllocator_dtor

// @f4 0x1417efeb0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_float_16_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417efeb0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_float_16_hkContainerHeapAllocator_dtor

// @f4 0x1417eff10  Havok/common/base/container/stringmap/hkstoragestringmap.h:25
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
void hkStorageStringMap_int_hkContainerHeapAllocator_clear(void*);

void hkStorageStringMap_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkStorageStringMap_int_hkContainerHeapAllocator_clear(apArg1);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(apArg1);
}

// @f4 0x1417eff40
namespace ns_ReferenceInfo_dtor {
struct ReferenceInfo;
struct hkMemoryAllocator;

struct ReferenceInfo
{
    uint8_t pad0[0x8];
    void* m_arrayRefs_m_data; // +0x8
    int m_arrayRefs_m_size; // +0x10
    int m_arrayRefs_m_capacityAndFlags; // +0x14
    void* m_objectRefs_m_data; // +0x18
    int m_objectRefs_m_size; // +0x20
    int m_objectRefs_m_capacityAndFlags; // +0x24
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void ReferenceInfo_dtor(ReferenceInfo* apArg1)
{
    int value = apArg1->m_objectRefs_m_capacityAndFlags;
    apArg1->m_objectRefs_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_objectRefs_m_data, (value & 0x3fffffff) * 0x10);
    }
    apArg1->m_objectRefs_m_data = 0;
    apArg1->m_objectRefs_m_capacityAndFlags = 0x80000000;
    int value2 = (&apArg1->m_arrayRefs_m_capacityAndFlags)[0];
    apArg1->m_arrayRefs_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_arrayRefs_m_data, (value2 & 0x3fffffff) * 0x10);
    }
    (&apArg1->m_arrayRefs_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_arrayRefs_m_data = 0;
}
}   // namespace ns_ReferenceInfo_dtor

// @f4 0x1417effd0
namespace ns_hkXmlLexAnalyzer_dtor {
struct hkXmlLexAnalyzer;

struct hkXmlLexAnalyzer
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkParserBuffer_dtor(void*);

void* hkXmlLexAnalyzer_dtor(hkXmlLexAnalyzer* apArg1)
{
    hkParserBuffer_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkXmlLexAnalyzer_dtor

// @f4 0x1417f0000
namespace ns_hkXmlStreamParser_dtor {
// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok SDK (hkArray layout and flags)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};



class hkStreamReader;

// src: PC_PDB_2019 (hkParserBuffer::~hkParserBuffer is virtual)
class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer() throw();

    hkArray<char>   m_buffer;       // 10
    hkStreamReader* m_reader;       // 20
    int             m_pos;          // 28
    int             m_lexemeStart;  // 2C
    int             m_row;          // 30
    int             m_col;          // 34
    int             m_lexemeRow;    // 38
    int             m_lexemeCol;    // 3C
    int             m_bufferSize;   // 40
};

// src: Havok SDK
class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    hkParserBuffer m_buffer;  // 10
};

// src: PC_PDB_2019 (callee name)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();

    void* m_elem;     // 00
    int   m_numElems; // 08
    int   m_hashMod;  // 0C
    bool  m_ownsElems; // 10
};

// src: Havok SDK
template <class V, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (layout)
class __declspec(novtable) hkXmlStreamParser : public hkReferencedObject
{
public:
    struct SubString
    {
        int m_start;
        int m_end;
    };

    enum Token
    {
        TOKEN_ERROR
    };

    virtual ~hkXmlStreamParser() throw();

    hkStringMap<int, hkContainerHeapAllocator>               m_attribMap;   // 10
    hkArray<const char*, hkContainerHeapAllocator>           m_keys;        // 28
    hkArray<char, hkContainerHeapAllocator>                  m_keyStorage;  // 38
    hkXmlLexAnalyzer                                         m_lex;         // 48
    hkArray<SubString, hkContainerHeapAllocator>             m_lexemes;     // A0
    Token                                                    m_token;       // B0
};

// src: PC_PDB_2019 0x1417f0000
hkXmlStreamParser::~hkXmlStreamParser() throw()
{
}
}   // namespace ns_hkXmlStreamParser_dtor

// @f4 0x1417f0100  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:20
namespace ns_ReferenceInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void ReferenceInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_ReferenceInfo_operator_new

// @f4 0x1417f0130  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:20
namespace ns_ReferenceInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void ReferenceInfo_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_ReferenceInfo_operator_delete

// @f4 0x1417f0190  Havok/common/serialize/data/hkDataObject.inl:104
namespace ns_hkDataObject_operator_assign {
struct hkDataRefCounted
{
    virtual void unk00(int flags) = 0;

    uint16_t weakCount;
    uint32_t m_count;
};

struct Handle
{
    hkDataRefCounted* ptr;
};

void hkDataObject_operator_assign(Handle* dest, Handle* o)
{
    hkDataRefCounted* incoming = o->ptr;
    if (incoming != 0)
    {
        ++incoming->weakCount;
        ++incoming->m_count;
    }

    hkDataRefCounted* previous = dest->ptr;
    if (previous != 0)
    {
        previous->weakCount += (uint16_t)0xffff;
        if (--previous->m_count == 0)
            previous->unk00(1);
    }

    dest->ptr = o->ptr;
}
}   // namespace ns_hkDataObject_operator_assign

// @f4 0x1417f0200  Havok/common/base/container/substring/hkSubString.h:67
namespace ns_hkSubString_operator_ne {
// src: PC_PDB_2019 0x1417f0200
// hkSubString::operator!=


class hkSubString
{
public:
    hkBool operator==(const char* rhs) const;
    hkBool operator!=(const char* rhs) const;

private:
    const char* m_start;    // 0x00
    const char* m_end;      // 0x08
};

hkBool hkSubString::operator!=(const char* rhs) const
{
    return !(*this == rhs);
}
}   // namespace ns_hkSubString_operator_ne

// @f4 0x1417f0230  Havok/common/serialize/data/hkDataObject.inl:149
namespace ns_hkDataObject_operator_index_hkXmlTagfileReader {
struct Object;
struct hkDataObjectImpl;

struct Object
{
    hkDataObjectImpl* m0; // +0x0
};

struct hkDataObjectImpl
{
    virtual void vf0();
    virtual void getHandle();
    virtual void getClass();
    virtual void accessByName(void*);
};


void* hkDataObject_operator_index_hkXmlTagfileReader(Object* apArg1, void* apArg2)
{
    apArg1->m0->accessByName(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_operator_index_hkXmlTagfileReader

// @f4 0x1417f0250
namespace ns_ReferenceInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void ReferenceInfo_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    ReferenceInfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_ReferenceInfo_scalar_deleting_dtor

// @f4 0x1417f02a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkXmlStreamParser_SubString_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkXmlStreamParser_SubString_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkXmlStreamParser_SubString_clearAndDeallocate

// @f4 0x1417f0300  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkXmlTagfileReader {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1417f0300
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkbEventPayload : public hkReferencedObject
{
};



typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkXmlTagfileReader

// @f4 0x1417f03a0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkDataClass
{
	namespace Cinfo
	{
		struct Member
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f03a0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkDataClass::Cinfo::Member>;
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_expandOne

// @f4 0x1417f03f0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:88
void Reader_parseObjectReferenceImpl_hkDataArray_Value(void*, void*);

void* Reader_parseObjectReference_hkDataArray_Value(void* apArg1, void* apArg2)
{
    Reader_parseObjectReferenceImpl_hkDataArray_Value(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417f0410  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:89
void Reader_parseObjectReferenceImpl_hkDataObject_Value(void*, void*);

void* Reader_parseObjectReference_hkDataObject_Value(void* apArg1, void* apArg2)
{
    Reader_parseObjectReferenceImpl_hkDataObject_Value(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417f0430  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataObject_pushBack {
struct QwordArray;

struct RefCounted {
    uint64_t unk00;
    uint16_t refCount16;
    uint32_t refCount32;
};

struct PtrArray {
    RefCounted** items;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArrayBase_hkDataObject_pushBack(PtrArray* array, void* alloc, RefCounted** t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 8);

    RefCounted** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted* value = *t;
        *slot = value;
        if (value != 0)
        {
            ++value->refCount16;
            ++value->refCount32;
        }
    }
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkDataObject_pushBack

// @f4 0x1417f04a0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:33
namespace ns_ReferenceInfo_assign {
struct hkDataObjectImpl {
    virtual void unk00(int flags) = 0;
    uint16_t refCount16;
    uint16_t unk0a;
    long m_count;
};


struct hkDataObject_Value {
    void* m_impl;
    uint64_t m_handle;
};

struct ReferenceInfo {
    hkDataObjectImpl* m_object;
    hkDataArray_Value* m_arrayRefs_m_data;
    int32_t m_arrayRefs_m_size;
    uint32_t m_arrayRefs_m_capacityAndFlags;
    hkDataObject_Value* m_objectRefs_m_data;
    int32_t m_objectRefs_m_size;
    void assign();
};

void ReferenceInfo::assign()
{
    int i = 0;
    for (; i < m_arrayRefs_m_size; i++) {
        hkDataObjectImpl* shared = m_object;
        if (shared) {
            ++shared->refCount16;
            ++shared->m_count;
        }
        hkDataArray_Value* entry = &m_arrayRefs_m_data[i];
        void* m_impl = entry->m_impl;
        void** vtable = *(void***)m_impl;
        ((void(__fastcall*)(void*, uint32_t, hkDataObjectImpl*))vtable[0xb0 / 8])(m_impl, entry->m_index, shared);
        if (shared) {
            --shared->refCount16;
            if (--shared->m_count == 0)
                shared->unk00(1);
        }
    }

    for (int j = 0; j < m_objectRefs_m_size; j++) {
        hkDataObject_Value* entry = &m_objectRefs_m_data[j];
        void* obj = entry->m_impl;
        void** vtable = *(void***)obj;
        ((void(__fastcall*)(void*, uint64_t, hkDataObjectImpl*))vtable[0xb8 / 8])(obj, entry->m_handle, m_object);
    }
}
}   // namespace ns_ReferenceInfo_assign

// @f4 0x1417f0590  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkDataObject_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1417f0590
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkbEventPayload : public hkReferencedObject
{
};



typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::clear();
}   // namespace ns_hkArrayBase_hkDataObject_clear

// @f4 0x1417f06c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkXmlTagfileReader {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1417f06c0
template <>
void hkArray<const char*, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkXmlTagfileReader

// @f4 0x1417f0720  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkXmlStreamParser {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f0720)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkXmlStreamParser

// @f4 0x1417f0780  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1417f0780
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkDataRefCounted
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_count;
};

class RefPtr
{
public:
	hkDataRefCounted* m_p;

	~RefPtr()
	{
		hkDataRefCounted* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_count == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1417f0780
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<RefPtr, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417f0820  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_expandOne {
class hkTypeManager
{
public:
    class Type;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char* name;
            hkTypeManager::Type* type;
            const void* valuePtr;
        };
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1417f0820
template <>
hkDataClass::Cinfo::Member& hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkDataClass::Cinfo::Member));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_expandOne

// @f4 0x1417f08f0  Havok/common/base/container/stringmap/hkstoragestringmap.h:33
extern char hkContainerHeapAllocator_s_alloc;

void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(void* context);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void* context, bool* flag, void* value);
void* hkString_strDup_hkMemoryAllocator(void* source, uint8_t* data);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* context, void* value, int64_t index);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(void* context, void* value);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(void* context, void* value, int64_t index);

void* hkStorageStringMap_int_hkContainerHeapAllocator_insert(void* context, void* source, int index)
{
    bool flag;
    void* ctx = context;
    void* src = source;
    void* result;
    void* value = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(ctx);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(ctx, &flag, value);
    if (!flag)
    {
        result = hkString_strDup_hkMemoryAllocator(src, reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(ctx, result, index);
    }
    else
    {
        result = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(ctx, value);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(ctx, value, index);
    }
    return result;
}

// @f4 0x1417f09a0  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_ReferenceInfo_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1417f09d0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_pushBack {
struct QwordArray;

struct RefCounted {
    uint64_t unk00;
    uint16_t refCount16;
    uint32_t refCount32;
};

struct RefArray {
    RefCounted** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArray_hkDataObject_hkContainerHeapAllocator_pushBack(RefArray* array, RefCounted** e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 8);

    RefCounted** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted* object = *e;
        *slot = object;
        if (object != 0)
        {
            ++object->refCount16;
            ++object->refCount32;
        }
    }
    ++array->size;
}
}   // namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_pushBack

// @f4 0x1417f0a40  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:29
namespace ns_ReferenceInfo_remember_hkDataArray_Value {
struct QwordArray;

struct hkDataArray_Value
{
    uint64_t m_impl;
    uint64_t unk08;
};

struct PairArray
{
    hkDataArray_Value* data;
    int32_t size;
    uint32_t capacityBits;
};

struct ReferenceInfo
{
    uint32_t unk00;
    uint32_t unk04;
    PairArray m_arrayRefs;
    void remember(const hkDataArray_Value* entry);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void ReferenceInfo::remember(const hkDataArray_Value* value)
{
    PairArray* array = &m_arrayRefs;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x10);

    hkDataArray_Value* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace ns_ReferenceInfo_remember_hkDataArray_Value

// @f4 0x1417f0aa0  Havok/common/serialize/tagfile/xml/hkXmlTagfileReader.cpp:25
namespace ns_ReferenceInfo_remember_hkDataObject_Value {
struct QwordArray;

struct hkDataObject_Value
{
    uint64_t m_impl;
    uint64_t m_handle;
};

struct PairArray
{
    hkDataObject_Value* data;
    int32_t size;
    uint32_t capacityBits;
};

struct ReferenceInfo
{
    uint64_t m_object;
    uint64_t m_arrayRefs_m_data;
    uint64_t unk10;
    PairArray m_objectRefs;
    void remember(const hkDataObject_Value* entry);
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void ReferenceInfo::remember(const hkDataObject_Value* value)
{
    PairArray* array = &m_objectRefs;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x10);

    hkDataObject_Value* slot = array->data + array->size;
    if (slot != 0)
        *slot = *value;

    array->size++;
}
}   // namespace ns_ReferenceInfo_remember_hkDataObject_Value

// @f4 0x1417f0b40  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_float_hkContainerHeapAllocator_setSize_hkXmlTagfileReader {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417f0b40
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_setSize_hkXmlTagfileReader
