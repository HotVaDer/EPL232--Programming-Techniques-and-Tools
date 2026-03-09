
#include<stdbool.h>
#include"DEF.h"
#include"Stack.h"
#include<string.h>


int initStack(STACK **stack) {
    *stack = (STACK *) malloc(sizeof(STACK));
    if ((*stack) == NULL) 
        return EXIT_FAILURE;
    (*stack)->top = NULL;
    (*stack)->size = 0;
    return EXIT_SUCCESS;
}
bool isEmpty(STACK *stack){
    if(stack==NULL)
        return EXIT_FAILURE;
    return stack->top==NULL;
}
int push(char value,STACK *stack){
     NODE *newnode=NULL;
    if(stack==NULL)
        return EXIT_FAILURE;
    newnode=(NODE *)malloc(sizeof(NODE *));
    if(newnode==NULL){
        perror("unable to allocate memory");
        return EXIT_FAILURE;
    }
    newnode->data=value;
    newnode->next=stack->top;
    stack->top=newnode;
    (stack->size)++;
    return EXIT_SUCCESS;

}
int pop(STACK *stack,char *retval){ 
    NODE *temp=NULL;
    if(isEmpty(stack) || stack->size==0)
        return EXIT_FAILURE;
    if(retval==NULL)
        printf("Retval is NULL");
   *retval=stack->top->data;
    temp=stack->top;
    stack->top=temp->next;
    (stack->size)--;
    free(temp);
    return EXIT_SUCCESS; 
}
int pop2(STACK *stack){ 
    NODE *temp=NULL;
    if(isEmpty(stack))
        return EXIT_FAILURE;
    temp=stack->top;
    stack->top=temp->next;
    free(temp);
    (stack->size)--;
    return EXIT_SUCCESS; 
}
void PrintStack(STACK *s)
{
    if (isEmpty(s))
        return;
    char x;
    pop(s,&x);
    printf("%c ",x);
    PrintStack(s);
    push(x,s);
}
