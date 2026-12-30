// Functions of Havok/common/serialize/util/xml/hkXmlStreamParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hkStringMapOperations.h"
#include "types/hkStreamReader.h"
#include "types/hkParserBuffer.h"

// @f4 0x141941f30  Havok/common/serialize/util/xml/hkXmlStreamParser.cpp:15


class hkXmlLexAnalyzer : public hkReferencedObject {
public:
    explicit hkXmlLexAnalyzer(hkStreamReader* reader);
    virtual ~hkXmlLexAnalyzer();

private:
    hkParserBuffer m_buffer;
    int m_token;
};


template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    explicit hkCachedHashMap(Operations operations);
    ~hkCachedHashMap();

private:
    struct Element;
    Element* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

template <class V, class Allocator>
class hkStringMap {
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;

public:
    hkStringMap() : m_map(hkStringMapOperations()) {}
};

class hkXmlStreamParser : public hkReferencedObject {
public:
    explicit hkXmlStreamParser(hkStreamReader* reader);
    virtual ~hkXmlStreamParser();

private:
    struct SubString {
        int m_start;
        int m_end;
    };
    enum Token { TOKEN_ERROR = 6 };

    hkStringMap<int, hkContainerHeapAllocator> m_attribMap;
    hkArray<const char*> m_keys;
    hkArray<char> m_keyStorage;
    hkXmlLexAnalyzer m_lex;
    hkArray<SubString> m_lexemes;
    Token m_token;
};

// src: PC_PDB_2019 0x141941f30
hkXmlStreamParser::hkXmlStreamParser(hkStreamReader* reader) : m_lex(reader), m_token(TOKEN_ERROR)
{
}
