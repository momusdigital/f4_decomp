// hkaSignedQuaternion: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQuaternionf;

class hkaSignedQuaternion
{
public:
    static void packSignedQuaternion16(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion24(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion32(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion40(const hkQuaternionf *, unsigned char *);
    static void packSignedQuaternion48(const hkQuaternionf *, unsigned char *);
    static void unpackSignedQuaternion16(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion24(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion32(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion40(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion48(const unsigned char *, hkQuaternionf *);
    static void unpackSignedQuaternion128(const unsigned char *, hkQuaternionf *);
    static float getApproximateAccuracySignedQuaternion24();
    static float getApproximateAccuracySignedQuaternion40();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void packSignedQuaternion128(const hkQuaternionf *, unsigned char *);
    static void handleEndianSignedQuaternion24(unsigned char *);
    static void handleEndianSignedQuaternion16(unsigned char *);
    static void handleEndianSignedQuaternion32(unsigned char *);
    static void handleEndianSignedQuaternion40(unsigned char *);
    static void handleEndianSignedQuaternion48(unsigned char *);
    static float getApproximateAccuracySignedQuaternion16();
    static float getApproximateAccuracySignedQuaternion32();
    static float getApproximateAccuracySignedQuaternion48();
    static float getApproximateAccuracySignedQuaternion128();
};   // 0x1
