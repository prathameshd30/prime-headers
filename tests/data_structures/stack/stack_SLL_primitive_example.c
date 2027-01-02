#include <stdio.h>
#include "data_structures/stack/stack_SLL.h"
#include "testing_macro.h"

DEFINE_STACK_SLL(intStack,intNode, int)
DEFINE_STACK_SLL(charStack, charNode, char)

void print_int(int a){
    printf("%d ",a);
}

int main(void){
    intStack* is = new_intStack();
    push_intStack(is,0);
    push_intStack(is,1);
    pop_intStack(is,NULL);
    pop_intStack(is,NULL);
    print_intStack(is,print_int);
    delete_intStack(is, NULL);
    charStack* cs = new_charStack();
    char string[6] = "()())";
    for(int i = 0; i < sizeof(string)/sizeof(string[0]); ++i){
        if (string[i] == '('){
            push_charStack(cs, string[i]);
        }
        else if(string[i] == ')'){
            if (isEmpty_charStack(cs)){
                printf("String is invalid\n");
            }
            else{
                pop_charStack(cs, NULL);
            }
        }
    }
    if(isEmpty_charStack(cs)){
        printf("String is invalid\n");
    }
    printf("String is valid.\n");
    delete_charStack(cs, NULL);    return 0;
}
