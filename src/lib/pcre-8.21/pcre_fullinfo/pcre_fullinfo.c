/* Target: pcre_fullinfo, 0x142355500.  // src: PCRE 8.21 pcre_fullinfo.c (the function's name in the stock source)
   Stock PCRE 8.21 release text, cut to what pcre_fullinfo needs: the build defines (Scaleform GFx 4.3.28's PCRE
   config.h values), then the lines of pcre.h, pcre_internal.h, ucp.h and pcre_fullinfo.c up to pcre_fullinfo that it uses
   (comments, unused declarations and other function bodies left out, backslash-continued lines joined: the
   site refuses them). Called functions are declared, "static" is left out where the function stands alone, and names the
   shared map lacks are given as FUN_/DAT_<address> as the site asks. Built as C with Visual C++ 2010.
   PCRE is Copyright (c) 1997-2011 University of Cambridge, written by Philip Hazel,
   BSD licence (see LICENCE in the PCRE distribution). */
#define SUPPORT_UTF8
#define PCRE_STATIC
#define LINK_SIZE 2
#define NEWLINE -2
#define BSR_ANYCRLF 1
#define MATCH_LIMIT 10000000
#define MATCH_LIMIT_RECURSION MATCH_LIMIT
#define MAX_NAME_SIZE 32
#define MAX_NAME_COUNT 10000
#define POSIX_MALLOC_THRESHOLD 10
#define _pcre_default_tables pcre_default_tables
#define _pcre_try_flipped pcre_try_flipped

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif
#ifndef PCRE_INTERNAL_H
#define PCRE_INTERNAL_H
#if 0
#define PCRE_DEBUG
#endif
#if defined EBCDIC && defined SUPPORT_UTF8
#error The use of both EBCDIC and SUPPORT_UTF8 is not supported.
#endif
#if defined SUPPORT_UCP && !defined SUPPORT_UTF8
#define SUPPORT_UTF8 1
#endif
#undef DPRINTF
#ifdef PCRE_DEBUG
#define DPRINTF(p) printf p
#else
#define DPRINTF(p)
#endif
#include <ctype.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef PCRE_EXP_DECL
#  ifdef _WIN32
#    ifndef PCRE_STATIC
#      define PCRE_EXP_DECL       extern __declspec(dllexport)
#      define PCRE_EXP_DEFN       __declspec(dllexport)
#      define PCRE_EXP_DATA_DEFN  __declspec(dllexport)
#    else
#      define PCRE_EXP_DECL       extern
#      define PCRE_EXP_DEFN
#      define PCRE_EXP_DATA_DEFN
#    endif
#  else
#    ifdef __cplusplus
#      define PCRE_EXP_DECL       extern "C"
#    else
#      define PCRE_EXP_DECL       extern
#    endif
#    ifndef PCRE_EXP_DEFN
#      define PCRE_EXP_DEFN       PCRE_EXP_DECL
#    endif
#    ifndef PCRE_EXP_DATA_DEFN
#      define PCRE_EXP_DATA_DEFN
#    endif
#  endif
#endif
#ifndef PCRE_CALL_CONVENTION
#define PCRE_CALL_CONVENTION
#endif
#if USHRT_MAX == 65535
typedef unsigned short pcre_uint16;
#elif UINT_MAX == 65535
typedef unsigned int pcre_uint16;
#else
#error Cannot determine a type for 16-bit unsigned integers
#endif
#if UINT_MAX == 4294967295
typedef unsigned int pcre_uint32;
#elif ULONG_MAX == 4294967295
typedef unsigned long int pcre_uint32;
#else
#error Cannot determine a type for 32-bit unsigned integers
#endif
#if HAVE_STDINT_H
#include <stdint.h>
#elif HAVE_INTTYPES_H
#include <inttypes.h>
#endif
#if defined INT64_MAX || defined int64_t
#else
#endif
typedef unsigned char uschar;
#ifdef CUSTOM_SUBJECT_PTR
#define PCRE_SPTR CUSTOM_SUBJECT_PTR
#else
#define PCRE_SPTR const char *
#endif
#ifndef _PCRE_H
#define _PCRE_H
#if defined(_WIN32) && !defined(PCRE_STATIC)
#  ifndef PCRE_EXP_DECL
#    define PCRE_EXP_DECL  extern __declspec(dllimport)
#  endif
#  ifdef __cplusplus
#    ifndef PCRECPP_EXP_DECL
#      define PCRECPP_EXP_DECL  extern __declspec(dllimport)
#    endif
#    ifndef PCRECPP_EXP_DEFN
#      define PCRECPP_EXP_DEFN  __declspec(dllimport)
#    endif
#  endif
#endif
#ifndef PCRE_EXP_DECL
#  ifdef __cplusplus
#    define PCRE_EXP_DECL  extern "C"
#  else
#    define PCRE_EXP_DECL  extern
#  endif
#endif
#ifdef __cplusplus
#  ifndef PCRECPP_EXP_DECL
#    define PCRECPP_EXP_DECL  extern
#  endif
#  ifndef PCRECPP_EXP_DEFN
#    define PCRECPP_EXP_DEFN
#  endif
#endif
#include <stdlib.h>
#ifdef __cplusplus
extern "C" {
#endif

 

#define PCRE_CASELESS           0x00000001   
#define PCRE_MULTILINE          0x00000002   
#define PCRE_DOTALL             0x00000004   
#define PCRE_EXTENDED           0x00000008   
#define PCRE_ANCHORED           0x00000010   
#define PCRE_DOLLAR_ENDONLY     0x00000020   
#define PCRE_EXTRA              0x00000040   
#define PCRE_NOTBOL             0x00000080   
#define PCRE_NOTEOL             0x00000100   
#define PCRE_UNGREEDY           0x00000200   
#define PCRE_NOTEMPTY           0x00000400   
#define PCRE_UTF8               0x00000800   
#define PCRE_NO_AUTO_CAPTURE    0x00001000   
#define PCRE_NO_UTF8_CHECK      0x00002000   
#define PCRE_AUTO_CALLOUT       0x00004000   
#define PCRE_PARTIAL_SOFT       0x00008000   
#define PCRE_PARTIAL            0x00008000   
#define PCRE_DFA_SHORTEST       0x00010000   
#define PCRE_DFA_RESTART        0x00020000   
#define PCRE_FIRSTLINE          0x00040000   
#define PCRE_DUPNAMES           0x00080000   
#define PCRE_NEWLINE_CR         0x00100000   
#define PCRE_NEWLINE_LF         0x00200000   
#define PCRE_NEWLINE_CRLF       0x00300000   
#define PCRE_NEWLINE_ANY        0x00400000   
#define PCRE_NEWLINE_ANYCRLF    0x00500000   
#define PCRE_BSR_ANYCRLF        0x00800000   
#define PCRE_BSR_UNICODE        0x01000000   
#define PCRE_JAVASCRIPT_COMPAT  0x02000000   
#define PCRE_NO_START_OPTIMIZE  0x04000000   
#define PCRE_NO_START_OPTIMISE  0x04000000   
#define PCRE_PARTIAL_HARD       0x08000000   
#define PCRE_NOTEMPTY_ATSTART   0x10000000   
#define PCRE_UCP                0x20000000   

 

#define PCRE_ERROR_NOMATCH         (-1)
#define PCRE_ERROR_NULL            (-2)
#define PCRE_ERROR_BADOPTION       (-3)
#define PCRE_ERROR_BADMAGIC        (-4)
#define PCRE_ERROR_UNKNOWN_OPCODE  (-5)
#define PCRE_ERROR_UNKNOWN_NODE    (-5)   
#define PCRE_ERROR_NOMEMORY        (-6)
#define PCRE_ERROR_NOSUBSTRING     (-7)
#define PCRE_ERROR_MATCHLIMIT      (-8)
#define PCRE_ERROR_CALLOUT         (-9)   
#define PCRE_ERROR_BADUTF8        (-10)
#define PCRE_ERROR_BADUTF8_OFFSET (-11)
#define PCRE_ERROR_PARTIAL        (-12)
#define PCRE_ERROR_BADPARTIAL     (-13)
#define PCRE_ERROR_INTERNAL       (-14)
#define PCRE_ERROR_BADCOUNT       (-15)
#define PCRE_ERROR_DFA_UITEM      (-16)
#define PCRE_ERROR_DFA_UCOND      (-17)
#define PCRE_ERROR_DFA_UMLIMIT    (-18)
#define PCRE_ERROR_DFA_WSSIZE     (-19)
#define PCRE_ERROR_DFA_RECURSE    (-20)
#define PCRE_ERROR_RECURSIONLIMIT (-21)
#define PCRE_ERROR_NULLWSLIMIT    (-22)   
#define PCRE_ERROR_BADNEWLINE     (-23)
#define PCRE_ERROR_BADOFFSET      (-24)
#define PCRE_ERROR_SHORTUTF8      (-25)
#define PCRE_ERROR_RECURSELOOP    (-26)
#define PCRE_ERROR_JIT_STACKLIMIT (-27)

 

#define PCRE_UTF8_ERR0               0
#define PCRE_UTF8_ERR1               1
#define PCRE_UTF8_ERR2               2
#define PCRE_UTF8_ERR3               3
#define PCRE_UTF8_ERR4               4
#define PCRE_UTF8_ERR5               5
#define PCRE_UTF8_ERR6               6
#define PCRE_UTF8_ERR7               7
#define PCRE_UTF8_ERR8               8
#define PCRE_UTF8_ERR9               9
#define PCRE_UTF8_ERR10             10
#define PCRE_UTF8_ERR11             11
#define PCRE_UTF8_ERR12             12
#define PCRE_UTF8_ERR13             13
#define PCRE_UTF8_ERR14             14
#define PCRE_UTF8_ERR15             15
#define PCRE_UTF8_ERR16             16
#define PCRE_UTF8_ERR17             17
#define PCRE_UTF8_ERR18             18
#define PCRE_UTF8_ERR19             19
#define PCRE_UTF8_ERR20             20
#define PCRE_UTF8_ERR21             21

 

#define PCRE_INFO_OPTIONS            0
#define PCRE_INFO_SIZE               1
#define PCRE_INFO_CAPTURECOUNT       2
#define PCRE_INFO_BACKREFMAX         3
#define PCRE_INFO_FIRSTBYTE          4
#define PCRE_INFO_FIRSTCHAR          4   
#define PCRE_INFO_FIRSTTABLE         5
#define PCRE_INFO_LASTLITERAL        6
#define PCRE_INFO_NAMEENTRYSIZE      7
#define PCRE_INFO_NAMECOUNT          8
#define PCRE_INFO_NAMETABLE          9
#define PCRE_INFO_STUDYSIZE         10
#define PCRE_INFO_DEFAULT_TABLES    11
#define PCRE_INFO_OKPARTIAL         12
#define PCRE_INFO_JCHANGED          13
#define PCRE_INFO_HASCRORLF         14
#define PCRE_INFO_MINLENGTH         15
#define PCRE_INFO_JIT               16
#define PCRE_INFO_JITSIZE           17

 

#define PCRE_CONFIG_UTF8                    0
#define PCRE_CONFIG_NEWLINE                 1
#define PCRE_CONFIG_LINK_SIZE               2
#define PCRE_CONFIG_POSIX_MALLOC_THRESHOLD  3
#define PCRE_CONFIG_MATCH_LIMIT             4
#define PCRE_CONFIG_STACKRECURSE            5
#define PCRE_CONFIG_UNICODE_PROPERTIES      6
#define PCRE_CONFIG_MATCH_LIMIT_RECURSION   7
#define PCRE_CONFIG_BSR                     8
#define PCRE_CONFIG_JIT                     9

 

#define PCRE_STUDY_JIT_COMPILE            0x0001

 

#define PCRE_EXTRA_STUDY_DATA             0x0001
#define PCRE_EXTRA_MATCH_LIMIT            0x0002
#define PCRE_EXTRA_CALLOUT_DATA           0x0004
#define PCRE_EXTRA_TABLES                 0x0008
#define PCRE_EXTRA_MATCH_LIMIT_RECURSION  0x0010
#define PCRE_EXTRA_MARK                   0x0020
#define PCRE_EXTRA_EXECUTABLE_JIT         0x0040

 

struct real_pcre;                  
typedef struct real_pcre pcre;

struct real_pcre_jit_stack;        
typedef struct real_pcre_jit_stack pcre_jit_stack;

 

#ifndef PCRE_SPTR
#define PCRE_SPTR const char *
#endif

 

typedef struct pcre_extra {
  unsigned long int flags;         
  void *study_data;                
  unsigned long int match_limit;   
  void *callout_data;              
  const unsigned char *tables;     
  unsigned long int match_limit_recursion;  
  unsigned char **mark;            
  void *executable_jit;            
} pcre_extra;

 

typedef struct pcre_callout_block {
  int          version;            
   
  int          callout_number;     
  int         *offset_vector;      
  PCRE_SPTR    subject;            
  int          subject_length;     
  int          start_match;        
  int          current_position;   
  int          capture_top;        
  int          capture_last;       
  void        *callout_data;       
   
  int          pattern_position;   
  int          next_item_length;   
   
  const unsigned char *mark;       
   
} pcre_callout_block;

 

#ifndef VPCOMPAT
PCRE_EXP_DECL void *(*pcre_malloc)(size_t);
PCRE_EXP_DECL void  (*pcre_free)(void *);
PCRE_EXP_DECL void *(*pcre_stack_malloc)(size_t);
PCRE_EXP_DECL void  (*pcre_stack_free)(void *);
PCRE_EXP_DECL int   (*pcre_callout)(pcre_callout_block *);
#else    
PCRE_EXP_DECL void *pcre_malloc(size_t);
PCRE_EXP_DECL void  pcre_free(void *);
PCRE_EXP_DECL void *pcre_stack_malloc(size_t);
PCRE_EXP_DECL void  pcre_stack_free(void *);
PCRE_EXP_DECL int   pcre_callout(pcre_callout_block *);
#endif   

 

typedef pcre_jit_stack *(*pcre_jit_callback)(void *);

 

PCRE_EXP_DECL pcre *pcre_compile(const char *, int, const char **, int *,
                  const unsigned char *);
PCRE_EXP_DECL pcre *pcre_compile2(const char *, int, int *, const char **,
                  int *, const unsigned char *);
PCRE_EXP_DECL int  pcre_config(int, void *);
PCRE_EXP_DECL int  pcre_copy_named_substring(const pcre *, const char *,
                  int *, int, const char *, char *, int);
PCRE_EXP_DECL int  pcre_copy_substring(const char *, int *, int, int, char *,
                  int);
PCRE_EXP_DECL int  pcre_dfa_exec(const pcre *, const pcre_extra *,
                  const char *, int, int, int, int *, int , int *, int);
PCRE_EXP_DECL int  pcre_exec(const pcre *, const pcre_extra *, PCRE_SPTR,
                   int, int, int, int *, int);
PCRE_EXP_DECL void pcre_free_substring(const char *);
PCRE_EXP_DECL void pcre_free_substring_list(const char **);
PCRE_EXP_DECL int  pcre_fullinfo(const pcre *, const pcre_extra *, int,
                  void *);
PCRE_EXP_DECL int  pcre_get_named_substring(const pcre *, const char *,
                  int *, int, const char *, const char **);
PCRE_EXP_DECL int  pcre_get_stringnumber(const pcre *, const char *);
PCRE_EXP_DECL int  pcre_get_stringtable_entries(const pcre *, const char *,
                  char **, char **);
PCRE_EXP_DECL int  pcre_get_substring(const char *, int *, int, int,
                  const char **);
PCRE_EXP_DECL int  pcre_get_substring_list(const char *, int *, int,
                  const char ***);
PCRE_EXP_DECL int  pcre_info(const pcre *, int *, int *);
PCRE_EXP_DECL const unsigned char *pcre_maketables(void);
PCRE_EXP_DECL int  pcre_refcount(pcre *, int);
PCRE_EXP_DECL pcre_extra *pcre_study(const pcre *, int, const char **);
PCRE_EXP_DECL void pcre_free_study(pcre_extra *);
PCRE_EXP_DECL const char *pcre_version(void);

 

PCRE_EXP_DECL pcre_jit_stack *pcre_jit_stack_alloc(int, int);
PCRE_EXP_DECL void pcre_jit_stack_free(pcre_jit_stack *);
PCRE_EXP_DECL void pcre_assign_jit_stack(pcre_extra *, pcre_jit_callback, void *);

#ifdef __cplusplus
}   
#endif

