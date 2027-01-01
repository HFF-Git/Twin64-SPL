//----------------------------------------------------------------------------------------
//
//  T64SPL - A compiler for Twin64 - Declarations
//
//----------------------------------------------------------------------------------------
// ...
//
//----------------------------------------------------------------------------------------
//
// T64SPL - A compiler for Twin64 - Declarations
// Copyright (C) 2026 - 2027 Helmut Fieres
//
// This program is free software: you can redistribute it and/or modify it under
// the terms of the GNU General Public License as published by the Free Software
// Foundation, either version 3 of the License, or any later version.
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
// FOR A PARTICULAR PURPOSE.  See the GNU General Public License for more details.
// You should have received a copy of the GNU General Public License along with
// this program. If not, see <http://www.gnu.org/licenses/>.
//
//----------------------------------------------------------------------------------------
#pragma once

//----------------------------------------------------------------------------------------
// Mac and Windows know different include files and procedure names for some 
// POSIX routines. Learned the hard way that these files better come really early
// in the project. All libraries and modules depend on these basic constants and
// type definitions and include the "T64-Common.h" file early on.
//
//----------------------------------------------------------------------------------------
#if __APPLE__
#include <unistd.h>
#include <termios.h>
#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include <iostream>
#include <fcntl.h>
#include <sys/ioctl.h>
#else
#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <string.h>
#include <errno.h>
#include <stdarg.h>
#include <iostream>
#include <io.h>
#endif

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
#include "Version.h"

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
constexpr int   MAX_TOKEN_NAME      = 32;
constexpr int   MAX_SRC_FILES       = 16;
constexpr int   MAX_FILE_PATH_SIZE  = 256;
constexpr int   MAX_TOKEN_STR_SIZE  = 256;

//----------------------------------------------------------------------------------------
// Annotations.
//
//----------------------------------------------------------------------------------------
enum AnnotationType : unsigned {

    ANN_ERR,
    ANN_WARN,
    ANN_NOTE
};

enum AnnotationId : unsigned {

    NO_ERR                          = 0,
    ERR_CMD_LINE_ERROR              = 1,

    ERR_FILE_NOT_FOUND              = 2,
    ERR_STRING_TOO_LONG             = 3,
    ERR_INVALID_UNICODE_ESCAPE      = 4,
    ERR_INVALID_NUM                 = 5,
    ERR_INVALID_HEX_ESCAPE          = 6,
    ERR_EXPECTED_CLOSING_QUOTE      = 7,
    ERR_INVALID_CHAR_IN_IDENT       = 8,
    ERR_UNTERMINATED_COMMENT        = 9,

    ERR_EXPECTED_COMMA_SYM          = 100,
    ERR_EXPECTED_COLON_SYM          = 101,
    ERR_EXPECTED_LPAREN_SYM         = 102,
    ERR_EXPECTED_RPAREN_SYM         = 103,
    ERR_EXPECTED_IDENT_SYM          = 104,
    ERR_EXPECTED_LBRACK_SYM         = 106,
    ERR_EXPECTED_RBRACK_SYM         = 107,
    ERR_EXPECTED_ASSIGN_SYM         = 108,  
    ERR_EXPECTED_THEN_SYM           = 109,
    ERR_EXPECTED_OF_SYM             = 110,
    ERR_EXPECTED_END_SYM            = 111,
    ERR_EXPECTED_WHEN_SYM           = 112,
    ERR_EXPECTED_DO_SYM             = 113,
    ERR_EXPECTED_UNTIL_SYM          = 114,
    ERR_EXPECTED_TO_SYM             = 115,
    ERR_EXPECTED_EQ_SYM             = 116,
    ERR_EXPECTED_BEGIN_SYM          = 117,
    ERR_EXPECTED_SEMIKOLON_SYM      = 118,
    ERR_EXPECTED_ENDCASE_SYM        = 119,
    ERR_EXPECTED_ENDIF_SYM          = 120,
    ERR_EXPECTED_ENDWHILE_SYM       = 121,
    ERR_EXPECTED_ENDWITH_SYM        = 122,
    ERR_EXPECTED_ENDTRY_SYM         = 123,
    ERR_EXPECTED_RECOVER_SYM        = 126,
    ERR_EXPECTED_ENDRECORD_SYM      = 124,
    ERR_EXPECTED_ENDMODULE_SYM      = 125,
    ERR_EXPECTED_ENDFUNCTION_SYM    = 133,
   
};

