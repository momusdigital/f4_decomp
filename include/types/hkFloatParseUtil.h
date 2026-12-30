// hkFloatParseUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkResult;
class hkStringBuf;
struct hkSubString;

class hkFloatParseUtil
{
public:
    static int getFloatType(double);
    static int getFloatType(float);
    static bool equals(double, double);
    static bool equals(float, float);
    static void calcFloatText(double, hkStringBuf &);
    static void calcFloatText(float, hkStringBuf &);
    static void calcFloatTextWithPoint(double, hkStringBuf &);
    static void calcFloatTextWithPoint(float, hkStringBuf &);
    static hkResult parseFloat(const hkSubString &, float &);
};   // 0x1
