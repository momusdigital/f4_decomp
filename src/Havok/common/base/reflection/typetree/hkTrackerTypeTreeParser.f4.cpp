// Functions of Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkSubString.h"

// @f4 0x141ac6df0  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:397
namespace ns_hkTrackerTypeTreeParser_parseType_TokenRange {
// Havok memory tracker: parses a type name with trailing pointer, reference and array suffixes.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;






// src: Havok (class name)
class hkTrackerTypeTreeNode {
public:
    // src: Havok (enum name)
    enum Type {
        TYPE_REFERENCE = 1,   // src: reasoned name
        TYPE_POINTER = 2,     // src: reasoned name
        TYPE_ARRAY = 0x13     // src: reasoned name
    };

    uint64_t unk00;
    uint64_t m_name_m_start;
    uint32_t unk10;
    uint32_t unk14;
    int m_dimension;                          // src: reasoned name
    uint32_t unk1c;
    const hkTrackerTypeTreeNode* m_contains;  // src: reasoned name
};

// src: Havok (class name)
class hkTrackerTypeTreeCache {
public:
    // src: PC_PDB_2019 0x141abc640
    hkTrackerTypeTreeNode* newNode(hkTrackerTypeTreeNode::Type type);
};

// src: Havok (class name)
class hkTrackerTypeTreeParser {
public:
    // src: Havok (enum name)
    enum TokenType {
        TOKEN_POINTER = 0,        // src: reasoned name
        TOKEN_REFERENCE = 1,      // src: reasoned name
        TOKEN_OPEN_SQUARE = 0xc,  // src: reasoned name
        TOKEN_CLOSE_SQUARE = 0xd, // src: reasoned name
        TOKEN_INT = 0xe           // src: reasoned name
    };

    // src: Havok (class name)
    struct Token {
        int m_token;            // src: reasoned name
        hkSubString m_string;   // src: reasoned name
    };

    // src: Havok (class name)
    struct TokenRange {
        Token* m_start;  // src: reasoned name
        Token* m_end;    // src: reasoned name
    };

protected:
    // src: PC_PDB_2019 0x141ac6f30
    static const hkTrackerTypeTreeNode* _parseTerminalType(TokenRange& range, hkTrackerTypeTreeCache& cache, const hkStringBuf& buf);

    // src: PC_PDB_2019 0x141ac6df0
    static const hkTrackerTypeTreeNode* _parseType(TokenRange& range, hkTrackerTypeTreeCache& cache);
};

// src: PC_PDB_2019 0x141ac6df0
const hkTrackerTypeTreeNode* hkTrackerTypeTreeParser::_parseType(TokenRange& range, hkTrackerTypeTreeCache& cache)
{
    hkStringBuf emptyPrefix;
    const hkTrackerTypeTreeNode* node = _parseTerminalType(range, cache, emptyPrefix);
    if (!node) {
        return 0;
    }

    while (range.m_start < range.m_end) {
        switch (range.m_start->m_token) {
            case TOKEN_POINTER: {
                hkTrackerTypeTreeNode* ptrNode = cache.newNode(hkTrackerTypeTreeNode::TYPE_POINTER);
                ptrNode->m_contains = node;
                range.m_start++;
                node = ptrNode;
                break;
            }
            case TOKEN_REFERENCE: {
                hkTrackerTypeTreeNode* refNode = cache.newNode(hkTrackerTypeTreeNode::TYPE_REFERENCE);
                refNode->m_contains = node;
                range.m_start++;
                node = refNode;
                break;
            }
            case TOKEN_OPEN_SQUARE: {
                if (range.m_start + 3 > range.m_end || range.m_start[1].m_token != TOKEN_INT || range.m_start[2].m_token != TOKEN_CLOSE_SQUARE) {
                    return 0;
                }
                hkTrackerTypeTreeNode* arrayNode = cache.newNode(hkTrackerTypeTreeNode::TYPE_ARRAY);
                arrayNode->m_contains = node;
                arrayNode->m_dimension = range.m_start[1].m_string.getInt();
                range.m_start += 3;
                node = arrayNode;
                break;
            }
            default:
                return node;
        }
    }
    return node;
}
}   // namespace ns_hkTrackerTypeTreeParser_parseType_TokenRange

// @f4 0x141ac6f30  Havok/common/base/reflection/typetree/hkTrackerTypeTreeParser.cpp:176
namespace ns_hkTrackerTypeTreeParser_parseTerminalType {
struct hkSubString
{
	void operator=(const char* text);
	int getInt() const;
	__forceinline int length() const { return static_cast<int>(m_end - m_start); }

	const char* m_start;
	const char* m_end;
};

class hkTrackerTypeTreeNode
{
public:
	enum Type
	{
		TYPE_STRUCT = 3,
		TYPE_NAMED_CLASS = 16,
		TYPE_NAMED_ENUM = 17,
		TYPE_NAMED_STRUCT = 18,
		TYPE_DIMENSION = 20,
	};

	void dumpType(hkOstream& os) const;

	Type m_type;
	hkSubString m_name;
	int m_dimension;
	const hkTrackerTypeTreeNode* m_contains;
	const hkTrackerTypeTreeNode* m_next;
};

class hkTrackerTypeTreeCache : public hkReferencedObject
{
public:
	hkTrackerTypeTreeNode* newNode(hkTrackerTypeTreeNode::Type type);
	const hkTrackerTypeTreeNode* newNamedNode(hkTrackerTypeTreeNode::Type type, const char* name, hkBool shared);
	const char* newText(const char* text);

