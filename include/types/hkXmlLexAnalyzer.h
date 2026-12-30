// hkXmlLexAnalyzer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkParserBuffer.h"

class hkBool;
struct hkSubString;

class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    virtual ~hkXmlLexAnalyzer();
    int advance();
    hkSubString getLexeme(int, int) const;
    hkSubString getLexeme() const;
    static hkBool isLetter(char);
    static hkBool isDigit(char);
    static hkBool isAlphaNumeric(char);
    static hkBool isWhiteSpace(char);
    int _lexComment();
    int _matchInBrackets();
    int _lexText();
    int _matchOutsideBrackets();
    int _lexQuotedString();
    int _handleError(const char *);
    int _lexIdentifier();
    int _lexWhiteSpace();

    hkParserBuffer m_buffer;   // 0x10
    int m_state;   // 0x50
};   // 0x58