//----------------------------------------------------------------------------------------
// Token IDs. The scanner creates the tokens. Each token has a token Id.
//
//----------------------------------------------------------------------------------------
enum TokenId : unsigned {

    TOK_NIL,
    TOK_EOS,
    TOK_EOF,
    TOK_ERR,

    TOK_IDENT,
    TOK_NUM,
    TOK_STR,
    TOK_INT,

    TOK_COMMA,
    TOK_COLON,
    TOK_PERIOD,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACK,
    TOK_RBRACK,
    TOK_EQUAL,
    TOK_ASSIGN,
    TOK_EQ,
    TOK_NE,
    TOK_LNOT,
    TOK_LE,
    TOK_LT,
    TOK_GE,
    TOK_GT,
    TOK_PLUS,
    TOK_MINUS,
    TOK_MULT,
    TOK_DIV,
    TOK_MOD,
    TOK_LAND,
    TOK_AND,
    TOK_LOR,
    TOK_OR,
    TOK_XOR,
    TOK_NEG,
    TOK_NOT,
     
    TOK_IF, 
    TOK_THEN,
    TOK_ELSE,
    TOK_ELSEIF,
    TOK_ENDIF,
    TOK_WHILE,
    TOK_DO,
    TOK_ENDWHILE,
    TOK_REPEAT,
    TOK_UNTIL,
    TOK_CASE,
    TOK_WHEN,
    TOK_ENDCASE,
    TOK_WITH,
    TOK_ENDWITH,
    TOK_TRY,
    TOK_RECOVER,
    TOK_ENDTRY,
    TOK_CONTINUE,
    TOK_BREAK,
    TOK_RETURN,
    TOK_BEGIN,
    TOK_END,
    TOK_POINTER,
    TOK_TO,
    TOK_ARRAY,
    TOK_OF,
    TOK_RECORD,
    TOK_ENDRECORD,
    TOK_STRING,
    TOK_CONST,
    TOK_TYPE,
    TOK_VAR,
    TOK_SEMIKOLON,
    TOK_FUNCTION,
    TOK_ENDFUNCTION,
    TOK_MODULE,
    TOK_ENDMODULE,
    TOK_OPTION,
    TOK_IMPORT
};

//----------------------------------------------------------------------------------------
// Objects descriptor type.
//
//----------------------------------------------------------------------------------------
enum ObjDescType : unsigned {

    OBJ_DESC_NONE,
    OBJ_DESC_CONST,
    OBJ_DESC_VAR,
    OBJ_DESC_PARAM,
    OBJ_DESC_TYPE,
    OBJ_DESC_WITH,
    OBJ_DESC_FUNC,
    OBJ_DESC_MODULE,
    OBJ_DESC_COMP_UNIT
};

//----------------------------------------------------------------------------------------
// Type descriptor type.
//
//----------------------------------------------------------------------------------------
enum TypeDescType : unsigned {

    TYPE_DESC_NONE,
    TYPE_DESC_BOOL,
    TYPE_DESC_BYTE,
    TYPE_DESC_SHORT,
    TYPE_DESC_WORD,
    TYPE_DESC_INT,
    TYPE_DESC_FLAOT,
    TYPE_DESC_ARRAY,
    TYPE_DESC_RECORD,
    TYPE_DESC_POINTER,
    TYPE_DESC_SET,
    TYPE_DESC_STRING
};

