// Functions of bnet/CMS/Converter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <stdint.h>

// @f4 0x1426d3be0
struct JsonObject;
struct ErrorMessage;
struct EscapedStringView {
  const char *data;
  size_t size;
  EscapedStringView() : data(0), size(0) {}
};
template <unsigned N> struct MessageString {
  char *begin;
  char *end;
  char *heapEnd;
  size_t capacity;
  char local[N];
  const char *text() const { return heapEnd == begin ? local : begin; }
};
struct BalanceMessage {
  unsigned typeID, messageID, language;
  MessageString<64> title;
  MessageString<504> content;
  MessageString<32> version;
  MessageString<40> creationTime;
  MessageString<64> creationAuthor;
  MessageString<40> updateTime;
  MessageString<64> updateAuthor;
  MessageString<16> languageName;
};
static const unsigned __int64 missingJsonField = 0x2000000000005ULL;

struct Conversion {
  const char *name;
  const JsonObject *object;
  unsigned __int64 *status;
  ErrorMessage *message;
  bool bnet_ConversionUtil_ConvertIntegerT_operator_call(const char *, unsigned &, bool) const;
};
int bnet_ElementNode_GetString(const JsonObject *, const char *, EscapedStringView *);
void bnet_JsonSubString_CopyTo_10_1(const EscapedStringView *, MessageString<16> *);
void bnet_JsonSubString_CopyTo_64_1(const EscapedStringView *, MessageString<64> *);
void bnet_JsonSubString_CopyTo_500_1(const EscapedStringView *, MessageString<504> *);
void UnescapeString(const EscapedStringView *, void *);
void bnet_JsonSubString_CopyTo_33_1(const EscapedStringView *, MessageString<40> *);
unsigned bnet_LanguageStringToEnum(const char *);
ErrorMessage *bnet_impl_detail_FixedString_format_512_0(ErrorMessage *, const char *, ...);

// src: STRING "ConvertBalance"
bool ConvertBalance(const JsonObject *object, BalanceMessage *output,
                    unsigned __int64 *status, ErrorMessage *message) {
  Conversion conversion = {"ConvertBalance", object, status, message};
  auto missing = [message, status](const char *key) {
    bnet_impl_detail_FixedString_format_512_0(message, "%s: \"%s\" not found in JSON", "ConvertBalance",
                  key);
    *status = missingJsonField;
    return false;
  };
  unsigned typeID;
  if (!conversion.bnet_ConversionUtil_ConvertIntegerT_operator_call("type_id", typeID, false))
    return false;
  output->typeID = typeID;
  unsigned messageID;
  if (!conversion.bnet_ConversionUtil_ConvertIntegerT_operator_call("message_id", messageID, false))
    return false;
  output->messageID = messageID;

  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "lang", &value) == 0) {
      bnet_JsonSubString_CopyTo_10_1(&value, &output->languageName);
      output->language = bnet_LanguageStringToEnum(output->languageName.text());
    } else {
      return missing("lang");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "title", &value) == 0) {
      bnet_JsonSubString_CopyTo_64_1(&value, &output->title);
    } else {
      return missing("title");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "content", &value) == 0) {
      bnet_JsonSubString_CopyTo_500_1(&value, &output->content);
    } else {
      return missing("content");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "version", &value) == 0) {
      UnescapeString(&value, &output->version);
    } else {
      return missing("version");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "ctime", &value) == 0) {
      bnet_JsonSubString_CopyTo_33_1(&value, &output->creationTime);
    } else {
      return missing("ctime");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "cauthor", &value) == 0) {
      bnet_JsonSubString_CopyTo_64_1(&value, &output->creationAuthor);
    } else {
      return missing("cauthor");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "utime", &value) == 0) {
      bnet_JsonSubString_CopyTo_33_1(&value, &output->updateTime);
    } else {
      return missing("utime");
    }
  }
  {
    EscapedStringView value;
    if (bnet_ElementNode_GetString(object, "uauthor", &value) == 0) {
      bnet_JsonSubString_CopyTo_64_1(&value, &output->updateAuthor);
    } else {
      return missing("uauthor");
    }
  }
  *status = 0;
  return true;
}
