#include <iostream>
using namespace std;

int fact(int n)
{
    if (n == 0 || n == 1)
    {
        return 1;
    }
    return n * fact(n - 1);
}

// Josephus Problem With recursion
int josephus(int n)
{
    if (n == 1)
        return 1;
    if (n % 2 != 0)
        return 2 * josephus(n / 2) + 1;
    else
        return 2 * josephus(n / 2) - 1;
}

int main()
{
    cout << fact(5) << endl;
}