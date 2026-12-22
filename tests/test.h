#include <stdbool.h>
#include <stdio.h>

bool Assert(bool Expression) {

    if (Expression) {printf("Expression is true.\n");}
    else {printf("Expression is false; the test has failed.\n");}

    return Expression;
}