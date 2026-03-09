#ifndef STACK_H
#define STACK_H
#include<stdlib.h>
#include<stdio.h>
#include "DEF.h"

typedef struct 
{
    int size;
    NODE *top;
}STACK;

int initStack(STACK **stack);
   
bool isEmpty(STACK *stack);

int push(char value,STACK *stack);

int pop(STACK *stack,char *retval);
int pop2(STACK *stack);
void PrintStack(STACK *s);
#endif