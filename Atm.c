#include <stdio.h>

int main() {
    // Arrays to store account information (3 accounts)
    int accountNumbers[3] = {1234, 5678, 9012};
    int pins[3] = {1111, 2222, 3333};
    double balances[3] = {1000.0, 500.0, 200.0};
    int blocked[3] = {0, 0, 1}; // 0 = not blocked, 1 = blocked

    int accountNumber;
    printf("Enter your account number: ");
    scanf("%d", &accountNumber);

    // Validate account number using if, else-if, else
    int accountIndex = -1;
    if (accountNumber == accountNumbers[0]) {
        accountIndex = 0;
    } else if (accountNumber == accountNumbers[1]) {
        accountIndex = 1;
    } else if (accountNumber == accountNumbers[2]) {
        accountIndex = 2;
    } else {
        printf("Invalid account number.\n");
        return 1;
    }

    // Check if account is blocked using if, else
    if (blocked[accountIndex] == 1) {
        printf("Account is blocked.\n");
        return 1;
    } else {
        // PIN validation with 3 attempts using nested if-else
        int pin;
        int loggedIn = 0; // 0 = not logged in, 1 = logged in
        printf("Enter your PIN (attempt 1/3): ");
        scanf("%d", &pin);
        if (pin == pins[accountIndex]) {
            loggedIn = 1;
        } else {
            printf("Incorrect PIN.\n");
            printf("Enter your PIN (attempt 2/3): ");
            scanf("%d", &pin);
            if (pin == pins[accountIndex]) {
                loggedIn = 1;
            } else {
                printf("Incorrect PIN.\n");
                printf("Enter your PIN (attempt 3/3): ");
                scanf("%d", &pin);
                if (pin == pins[accountIndex]) {
                    loggedIn = 1;
                } else {
                    printf("Incorrect PIN.\n");
                    blocked[accountIndex] = 1;
                    printf("Account blocked due to too many incorrect PIN attempts.\n");
                    return 1;
                }
            }
        }

        // If logged in, show menu in a loop until exit
        if (loggedIn) {
            int exitFlag = 0; // 0 = continue, 1 = exit
            while (exitFlag == 0) {
                int choice;
                printf("\nATM Menu:\n");
                printf("1. Check Balance\n");
                printf("2. Deposit\n");
                printf("3. Withdraw\n");
                printf("4. Exit\n");
                printf("Enter your choice: ");
                scanf("%d", &choice);

                switch (choice) {
                    case 1:
                        // Check Balance
                        printf("Your current balance is: ₱%.2f\n", balances[accountIndex]);
                        break;
                    case 2:
                        // Deposit: use simple if to check amount > 0
                        double amount;
                        printf("Enter deposit amount: ");
                        scanf("%lf", &amount);
                        if (amount > 0) {
                            balances[accountIndex] += amount;
                            printf("Deposit successful. Your new balance is: ₱%.2f\n", balances[accountIndex]);
                        } else {
                            printf("Invalid deposit amount. Amount must be greater than zero.\n");
                        }
                        break;
                    case 3:
                        // Withdraw: use nested if-else to check amount > 0 and amount <= balance
                        printf("Enter withdrawal amount: ");
                        scanf("%lf", &amount);
                        if (amount > 0) {
                            if (amount <= balances[accountIndex]) {
                                balances[accountIndex] -= amount;
                                printf("Withdrawal successful. Your new balance is: ₱%.2f\n", balances[accountIndex]);
                            } else {
                                printf("Insufficient funds. Your balance is: ₱%.2f\n", balances[accountIndex]);
                            }
                        } else {
                            printf("Invalid withdrawal amount. Amount must be greater than zero.\n");
                        }
                        break;
                    case 4:
                        // Exit
                        printf("Thank you for using the ATM. Goodbye!\n");
                        exitFlag = 1;
                        break;
                    default:
                        // Handle invalid choice using else (in switch default)
                        printf("Invalid choice. Please select a valid option.\n");
                        break;
                }
            }
        }
    }

    return 0;
}