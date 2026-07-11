#include <stdio.h>
#include <string.h>

int f (void)
{
    char str[10] = "ABCD";
    printf("%s\n",str);
    char *s[10] = {str, "EFGH"};
    printf("%d\n",*s[0]);
    printf("%d\n",*s[1]);
    strcat(*s +2, "1234");
    printf("%d\n",*s[0]);
    printf("%d\n",*s[1]);
    return(*s)[3];
}

int main()
{
    int a = f();
    printf("%d\n", a);
}