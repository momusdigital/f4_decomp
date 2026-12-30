// Functions of Havok/common/serialize/util/xml/hkXmlParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkSeekableStreamReader.h"
#include "types/hkStreamReader.h"

// @f4 0x141943f50  Havok/common/serialize/util/xml/hkXmlParser.cpp:361
#pragma push_macro("RETURN_FAILURE_IF")
// hkXmlParser::nextNode: returns the next XML node from a stream, buffering character
// data until a real tag follows it.
// Written after the Havok 2013.2 source (hkXmlParser.cpp) and the Havok 2014.1.0 SDK
// headers; the stand-in types the kit does not ship follow those headers.

template <class hkTreeValue> class hkTree;


// src: Havok 2014.1.0 SDK, Common/Base/System/Io/IStream/hkIStream.h
class hkIstream : public hkReferencedObject
{
public:
    explicit hkIstream(hkStreamReader*);
    ~hkIstream();
    hkBool isOk() const;
    hkStreamReader* getStreamReader();

protected:
    hkRefPtr<hkStreamReader> m_streamReader;
};

// src: Havok 2014.1.0 SDK, Common/Base/System/Io/IStream/hkIStream.inl
__forceinline hkStreamReader* hkIstream::getStreamReader()
{
    return m_streamReader;
}

// src: PDB 1.10.155 (class, nested types, members and virtual slots of hkXmlParser)
class hkXmlParser : public hkReferencedObject
{
public:
    enum NodeType
    {
        INVALID,
        START_ELEMENT,
        END_ELEMENT,
        CHARACTERS,
        MAX_ID
    };

    struct Attribute
    {
        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Attribute));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Attribute));
            }
        }
        __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
        __forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
        __forceinline void __cdecl operator delete(void*, void*) {}
        __forceinline void __cdecl operator delete[](void*, void*) {}

        hkStringPtr name;
        hkStringPtr value;
    };

    struct StartElement;
    struct EndElement;
    struct Characters;

    struct Node : public hkReferencedObject
    {
        Node(NodeType t) : type(t) {}
        StartElement* asStart();
        EndElement* asEnd();
        Characters* asCharacters();

        NodeType type;
    };

    struct StartElement : public Node
    {
        StartElement(const char*);
        const char* getAttribute(const char*, const char*) const;

        hkStringPtr name;
        hkArray<Attribute, hkContainerHeapAllocator> attributes;
    };

    struct EndElement : public Node
    {
        EndElement(const char*);

        hkStringPtr name;
    };

    struct Characters : public Node
    {
        Characters(const char* t) : Node(CHARACTERS), text(t) {}
        // hkXmlParser::Characters::Characters(const char *, int)
        Characters* hkXmlParser_Characters_ctor_int(const char*, int);
        hkResult canonicalize(const char*);

        hkStringPtr text;
    };

    hkXmlParser();
    virtual ~hkXmlParser();
    virtual hkResult nextNode(Node** ret, hkStreamReader* reader);
    virtual void putBack(Node* node);
    virtual hkResult expandNode(StartElement*, hkTree<hkRefPtr<Node> >&, hkStreamReader*);
    static int translateEntities(char*, const char*);
    static int canonicalize(char*, const char*, const char*);
    const char* getLastError() const;

protected:
    hkArray<Node*, hkContainerHeapAllocator> m_pendingNodes;
    hkStringPtr m_lastError;
};

// src: Havok 2013.2 SDK source, Common/Serialize/Util/Xml/hkXmlParser.cpp
static inline hkBool isSpace(char c)
{
    return (c == ' ') || (c == '\t') || (c == '\n') || (c == '\r');
}

void eatTag(char*, int, int, hkStreamReader*, hkArray<char, hkContainerHeapAllocator>* = 0);
void eatText(char*, int, int, hkStreamReader*, hkArray<char, hkContainerHeapAllocator>&);
// eatComment
void eatComment(char*, int, int, hkStreamReader*);
// extractAttributes
hkResult extractAttributes(const char*, hkArray<hkXmlParser::Attribute, hkContainerHeapAllocator>&);

// src: Havok 2013.2 SDK source, Common/Serialize/Util/Xml/hkXmlParser.cpp
#define RETURN_FAILURE_IF(test, msg) if (test) { m_lastError.printf msg; return HK_FAILURE; }

