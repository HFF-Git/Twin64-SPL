//----------------------------------------------------------------------------------------
//
//  T64SPL - A compiler for Twin64 - Annotations
//
//----------------------------------------------------------------------------------------
// ...
//
//----------------------------------------------------------------------------------------
//
// T64SPL - A compiler for Twin64 - Annotations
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
#include "Compiler.h"

//----------------------------------------------------------------------------------------
// Name space for local routines.
//
//----------------------------------------------------------------------------------------
namespace {

//----------------------------------------------------------------------------------------
// Local variables.
//
//----------------------------------------------------------------------------------------
constexpr   size_t ANN_AREA_BLOCK_SIZE = 16 * 1024;

ArenaDesc   *annotationArena = nullptr;
Annotation  *annotationFirst = nullptr;
Annotation  *annotationLast  = nullptr;

unsigned    annotationCount  = 0;
unsigned    errorCount       = 0;
unsigned    warningCount     = 0;
unsigned    noteCount        = 0;
unsigned    infoCount        = 0;

//----------------------------------------------------------------------------------------
// Annotation messages.
//
//----------------------------------------------------------------------------------------
struct AnnotationMsg {

    AnnotationId id;
    const char   *str;
};

AnnotationMsg msgTab[ ] = {

    {   .id = NO_ERR, .str = "No error" },
   
    {   .id = ERR_CMD_LINE_ERROR, 
        .str = "Command line error" },

    {   .id = ERR_FILE_NOT_FOUND, 
        .str = "File not found"     },

    {   .id = ERR_STRING_TOO_LONG, 
        .str = "String too long" },

    {   .id = ERR_INVALID_UNICODE_ESCAPE, 
        .str = "Invalid unicode escape" },

    {   .id = ERR_INVALID_NUM, 
        .str = "Invalid numeric value" },

    {   .id = ERR_INVALID_HEX_ESCAPE, 
        .str = "Invalid HEX escape sequence" },

    {   .id = ERR_EXPECTED_CLOSING_QUOTE, 
        .str = "Expected a closing quote" },

    {   .id = ERR_INVALID_CHAR_IN_IDENT, 
        .str = "Invalid character in source text" },

    {   .id = ERR_UNTERMINATED_COMMENT, 
        .str = "Comment not terminated" },

};

constexpr int MAX_MSG_TAB = sizeof( msgTab ) / sizeof( AnnotationMsg );

}; // namespace

//----------------------------------------------------------------------------------------
// Initialize annotation module. 
//
//----------------------------------------------------------------------------------------
void initAnnotations( ) {

    annotationArena = createArena( ANN_AREA_BLOCK_SIZE );
    annotationFirst = nullptr;
    annotationLast  = nullptr;

    annotationCount = 0;
    errorCount   = 0;
    warningCount = 0;
    noteCount    = 0;
    infoCount    = 0;
}

//----------------------------------------------------------------------------------------
// Add an annotation.
//
//----------------------------------------------------------------------------------------
void addAnnotation( AnnotationType type,
                    AnnotationId id,
                    unsigned srcFileIndex,
                    unsigned srcLineNum,
                    unsigned srcLineCol,
                    const char *message ) {

    Annotation *ann = static_cast<Annotation *>(
        arenaAlloc( annotationArena, sizeof( Annotation )));

    if ( ann == nullptr ) {

        fprintf( stderr, "Fatal error: cannot allocate annotation\n" );

        exit( 1 );
    }

    ann -> type         = type;
    ann -> id           = id;
    ann -> srcFileIndex = srcFileIndex;
    ann -> srcLineNum   = srcLineNum;
    ann -> srcLineCol   = srcLineCol;

    if ( message != nullptr ) {

        ann -> msgStr = static_cast<char *>(
            arenaAlloc( annotationArena, strlen( message + 1 )));

        strcpy( ann -> msgStr, message );
    }
    else ann -> msgStr = nullptr;
   
    if ( annotationFirst == nullptr )   annotationFirst = ann;
    else                                annotationLast -> next = ann;

    annotationLast = ann;
    annotationCount++;

    switch ( type ) {

        case ANN_ERROR:   errorCount++;   break;
        case ANN_WARNING: warningCount++; break;
        case ANN_NOTE:    noteCount++;    break;
        case ANN_INFO:    infoCount++;    break;
    }
}

//----------------------------------------------------------------------------------------
// Lookup the annotation message string.
//
//----------------------------------------------------------------------------------------
const char *getAnnotationStr( AnnotationId id ) {

    for ( unsigned i = 0; i < MAX_MSG_TAB; i++ ) {

        if ( msgTab[ i ].id == id ) return( msgTab[ i ].str );
    }

    return( "" );
}

//----------------------------------------------------------------------------------------
// Getters.
//
//----------------------------------------------------------------------------------------
unsigned annotationsGetCount( ) {

    return( annotationCount );
}

const Annotation *annotationsGetFirst( ) {

    return( annotationFirst );
}

unsigned annotationsGetErrorCount( ) {

    return( errorCount );
}

unsigned annotationsGetWarningCount( ) {

    return( warningCount );
}

unsigned annotationsGetNoteCount( ) {

    return( noteCount );
}