//----------------------------------------------------------------------------------------
// Item descriptor type.
//
//----------------------------------------------------------------------------------------
enum ItemDescType : unsigned {

    ITEM_DESC_NONE,
   
};

//----------------------------------------------------------------------------------------
// Visibility type.
//
//----------------------------------------------------------------------------------------
enum VisibilityType : unsigned {

    V_PUBLIC,
    V_PRIVATE
};


//----------------------------------------------------------------------------------------
// Forwards.
//
//----------------------------------------------------------------------------------------
struct ObjDesc;
struct TypeDesc;

//----------------------------------------------------------------------------------------
// Arenas are allocated in blocks of memory. When a block fills up, another
// one is created and appended to the list.
//
//----------------------------------------------------------------------------------------
struct ArenaBlock {

    ArenaBlock  *next;
    size_t      size;
    size_t      used;

    alignas( max_align_t ) unsigned char data[ 1 ];
};

//----------------------------------------------------------------------------------------
// Arena descriptor. It contains references to the block list and the current 
// block used. The block size is the increment size when new blocks are created.
//
//----------------------------------------------------------------------------------------
struct ArenaDesc {

    struct  ArenaBlock  *first;
    struct  ArenaBlock  *current;
    size_t  blockSize;
};

//----------------------------------------------------------------------------------------
// Annotation is the structure for recording an error, warning or note. Since
// we may run the compiler in am IDE or as a program from the command line 
// shell, the annotations are recorded and printed when needed. In addition, 
// since the compiler runs in phases, annotations can be produced by later 
// stages, but are expected to be shown in the correct source file place. 
// 
// An annotation records the error, the source position and an optional 
// message string.
//
//----------------------------------------------------------------------------------------
struct Annotation {

    Annotation      *next;
    AnnotationType  type;
    AnnotationId    id;

    unsigned        srcFileIndex;
    unsigned        srcLineNum;
    unsigned        srcLineCol;
    char            *msgStr;
};

//----------------------------------------------------------------------------------------
// Objects have a type. The type descriptor describes the type attributes. We
// have a couple of types, which inherit from this basic structure. Common to
// all is that they have a type, an alignment and size expressed in bits.
//
//----------------------------------------------------------------------------------------
struct TypeDesc {

    TypeDescType  typ;
    unsigned      bitAlignment;
    unsigned      bitSize;
};

//----------------------------------------------------------------------------------------
// The array type. The array type contains the element type and number of 
// elements. 
//
// ??? do we keep the element size hidden ?
// ??? what about unbounded arrays ?
//----------------------------------------------------------------------------------------
struct ArrayTypeDesc : public TypeDesc {

    TypeDesc    *elemType;
    int         elemCount;

};

//----------------------------------------------------------------------------------------
// The record type. A record is structured type with a list of fields. 
//
// ??? extension ?
//----------------------------------------------------------------------------------------
struct RecordTypeDesc : public TypeDesc {

    TypeDesc    *parentRecordType;
    ObjDesc     *fieldList;
};

//----------------------------------------------------------------------------------------
// The pointer type. 
//
//----------------------------------------------------------------------------------------
struct PointerTypeDesc : public TypeDesc {

    TypeDesc *pointedTypeDesc;
};

//----------------------------------------------------------------------------------------
// The string type. 
//
// ??? need a scalar type for string elements ?
//----------------------------------------------------------------------------------------
struct StringTypeDesc : public TypeDesc {

    
    unsigned stringSize;
};

//----------------------------------------------------------------------------------------
// Objects are the elements of declaration. An object has a type, a name and
// a link to the type descriptor, 
// 
// Objects themselves are declared in a scope, linked by
// the "next" field.
//
// ??? be clear about types ....
//----------------------------------------------------------------------------------------
struct ObjDesc {

    ObjDescType     typ;
    char            *name;
    TypeDesc        *typeDesc;
    
    ObjDesc         *next; 
};

//----------------------------------------------------------------------------------------
// At the top of the symbol table is the compiler environment scope. 
//
//----------------------------------------------------------------------------------------
struct CompEnvDesc : public ObjDesc {

