#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int comp(const void *a, const void *b)
{
    long x = *(long *)a, y = *(long *)b;
    return (x>y)-(x<y);
}

long pthFactor(long n, long p)
{
    long factors[200000];
    long count = 0;

    for (long i = 1; i * i <= n; i++)
    {
        if (n % i == 0)
        {
            factors[count++] = i;
            if(i != n / i)
            factors[count++] = n / i; 
        }
    }

    qsort(factors, count, sizeof(long), comp);

    return (p <= count) ? factors[p - 1] : 0;
}

int main()
{
    long n, p;
    printf("Enter n and p: ");
    scanf("%ld %ld", &n, &p);

    long result = pthFactor(n, p);
    
    if (result == 0) {
        printf("The %ld-th factor does not exist.\n", p);
    } else {
        printf("The %ld-th factor is: %ld\n", p, result);
    }
    
    return 0;
}