// src: PC_PDB_2019 0x141943f50
hkResult hkXmlParser::nextNode(Node** ret, hkStreamReader* reader)
{
    hkIstream is(reader);
    if (m_pendingNodes.getSize() != 0)
    {
        *ret = m_pendingNodes.back();
        m_pendingNodes.popBack();
        return HK_SUCCESS;
    }

    *ret = 0;
    if (is.isOk() == false)
    {
        m_lastError = "End of stream";
        return HK_FAILURE;
    }

    const int MAX_BUF_SIZE = 32;
    int bufSize = 0;
    char buf[MAX_BUF_SIZE];
    hkStreamReader* sb = is.getStreamReader();

    hkArray<char> pendingChars;

    while (1)
    {
        bufSize = sb->peek(buf, MAX_BUF_SIZE);
        RETURN_FAILURE_IF(bufSize == 0 || (buf[0] == '<' && bufSize < 2),
            ("premature end of stream"));

        if (buf[0] == '<')
        {
            if (buf[1] == '?')
            {
                eatTag(buf, bufSize, MAX_BUF_SIZE, sb);
            }
            else if (bufSize >= 4 && hkString::strNcmp("!--", buf + 1, 3) == 0)
            {
                eatComment(buf, bufSize, MAX_BUF_SIZE, sb);
            }
            else if (pendingChars.getSize() != 0)
            {
                int i;
                for (i = 0; i < pendingChars.getSize(); ++i)
                {
                    if (isSpace(pendingChars[i]) == false)
                    {
                        break;
                    }
                }
                if (i != pendingChars.getSize())
                {
                    pendingChars.pushBack(0);
                    char* s = pendingChars.begin();
                    int l = translateEntities(s, s);
                    if (l != 1 || s[0] != 0)
                    {
                        hkXmlParser::Characters* c = static_cast<hkXmlParser::Characters*>(hkXmlParser::Characters::operator new(sizeof(hkXmlParser::Characters))); // Q14: holds the allocated character node across its construction, kept for the bytes (1613 B with it, 1610 B without; the PDB lists no such local)
                        *ret = c ? c->hkXmlParser_Characters_ctor_int(s, l) : c;
                    }
                    else
                    {
                        *ret = new hkXmlParser::Characters(0);
                    }
                    return HK_SUCCESS;
                }
                pendingChars.clear();
            }
            else
            {
                hkArray<char> tag;
                eatTag(buf, bufSize, MAX_BUF_SIZE, sb, &tag);
                RETURN_FAILURE_IF(tag.getSize() == 0, ("Empty tag"));
                tag.pushBack(0);
                char* tagBegin = tag.begin();
                int tagLen = translateEntities(tagBegin, tagBegin);
                RETURN_FAILURE_IF(tagLen == -1, ("Bad tag"));
                tag.setSizeUnchecked(tagLen);

                if (tag[1] == '/')
                {
                    hkStringBuf endtag = tag.begin() + 2;
                    *ret = new hkXmlParser::EndElement(endtag);
                    return HK_SUCCESS;
                }

                hkBool emptyElement = tag.back() == '/';
                if (emptyElement)
                {
                    tag.back() = 0;
                    tag.popBack();
                }

                int space = 0;
                while (space < tag.getSize() && tag[space] != ' ')
                {
                    ++space;
                }

                hkArray<Attribute> attributes;
                if (space != tag.getSize())
                {
                    if (extractAttributes(tag.begin() + space, attributes) == HK_FAILURE)
                    {
                        RETURN_FAILURE_IF(0, ("Cannot extract attributes"));
                    }
                    tag[space] = 0;
                    tag.setSizeUnchecked(space);
                }
                const char* tagName = tag.begin() + 1;
                hkXmlParser::StartElement* n = new hkXmlParser::StartElement(tagName);
                n->attributes.swap(attributes);

                if (emptyElement)
                {
                    putBack(new hkXmlParser::EndElement(tagName));
                }

                *ret = n;
                return HK_SUCCESS;
            }
        }
        else
        {
            eatText(buf, bufSize, MAX_BUF_SIZE, sb, pendingChars);
        }
    }
    return HK_SUCCESS;
}
#pragma pop_macro("RETURN_FAILURE_IF")
