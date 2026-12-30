// hkProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkDebugDisplayHandler;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkProcessHandler;

class hkProcess
{
public:
    virtual ~hkProcess();
    virtual int getProcessTag();
    virtual int getType() const;
    virtual void getConsumableCommands(unsigned char *&, int &);
    virtual void consumeCommand(unsigned char);
    virtual bool isOk();
    virtual void init();
    virtual void step(float);

    hkBool m_selectable;   // 0x8
    hkDisplaySerializeIStream *m_inStream;   // 0x10
    hkDisplaySerializeOStream *m_outStream;   // 0x18
    hkDebugDisplayHandler *m_displayHandler;   // 0x20
    hkProcessHandler *m_processHandler;   // 0x28
};   // 0x30
