// hkSocket: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkBool;
struct hkResult;
class hkStreamReader;
class hkStreamWriter;
class hkStringBuf;

class hkSocket : public hkReferencedObject
{
public:
    virtual ~hkSocket();
    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void *, int);
    virtual int write(const void *, int);
    virtual hkResult connect(const char *, int);
    virtual hkResult listen(int);
    virtual hkResult asyncSelect(void *, unsigned int, int);
    virtual bool canRead();
    virtual hkSocket *pollForNewClient();
    virtual void getAddress(hkStringBuf &, int &) const;
    hkStreamReader &getReader();
    hkStreamWriter &getWriter();

    __declspec(align(8)) uint8_t m_reader[0x18];   // hkSocket::ReaderAdapter, 0x10
    __declspec(align(8)) uint8_t m_writer[0x18];   // hkSocket::WriterAdapter, 0x28
};   // 0x40
