#include <stdlib.h>
float (*AllocMatrix_float4x4(void))[4]
{
    return calloc(4 * 4, sizeof(float)); //malloc (4*4*sizeof(float)) nenuluje pole, proto calloc
}
int main(void)
{
    float (*p)[4] = AllocMatrix_float4x4();
    if (p)
    {
        p[3][3] = 1;
        free(p);
    }
    return 0;
}