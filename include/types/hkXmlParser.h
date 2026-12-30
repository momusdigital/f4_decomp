// hkXmlParser: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

struct hkResult;
class hkStreamReader;

class hkXmlParser : public hkReferencedObject
{
public:
    virtual ~hkXmlParser();
    virtual hkResult nextNode(void **, hkStreamReader *);
    virtual void putBack(void *);
    virtual void expandNode();
    static int translateEntities(char *, const char *);
    static int canonicalize(char *, const char *, const char *);
    const char *getLastError() const;

    __declspec(align(8)) uint8_t m_pendingNodes[0x10];   // hkArray<hkXmlParser::Node *,hkContainerHeapAllocator>, 0x10
    hkStringPtr m_lastError;   // 0x20
};   // 0x28
