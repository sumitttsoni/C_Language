#include <stdio.h>

int main(void)
{
    char t;
    int h;
    int f;

    printf("Enter vehicle type (T/F): ");
    scanf(" %c", &t);

    printf("Enter parked hours: ");
    scanf("%d", &h);

    if (t != 'T' && t != 'F')
    {
        printf("Error: invalid vehicle type\n");
    }
    else if (h < 1)
    {
        printf("Error: hours must be at least 1\n");
    }
    else
    {
        if (t == 'T')
        {
            f = (h - 1) * 10;
        }
        else
        {
            f = (h - 1) * 30;
        }
        printf("Parking fee: Rs. %d\n", f);
    }

    return 0;
}
