#include "symtable.h"
int main() {
    ScopeStack stack;
    printf("\n=== SYMBOL TABLE TEST ===\n");
    init(&stack);
    printf("\n1. Creating global scope:\n");
    enter(&stack);
    add(&stack, "x", 1);
    add(&stack, "y", 2);
    add(&stack, "z", 1);
    print(&stack);
    printf("\n2. Entering inner scope:\n");
    enter(&stack);
    add(&stack, "a", 1);
    add(&stack, "b", 2);
    print(&stack);
    printf("\n3. Testing lookup:\n");
    find(&stack, "x");
    find(&stack, "a");
    find(&stack, "z");
    printf("\n4. Testing duplicate:\n");
    add(&stack, "a", 1);
    printf("\n5. Exiting inner scope:\n");
    exit_scope(&stack);
    print(&stack);
    printf("\n6. Testing lookup after exit:\n");
    find(&stack, "a");
    find(&stack, "x");
    printf("\n7. Cleanup:\n");
    exit_scope(&stack);
    printf("\n=== DONE ===\n");
    printf("\nPress Enter to exit...");
    getchar();
    return 0;
}
