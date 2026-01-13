#pragma once

#include <iostream>
using namespace std;

class Stack
{
public:
    /* Empty stack array. */
    int *stack = 0;

    /* Variable that keeps count of elements being pushed and popped from the stack. */
    int size_check;

    /* Constructor creating a stack for a defined size. */
    Stack(int _size);

    /* Deconstructor/Destructor */
    ~Stack();

    /* Function pushes values into the stack. */
    void push(int x);

    /* Function returns the top value stored in the stack. */
    int pop();

    /* Function to check if the stack is empty. */
    bool empty();

    /* Function that displays the content of the stack, from TOP to BOTTOM. */
    void displayCont();

private:
    /* This variable stores the index position of the top element in the array, since the implementation of stacks
    has been done through arrays. When the stack is empty, top equals -1, since there is no element in the stack/array. */
    int top;

    /* Variable for the stack size. */
    int size;
};