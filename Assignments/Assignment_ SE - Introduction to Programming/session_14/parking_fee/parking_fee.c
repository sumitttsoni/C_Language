#include <stdio.h>

int main(void)
{
    char vehicle_type;
    int parked_hours;
    int parking_fee;

    printf("Enter vehicle type (T/F): ");
    scanf(" %c", &vehicle_type);

    printf("Enter parked hours: ");
    scanf("%d", &parked_hours);

    if (vehicle_type != 'T' && vehicle_type != 'F')
    {
        printf("Error: invalid vehicle type\n");
    }
    else if (parked_hours < 1)
    {
        printf("Error: hours must be at least 1\n");
    }
    else
    {
        if (vehicle_type == 'T')
        {
            parking_fee = (parked_hours - 1) * 10;
        }
        else
        {
            parking_fee = (parked_hours - 1) * 30;
        }

        printf("Parking fee: Rs. %d\n", parking_fee);
    }

    return 0;
}