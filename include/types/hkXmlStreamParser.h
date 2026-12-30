// hkXmlStreamParser: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkXmlLexAnalyzer.h"

class hkBool;
class hkOstream;
struct hkResult;
class hkStringBuf;
struct hkSubString;

class hkXmlStreamParser : public hkReferencedObject
{
public:
    virtual ~hkXmlStreamParser();
    int advance();
    hkSubString getBlockName() const;
    int getToken() const;
    hkResult getValue(const char *, hkSubString &) const;
    hkResult getIntAttribute(const char *, int &) const;
    hkBool hasAttribute(const char *) const;
    hkSubString getLexeme() const;
    void dumpParse(hkOstream &);
    static hkBool needsDecode(const hkSubString &);
    static hkResult decodeString(const hkSubString &, hkStringBuf &);
    static hkResult parseInt(const hkSubString &, __int64 &);
    static hkResult parseInt(const hkSubString &, int &, unsigned __int64 &);
    static hkResult parseReal(const hkSubString &, float &);
    void _pushLexeme();
    int _parseBlock();
    int _parseQBlock();
    void _extractAttributes();
    int _advance();

    __declspec(align(8)) uint8_t m_attribMap[0x18];   // hkStringMap<int,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_keys[0x10];   // hkArray<char const *,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_keyStorage[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x38
    hkXmlLexAnalyzer m_lex;   // 0x48
    __declspec(align(8)) uint8_t m_lexemes[0x10];   // hkArray<hkXmlStreamParser::SubString,hkContainerHeapAllocator>, 0xa0
    int m_token;   // 0xb0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    hkResult getRealAttribute(const char *, float &) const;
};   // 0xb8
