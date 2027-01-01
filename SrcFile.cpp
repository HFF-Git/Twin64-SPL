//----------------------------------------------------------------------------------------
//
//  T64SPL - A compiler for Twin64 - SrcFile
//
//----------------------------------------------------------------------------------------
// The source file handler. The file is opened and we read it line by line.
// The key routine called by the scanner returns a character at a time. We 
// maintain a line number and character index i that line.
//
//----------------------------------------------------------------------------------------
//
// T64SPL - A compiler for Twin64 - SrcFile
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
// Each opened source file is recorded in the source file map. The map is used
// to support include files. File descriptors remain in the map after closing
// the corresponding file, as their information is needed for annotations.
//
// File index 0 means no current file. Valid file indices start at 1.
//
//----------------------------------------------------------------------------------------
struct SrcFileDesc {

    FILE        *srcFile                          = nullptr;

    char        srcFilePath[ MAX_FILE_PATH_SIZE ] = { 0 };
    char        srcFileName[ MAX_FILE_PATH_SIZE ] = { 0 };

    unsigned    srcFileLineIndex                  = 1;
    unsigned    previousSrcFile                   = 0;

    char        srcFileLine[ MAX_INPUT ]          = { 0 };
    unsigned    srcFileLineLength                 = 0;
    unsigned    srcFileLinePos                    = 0;
};

struct SrcFileMap {

    unsigned        hwm     = 0;
    unsigned        current = 0;

    SrcFileDesc     map[ MAX_SRC_FILES ];
};

SrcFileMap srcFileMap;

}; // namespace

//----------------------------------------------------------------------------------------
// Open source file.
//
//----------------------------------------------------------------------------------------
void openSrcFile( const char *filePath ) {

    if ( srcFileMap.hwm >= MAX_SRC_FILES ) {

        fprintf( stderr, "Too many source files.\n" );
        return;
    }

    FILE *srcFile = fopen( filePath, "r" );

    if ( srcFile == nullptr ) {

        fprintf( stderr, "Cannot open source file: %s\n", filePath );
        return;
    }

    // Allocate a new source file descriptor.

    unsigned index = srcFileMap.hwm ++ ;

    SrcFileDesc *f = &srcFileMap.map[ index ];

    f -> srcFile          = srcFile;
    f -> srcFileLineIndex = 1;
    f -> previousSrcFile  = srcFileMap.current;

    // Extract path and file name.

    const char *sep  = strrchr( filePath, '/' );
    const char *sep2 = strrchr( filePath, '\\' );

    if ( sep == nullptr || ( sep2 != nullptr && sep2 > sep )) sep = sep2;

    if ( sep != nullptr ) {

        size_t len = static_cast<size_t>(( sep - filePath ) + 1 );

        snprintf( f -> srcFilePath, sizeof( f -> srcFilePath ),
                  "%.*s", static_cast<int>( len ), filePath );

        snprintf( f -> srcFileName, sizeof( f -> srcFileName ),
                  "%s", sep + 1 );
    }
    else {

        snprintf( f -> srcFileName, sizeof( f -> srcFileName ),
                  "%s", filePath );
    }

    // Make this the current source file.

    srcFileMap.current = index;
}


//----------------------------------------------------------------------------------------
// Close current source file.
//
//----------------------------------------------------------------------------------------
void closeSrcFile( ) {

    if ( srcFileMap.current == 0 ) return;

    SrcFileDesc *f = &srcFileMap.map[ srcFileMap.current ];

    if ( f -> srcFile != nullptr ) {

        fclose( f -> srcFile );
        f -> srcFile = nullptr;
    }

    // Restore the previous source file.

    srcFileMap.current = f -> previousSrcFile;
}


//----------------------------------------------------------------------------------------
// "srcFileGetChar" returns the next character from the source file. A '\n' is
// returned for end of line (LF or CR/LF), a '\0' for end of all source files.
// When a file reaches EOF, it is automatically closed and the previous file
// becomes current again.
//
//----------------------------------------------------------------------------------------
char srcFileGetChar( ) {

    if ( srcFileMap.current == 0 ) return( '\0' );

    SrcFileDesc *f = &srcFileMap.map[ srcFileMap.current ];

    if ( f -> srcFile == nullptr ) return( '\0' );

    if ( f -> srcFileLinePos >= f -> srcFileLineLength ) {

        if ( fgets( f -> srcFileLine,
                    sizeof( f -> srcFileLine ),
                    f -> srcFile ) == nullptr ) {

            closeSrcFile( );
            return( srcFileGetChar( ));
        }

        f -> srcFileLineLength = static_cast<unsigned>( strlen( f -> srcFileLine ));
        f -> srcFileLinePos    = 0;
    }

    char ch = f -> srcFileLine[ f -> srcFileLinePos++ ];

    if ( ch == '\r' ) {

        if (( f -> srcFileLinePos < f -> srcFileLineLength ) &&
            ( f -> srcFileLine[ f -> srcFileLinePos ] == '\n' )) {

            f -> srcFileLinePos++;
        }

        ch = '\n';
    }

    if ( ch == '\n' ) {

        f -> srcFileLineIndex++;
        f -> srcFileLinePos = f -> srcFileLineLength;
    }

    return( ch );
}

//----------------------------------------------------------------------------------------
// Accessors.
//
//----------------------------------------------------------------------------------------
unsigned currentSrcFileIndex( ) {

    return( srcFileMap.current );
}

const char *srcFileGetPath( ) {

    return( srcFileMap.map[ srcFileMap.current ].srcFilePath );
}

const char *srcFileGetName( ) {

    return( srcFileMap.map[ srcFileMap.current ].srcFileName );
}

unsigned srcFileGetIndex( ) {

    return( srcFileMap.current );
}

unsigned srcFileGetLineNum( ) {

    return( srcFileMap.map[ srcFileMap.current ].srcFileLineIndex );
}

unsigned srcFileGetLinePos( ) {

    return( srcFileMap.map[ srcFileMap.current ].srcFileLinePos );
}