#endif  
 

#ifndef _UCP_H
#define _UCP_H

 

 

enum {
  ucp_C,      
  ucp_L,      
  ucp_M,      
  ucp_N,      
  ucp_P,      
  ucp_S,      
  ucp_Z       
};
#endif
#ifdef VPCOMPAT
#define memmove(d,s,n)   _memmove(d,s,n)
#else
#ifndef HAVE_MEMMOVE
#undef  memmove
#ifdef HAVE_BCOPY
#define memmove(a, b, c) bcopy(b, a, c)
#else
#define memmove(a, b, c) pcre_memmove(a, b, c)
#endif
#endif
#endif
#if LINK_SIZE == 2
#elif LINK_SIZE == 3
#elif LINK_SIZE == 4
#else
#error LINK_SIZE must be either 2, 3, or 4
#endif
#ifndef SUPPORT_UTF8
#else
#endif
#ifndef offsetof
#define offsetof(p_type,field) ((size_t)&(((p_type *)0)->field))
#endif
#define PCRE_NOPARTIAL     0x0001
#define PCRE_FIRSTSET      0x0002
#define PCRE_REQCHSET      0x0004
#define PCRE_STARTLINE     0x0008
#define PCRE_JCHANGED      0x0010
#define PCRE_HASCRORLF     0x0020
#define PCRE_STUDY_MAPPED  0x0001
#define PCRE_STUDY_MINLEN  0x0002
#define PCRE_NEWLINE_BITS (PCRE_NEWLINE_CR|PCRE_NEWLINE_LF|PCRE_NEWLINE_ANY|                             PCRE_NEWLINE_ANYCRLF)
#define PUBLIC_COMPILE_OPTIONS    (PCRE_CASELESS|PCRE_EXTENDED|PCRE_ANCHORED|PCRE_MULTILINE|     PCRE_DOTALL|PCRE_DOLLAR_ENDONLY|PCRE_EXTRA|PCRE_UNGREEDY|PCRE_UTF8|     PCRE_NO_AUTO_CAPTURE|PCRE_NO_UTF8_CHECK|PCRE_AUTO_CALLOUT|PCRE_FIRSTLINE|     PCRE_DUPNAMES|PCRE_NEWLINE_BITS|PCRE_BSR_ANYCRLF|PCRE_BSR_UNICODE|     PCRE_JAVASCRIPT_COMPAT|PCRE_UCP|PCRE_NO_START_OPTIMIZE)
#define MAGIC_NUMBER  0x50435245UL
#ifndef FALSE
#define FALSE   0
#endif
#ifndef SUPPORT_UTF8
#define CHAR_HT                     '\t'
#define CHAR_FF                     '\f'
#define CHAR_CR                     '\r'
#define CHAR_NL                     '\n'
#ifdef EBCDIC
#define CHAR_ESC                    '\047'
#else
#define CHAR_ESC                    '\033'
#endif
#ifdef EBCDIC
#else
#endif
#else
#define CHAR_HT                     '\011'
#define CHAR_FF                     '\014'
#define CHAR_CR                     '\015'
#define CHAR_NL                     '\012'
#define CHAR_ESC                    '\033'
#endif
#ifndef ESC_e
#define ESC_e CHAR_ESC
#endif
#ifndef ESC_f
#define ESC_f CHAR_FF
#endif
#ifndef ESC_n
#define ESC_n CHAR_NL
#endif
#ifndef ESC_r
#define ESC_r CHAR_CR
#endif
#ifndef ESC_tee
#define ESC_tee CHAR_HT
#endif
typedef struct real_pcre {
  pcre_uint32 magic_number;
  pcre_uint32 size;                
  pcre_uint32 options;             
  pcre_uint16 flags;               
  pcre_uint16 dummy1;              
  pcre_uint16 top_bracket;
  pcre_uint16 top_backref;
  pcre_uint16 first_byte;
  pcre_uint16 req_byte;
  pcre_uint16 name_table_offset;   
  pcre_uint16 name_entry_size;     
  pcre_uint16 name_count;          
  pcre_uint16 ref_count;           

  const unsigned char *tables;     
  const unsigned char *nullpad;    
} real_pcre;
typedef struct pcre_study_data {
  pcre_uint32 size;                
  pcre_uint32 flags;               
  uschar start_bits[32];           
  pcre_uint32 minlength;           
} pcre_study_data;
#ifdef SUPPORT_JIT
#endif
extern const uschar _pcre_default_tables[];
extern real_pcre    *_pcre_try_flipped(const real_pcre *, real_pcre *,
                       const pcre_study_data *, pcre_study_data *);
