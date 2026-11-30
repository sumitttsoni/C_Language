#include <stdio.h>
#include <string.h>


void swap_ints(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}


void find_most_overdue(int *days, int count, int *position)
{
    int i;

    *position = 0;

    for (i = 1; i < count; i++)
    {
        if (*(days + i) > *(days + *position))
        {
            *position = i;
        }
    }
}

int main(void)
{

    char titles[8][30];
    char issued_to[8][30];
    char search[30];
    char member[30];
    int i;
    int found;

    int fine_days[8] = {3, 0, 7, 2, 12, 5, 1, 4};
    int *p;
    int total_fine = 0;
    int books_issued = 5;
    int *ptr;
    int position;


    for (i = 0; i < 8; i++)
    {
        issued_to[i][0] = '\0';
    }


    strcpy(titles[0], "Ocean_Notes");
    strcpy(titles[1], "The_Silent_Lamp");
    strcpy(titles[2], "River_of_Stars");
    strcpy(titles[3], "Clockwork_Garden");
    strcpy(titles[4], "Maps_of_Nowhere");
    strcpy(titles[5], "The_Paper_Kite");
    strcpy(titles[6], "Winter_Orchard");
    strcpy(titles[7], "Moon_Bakery");


    for (i = 0; i < 8; i++)
    {
        printf("%s - %zu\n", titles[i], strlen(titles[i]));
    }


    while (1)
    {
        printf("\nEnter a title to search (or exit): ");
        if (scanf("%29s", search) != 1 || strcmp(search, "exit") == 0)
        {
            break;
        }

        found = 0;


        for (i = 0; i < 8; i++)
        {
            if (strcmp(search, titles[i]) == 0)
            {
                printf("Found on shelf %d\n", i + 1);
                found = 1;

                
                if (strlen(issued_to[i]) == 0)
                {
                    printf("Enter member name: ");
                    if (scanf("%29s", member) == 1)
                    {
                        strcpy(issued_to[i], member);
                        printf("Issued to %s\n", issued_to[i]);
                    }
                }
                else
                {
                    printf("Already issued to %s\n", issued_to[i]);
                }
                break;
            }
        }

        if (found == 0)
        {
            printf("Not available\n");
        }
    }
    printf("\nEnter a title to return: ");
    if (scanf("%29s", search) == 1)
    {
        found = 0;

        for (i = 0; i < 8; i++)
        {
            if (strcmp(search, titles[i]) == 0)
            {
                found = 1;

                if (strlen(issued_to[i]) == 0)
                {
                    printf("This book is not issued\n");
                }
                else
                {
                    strcpy(issued_to[i], "");
                    printf("Returned %s\n", titles[i]);
                }
                break;
            }
        }

        if (found == 0)
        {
            printf("Not available\n");
        }
    }

    printf("\nLibrary Register\n");
    for (i = 0; i < 8; i++)
    {
        if (strlen(issued_to[i]) == 0)
        {
            printf("%s - Available\n", titles[i]);
        }
        else
        {
            printf("%s - %s\n", titles[i], issued_to[i]);
        }
    }

    p = fine_days;

    printf("\nOverdue Days\n");
    for (i = 0; i < 8; i++)
    {
        printf("%s - %d days\n", titles[i], *(p + i));
        total_fine = total_fine + *(p + i) * 2;
    }
    printf("Total fine: Rs. %d\n", total_fine);

ptr = &books_issued;

    printf("\nBooks issued: %d\n", books_issued);
    printf("Address: %p\n", (void *)ptr);
    printf("Value through pointer: %d\n", *ptr);

    *ptr = 6;
    printf("Books issued after change: %d\n", books_issued);

    printf("\nBefore swap: ");
    for (i = 0; i < 8; i++)
    {
        printf("%d ", *(p + i));
    }

    swap_ints(&fine_days[0], &fine_days[7]);

    printf("\nAfter swap: ");
    for (i = 0; i < 8; i++)
    {
        printf("%d ", *(p + i));
    }
    printf("\n");

    swap_ints(&fine_days[0], &fine_days[7]);

    find_most_overdue(fine_days, 8, &position);

    printf("\nMost overdue book: %s (%d days)\n", titles[position], *(p + position));

    return 0;
}