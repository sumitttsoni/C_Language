#include <stdio.h>

#define DAYS 7
#define ITEMS 3
#define RUPEES_PER_STAR 20
#define FILE_NAME "sales.txt"

int main()
{
    int choice, day, i, j, k;
    int revenue, total, bestDay, bestRevenue;
    int sold[DAYS][ITEMS] = {0};
    int price[ITEMS] = {10, 15, 12};
    const char *items[ITEMS] = {"Tea", "Coffee", "Samosa"};
    FILE *fp;

    /* Load saved sales if the file exists */
    fp = fopen(FILE_NAME, "r");
    if (fp != NULL)
    {
        for (i = 0; i < DAYS; i++)
        {
            for (j = 0; j < ITEMS; j++)
            {
                if (fscanf(fp, "%d", &sold[i][j]) != 1)
                {
                    sold[i][j] = 0;
                }
            }
        }
        fclose(fp);
        printf("Saved sales loaded from %s\n", FILE_NAME);
    }

    do
    {
        printf("\n1. Add day's sales\n");
        printf("2. Weekly report\n");
        printf("3. Save\n");
        printf("4. Exit\n");
        printf("5. Bar chart\n");
        printf("Enter your choice :- ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nPlease enter numbers only.\n");
            break;
        }

        switch (choice)
        {
            case 1:
                printf("\nEnter day No. (1-%d) :- ", DAYS);

                if (scanf("%d", &day) != 1 || day < 1 || day > DAYS)
                {
                    printf("Invalid day! Enter 1 to %d.\n", DAYS);
                    break;
                }

                for (j = 0; j < ITEMS; j++)
                {
                    printf("Enter sale of %s :- ", items[j]);
                    scanf("%d", &sold[day - 1][j]);   /* day 1 is stored in sold[0] */
                }
                printf("Sales added for day %d.\n", day);
                break;

            case 2:
                total = 0;
                bestDay = 1;
                bestRevenue = 0;

                printf("\nDay\t");
                for (j = 0; j < ITEMS; j++)
                {
                    printf("%s\t", items[j]);
                }
                printf("Revenue\n");

                for (i = 0; i < DAYS; i++)
                {
                    revenue = 0;
                    printf("%d\t", i + 1);

                    for (j = 0; j < ITEMS; j++)
                    {
                        printf("%d\t", sold[i][j]);
                        revenue += sold[i][j] * price[j];
                    }
                    printf("Rs %d\n", revenue);

                    total += revenue;

                    if (revenue > bestRevenue)
                    {
                        bestRevenue = revenue;
                        bestDay = i + 1;
                    }
                }

                printf("\nWeekly revenue : Rs %d\n", total);

                if (total > 0)
                {
                    printf("Best day       : %d (Rs %d)\n", bestDay, bestRevenue);
                }
                else
                {
                    printf("Best day       : no sales yet\n");
                }
                break;

            case 3:
                fp = fopen(FILE_NAME, "w");
                if (fp == NULL)
                {
                    printf("\nCould not save the file.\n");
                    break;
                }

                for (i = 0; i < DAYS; i++)
                {
                    for (j = 0; j < ITEMS; j++)
                    {
                        fprintf(fp, "%d ", sold[i][j]);
                    }
                    fprintf(fp, "\n");   /* one day per line */
                }
                fclose(fp);
                printf("\nSales saved to %s\n", FILE_NAME);
                break;

            case 4:
                printf("\nGoodbye!\n");
                break;

            case 5:
                printf("\nBar chart (* = Rs %d)\n", RUPEES_PER_STAR);

                for (i = 0; i < DAYS; i++)
                {
                    revenue = 0;
                    for (j = 0; j < ITEMS; j++)
                    {
                        revenue += sold[i][j] * price[j];
                    }

                    printf("Day %d: ", i + 1);

                    /* integer division rounds down */
                    for (k = 0; k < revenue / RUPEES_PER_STAR; k++)
                    {
                        printf("*");
                    }
                    printf("\n");
                }
                break;

            default:
                printf("\nInvalid choice!\n");
        }
    } while (choice != 4);

    return 0;
}