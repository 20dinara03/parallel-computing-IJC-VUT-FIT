#include <assert.h>
#include <limits.h>
#include <stdio.h>

#define ROT_BITS_LEFT(x,n) do { \
assert(n>=0); \
assert(n <= (CHAR_BIT*sizeof(x))); \
x = (x<<n) | (x>>((sizeof(x)*CHAR_BIT)-n)); \
} while (0)

int main(void)
{
unsigned y = 0xaabbccdd;
printf("old y: %x\n",y);
ROT_BITS_LEFT(y, 8) ; //středník za while(0) do makra nepište!!
printf("new y: %x\n",y);
return y;
}