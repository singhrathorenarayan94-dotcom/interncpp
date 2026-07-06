#include <iostream>
#include <cassert>
#include "calci.h"

using namespace std;

int main()
{
    calci c;

    assert(c.add(2, 3) == 5);
    assert(c.add(-2, 3) == 1);
    assert(c.add(0, 0) == 0);

    assert(c.sub(10, 4) == 6);
    assert(c.sub(5, 10) == -5);
    assert(c.sub(0, 0) == 0);

    assert(c.multi(5, 4) == 20);
    assert(c.multi(-2, 3) == -6);
    assert(c.multi(0, 10) == 0); 

    assert(c.div(20, 4) == 5);
    assert(c.div(5, 2) == 2);  
    assert(c.div(0, 5) == 0);
    cout << " All Calculator Test Cases Passed " << endl;
    return 0;
}