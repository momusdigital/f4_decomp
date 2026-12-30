// Functions of Havok/common/serialize/util/hkSerializeDeprecated in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417fae50  Havok/common/serialize/util/hkSerializeDeprecated.cpp:54
class hkStreamReader;

// Havok 2014.1 hkSerializeUtil.h
namespace hkSerializeUtil
{
	struct ErrorDetails
	{
		ErrorDetails() : id(ERRORID_NONE) {}

		enum ErrorID
		{
			ERRORID_NONE,
			ERRORID_READ_FAILED,
			ERRORID_UNSUPPORTED_FORMAT,
			ERRORID_PACKFILE_PLATFORM,
			ERRORID_VERSIONING_FAILED,
			ERRORID_NONHEAP_OBJECT,
			ERRORID_LOAD_FAILED,
			ERRORID_DEPRECATED_NOT_INITIALIZED,
			ERRORID_MAX_ID,
		};

		void raiseError( ErrorID i, const char* msg )
		{
			if(id == ERRORID_NONE)
			{
				id = i;
				defaultMessage = msg;
			}
		}

		hkEnum<ErrorID, hkInt32> id;
		hkStringPtr defaultMessage;
	};
}

// Havok 2014.1 hkXmlParser.h, hkXmlParser.inl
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
			hkStringPtr name;
			hkStringPtr value;
		};

		struct StartElement;

		struct Node : public hkReferencedObject
		{
			inline StartElement* asStart();

			NodeType type;
		};

		struct StartElement : public Node
		{
			hkStringPtr name;
			hkArray<Attribute> attributes;
		};

		hkXmlParser();
		~hkXmlParser();

		virtual hkResult nextNode( Node** nodeOut, hkStreamReader* reader );

	protected:
		hkArray<Node*> m_pendingNodes;
		hkStringPtr m_lastError;
};

inline hkXmlParser::StartElement* hkXmlParser::Node::asStart()
{
	return (type==START_ELEMENT) ? static_cast<hkXmlParser::StartElement*>(this) : 0;
}

// Havok 2014.1 hkSerializeDeprecated.h
class hkSerializeDeprecated : public hkReferencedObject, public hkSingleton<hkSerializeDeprecated>
{
	public:
		struct XmlPackfileHeader
		{
			int m_classVersion;
			hkStringPtr m_contentsVersion;
			hkStringPtr m_topLevelObject;
			hkUint16 m_maxpredicate;
			hkArray<hkUint16> m_truePredicates;
		};

		virtual hkResult readXmlPackfileHeader(hkStreamReader* stream, XmlPackfileHeader& out, hkSerializeUtil::ErrorDetails* errorOut);
};

// src: PC_PDB_2019 0x1417fae50
hkResult hkSerializeDeprecated::readXmlPackfileHeader(hkStreamReader* stream, XmlPackfileHeader& out, hkSerializeUtil::ErrorDetails* errorOut)
{
	if( errorOut )
	{
		hkXmlParser parser;
		hkXmlParser::Node* node = 0;
		if( parser.nextNode(&node, stream) == HK_SUCCESS )
		{
			hkXmlParser::StartElement* start = node->asStart();
			if( start && start->name == "hkpackfile" )
			{
				errorOut->raiseError( hkSerializeUtil::ErrorDetails::ERRORID_DEPRECATED_NOT_INITIALIZED,
					"Packfile versioning support is not linked. Versioning packfiles at runtime was deprecated in Havok-7.0.0.\n"
					"To do so requires linking some deprecated code from Source/Common/Compat/Deprecated\n"
					"If you are using hkProductFeatures.cxx, ensure you do not define HK_EXCLUDE_FEATURE_SerializeDeprecatedPre700.\n"
					"Note that by default this pulls in a lot of code and data (mainly previous versions of hkClasses).\n"
					"Some extra effort is required to strip the unused code and data but it will still cost several hundred Kb.\n"
					"Alternatively, you can use Tools/PackfileConvert/AsseetCc2 to convert your packfiles the the latest version before loading.\n" );
			}
			node->removeReference();
		}
	}
	return HK_FAILURE;
}
