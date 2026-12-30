// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141a91860, hkCommandRouter::consumeCommands); layout via Geiger-1 hklayout.
// hkMultiMap members getNext/getValue/isValid/hasKey per Havok 2014 SDK Common/Base/Container/PointerMultiMap/hkMultiMap.h:232-270 and hkPointerMultiMap.h.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
#include "types/hkStreamReader.h"
#include "types/hkProcessHandler.h"

class hkCommandRouter;
class hkDebugDisplayHandler;
class hkDisplaySerializeIStream;
class hkIArchive;
class hkProcess;

#include "hkMultiMap.h"

template <>
inline hkMultiMap<hkUint64, hkUint64>::Iterator hkMultiMap<hkUint64, hkUint64>::getNext(Iterator it, hkUint64 key) const
{
    int i = HK_MULTI_MAP_ITERATOR_TO_INDEX(it);
    int hashMod = (int)m_hashMod;
    for (i += 1; ; i = 0)
    {
        for (; i <= hashMod; ++i)
        {
            if (!hkMultiMapOperations<hkUint64>::isValid(m_elem[i].key)) return HK_MULTI_MAP_INDEX_TO_ITERATOR(hashMod + 1);
            if (hkMultiMapOperations<hkUint64>::equal(m_elem[i].key, key)) return HK_MULTI_MAP_INDEX_TO_ITERATOR(i);
        }
    }
}

class hkReplayStreamReader : public hkStreamReader
{
public:
    hkReplayStreamReader(hkStreamReader* s) : m_stream(s), m_rpos(0) { m_stream->addReference(); }
    virtual ~hkReplayStreamReader() {}
    void rewind() { m_rpos = 0; }
    hkStreamReader* m_stream;
    int m_rpos;
    hkArray<char, hkContainerHeapAllocator> m_buffer;
};

class hkIArchive : public hkReferencedObject
{
public:
    virtual ~hkIArchive();
    void readArrayGeneric(void* array, int elemsize, int arraySize);
    hkBool isOk() const;
    hkStreamReader* getStreamReader();
    void setStreamReader(hkStreamReader* newBuf);
    unsigned char read8u() { unsigned char c; readArrayGeneric(&c, 1, 1); return c; }
    unsigned __int64 read64u() { unsigned __int64 c; readArrayGeneric(&c, 8, 1); return c; }
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

class hkDisplaySerializeIStream : public hkIArchive
{
public:
    virtual ~hkDisplaySerializeIStream();
    void readQuadVector4(hkVector4f& v);
};

class hkDisplaySerializeOStream;

class hkProcess
{
public:
    virtual ~hkProcess();
    virtual int getProcessTag();
    virtual int getType() const;
    virtual void getConsumableCommands(unsigned char*& commands, int& numCommands);
    virtual void consumeCommand(unsigned char command);
    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;
};

class hkCommandRouter : public hkReferencedObject
{
public:
    virtual ~hkCommandRouter();
    hkBool consumeCommands(hkDisplaySerializeIStream* stream);
    struct Map
    {
        hkMultiMap<hkUint64, hkUint64> m_map;
        typedef hkMultiMap<hkUint64, hkUint64>::Iterator Iterator;
        hkBool hasKey(hkUint8 key) const { return m_map.isValid(m_map.findKey((hkUint64)key)); }
        Iterator findKey(hkUint8 key) const { return m_map.findKey((hkUint64)key); }
        hkBool32 isValid(Iterator it) const { return m_map.isValid(it); }
        Iterator getNext(Iterator it, hkUint8 key) const { return m_map.getNext(it, (hkUint64)key); }
        hkProcess* getValue(Iterator it) const { return (hkProcess*)m_map.getValue(it); }
    };
    Map m_commandMap;
    bool m_haveClientVersion;
};

hkBool hkCommandRouter::consumeCommands(hkDisplaySerializeIStream* stream)
{
    unsigned char command = stream->read8u();
    while (stream->isOk() && command != 0xf0)
    {
        bool commandsConsumed = false;
        if (m_commandMap.hasKey(command))
        {
            hkStreamReader* origReader = stream->getStreamReader();
            hkReplayStreamReader* replay = new hkReplayStreamReader(origReader);
            stream->setStreamReader(replay);
            for (hkMultiMap<hkUint64, hkUint64>::Iterator it = m_commandMap.findKey(command); m_commandMap.isValid(it); it = m_commandMap.getNext(it, command))
            {
                hkProcess* handler = m_commandMap.getValue(it);
                if (handler)
                {
                    commandsConsumed = true;
                    handler->consumeCommand(command);
                    replay->rewind();
                }
            }
            stream->setStreamReader(origReader);
            replay->removeReference();
        }
        if (!commandsConsumed)
        {
            hkVector4f t;
            if (command == 0xB0)
            {
                stream->readQuadVector4(t);
                stream->read64u();
            }
            else if (command == 0xB1)
            {
                stream->readQuadVector4(t);
            }
            hkStringBuf str;
            str.printf("VDB: Found a command (%x) with no handler. Could corrupt the stream.", int(command));
        }
        command = stream->read8u();
    }
    return true;
}