	const hkTrackerTypeTreeNode* m_builtInTypes[21];
};

class hkTrackerTypeTreeParser
{
public:
	struct Token
	{
		int m_type;
		int m_value;
		hkSubString m_string;
	};

	struct TokenRange
	{
		const Token* m_start;
		const Token* m_end;
	};

	struct UndoPlaceHolders
	{
		~UndoPlaceHolders();
		void addPlaceHolder(const hkTrackerTypeTreeNode** placeHolder);

		hkArray<const hkTrackerTypeTreeNode**, hkContainerTempAllocator> m_placeHolders;
	};

protected:
	static const hkTrackerTypeTreeNode* _parseTerminalType(TokenRange& range, hkTrackerTypeTreeCache& cache, const hkStringBuf& prefix);
	static const hkTrackerTypeTreeNode* _parseType(TokenRange& range, hkTrackerTypeTreeCache& cache);
};

// src: PC_PDB_2019 0x141ac6f30
const hkTrackerTypeTreeNode* hkTrackerTypeTreeParser::_parseTerminalType(TokenRange& range, hkTrackerTypeTreeCache& cache, const hkStringBuf& prefix)
{
	const Token* token = range.m_start;
	const Token* end = range.m_end;
	if (token == end)
		return nullptr;

	switch (token->m_type)
	{
	case 6:
	case 7:
	{
		range.m_start = token + 1;
		if (range.m_start >= end || range.m_start->m_type != 5)
			return nullptr;
		int index = range.m_start->m_value;
		++range.m_start;
		if (token->m_type == 6)
		{
			if (index >= 4 && index <= 7)
				index += 4;
		}
		else
		{
			if (index >= 8 && index <= 11)
				index -= 4;
		}
		return cache.m_builtInTypes[index];
	}
	case 5:
		range.m_start = token + 1;
		return cache.m_builtInTypes[token->m_value];
	case 4:
	{
		if (token + 2 > end || token[1].m_type != 2)
			return nullptr;
		range.m_start = token + 2;
		hkStringBuf newPrefix(prefix);
		newPrefix.append(token[1].m_string.m_start, token[1].m_string.length());
		return cache.newNamedNode(hkTrackerTypeTreeNode::TYPE_NAMED_ENUM, newPrefix.cString(), true);
	}
	case 2:
	case 3:
	{
		const hkTrackerTypeTreeNode::Type namedType = token->m_type == 2 ? hkTrackerTypeTreeNode::TYPE_NAMED_CLASS : hkTrackerTypeTreeNode::TYPE_NAMED_STRUCT;
		if (token->m_type == 3)
			++token;
		if (token >= end || token->m_type != 2)
			return nullptr;

		const hkTrackerTypeTreeNode* node;
		if (token + 1 < end && token[1].m_type == 8)
		{
			hkTrackerTypeTreeNode* structNode = cache.newNode(hkTrackerTypeTreeNode::TYPE_STRUCT);
			node = structNode;
			hkStringBuf name(prefix);
			name.append(token->m_string.m_start, token->m_string.length());
			structNode->m_name = cache.newText(name.cString());

			const hkTrackerTypeTreeNode** tail = &structNode->m_contains; // Q14: declared ahead of undo
			UndoPlaceHolders undo;
			range.m_start = token + 2;

			for (;;) // Q14: exits tested at the bottom of the body
			{
				hkTrackerTypeTreeNode* child;
				if (range.m_start < range.m_end && range.m_start->m_type == 14)
				{
					child = cache.newNode(hkTrackerTypeTreeNode::TYPE_DIMENSION);
					child->m_dimension = range.m_start->m_string.getInt();
					++range.m_start;
				}
				else
				{
					child = const_cast<hkTrackerTypeTreeNode*>(_parseType(range, cache));
					if (!child)
						break;
				}

				if (child == cache.m_builtInTypes[child->m_type])
					child = cache.newNode(child->m_type);

				*tail = child;
				tail = &child->m_next;
				undo.addPlaceHolder(tail);

				if (range.m_start >= range.m_end)
					break;
				if (range.m_start->m_type == 10)
				{
					if (++range.m_start >= range.m_end)
						break;
				}
				else if (range.m_start->m_type == 9)
				{
					++range.m_start;
					goto closed; // Q14: leaves the loop past the failure return
				}
			}
			return nullptr;
		closed:;
		}
		else
		{
			range.m_start = token + 1;
			hkStringBuf newPrefix(prefix);
			newPrefix.append(token->m_string.m_start, token->m_string.length());
			node = cache.newNamedNode(namedType, newPrefix.cString(), true);
		}

		if (range.m_start < range.m_end && (range.m_start->m_type == 2 || range.m_start->m_type == 3))
		{
			hkStringBuf newPrefix(prefix);
			{
				hkArray<char, hkContainerHeapAllocator> ar;
				hkOstream os(ar);
				node->dumpType(os);
				newPrefix.append(ar.begin(), ar.getSize());
				newPrefix.append("::");
			}
			return _parseTerminalType(range, cache, newPrefix);
		}
		return node;
	}
	}
	return nullptr;
}
}   // namespace ns_hkTrackerTypeTreeParser_parseTerminalType
