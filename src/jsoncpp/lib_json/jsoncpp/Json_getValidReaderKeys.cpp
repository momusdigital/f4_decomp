// src: PC_PDB_2019 0x141497210
// src: jsoncpp 1.6.2 src/lib_json/json_reader.cpp, getValidReaderKeys (MIT licence, (c) 2007-2010 Baptiste Lepilleur)
#define _Nil_obj Nil_obj_local
#include <xtr1common>
#undef _Nil_obj
namespace std { extern _Nil Nil_obj; }
#define _Nil_obj Nil_obj
#include "f4_common.h"
#include <string>
#include <set>

namespace Json {
void getValidReaderKeys(std::set<std::string>* valid_keys) {
  valid_keys->clear();
  valid_keys->insert("collectComments");
  valid_keys->insert("allowComments");
  valid_keys->insert("strictRoot");
  valid_keys->insert("allowDroppedNullPlaceholders");
  valid_keys->insert("allowNumericKeys");
  valid_keys->insert("allowSingleQuotes");
  valid_keys->insert("stackLimit");
  valid_keys->insert("failIfExtra");
  valid_keys->insert("rejectDupKeys");
}
}
