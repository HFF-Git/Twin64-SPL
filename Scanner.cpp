//----------------------------------------------------------------------------------------
//
//  T64SPL - A compiler for Twin64 - Scanner
//
//----------------------------------------------------------------------------------------
// The scanner builds token from the source file input. The scanner maintains 
// a keyword table to recognize keywords. Strings are handled C-style which 
// concatenation of several strings to support large strings. Numbers are 
// hex, binary or plain decimal numbers. Comments are "--" for a comment up to
// the end of the line. Multi-line comments start with a "--*" and and with a
// "*--". We also support unicode characters. 
// 
//----------------------------------------------------------------------------------------
//
// T64SPL - A compiler for Twin64 - Scanner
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
// Keyword data structures. The keyword table is organized as an array of key
// words sorted by name length. The order of keywords with the same name length 
// does not matter. The key table index array entries point to the beginning
// of the group of keywords with the same name length. 
//
//----------------------------------------------------------------------------------------
constexpr int MAX_KEY_WORDS         = 128;
constexpr int MAX_KEY_WORD_INDEX    = 16;

//----------------------------------------------------------------------------------------
// A keyword table entry.
//
//----------------------------------------------------------------------------------------
struct KeyTableEntry {

    TokenId tokId;
    char    name[ MAX_TOKEN_NAME ];
};

//----------------------------------------------------------------------------------------
// Scanner global variables.
//
//----------------------------------------------------------------------------------------
char            currentChar                             = ' ';
TokenId         currentTokId                            = TOK_NIL;
int64_t         currentTokIntVal                        = 0;
char            currentTokStrVal[ MAX_TOKEN_STR_SIZE ]  = { 0 };

KeyTableEntry   keyTab[ MAX_KEY_WORDS ];
int             keyTabIndex[ MAX_KEY_WORD_INDEX ];

//----------------------------------------------------------------------------------------
// Get the next character from the source file.
//
//----------------------------------------------------------------------------------------
void nextChar( ) {

    currentChar = srcFileGetChar( );
}

//----------------------------------------------------------------------------------------
// "appendChar" appends a character to a string.
//
//----------------------------------------------------------------------------------------
void appendChar( char *&out, char *end, char c ) {
   
    if ( out >= end )  throw( ERR_STRING_TOO_LONG );
    *out++ = c;
}

