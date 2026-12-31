#include<stdio.h>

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

int main()
{
    int bookingValue;
    int daysBeforeEvent;

    int deposit;
    int refundPercentage;
    int refundAmount;
    int companyRetained;

    int receiptNumber = 1001;

    printf("\n");
    printf("==============================================\n");
    printf("          EVENT AND VENUE HIRE SYSTEM\n");
    printf("==============================================\n");

    printf("Client       : Ballam Events Company\n");
    printf("Group Number : %s\n", GROUP_NUMBER);

    printf("==============================================\n");

    printf("\nEnter booking value (UGX): ");

    if (scanf("%d", &bookingValue) != 1)
    {
        printf("\nERROR: Invalid booking value.\n");
        printf("Please enter a whole number.\n");

        return 1;
    }

    if (bookingValue < MIN_BOOKING ||
        bookingValue > MAX_BOOKING)
    {
        printf("\nREJECTED!\n");

        printf("Booking value must be a whole number ");
        printf("from %d to %d UGX.\n",
               MIN_BOOKING, MAX_BOOKING);

        printf("No slip is printed.\n");

        return 1;
    }

    printf("\nEnter days before the event (0-365): ");

    if (scanf("%d", &daysBeforeEvent) != 1)
    {
        printf("\nERROR: Invalid number of days.\n");
        printf("Please enter a whole number.\n");

        return 1;
    }

    if (daysBeforeEvent < MIN_DAYS ||
        daysBeforeEvent > MAX_DAYS)
    {
        printf("\nREJECTED!\n");

        printf("Days before the event must be ");
        printf("a whole number from 0 to 365 days.\n");

        printf("No slip is printed.\n");

        return 1;
    }

        deposit = bookingValue * DEPOSIT_RATE / 100;

    if (daysBeforeEvent >= 0 &&
        daysBeforeEvent <= 6)
    {
        refundPercentage = REFUND_0_TO_6;
    }

    else if (daysBeforeEvent >= 7 &&
             daysBeforeEvent <= 29)
    {
        refundPercentage = REFUND_7_TO_29;
    }

    else if (daysBeforeEvent >= 30 &&
             daysBeforeEvent <= 59)
    {
        refundPercentage = REFUND_30_TO_59;
    }

    else if (daysBeforeEvent >= 60 &&
             daysBeforeEvent <= 365)
    {
        refundPercentage = REFUND_60_TO_365;
    }

    else
    {
        printf("Error calculating refund.\n");
        return 1;
    }

        refundAmount =
        (int)((long long)deposit * refundPercentage / 100);

        companyRetained = deposit - refundAmount;

     
    return 0;
}

