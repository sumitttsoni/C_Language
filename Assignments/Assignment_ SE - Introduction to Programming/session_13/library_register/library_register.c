#include <stdio.h>
#include <string.h>

#define BOOK_COUNT 8

struct Date
{
    int day;
    int month;
    int year;
};

struct Book
{
    int id;
    char title[30];
    char member[30];
    struct Date issue_date;
};

void print_book(struct Book b)
{
    if (strlen(b.member) == 0)
    {
        printf("%-5d %-20s Available\n", b.id, b.title);
    }
    else
    {
        printf("%-5d %-20s %s (%02d/%02d/%04d)\n", b.id, b.title, b.member,
               b.issue_date.day, b.issue_date.month, b.issue_date.year);
    }
}

void show_register(struct Book books[])
{
    int i;

    printf("\nLibrary Register\n");
    printf("%-5s %-20s %s\n", "Id", "Title", "Status");
    for (i = 0; i < BOOK_COUNT; i++)
    {
        print_book(books[i]);
    }
}

void save_register(struct Book books[])
{
    FILE *fp;
    int i;

    fp = fopen("library.txt", "w");
    if (fp == NULL)
    {
        printf("Could not open library.txt for saving\n");
        return;
    }

    for (i = 0; i < BOOK_COUNT; i++)
    {
        fprintf(fp, "%d %s %s %d %d %d\n",
                books[i].id,
                books[i].title,
                strlen(books[i].member) == 0 ? "-" : books[i].member,
                books[i].issue_date.day,
                books[i].issue_date.month,
                books[i].issue_date.year);
    }

    fclose(fp);
    printf("Register saved\n");
}

void load_register(struct Book books[])
{
    FILE *fp;
    struct Book b;
    int i;

    fp = fopen("library.txt", "r");
    if (fp == NULL)
    {
        printf("library.txt not found, using default books\n");
        return;
    }

    for (i = 0; i < BOOK_COUNT; i++)
    {
        if (fscanf(fp, "%d %29s %29s %d %d %d", &b.id, b.title, b.member,
                   &b.issue_date.day, &b.issue_date.month,
                   &b.issue_date.year) != 6)
        {
            break;
        }

        if (strcmp(b.member, "-") == 0)
        {
            strcpy(b.member, "");
        }

        books[i] = b;
    }

    fclose(fp);
    printf("Register loaded\n");
}

void write_log(char action[], int id, struct Date d)
{
    FILE *fp;

    fp = fopen("library_log.txt", "a");
    if (fp == NULL)
    {
        printf("Could not open library_log.txt\n");
        return;
    }

    fprintf(fp, "%s %d %02d/%02d/%04d\n", action, id, d.day, d.month, d.year);
    fclose(fp);
}

void clear_input(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int find_book(struct Book books[])
{
    int id;
    int i;

    printf("Enter book id: ");
    if (scanf("%d", &id) != 1)
    {
        clear_input();
        printf("No such book\n");
        return -1;
    }

    for (i = 0; i < BOOK_COUNT; i++)
    {
        if (books[i].id == id)
        {
            return i;
        }
    }

    printf("No such book\n");
    return -1;
}

int read_date(struct Date *d)
{
    printf("Enter date (dd/mm/yyyy): ");
    if (scanf("%d/%d/%d", &d->day, &d->month, &d->year) != 3)
    {
        clear_input();
        printf("Invalid date\n");
        return 0;
    }
    return 1;
}

void issue_book(struct Book books[])
{
    char member[30];
    struct Date d;
    int i;

    i = find_book(books);
    if (i == -1)
    {
        return;
    }

    if (strlen(books[i].member) != 0)
    {
        printf("Already issued to %s\n", books[i].member);
        return;
    }

    printf("Enter member name (one word): ");
    if (scanf("%29s", member) != 1)
    {
        return;
    }

    if (strcmp(member, "-") == 0)
    {
        printf("Invalid name\n");
        return;
    }

    if (read_date(&d) == 0)
    {
        return;
    }

    strcpy(books[i].member, member);
    books[i].issue_date = d;
    write_log("ISSUED", books[i].id, d);

    printf("Issued: %d, %s, %02d/%02d/%04d\n", books[i].id, books[i].member,
           d.day, d.month, d.year);
}

void return_book(struct Book books[])
{
    struct Date d;
    int i;

    i = find_book(books);
    if (i == -1)
    {
        return;
    }

    if (strlen(books[i].member) == 0)
    {
        printf("This book is not issued\n");
        return;
    }

    if (read_date(&d) == 0)
    {
        return;
    }

    strcpy(books[i].member, "");
    books[i].issue_date.day = 0;
    books[i].issue_date.month = 0;
    books[i].issue_date.year = 0;
    write_log("RETURNED", books[i].id, d);

    printf("Returned: %s\n", books[i].title);
}

int main(void)
{
    struct Book books[BOOK_COUNT] = {
        {101, "Ocean_Notes",      "", {0, 0, 0}},
        {102, "The_Silent_Lamp",  "", {0, 0, 0}},
        {103, "River_of_Stars",   "", {0, 0, 0}},
        {104, "Clockwork_Garden", "", {0, 0, 0}},
        {105, "Maps_of_Nowhere",  "", {0, 0, 0}},
        {106, "The_Paper_Kite",   "", {0, 0, 0}},
        {107, "Winter_Orchard",   "", {0, 0, 0}},
        {108, "Moon_Bakery",      "", {0, 0, 0}}
    };
    int choice;

    load_register(books);

    do
    {
        printf("\n1 Issue\n2 Return\n3 Show register\n4 Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
            {
                choice = 4;
            }
            else
            {
                clear_input();
                choice = 0;
            }
        }

        switch (choice)
        {
        case 1:
            issue_book(books);
            break;
        case 2:
            return_book(books);
            break;
        case 3:
            show_register(books);
            break;
        case 4:
            save_register(books);
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 4);

    return 0;
}