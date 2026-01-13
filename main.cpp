#include "arithmeticFunc.cpp"
#include "HashTable.h"
#include "Stack.h"

#include <iostream>
using namespace std;

void Init(HashTable *h);
bool CheckInit(string input);
void InsertVal(string input, HashTable *h);
int OperandCount(string input);
int Traverse(string input, int size, HashTable *h);
int BinaryOps(int x, int y, char op);

int main()
{
    HashTable *h = new HashTable(26, 65); // Creating a Symbol Table (HashTable)

    cout << "\n-------- Welcome to the Postfix++ Interpreter! --------\n\n";

    while (true)
    {
        Init(h);
    }

    h->~HashTable(); // Deconstructing the Symbol Table after use

    return 0;
}

/* Displays input request and provides the output. */
void Init(HashTable *h)
{
    string input;

    cout << "=======================================================" << endl;
    cout << "Please enter your postfix++ expression (e.g. 3 4 5 + *) : " << endl;

    getline(cin, input);

    if (CheckInit(input)) // Checking if the expression is storing a value in the symbol table
    {
        cout << "You wanted the following variable and its value to be initialised: " << input << endl;
        InsertVal(input, h); // Inserting the value into the Symbol Table
    }
    else // Else the expression is calculations
    {
        int size = OperandCount(input); // Calculating the maximum size required of the stack
        cout << "\n";
        cout << "Result: " << Traverse(input, size, h) << endl; // Calculating the expression
    }

    cout << "=======================================================\n\n";
}

/* Checks if the input expression is storing a value in the symbol table. */
bool CheckInit(string input)
{
    /* The following for loop is used to traverse through the input expression, while searching for '=' operator.
    If true, it means the expression is storing a value using a key. */

    for (unsigned int i = 0; i <= input.size() - 1; i++)
    {
        if (input[i] == '=')
        {
            return true;
        }
    }

    return false;
}

/* Inserts the the value of the key into the Symbol Table. */
void InsertVal(string input, HashTable *h)
{
    char key;
    int value = 0;

    int start = -1;
    int length = 0;

    /* The following for loop traverses through the input expression, finds the key, its value and initialises it in the symbol table. */

    for (int i = 0; i <= input.size() - 1; i++)
    {
        /* According to the postfix++ requirements, the key would be a single alphabet between 'A' and 'Z'. */

        if (input[i] >= 'A' && input[i] <= 'Z')
        {
            key = input[i];
        }

        /* When the expression comes across the first digit, its index value is stored as 'start'. If the next input elements
        remain digits, 'length' is incremented. However, as soon as the element in the expression is not a digit, start and length
        integer values are used to extract the number from the string, using substr function, and store it in the integer variable: value. */

        if (isdigit(input[i]) && start == -1)
        {
            start = i;
            length = length + 1;
        }
        else if (isdigit(input[i]) && start != -1)
        {
            length = length + 1;
        }
        else if (!isdigit(input[i]) && length > 0)
        {
            value = stoi(input.substr(start, length));

            start = -1;
            length = 0;
        }

        /* When we've collected the key, and its value from the input expression, and we come across the '=' operator,
        the value is stored in the symbol table according to its key. */

        if ((input[i] == '=') && (key >= 'A' && key <= 'Z') && (value))
        {
            h->insert(key, value);
        }
    }
}

/* Counts the number of operands in the input expression. */
int OperandCount(string input)
{
    int op_count = 0;

    /* The following for loop traverses through the input expression, and counts each operand. */

    for (unsigned int i = 0; i <= input.size() - 1; i++)
    {
        /* An operand will be a single/double/triple... digit number.
        A number not followed by a digit symbolises the end of that number, hence increase in op_count. */

        if (isdigit(input[i]) && !isdigit(input[i + 1]))
        {
            op_count++;
        }

        /* An operand can also be a key of alphabets between 'A' and 'Z'. According to current postfix++
        requirements, the keys are considered to be consisting of a single alphabet only. */

        if (input[i] >= 'A' && input[i] <= 'Z')
        {
            op_count++;
        }
    }

    return op_count;
}

/* Traverses through the input expression, pushes numbers into stack, and solves the input expressions. */
int Traverse(string input, int size, HashTable *h)
{
    Stack *stack = new Stack(size); // Creating new Stack

    int start = -1; // Stores the index at which the first digit of a number appeared
    int length = 0; // Stored the length of the number

    for (unsigned int i = 0; i <= input.size() - 1; i++)
    {
        if (isdigit(input[i]) && start == -1)
        {
            start = i;
            length++;
        }
        else if (isdigit(input[i]) && start != -1)
        {
            length++;
        }
        else if (!isdigit(input[i]) && length > 0)
        {
            /* When the number ends, and if the length is > 0, the number is extracted from the string, and pushed into the stack.
            The stack's size check is incremented, to keep count of elements being pushed to the stack.
            The integers start and length are initialised again, to carry on the same process on another number in the expression.  */

            int push_to_stack = stoi(input.substr(start, length));

            stack->push(push_to_stack);
            stack->size_check++;

            start = -1;
            length = 0;
        }

        if (input[i] >= 'A' && input[i] <= 'Z')
        {
            /* If the expression uses a key (variable), its value will be extracted from the symbol table, and pushed into the stack.
            The stack's size check is incremented, to keep count of elements being pushed to the stack. */

            int value = h->find(input[i]);

            stack->push(value);
            stack->size_check++;
        }

        if ((input[i] >= '%' && input[i] <= '/') || (input[i] == '^'))
        {
            /* If the expression comes across an operator, the operator is converted into a character.
            As its a binary operator, two values are popped from the stack, and stack's size is decremented twice.
            The values, and operator are passed onto a function to carry out the calculation.
            The result is returned, pushed into the stack, and once again, stack's size is incremented. */

            char op = input[i];

            int x = stack->pop(), y = stack->pop();
            stack->size_check -= 2;

            int result = BinaryOps(x, y, op);

            stack->push(result);
            stack->size_check++;
        }
    }

    if (stack->size_check == 1)
    {
        /* At the end of the expression, the stack should only be containing one value, which is the result,that also confirms the
        expression input was correct. If that condition is true, the result is popped from the stack and displayed. */

        return stack->pop();
    }
    else
    {
        cout << "Invalid input expression. Please try again." << endl;
        return stack->pop();
    }

    stack->~Stack(); // The stack is deleted after the expression has been calculated.
}

/* Solves the Binary Operations in the expression. */
int BinaryOps(int x, int y, char op)
{
    int result = 0;

    /* Calls the appropriate functions on the integer values
    according to the operator provided as an argument to the function. */

    if (op == '+')
    {
        result = Add(x, y);
    }
    else if (op == '-')
    {
        result = Subtract(x, y);
    }
    else if (op == '*')
    {
        result = Mult(x, y);
    }
    else if (op == '/')
    {
        result = Div(x, y);
    }
    else if (op == '%')
    {
        result = Mod(x, y);
    }
    else if (op == '^')
    {
        result = Power(x, y);
    }
    else
    {
        cout << "Invalid Operator: " << op << endl;
    }

    return result;
}