#ifndef SYMTABLE_H
#define SYMTABLE_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Symbol {
    char name[50];
    int type;
    struct Symbol* next;
} Symbol;
typedef struct SymbolTable {
    Symbol* head;
    struct SymbolTable* parent;
} SymbolTable;
typedef struct ScopeStack {
    SymbolTable* top;
} ScopeStack;
void init(ScopeStack* s);
void enter(ScopeStack* s);
void exit_scope(ScopeStack* s);
void add(ScopeStack* s, char* name, int type);
int find(ScopeStack* s, char* name);
void print(ScopeStack* s);
#endif