    ArenaDesc       *arena; // ??? rather local to symtab ?
    ObjDesc         *child; 
};

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
struct ModuleObjDesc : public ObjDesc {

    VisibilityType  visibility;
    ArenaDesc       *arena;
    ObjDesc         *child; 
};

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
struct FunctionObjDesc : public ObjDesc {

    VisibilityType  visibility;
    ArenaDesc       *arena;
    ObjDesc         *paramList; 

    // ??? fileInfo
};

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
struct VarObjDesc : public ObjDesc {

    // ??? offset
    // ??? size
    // ??? align 
    // ??? fileInfo

};

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
struct TypeObjDesc : public ObjDesc {

    VisibilityType  visibility;
    TypeDesc        *typeDesc;
};

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
struct ConstObjDesc : public ObjDesc {

    VisibilityType  visibility;
    TypeDesc        *typeDesc;

     // ??? value
};

//----------------------------------------------------------------------------------------
// Expressions work on an item descriptor. During the parsing process the 
// routines return their results in an item, so that the code generation can
// be delayed until we know the best unit to emit.
//
//----------------------------------------------------------------------------------------
struct ItemDesc {

    ItemDescType    typ;

};

//----------------------------------------------------------------------------------------
// Function prototypes. We declare them here so every file can use them. Local 
// functions are kept in the file anonymous name space of each file.
//
//----------------------------------------------------------------------------------------

//----------------------------------------------------------------------------------------
// Command line processing.
//
//----------------------------------------------------------------------------------------
void                processCmdLineOptions( int argc, char *argv[ ] );

const char          *getSourceFile( );
const char          *getLogFile( );
const char          *getObjectFile( );
const char          *getAsmFile( );
bool                getVerboseFlag( );

//----------------------------------------------------------------------------------------
// Memory arenas.
//
//----------------------------------------------------------------------------------------
ArenaDesc           *createArena( size_t blockSize );
void                releaseArena( ArenaDesc *arena );
void                resetArena( ArenaDesc *arena );

void                *arenaAlloc( ArenaDesc *arena, 
                                 size_t size, 
                                 uint8_t initByte = 0 );

//----------------------------------------------------------------------------------------
// Annotations.
//
//----------------------------------------------------------------------------------------
void                initAnnotations( );

void                addAnnotation( AnnotationType type,
                                   AnnotationId id,
                                   unsigned srcFileIndex,
                                   unsigned srcLineNum,
                                   unsigned srcLineCol,
                                   const char *message = nullptr );

unsigned            annotationsGetCount( );
unsigned            annotationsGetErrorCount( );
unsigned            annotationsGetWarningCount( );
unsigned            annotationsGetNoteCount( );
unsigned            annotationsGetInfoCount( );

const Annotation    *annotationsGetFirst( );
const char          *getAnnotationStr( AnnotationId id );

//----------------------------------------------------------------------------------------
// Source file.
//
//----------------------------------------------------------------------------------------
void                openSrcFile( const char *filePath );
void                closeSrcFile( );

unsigned            currentSrcFileIndex( );
const char          *srcFileGetPath( );
const char          *srcFileGetName( );
unsigned            srcFileGetIndex( );
unsigned            srcFileGetLineNum( );
unsigned            srcFileGetLinePos( );
char                srcFileGetChar( );

//----------------------------------------------------------------------------------------
// Scanner.
//
//----------------------------------------------------------------------------------------
void                initScanner( );
void                nextToken( );
TokenId             tokenId( );
bool                isToken( TokenId  id );

//----------------------------------------------------------------------------------------
// Scopes.
//
//----------------------------------------------------------------------------------------
void                initScopes( );
void                addToScope( ObjDesc *parent, ObjDesc *ob );

//----------------------------------------------------------------------------------------
// Parser.
//
//----------------------------------------------------------------------------------------
void                initParser( );
void                parse( );