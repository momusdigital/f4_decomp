// hkBlockStreamCommandWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSecondaryCommandDispatcher.h"

class hkCommand;

class hkBlockStreamCommandWriter : public hkSecondaryCommandDispatcher
{
public:
    virtual ~hkBlockStreamCommandWriter();
    virtual void exec(const hkCommand &);
    void *allocBuffer(int);

    __declspec(align(8)) uint8_t m_writer[0x28];   // hkBlockStream<hkCommand>::Writer, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void append(const hkCommand &);
};   // 0x38
