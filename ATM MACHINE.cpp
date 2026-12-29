#include <stdio.h>
#include <string.h>

int main() {

    char names[4][20] = {"Muhammad Usman", "Kantesh Kumar", "Mughal", "GOAT MAHAD"};
    char pins[4][5]   = {"0000", "2007", "6969", "0912"};
    float balances[4] = {5000, 5000, 5000, 5000};

    char input[20];
    char choice;
    float amount;
    int attempts;
    int user;
    int loggedIn;
    int i;

    printf("==========================================\n");
    printf("         WELCOME TO THE ATM SYSTEM        \n");
    printf("==========================================\n");

    while (1) {
        attempts = 0;
        user = -1;

        printf("\n(Type 'exit' to shut down the ATM)\n");

        while (attempts < 3) {
            printf("Please enter your 4-digit PIN: ");
            scanf("%19s", input);

            if (strcmp(input, "exit") == 0) {
                printf("\n[System] ATM shutting down. Goodbye!\n");
                return 0;
            }

            for (i = 0; i < 4; i++) {
                if (strcmp(input, pins[i]) == 0) {
                    user = i;
                }
            }

            if (user != -1) {
                break;
            }

            attempts++;
            if (attempts < 3) {
                printf("[Error] Incorrect PIN! %d attempt(s) left.\n\n", 3 - attempts);
            }
        }

        if (user == -1) {
            printf("\n[Security] Too many wrong attempts.\n");
            printf("Your card has been retained. Please contact your bank.\n");
            continue;
        }

        printf("\n[Success] PIN verified. Welcome, %s!\n", names[user]);
        loggedIn = 1;

        while (loggedIn) {
            printf("\n---------- ATM MENU ----------\n");
            printf("1. Check Balance\n");
            printf("2. Deposit Money\n");
            printf("3. Withdraw Money\n");
            printf("4. Exit\n");
            printf("------------------------------\n");
            printf("Enter your choice: ");
            scanf(" %c", &choice);

            switch (choice) {

                case '1':
                    printf("\n[Balance] Account Holder: %s\n", names[user]);
                    printf("Current balance: Rs. %.2f\n", balances[user]);
                    break;

                case '2':
                    printf("\nEnter the amount to deposit: Rs. ");
                    scanf("%f", &amount);
                    if (amount <= 0) {
                        printf("[Error] Please enter an amount greater than 0.\n");
                    } else {
                        balances[user] = balances[user] + amount;
                        printf("[Success] Rs. %.2f deposited successfully!\n", amount);
                        printf("New balance: Rs. %.2f\n", balances[user]);
                    }
                    break;

                case '3':
                    printf("\nEnter the amount to withdraw: Rs. ");
                    scanf("%f", &amount);
                    if (amount <= 0) {
                        printf("[Error] Please enter an amount greater than 0.\n");
                    } else if (amount > balances[user]) {
                        printf("[Failed] Insufficient Balance.\n");
                        printf("Available balance: Rs. %.2f\n", balances[user]);
                    } else {
                        balances[user] = balances[user] - amount;
                        printf("[Success] Rs. %.2f withdrawn successfully!\n", amount);
                        printf("Remaining balance: Rs. %.2f\n", balances[user]);
                        printf("Please collect your cash.\n");
                    }
                    break;

                case '4':
                    printf("\n==========================================\n");
                    printf("   Thank you for using our ATM, %s!\n", names[user]);
                    printf("   Please take your card. Have a great day :)\n");
                    printf("==========================================\n");
                    loggedIn = 0;
                    break;

                default:
                    printf("\n[Invalid] Wrong choice! Please enter a number between 1 and 4.\n");
                    break;

            }
        }
    }

    return 0;
}
