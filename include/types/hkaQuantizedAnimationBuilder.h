// hkaQuantizedAnimationBuilder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQuaternionf;
class hkSimdFloat32;

class hkaQuantizedAnimationBuilder
{
public:
    static void getRange(hkSimdFloat32 &, hkSimdFloat32 &, const float *, int, int);
    void align(const int);
    static void align(unsigned int &, int);
    void appendData(const float &);
    void appendData(const unsigned int &);
    void appendData(const unsigned short &);
    void appendData(const void *, int);
    static void quantizeQuaternion(unsigned short *, const hkQuaternionf &);

    __declspec(align(8)) uint8_t m_data[0x8];   // hkArray<unsigned char,hkContainerHeapAllocator> &, 0x0
    __declspec(align(8)) uint8_t m_endian[0x8];   // unsigned int &, 0x8
    __declspec(align(8)) uint8_t m_skeleton[0x8];   // const hkaSkeleton * &, 0x10
    __declspec(align(8)) uint8_t m_type[0x8];   // hkEnum<enum hkaAnimation::AnimationType,int> &, 0x18
};   // 0x20
