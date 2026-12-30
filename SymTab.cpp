//----------------------------------------------------------------------------------------
//
//  T64SPL - A compiler for Twin64 - SymTab
//
//----------------------------------------------------------------------------------------
// ...
//
//----------------------------------------------------------------------------------------
//
// T64SPL - A compiler for Twin64 - SymTab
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

// ??? general: what is our arena strategy ? 
// ??? one area for Symtab ? Stays until program ends...

//----------------------------------------------------------------------------------------
// Name space for local routines.
//
//----------------------------------------------------------------------------------------
namespace {

    CompEnvDesc *comEnvScope; 

    // ??? they should rather be in parser ?
    TypeDesc *booleanType;
    TypeDesc *byteType;
    TypeDesc *shortType;
    TypeDesc *wordType;
    TypeDesc *intType;


};

//----------------------------------------------------------------------------------------
// Build a scalar type descriptor.
// 
//  BOOL    -> align: 8, size: 8
//  BYTE    -> align: 8, size: 8
//  SHORT   -> align: 16, size: 16
//  WORD    -> align: 32, size: 32
//  INT     -> align: 64, size: 64
//  FLOAT   -> align: 64, size: 64
//
//----------------------------------------------------------------------------------------
TypeDesc *makeScalarType( TypeDescType typ,  unsigned align, unsigned size ) {

    TypeDesc *t = 
        static_cast<TypeDesc *>( arenaAlloc( comEnvScope -> arena,
                                             sizeof( TypeDesc )));

    t -> typ            = typ;
    t -> bitAlignment   = align;
    t -> bitSize        = size;
}

//----------------------------------------------------------------------------------------
//
// 
//----------------------------------------------------------------------------------------
ArrayTypeDesc *makeArrayType( ) {

    ArrayTypeDesc *t = 
        static_cast<ArrayTypeDesc *>( arenaAlloc( comEnvScope -> arena,
                                             sizeof( ArrayTypeDesc )));

    t -> typ            = TYPE_DESC_ARRAY;
    t -> bitAlignment   = 0;
    t -> bitSize        = 0;

    t -> elemCount      = 0;
    t -> elemType       = nullptr;
}

//----------------------------------------------------------------------------------------
//
// 
//----------------------------------------------------------------------------------------
RecordTypeDesc *makeRecordType( ) {

    RecordTypeDesc *t = 
        static_cast<RecordTypeDesc *>( arenaAlloc( comEnvScope -> arena,
                                             sizeof( RecordTypeDesc )));

    t -> typ = TYPE_DESC_RECORD;
    t -> bitAlignment   = 64;
    t -> bitSize        = 0;

    t -> fieldList      = nullptr;
}

//----------------------------------------------------------------------------------------
//
// 
//----------------------------------------------------------------------------------------
PointerTypeDesc *makePointerType( ) {

    PointerTypeDesc *t = 
        static_cast<PointerTypeDesc *>( arenaAlloc( comEnvScope -> arena,
                                             sizeof( PointerTypeDesc )));

    t -> typ            = TYPE_DESC_POINTER;
    t -> bitAlignment   = 64;
    t -> bitSize        = 64;

    t ->pointedTypeDesc = nullptr;
}

//----------------------------------------------------------------------------------------
//
// 
//----------------------------------------------------------------------------------------
StringTypeDesc *makeStringType( ) {

    StringTypeDesc *t = 
        static_cast<StringTypeDesc *>( arenaAlloc( comEnvScope -> arena,
                                             sizeof( StringTypeDesc )));

    t -> typ = TYPE_DESC_STRING;
    t -> bitAlignment   = 64;
    t -> bitSize        = 0;
}


//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
void enterPredefines( ) {

    // ??? build an objDesc, the type, and add it to env scope...

   
}

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
void initScopes( ) {

    
    enterPredefines( );

}

//----------------------------------------------------------------------------------------
//
//
//----------------------------------------------------------------------------------------
void addToScope( ObjDesc *parent, ObjDesc *obj ) {

}

ObjDesc *searchLocalScope( ObjDesc *objDesc ) {

    return( nullptr );
}

ObjDesc *searchScopes( ObjDesc *objDesc ) {

    return( nullptr );
}


#if 0
    #-------------------------------------------------------------------------------------
    # "enterObj" will add an object to the current scope. We check for duplicates
    # and redefinition of predefined objects.
    # 
    #-------------------------------------------------------------------------------------
    def enterObj( self, scope : ObjDesc, obj : ObjDesc ):

        if ( compEnvScope.lookupLocal( obj.name ) ):
            self.annotate( Msg.ERR_REDEFINE_DEFINED )

        elif ( scope.lookupLocal( obj.name )):
            self.annotate( Msg.ERR_DUPLICATE_IDENT )
        
        else:
            scope.enter( obj )
#endif

