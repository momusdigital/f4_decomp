// Functions of Umbra/UserList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428aec60
namespace ns_Umbra_UserList_int_getSize {
struct Record { unsigned __int64 field00; int first; int second; };
unsigned __int64 Umbra_UserList_int_getSize(Record* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace ns_Umbra_UserList_int_getSize

// @f4 0x1428aec80
namespace ns_Umbra_UserList_float_getSize {
struct Record { unsigned __int64 field00; int first; int second; };
unsigned __int64 Umbra_UserList_float_getSize(Record* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace ns_Umbra_UserList_float_getSize

// @f4 0x1428aeca0
namespace ns_Umbra_UserList_Umbra_Path_Node_getSize {
struct Record { unsigned __int64 field00; int first; int second; };
unsigned __int64 Umbra_UserList_Umbra_Path_Node_getSize(Record* record, bool useMinimum) {
 if(useMinimum) {
 const int* result = &record->first;
 if(record->second <= *result) result = &record->second;
 return static_cast<unsigned int>(*result);
 }
 return static_cast<unsigned int>(record->second);
}
}   // namespace ns_Umbra_UserList_Umbra_Path_Node_getSize
