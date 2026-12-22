#include <stdbool.h>
#include <stdio.h>

#ifndef LLU
    typedef unsigned long long LLU;
#endif

bool Assert(bool Expression) {

    if (Expression) {printf("Expression is true.\n");}

    else {
        printf("Expression is false; the test has failed.\n");
    }

    return Expression;
}

bool AssertEquals(LLU Val1, LLU Val2) {

    bool Equals = (Val1 == Val2);

    if (Equals) {printf("Values are equivalent.\n");}

    else {
        printf("The values are different; The test has failed\n");
    }

    return Equals;

}