#ifdef SUPPORT_JIT
extern int           _pcre_jit_get_size(void *);
#endif
#ifdef SUPPORT_JIT
#endif
#endif

PCRE_EXP_DEFN int PCRE_CALL_CONVENTION
pcre_fullinfo(const pcre *argument_re, const pcre_extra *extra_data, int what,
  void *where)
{
real_pcre internal_re;
pcre_study_data internal_study;
const real_pcre *re = argument_re;
const pcre_study_data *study = NULL;

if (re == NULL || where == NULL) return PCRE_ERROR_NULL;

if (extra_data != NULL && (extra_data->flags & PCRE_EXTRA_STUDY_DATA) != 0)
  study = extra_data->study_data;

if (re->magic_number != MAGIC_NUMBER)
  {
  re = _pcre_try_flipped(re, &internal_re, study, &internal_study);
  if (re == NULL) return PCRE_ERROR_BADMAGIC;
  if (study != NULL) study = &internal_study;
  }

switch (what)
  {
  case PCRE_INFO_OPTIONS:
  *((unsigned long int *)where) = re->options & PUBLIC_COMPILE_OPTIONS;
  break;

  case PCRE_INFO_SIZE:
  *((size_t *)where) = re->size;
  break;

  case PCRE_INFO_STUDYSIZE:
  *((size_t *)where) = (study == NULL)? 0 : study->size;
  break;

  case PCRE_INFO_JITSIZE:
#ifdef SUPPORT_JIT
  *(where) =
      (extra_data != NULL &&
      (extra_data->flags & PCRE_EXTRA_EXECUTABLE_JIT) != 0 &&
      extra_data->executable_jit != NULL)?
    _pcre_jit_get_size(extra_data->executable_jit) : 0;
#else
  *((size_t *)where) = 0;
#endif

  break;

  case PCRE_INFO_CAPTURECOUNT:
  *((int *)where) = re->top_bracket;
  break;

  case PCRE_INFO_BACKREFMAX:
  *((int *)where) = re->top_backref;
  break;

  case PCRE_INFO_FIRSTBYTE:
  *((int *)where) =
    ((re->flags & PCRE_FIRSTSET) != 0)? re->first_byte :
    ((re->flags & PCRE_STARTLINE) != 0)? -1 : -2;
  break;

   

  case PCRE_INFO_FIRSTTABLE:
  *((const uschar **)where) =
    (study != NULL && (study->flags & PCRE_STUDY_MAPPED) != 0)?
      ((const pcre_study_data *)extra_data->study_data)->start_bits : NULL;
  break;

  case PCRE_INFO_MINLENGTH:
  *((int *)where) =
    (study != NULL && (study->flags & PCRE_STUDY_MINLEN) != 0)?
      study->minlength : -1;
  break;

  case PCRE_INFO_JIT:
  *((int *)where) = extra_data != NULL &&
                    (extra_data->flags & PCRE_EXTRA_EXECUTABLE_JIT) != 0 &&
                    extra_data->executable_jit != NULL;
  break;

  case PCRE_INFO_LASTLITERAL:
  *((int *)where) =
    ((re->flags & PCRE_REQCHSET) != 0)? re->req_byte : -1;
  break;

  case PCRE_INFO_NAMEENTRYSIZE:
  *((int *)where) = re->name_entry_size;
  break;

  case PCRE_INFO_NAMECOUNT:
  *((int *)where) = re->name_count;
  break;

  case PCRE_INFO_NAMETABLE:
  *((const uschar **)where) = (const uschar *)re + re->name_table_offset;
  break;

  case PCRE_INFO_DEFAULT_TABLES:
  *((const uschar **)where) = (const uschar *)(_pcre_default_tables);
  break;

   

  case PCRE_INFO_OKPARTIAL:
  *((int *)where) = (re->flags & PCRE_NOPARTIAL) == 0;
  break;

  case PCRE_INFO_JCHANGED:
  *((int *)where) = (re->flags & PCRE_JCHANGED) != 0;
  break;

  case PCRE_INFO_HASCRORLF:
  *((int *)where) = (re->flags & PCRE_HASCRORLF) != 0;
  break;

  default: return PCRE_ERROR_BADOPTION;
  }

return 0;
}
