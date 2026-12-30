// hkVariantDataUtil: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkClass;
class hkClassMember;
class hkClassNameRegistry;
class hkHalf;
struct hkStridedBasicArray;
class hkTypeInfoRegistry;
struct hkVariant;
class hkVtableClassRegistry;

struct hkVariantDataUtil
{
public:
    static void setReal(int, void *, float);
    static void setHalf(int, void *, hkHalf);
    static __int64 getInt(int, int, const void *);
    static __int64 getInt(int, const void *);
    static void setInt(int, int, void *, __int64);
    static void setInt(int, void *, __int64);
    static void setString(int, void *, const char *);
    static hkBool needsConstruction(const hkTypeInfoRegistry *, hkClassMember &);
    static void newInstance(const hkClass &, void *);
    static void finishObject(const hkTypeInfoRegistry *, const hkClass &, void *);
    static void newArray(const hkTypeInfoRegistry *, int, const hkClass *, void *, int, int);
    static void newArray(const hkTypeInfoRegistry *, const hkClass &, void *, int, int);
    static void finishObjectArray(const hkTypeInfoRegistry *, const hkClass &, void *, int, int);
    static void deleteArray(const hkTypeInfoRegistry *, int, const hkClass *, void *, int, int);
    static void deleteArray(const hkTypeInfoRegistry *, const hkClass &, void *, int, int);
    static void *setArraySize(const hkTypeInfoRegistry *, void *, int, const hkClass *, int);
    static unsigned __int64 calcElementSize(int, int, const hkClass *, int);
    static int calcElementSize(int, const hkClass *);
    static int calcNumReals(int, int);
    static void setReals(int, int, const float *, void *, int);
    static hkVariant getObject(int, const hkClass *, const hkVtableClassRegistry *, const hkClassNameRegistry *, const void *);
    static const hkClass *findMostDerivedClass(const void *, const hkVtableClassRegistry *, const hkClassNameRegistry *);
    static hkVariant getVariantWithMostDerivedClass(const hkClass *, const void *, const hkVtableClassRegistry *, const hkClassNameRegistry *);
    static void setPointer(const hkClass &, void *, void **, hkBool);
    static unsigned __int64 calcBasicElementSize(int, const hkClass *);
    static void convertTypeToInt32Array(int, const void *, int *, int);
    static void convertInt32ToTypeArray(const int *, int, void *, int);
    static void convertUint32ToTypeArray(const unsigned int *, int, void *, int);
    static void convertInt64ToTypeArray(const __int64 *, int, void *, int);
    static void convertTypeToBoolArray(int, const void *, hkBool *, int);
    static void convertBoolToTypeArray(const hkBool *, int, void *, int);
    static void convertTypeToTypeArray(int, const void *, int, void *, int);
    static void stridedCopy(const void *, int, void *, int, int, int);
    static void convertArray(const hkStridedBasicArray &, const hkStridedBasicArray &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float getReal(int, const void *);
    static const char *getString(int, const void *);
    static void deleteInstance(const hkTypeInfoRegistry *, const hkClass &, void *);
    static void finishObjectWithoutTracker(const hkTypeInfoRegistry *, const hkClass &, void *);
    static void clearArray(const hkTypeInfoRegistry *, void *, int, const hkClass *);
    static int getArraySize(void *);
    static void *reserveArray(void *, int, const hkClass *, int);
};   // 0x1
