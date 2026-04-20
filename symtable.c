#include "symtable.h"
void init(ScopeStack* s) {
    s->top = NULL;
}
void enter(ScopeStack* s) {
    SymbolTable* new = (SymbolTable*)malloc(sizeof(SymbolTable));
    new->head = NULL;
    new->parent = s->top;
    s->top = new;
    printf("\n>>> Entered new scope\n");
}
void exit_scope(ScopeStack* s) {
    if(!s->top) return;
    Symbol* current = s->top->head;
    while(current) {
        Symbol* temp = current;
        current = current->next;
        free(temp);
    }
    SymbolTable* old = s->top;
    s->top = s->top->parent;
    free(old);
    printf("\n>>> Exited scope\n");
}
void add(ScopeStack* s, char* name, int type) {
    if(!s->top) {
        printf("No scope! Call enter first.\n");
        return;
    }
    Symbol* current = s->top->head;
    while(current) {
        if(strcmp(current->name, name) == 0) {
            printf("ERROR: %s already exists!\n", name);
            return;
        }
        current = current->next;
    }
    Symbol* new = (Symbol*)malloc(sizeof(Symbol));
    strcpy(new->name, name);
    new->type = type;
    new->next = s->top->head;
    s->top->head = new;
    printf("  + Added %s\n", name);
}
int find(ScopeStack* s, char* name) {
    SymbolTable* t = s->top;
    while(t) {
        Symbol* current = t->head;
        while(current) {
            if(strcmp(current->name, name) == 0) {
                printf("  Found %s\n", name);
                return 1;
            }
            current = current->next;
        }
        t = t->parent;
    }
    printf("  NOT found: %s\n", name);
    return 0;
}
void print(ScopeStack* s) {
    if(!s->top) {
        printf("No scope\n");
        return;
    }
    printf("\n=== Current Scope ===\n");
    Symbol* current = s->top->head;
    if(!current) {
        printf("(empty)\n");
    }
    while(current) {
        printf("  %s (type: %d)\n", current->name, current->type);
        current = current->next;
    }
    printf("====================\n");
}
