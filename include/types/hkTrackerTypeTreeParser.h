// hkTrackerTypeTreeParser: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
struct hkSubString;
class hkTrackerTypeTreeCache;
class hkTrackerTypeTreeNode;

class hkTrackerTypeTreeParser
{
public:
    static const hkTrackerTypeTreeNode *parseType(const hkSubString &, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode *parseType(const char *, hkTrackerTypeTreeCache &);
    static const hkTrackerTypeTreeNode *parseNewType(const hkSubString &, hkTrackerTypeTreeCache &);
    static hkBool _isLetter(char);
    static hkBool _isDigit(char);
    static int _calcBuiltInType(const hkSubString &);
};   // 0x1
