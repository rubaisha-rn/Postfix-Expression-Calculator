#include "Stack.h"

/* Constructor creating a stack for a defined size. */
Stack::Stack(int _size)
{
    size = _size; // Initialising the stack size variable, to be used in later function

    stack = new int[size](); // Initialses the stack array with a defined size
    size_check = 0;          // stack's size_check variable is initialised to 0 as the stack is currently empty

    top = -1; // top variable points to the top index of the stack, since the stack is empty, top equals -1
}

/* Deconstructor/Destructor */
Stack::~Stack()
{
    delete[] stack;  // Deletes the stack regardless of it being empty or full
    stack = nullptr; // stack points to null memory address.

    top = -1; // Since the stack is empty, top is initialised to -1

    cout << "Stack has been emptied." << endl;
}

/* Function pushes values into the stack. */
void Stack::push(int x)
{
    if (top + 1 < size) // Check to see if stack can store another element
    {
        top += 1;       // top points to new top
        stack[top] = x; // x is stored as the new/current top
    }
    else
    {
        cout << "Stack is full." << endl;
    }
}

/* Function returns the top value stored in the stack. */
int Stack::pop()
{
    if (!empty()) // If stack is not empty, we can pop an element
    {
        int prevTop = top; // Storing the current top, as after popping, it will become the previous top
        top -= 1;          // Changing the current top

        return stack[prevTop]; // Returning the 'popped' element
    }
    else
    {
        cout << "Stack is empty." << endl;
        return -1; // As stack is empty, it returns -1
    }
}

/* Function to check if the stack is empty. */
bool Stack::empty()
{
    if (top == -1) // top equals -1 when stack is empty, since top would not be pointing to any index of the stack array
    {
        return true;
    }
    else
    {
        return false;
    }
}

/* Function that displays the content of the stack, from TOP to BOTTOM. */
void Stack::displayCont()
{
    if (!empty()) // If the stack is not empty
    {
        cout << "Beginning from TOP:        ";

        for (int pntr = top; pntr >= 0; pntr--) // Where pntr is a variable pointing to the top index of the stack, and working down the stack
        {
            cout << stack[pntr] << ", "; // Printing stack elements
        }

        cout << "        END of Stack" << endl;
    }
    else
    {
        cout << "Stack is empty." << endl;
    }

    return;
}