//----------------------------------------------------------------------------------------
// Append a UTF8 unicode character to the string.
//
//----------------------------------------------------------------------------------------
void appendUTF8(char *&out, char *end, uint32_t cp) {

    if ( cp <= 0x7F ) {

        appendChar( out, end, static_cast<char>(cp));
    }
    else if ( cp <= 0x7FF ) {

        appendChar( out, end, static_cast<char>(0xC0 | (cp >> 6)));
        appendChar( out, end, static_cast<char>(0x80 | (cp & 0x3F)));
    }
    else if ( cp <= 0xFFFF ) {

        appendChar( out, end, static_cast<char>(0xE0 | (cp >> 12)));
        appendChar( out, end, static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        appendChar( out, end, static_cast<char>(0x80 | (cp & 0x3F)));
    }
    else if ( cp <= 0x10FFFF ) {

        appendChar( out, end, static_cast<char>(0xF0 | (cp >> 18)));
        appendChar( out, end, static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        appendChar( out, end, static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        appendChar( out, end, static_cast<char>(0x80 | (cp & 0x3F)));
    }
    else throw( ERR_INVALID_UNICODE_ESCAPE );
}

//----------------------------------------------------------------------------------------
// A little helper to test for a HEX char.
//
//----------------------------------------------------------------------------------------
int hexValue( char c ) {

    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

//----------------------------------------------------------------------------------------
// Enter a keyword. 
//
//----------------------------------------------------------------------------------------
void enterKeyWord( const char *name, TokenId tokId, int *pos ) {

    strncpy( keyTab[ *pos ].name, name, MAX_TOKEN_NAME - 1 );
    keyTab[ *pos ].name[ MAX_TOKEN_NAME - 1 ] = '\0';
    keyTab[ *pos ].tokId = tokId;
    *pos = *pos + 1;
}

//----------------------------------------------------------------------------------------
// Build the keyword table. The table is sorted by keyword string length. An 
// index table will then have pointers to each length group start.
//
//----------------------------------------------------------------------------------------
void buildKeyWordTable( ) {

    keyTabIndex[ 0 ] = 0;
    keyTabIndex[ 1 ] = 0;

    int pos = 0;

    // 2 characters
    enterKeyWord( "IF", TOK_IF, &pos );
    enterKeyWord( "DO", TOK_DO, &pos );
    enterKeyWord( "TO", TOK_TO, &pos );
    enterKeyWord( "OF", TOK_OF, &pos );
    keyTabIndex[ 2 ] = pos;

    // 3 characters
    enterKeyWord( "END", TOK_END, &pos );
    enterKeyWord( "TRY", TOK_TRY, &pos );
    enterKeyWord( "VAR", TOK_VAR, &pos );
    keyTabIndex[ 3 ] = pos;

    // 4 characters
    enterKeyWord( "THEN", TOK_THEN, &pos );
    enterKeyWord( "ELSE", TOK_ELSE, &pos );
    enterKeyWord( "CASE", TOK_CASE, &pos );
    enterKeyWord( "WHEN", TOK_WHEN, &pos );
    enterKeyWord( "WITH", TOK_WITH, &pos );
    enterKeyWord( "TYPE", TOK_TYPE, &pos );
    keyTabIndex[ 4 ] = pos;

    // 5 characters
    enterKeyWord( "ENDIF", TOK_ENDIF, &pos );
    enterKeyWord( "WHILE", TOK_WHILE, &pos );
    enterKeyWord( "UNTIL", TOK_UNTIL, &pos );
    enterKeyWord( "BEGIN", TOK_BEGIN, &pos );
    enterKeyWord( "ARRAY", TOK_ARRAY, &pos );
    enterKeyWord( "CONST", TOK_CONST, &pos );
    enterKeyWord( "BREAK", TOK_BREAK, &pos );
    keyTabIndex[ 5 ] = pos;

    // 6 characters
    enterKeyWord( "ELSEIF", TOK_ELSEIF, &pos );
    enterKeyWord( "REPEAT", TOK_REPEAT, &pos );
    enterKeyWord( "ENDTRY", TOK_ENDTRY, &pos );
    enterKeyWord( "RECORD", TOK_RECORD, &pos );
    enterKeyWord( "STRING", TOK_STRING, &pos );
    enterKeyWord( "RETURN", TOK_RETURN, &pos );
    enterKeyWord( "IMPORT", TOK_IMPORT, &pos );
    keyTabIndex[ 6 ] = pos;

    // 7 characters
    enterKeyWord( "ENDCASE", TOK_ENDCASE, &pos );
    enterKeyWord( "ENDWITH", TOK_ENDWITH, &pos );
    enterKeyWord( "RECOVER", TOK_RECOVER, &pos );
    enterKeyWord( "POINTER", TOK_POINTER, &pos );
    enterKeyWord( "MODULE", TOK_MODULE, &pos );
    enterKeyWord( "OPTION", TOK_OPTION, &pos );
    keyTabIndex[ 7 ] = pos;

    // 8 characters
    enterKeyWord( "ENDWHILE", TOK_ENDWHILE, &pos );
    enterKeyWord( "CONTINUE", TOK_CONTINUE, &pos );
    enterKeyWord( "FUNCTION", TOK_FUNCTION, &pos );
    keyTabIndex[ 8 ] = pos;

    // 9 characters
    enterKeyWord( "ENDMODULE", TOK_ENDMODULE, &pos );
    enterKeyWord( "ENDRECORD", TOK_ENDRECORD, &pos );
    keyTabIndex[ 9 ] = pos;

    // 11 characters
    enterKeyWord( "ENDFUNCTION", TOK_ENDFUNCTION, &pos );
    keyTabIndex[ 10 ] = pos;

    // Final boundary
    keyTabIndex[ 11 ] = pos;
}

//----------------------------------------------------------------------------------------
// Look up a keyword in the keyword table. Keywords are case insensitive. The 
// keyword table is arranged by string length. The index table contains the 
// starting position of each length group.
//
//----------------------------------------------------------------------------------------
TokenId lookupKeyWordTab( const char *name ) {

    size_t len = strlen( name );

     if ( len + 1 >= MAX_KEY_WORD_INDEX ) return( TOK_IDENT );

    int start = keyTabIndex[ len ];
    int end   = keyTabIndex[ len + 1 ];

    for ( int i = start; i < end; i++ ) {

        if ( strcasecmp( name, keyTab[ i ].name ) == 0 ) {
            return( keyTab[ i ].tokId );
        }
    }

    return( TOK_IDENT );    
}

//----------------------------------------------------------------------------------------
// "parseNum" will parse a number. We accept decimals, hexadecimals and binary 
// numbers. The numeric string can also contain "_" characters for readability.
// Hex numbers start with "0x", binary with "0b", decimals just with numeric 
// digits.
//
//----------------------------------------------------------------------------------------
void parseNum( ) {

    int     base        = 10;
    int     maxDigits   = 22;
    int     digits      = 0;
    int64_t tmpVal      = 0;

    currentTokId        = TOK_NUM;
    currentTokIntVal    = 0;
    
    if ( currentChar == '0' ) {
        
        nextChar( );
        if (( currentChar == 'X' ) || ( currentChar == 'x' )) {
            
            base        = 16;
            maxDigits   = 16;
            nextChar( );
        }
        else if (( currentChar == 'B' ) || ( currentChar == 'b' )) {
            
            base        = 2;
            maxDigits   = 64;
            nextChar( );
        }
        else if ( !isdigit( currentChar )) {

            return;
        }
    }
    
    do {
        
        if ( currentChar == '_' ) {
            
            nextChar( );
            continue;
        }
        else {

            if ( isdigit( currentChar )) {

                int digit = currentChar - '0';
                if ( digit >= base ) throw ( ERR_INVALID_NUM );

                tmpVal = ( tmpVal * base ) + digit;
            }
            else if (( base == 16         ) && 
                     ( currentChar >= 'a' ) && 
                     ( currentChar <= 'f' )) {

                tmpVal = ( tmpVal * base ) + currentChar - 'a' + 10;            
            }
            else if (( base == 16         ) && 
                     ( currentChar >= 'A' ) && 
                     ( currentChar <= 'F' )) {

                tmpVal = ( tmpVal * base ) + currentChar - 'A' + 10;
            }      
            else throw ( ERR_INVALID_NUM );
            
            nextChar( );
            digits ++;
            
            if ( digits > maxDigits ) throw ( ERR_INVALID_NUM );
        }
    }
    while (( currentChar == '_' ) ||
           ( isdigit( currentChar )) ||
           (( base == 16 ) &&
           (( currentChar >= 'a' && currentChar <= 'f' ) ||
            ( currentChar >= 'A' && currentChar <= 'F' ) )));

    currentTokIntVal = tmpVal;
}

//----------------------------------------------------------------------------------------
// "parseHex2" gets a two digit hex number.
//
//----------------------------------------------------------------------------------------
uint32_t parseHex2( ) {

    uint32_t value = 0;

    for ( int i = 0; i < 2; i++ ) {

        nextChar( );
        int h = hexValue( currentChar) ;
        if ( h < 0 ) throw( ERR_INVALID_HEX_ESCAPE );
        value = ( value << 4 ) | static_cast<uint32_t> ( h );
    }

    return value;
}

//----------------------------------------------------------------------------------------
// "parseHex4" gets a four digit hex number.
//
//----------------------------------------------------------------------------------------
uint32_t parseHex4( ) {

    uint32_t value = 0;

    for ( int i = 0; i < 4; i++ ) {

        nextChar( );
        int h = hexValue( currentChar );
        if ( h < 0 ) throw( ERR_INVALID_UNICODE_ESCAPE );
        value = ( value << 4 ) | static_cast<uint32_t> ( h );
    }

    return value;
}

//----------------------------------------------------------------------------------------
// "parseHex8" gets an eight digit hex number.
//
//----------------------------------------------------------------------------------------
uint32_t parseHex8( ) {

    uint32_t value = 0;

    for ( int i = 0; i < 8; i++ ) {

        nextChar( );
        int h = hexValue( currentChar );
        if ( h < 0 ) throw( ERR_INVALID_UNICODE_ESCAPE) ;
        value = ( value << 4 ) | static_cast<uint32_t> ( h );
    }

    return value;
}

//----------------------------------------------------------------------------------------
// "parseString" gets a string. We manage special characters inside the string 
// with the "\" prefix. 
//
//----------------------------------------------------------------------------------------
void parseString( ) {

    currentTokId            = TOK_STR;
    currentTokStrVal[ 0 ]   = '\0';

    char *out = currentTokStrVal;
    char *end = currentTokStrVal + sizeof( currentTokStrVal ) - 1;

    do {

        nextChar( );

        while (( currentChar != 0 ) && ( currentChar != '"' )) {

            if ( currentChar == '\\' ) {

                nextChar( );

                if ( currentChar == 0 )
                    throw( ERR_EXPECTED_CLOSING_QUOTE );

                switch ( currentChar ) {

                    case 'n':  appendChar( out, end, '\n' ); break;
                    case 't':  appendChar( out, end, '\t' ); break;
                    case 'r':  appendChar( out, end, '\r' ); break;
                    case '\\': appendChar( out, end, '\\' ); break;
                    case '"':  appendChar( out, end, '"' ); break;

                    case 'x': {

                        uint32_t v = parseHex2( );
                        appendChar( out, end, static_cast<char> ( v )) ;
                        
                    } break;

                    case 'u': {

                        uint32_t codepoint = parseHex4( );

                        if ( codepoint >= 0xD800 && codepoint <= 0xDFFF )
                            throw( ERR_INVALID_UNICODE_ESCAPE );

                        appendUTF8( out, end, codepoint );
                        
                    } break;

                    case 'U': {

                        uint32_t cp = parseHex8( );
                        appendUTF8( out, end, cp );
                    
                    } break;

                    default: {

                        appendChar( out, end, currentChar );
                    
                    } break;
                }

            } 
            else appendChar( out, end, currentChar );
        
            nextChar( );
        }

        if ( currentChar != '"' ) throw( ERR_EXPECTED_CLOSING_QUOTE );

        nextChar( );
        while ( isspace( currentChar )) nextChar();

    } while ( currentChar == '"' );

    appendChar( out, end, '\0' ); 
}

//----------------------------------------------------------------------------------------
// "parseIdent" parses an identifier or keyword.  
//
//----------------------------------------------------------------------------------------
void parseIdent( ) {

    char identBuf[ MAX_TOKEN_STR_SIZE ];
    char *out = identBuf;
    char *end = identBuf + sizeof( identBuf ) - 1;

    while (( isalnum( static_cast<unsigned char>( currentChar ))) || 
           ( currentChar == '_' )) {

        appendChar( out, end, currentChar );
        nextChar( );
    }

    *out = '\0';

    currentTokId = lookupKeyWordTab( identBuf );

    if ( currentTokId == TOK_IDENT ) {

        strcpy( currentTokStrVal, identBuf );
    }
    else currentTokStrVal[ 0 ] = '\0';
}

//----------------------------------------------------------------------------------------
// Skip comment.
//
// Single-line comment: -- ... \n
// Multi-line comment:  --* ... *--
//
//----------------------------------------------------------------------------------------
void skipComment( ) {

    nextChar( );

    if ( currentChar == '*' ) {

        // Multi-line comment: --* ... *--

        nextChar( );

        while ( currentChar != '\0' ) {

            if ( currentChar == '*' ) {

                nextChar( );

                if ( currentChar == '-' ) {

                    nextChar( );

                    if ( currentChar == '-' ) {

                        nextChar( );
                        return;
                    }
                }
            }
            else nextChar( );
        }

        throw( ERR_UNTERMINATED_COMMENT );
    }
    else {

        // Single-line comment: -- ... \n

        while ( currentChar != '\n' && currentChar != '\0' ) {

            nextChar( );
        }
    }
}

}; // namespace

//----------------------------------------------------------------------------------------
// Setup the scanner.
//
//----------------------------------------------------------------------------------------
void initScanner( ) {

    currentChar             = ' ';
    currentTokId            = TOK_NIL;
    currentTokIntVal        = 0;
    currentTokStrVal[ 0 ]   = '\0';

    buildKeyWordTable( );
}

//----------------------------------------------------------------------------------------
// Getter functions.
//
//----------------------------------------------------------------------------------------
TokenId tokenId( ) {

    return( currentTokId );
}

int64_t tokenNumVal( ) {

    return( currentTokIntVal );
}

char *tokenStr( ) {

    return( currentTokStrVal );
}

bool isToken( TokenId  id ) {

    return( id == currentTokId );
}

//----------------------------------------------------------------------------------------
// "nextToken" is the entry point to the token business. It returns the next 
// token from the input string.
//
//  <digit> -> "0" | "1" | "2" | "3" | "4" | "5" | "6" | "7" | "8" | "9"
//  <hexDigit> -> <digit> | "a" .. "f" | "A" .. "F"
//  <letter> -> "a" .. "z" | "A" .. "Z"
//  <ident> -> <letter> { <letter> | <digit> | "_"
//  <number> -> <decNum> | <hexNum> | <binNum>
//  <decNum> -> <digit> { <digit> | "_" }
//  <hexNum> -> "0x" <hexDigit> { <hexDigit> | "_" }
//  <binNum> -> "0b" <digit> { <digit> | "_" }
//  <string> -> '"' { <char> | "\" <char> } '"'
//
//----------------------------------------------------------------------------------------
void nextToken( ) {

    while ( true ) {

        try {

            currentTokId = TOK_NIL;
        
            while ( currentChar == ' '  ||
                    currentChar == '\t' ||
                    currentChar == '\n' ) {

                nextChar( );
            }
            
            if ( isalpha( currentChar )) {
                
                parseIdent( );
            }
            else if ( isdigit( currentChar )) {
                
                parseNum( );
            }
            else if ( currentChar == '"' ) {
                
                parseString( );
            }
            if ( currentChar == '-' ) {

                nextChar( );

                if ( currentChar == '-' ) {

                    skipComment( );
                    continue;
                }

                currentTokId = TOK_MINUS;
                return;
            }
            else if ( currentChar == '=' ) {

                nextChar( );
                if ( currentChar == '=' ) {

                    currentTokId = TOK_EQ;
                    nextChar( );
                }
                else currentTokId = TOK_EQUAL;
            }
            else if ( currentChar == '!' ) {

                nextChar( );
                if ( currentChar == '=' ) {

                    currentTokId   = TOK_NE;
                    nextChar( );
                }
                else currentTokId   = TOK_LNOT;
            }
            else if ( currentChar == '<' ) {

                nextChar( );
                if ( currentChar == '=' ) {

                    currentTokId = TOK_LE;
                    nextChar( );
                }
                else currentTokId = TOK_LT;
            }
            else if ( currentChar == '>' ) {

                nextChar( );
                if ( currentChar == '=' ) {

                    currentTokId = TOK_GE;
                    nextChar( );
                }
                else currentTokId = TOK_GT;
            }
            else if ( currentChar == '&' ) {

                nextChar( );
                if ( currentChar == '&' ) {

                    currentTokId   = TOK_LAND;
                    nextChar( );
                }
                else currentTokId = TOK_AND;
            }
            else if ( currentChar == '|' ) {
            
                nextChar( );
                if ( currentChar == '|' ) {

                    currentTokId = TOK_LOR;
                    nextChar( );
                }
                else currentTokId = TOK_OR;
            }
            else if ( currentChar == '.' ) {
                
                currentTokId   = TOK_PERIOD;
                nextChar( );
            }
            else if ( currentChar == ':' ) {
            
                currentTokId = TOK_COLON;
                nextChar( );
            }
            else if ( currentChar == '+' ) {
                
                currentTokId = TOK_PLUS;
                nextChar( );
            }
            else if ( currentChar == '*' ) {
                
                currentTokId = TOK_MULT;
                nextChar( );
            }
            else if ( currentChar == '/' ) {
                
                currentTokId = TOK_DIV;
                nextChar( );
            }
            else if ( currentChar == '%' ) {
                
                currentTokId = TOK_MOD;
                nextChar( );
            }
            else if ( currentChar == '^' ) {
                
                currentTokId = TOK_XOR;
                nextChar( );
            }
            else if ( currentChar == '~' ) {
                
                currentTokId = TOK_NEG;
                nextChar( );
            }
            else if ( currentChar == '(' ) {
                
                currentTokId = TOK_LPAREN;
                nextChar( );
            }
            else if ( currentChar == ')' ) {
                
                currentTokId = TOK_RPAREN;
                nextChar( );
            }
            else if ( currentChar == '[' ) {
                
                currentTokId = TOK_LBRACK;
                nextChar( );
            }
            else if ( currentChar == ']' ) {
                
                currentTokId = TOK_RBRACK;
                nextChar( );
            }
            else if ( currentChar == ',' ) {
                
                currentTokId = TOK_COMMA;
                nextChar( );
            }
            else if ( currentChar == '\0' ) {
                
                currentTokId = TOK_EOS;
            }
            else throw ( ERR_INVALID_CHAR_IN_IDENT );
        }
        catch ( AnnotationId err  ) {

            addAnnotation( ANN_ERR, 
                           err, 
                           srcFileGetIndex( ),
                           srcFileGetLineNum( ), 
                           srcFileGetLinePos( ));

            currentTokId = TOK_ERR;
        }
    } 
}