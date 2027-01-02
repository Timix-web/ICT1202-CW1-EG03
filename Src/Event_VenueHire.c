#include<stdio.h>

#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define DEPOSIT_RATE 30
#define REFUND_0_TO_6 0
#define REFUND_7_TO_29 50
#define REFUND_30_TO_59 75
#define REFUND_60_TO_365 100
#define MIN_BOOKING 100000
#define MAX_BOOKING 20000000
#define MIN_DAYS 0
#define MAX_DAYS 365
#define GROUP_NUMBER "EG03"

int receiptNumber = 1001;

/* Read text input */
int readText(const char *prompt, char text[], int size)
{
    printf("%s", prompt);

    if (fgets(text, size, stdin) == NULL)
        return 0;

    text[strcspn(text, "\n")] = '\0';

    return 1;
}

/* Read whole number input */
int readInteger(const char *prompt, int *value)
{
    char input[100];
    char *end;

    printf("%s", prompt);

    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    errno = 0;
    long number = strtol(input, &end, 10);

    while (isspace((unsigned char)*end))
        end++;

    if (end == input || *end != '\0' ||
        errno == ERANGE || number < INT_MIN ||
        number > INT_MAX)
    {
        printf("\nERROR: Enter a valid whole number.\n");
        return 0;
    }

    *value = (int)number;

    return 1;
}

/* Read YES or NO */
int readYesNo(const char *prompt, int *answer)
{
    char input[20];

    while (1)
    {
        if (!readText(prompt, input, sizeof(input)))
            return 0;

        int i;

        for (i = 0; input[i] != '\0'; i++)
            input[i] = (char)toupper(
                (unsigned char)input[i]);

        if (strcmp(input, "YES") == 0)
        {
            *answer = 1;
            return 1;
        }

        if (strcmp(input, "NO") == 0)
        {
            *answer = 0;
            return 1;
        }

        printf("Invalid input. Enter YES or NO.\n");
    }
}

int main()
{
    char customerName[100];
    char contact[50];
    char eventName[100];
    char eventType[50];
    char eventDate[50];
    char venue[100];

    int venueAvailable;
    int cancelRequest;

    int bookingValue;
    int deposit;
    int amountPaid;

    int days;
    int refundRate;
    int refund;
    int amountKept;

    printf("\n");
    printf("============================================\n");
    printf("          EVENT AND VENUE HIRE SYSTEM\n");
    printf("============================================\n");

    printf("Client       : Ballam Events Company\n");
    printf("Group Number : %s\n", GROUP_NUMBER);

    printf("============================================\n");

    /* CUSTOMER INFORMATION */

    printf("\nCUSTOMER INFORMATION\n");

    if (!readText("Enter customer name: ",
                  customerName, sizeof(customerName)))
        return 1;

    if (!readText("Enter customer contact: ",
                  contact, sizeof(contact)))
        return 1;

    /* EVENT INFORMATION */

    printf("\nEVENT INFORMATION\n");

    if (!readText("Enter event name: ",
                  eventName, sizeof(eventName)))
        return 1;

    if (!readText("Enter event type: ",
                  eventType, sizeof(eventType)))
        return 1;

    if (!readText("Enter event date: ",
                  eventDate, sizeof(eventDate)))
        return 1;

    if (!readText("Enter venue: ",
                  venue, sizeof(venue)))
        return 1;

    /* VENUE AVAILABILITY */

    if (!readYesNo("Is the venue available? (YES/NO): ",
                   &venueAvailable))
        return 1;

    if (!venueAvailable)
    {
        printf("\nVenue not available.\n");
        return 0;
    }

    /* BOOKING VALUE */

    if (!readInteger("\nEnter booking value (UGX): ",
                     &bookingValue))
        return 1;

    if (bookingValue < MIN_BOOKING ||
        bookingValue > MAX_BOOKING)
    {
        printf("\nREJECTED!\n");
        printf("Booking value must be between ");
        printf("UGX %d and UGX %d.\n",
               MIN_BOOKING, MAX_BOOKING);

        return 1;
    }

    /* DEPOSIT CALCULATION */

    deposit = (int)((long long)bookingValue *
                    DEPOSIT_RATE / 100);

    printf("\nTotal hire: UGX %d\n", bookingValue);
    printf("Deposit required (30%%): UGX %d\n", deposit);

    /* AMOUNT PAID */

    if (!readInteger("\nEnter amount paid (UGX): ",
                     &amountPaid))
        return 1;

    if (amountPaid < deposit ||
        amountPaid > bookingValue)
    {
        printf("\nREJECTED!\n");
        printf("Payment must not be less than the deposit ");
        printf("or greater than the total hire.\n");

        return 1;
    }
    return 0;
}

