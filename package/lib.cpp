#include "package/lib.h"
#include <iostream>

struct tmp
{
    size_t a;
    size_t b;
    size_t i;
};

size_t AddTwo(size_t a, size_t b)
{
    tmp t;
    t.a = a;
    t.b = b;

    return t.a+t.b;
}