#include <stdio.h>
#include <string.h>

int main(void)
{

    char titles[8][30];
    char issued_to[8][30];
    char search[30];
    char member[30];
    int i;
    int found;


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

    /* Print each title with its length */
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

    return 0;
}