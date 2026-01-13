/* File containing all arithmetic functions being provided for the postfix++ interpreter. */
#pragma once

#include <iostream>
using namespace std;

/* Addition between two integers. */
int Add(int x, int y)
{
    return x + y;
}

/* Subtraction between two integers. */
int Subtract(int x, int y)
{
    return x - y;
}

/* Multiplication between two integers. */
int Mult(int x, int y)
{
    return x * y;
}

/* Division between two integers. */
double Div(int x, int y)
{
    return double(x) / double(y);
}

/* Modulus of two integers. */
int Mod(int x, int y)
{
    return x % y;
}

/* Taking power using two integers. */
int Power(int x, int y)
{
    int result = 0; // Default Value

    if (y == 0)
    {
        result = 1;
    }
    else if (y == 1)
    {
        result = x;
    }
    else
    {
        result = x;
        while (y > 1)
        {
            result = result * x;
            y--;
        }
    }

    return result;
}