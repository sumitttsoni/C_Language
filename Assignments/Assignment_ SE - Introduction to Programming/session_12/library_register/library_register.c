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

int main(void)
{
    struct Book book;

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

    char member[30];
    int id;
    int i;
    int n;
    int found;

    book.id = 100;
    strcpy(book.title, "Sample_Book");
    strcpy(book.member, "Asha");
    book.issue_date.day = 12;
    book.issue_date.month = 10;
    book.issue_date.year = 2026;

    printf("Book Details\n");
    printf("Id: %d\n", book.id);
    printf("Title: %s\n", book.title);
    printf("Member: %s\n", book.member);
    printf("Issued: %02d/%02d/%04d\n", book.issue_date.day,
           book.issue_date.month, book.issue_date.year);

    printf("\nLibrary Register\n");
    printf("%-5s %-20s %s\n", "Id", "Title", "Status");
    for (i = 0; i < BOOK_COUNT; i++)
    {
        print_book(books[i]);
    }

    for (n = 0; n < 2; n++)
    {
        printf("\nEnter book id to issue: ");
        if (scanf("%d", &id) != 1)
        {
            printf("Invalid input\n");
            return 1;
        }

        printf("Enter member name (one word): ");
        if (scanf("%29s", member) != 1)
        {
            printf("Invalid input\n");
            return 1;
        }

        found = 0;

        for (i = 0; i < BOOK_COUNT; i++)
        {
            if (books[i].id == id)
            {
                found = 1;

                if (strlen(books[i].member) != 0)
                {
                    printf("Already issued to %s\n", books[i].member);
                    break;
                }

                strcpy(books[i].member, member);

                printf("Enter issue date (dd mm yyyy): ");
                if (scanf("%d %d %d", &books[i].issue_date.day,
                          &books[i].issue_date.month,
                          &books[i].issue_date.year) != 3)
                {
                    printf("Invalid date\n");
                    return 1;
                }

                printf("Issued: %d, %s, %02d/%02d/%04d\n", books[i].id,
                       books[i].member, books[i].issue_date.day,
                       books[i].issue_date.month, books[i].issue_date.year);
                break;
            }
        }

        if (found == 0)
        {
            printf("No such book\n");
        }
    }

    printf("\nEnter book id to return: ");
    if (scanf("%d", &id) != 1)
    {
        printf("Invalid input\n");
        return 1;
    }

    found = 0;

    for (i = 0; i < BOOK_COUNT; i++)
    {
        if (books[i].id == id)
        {
            found = 1;

            if (strlen(books[i].member) == 0)
            {
                printf("This book is not issued\n");
            }
            else
            {
                strcpy(books[i].member, "");
                books[i].issue_date.day = 0;
                books[i].issue_date.month = 0;
                books[i].issue_date.year = 0;
                printf("Returned: %s\n", books[i].title);
            }
            break;
        }
    }

    if (found == 0)
    {
        printf("No such book\n");
    }

    printf("\nUpdated Library Register\n");
    printf("%-5s %-20s %s\n", "Id", "Title", "Status");
    for (i = 0; i < BOOK_COUNT; i++)
    {
        print_book(books[i]);
    }

    return 0;
}