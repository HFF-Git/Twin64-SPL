# Twin64-SPL - a Compiler for Twin64

- modular
- extensible types
- less cluttered syntax, few special chars
- hardware support ( + inline assembly )
- straightforward recursive descent parser
- IR ( optional ? ) basic blocks, etc.
- simplicity!
- separate compilation support
- ELF file based
- assembly source output or binary output ?
- elements exported from a module: const, type, functions.
- grammar uses explicit keywords. e.g. MODULE ... ENDMODULE
- reduce ";" usage
- keywords are NOT case sensitive.

- basic types have value ranges. E.g. BYTE -> -128 .. 127.
- main types are bool, int and float.
- all other representations use conversion functions. e.g. byte( <val> )
- all number are of type int, small numbers can be used if they fall in the range of a subtype.
- we must tell the compiler explicitly when accessing subranges.


