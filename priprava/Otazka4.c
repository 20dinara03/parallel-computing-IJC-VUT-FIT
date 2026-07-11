#include <stdio.h>
#include <string.h>

char f(void)
{
    const char *s[] = {"012", "345", "678",};
    return *++(*s);
}

int main()
{
    printf("%c", f());
}