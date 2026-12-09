#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_DESCRIPTION 100
#define FILE_NAME "budget_data.txt"

const char *categories[] = {
    "Food",
    "Transportation",
    "School",
    "Housing",
    "Personal"
};
// Function prototypes
void displayMenu(void);
void setBudget(double *budget);
void addExpense(double amounts[], int categoryNumbers[],
                char descriptions[][MAX_DESCRIPTION],
                int *count);
void viewExpenses(double amounts[], int categoryNumbers[],
                 char descriptions[][MAX_DESCRIPTION],
                 int count);
double calculateTotal(double amounts[], int count);
void checkBudget(double budget, double amounts[], int count);
void viewByCategory(double amounts[], int categoryNumbers[],
                    int count);
void saveExpenses(double budget, double amounts[],
                 int categoryNumbers[],
                 char descriptions[][MAX_DESCRIPTION],
                 int count);
void loadExpenses(double *budget, double amounts[],
                 int categoryNumbers[],
                 char descriptions[][MAX_DESCRIPTION],
                 int *count);
void readLine(char input[], int size);
double readDouble(void);
int readInteger(void);

// Main function
int main(void)
{
    double budget = 0.0;
    double amounts[MAX_EXPENSES];
    int categoryNumbers[MAX_EXPENSES];
    char descriptions[MAX_EXPENSES][MAX_DESCRIPTION];
    int count = 0;
    int choice;
    // Load saved information
    loadExpenses(&budget, amounts, categoryNumbers,
                 descriptions, &count);
    printf("\n====================================\n");
    printf(" STUDENT BUDGET AND EXPENSE MANAGER\n");
    printf("====================================\n");
    do
    {
        displayMenu();
        printf("Enter your choice: ");
        choice = readInteger();
        switch (choice)
        {
            case 1:
                setBudget(&budget);
                saveExpenses(budget, amounts, categoryNumbers,
                             descriptions, count);
                break;
            case 2:
                addExpense(amounts, categoryNumbers,
                           descriptions, &count);
                saveExpenses(budget, amounts, categoryNumbers,
                             descriptions, count);
                break;
            case 3:
                viewExpenses(amounts, categoryNumbers,
                            descriptions, count);
                break;
            case 4:
                viewByCategory(amounts, categoryNumbers, count);
                break;
            case 5:
                checkBudget(budget, amounts, count);
                break;
            case 6:
                saveExpenses(budget, amounts, categoryNumbers,
                             descriptions, count);
                printf("\nYour information has been saved.\n");
                printf("Thank you for using the program!\n");
                break;
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 6);
    return 0;
}

// Display the main menu
void displayMenu(void)
{
    printf("\n------------- MAIN MENU -------------\n");
    printf("1. Set Monthly Budget\n");
    printf("2. Add an Expense\n");
    printf("3. View All Expenses\n");
    printf("4. View Spending by Category\n");
    printf("5. Check Remaining Budget\n");
    printf("6. Exit Program\n");
    printf("------------------------------------\n");
}

// Set the monthly budget
void setBudget(double *budget)
{
    printf("\nEnter your monthly budget: $");
    *budget = readDouble();

    if (*budget < 0)
    {
        printf("Budget cannot be negative.\n");
        *budget = 0.0;
    }
    else
    {
        printf("Monthly budget set to $%.2f\n", *budget);
    }
}

// Add a new expense
void addExpense(double amounts[], int categoryNumbers[],
                char descriptions[][MAX_DESCRIPTION],
                int *count)
{
    int category;
    double amount;
    if (*count >= MAX_EXPENSES)
    {
        printf("\nExpense list is full.\n");
        return;
    }
    printf("\nEnter expense description: ");
    readLine(descriptions[*count], MAX_DESCRIPTION);
    // Prevent the file separator from appearing in descriptions
    for (int i = 0; descriptions[*count][i] != '\0'; i++)
    {
        if (descriptions[*count][i] == '|')
        {
            descriptions[*count][i] = '-';
        }
    }
    printf("\nExpense Categories:\n");
    for (int i = 0; i < 5; i++)
    {
        printf("%d. %s\n", i + 1, categories[i]);
    }
    printf("Select category: ");
    category = readInteger();
    if (category < 1 || category > 5)
    {
        printf("Invalid category.\n");
        return;
    }
    printf("Enter expense amount: $");
    amount = readDouble();
    if (amount <= 0)
    {
        printf("Expense must be greater than zero.\n");
        return;
    }
    amounts[*count] = amount;
    categoryNumbers[*count] = category;
    (*count)++;
    printf("\nExpense added successfully!\n");
}

// Display all expenses
void viewExpenses(double amounts[], int categoryNumbers[],
                  char descriptions[][MAX_DESCRIPTION],
                  int count)
{
    if (count == 0)
    {
        printf("\nNo expenses have been recorded.\n");
        return;
    }
    printf("\n-------------- EXPENSES --------------\n");
    for (int i = 0; i < count; i++)
    {
        printf("\nExpense #%d\n", i + 1);
        printf("Description: %s\n", descriptions[i]);
        printf("Category: %s\n", categories[categoryNumbers[i] - 1]);
        printf("Amount: $%.2f\n", amounts[i]);
    }
    printf("\nTotal Expenses: $%.2f\n",
           calculateTotal(amounts, count));
}
// Calculate total spending
double calculateTotal(double amounts[], int count)
{
    double total = 0.0;
    for (int i = 0; i < count; i++)
    {
        total += amounts[i];
    }
    return total;
}

// Check remaining budget
void checkBudget(double budget, double amounts[], int count)
{
    double total;
    double remaining;
    total = calculateTotal(amounts, count);
    remaining = budget - total;
    printf("\n--------- BUDGET SUMMARY ---------\n");
    printf("Monthly Budget: $%.2f\n", budget);
    printf("Total Expenses: $%.2f\n", total);
    if (budget <= 0)
    {
        printf("Please set your monthly budget first.\n");
        return;
    }
    printf("Remaining Budget: $%.2f\n", remaining);

    if (remaining < 0)
    {
        printf("WARNING: You are over your budget!\n");
    }
    else if (total >= budget * 0.8)
    {
        printf("WARNING: You have spent 80%% or more of your budget.\n");
    }
    else
    {
        printf("You are within your budget.\n");
    }
}

// Display spending by category
void viewByCategory(double amounts[], int categoryNumbers[],
                    int count)
{
    double categoryTotals[5] = {0, 0, 0, 0, 0};
    if (count == 0)
    {
        printf("\nNo expenses have been recorded.\n");
        return;
    }
    // Add expenses to their corresponding categories
    for (int i = 0; i < count; i++)
    {
        categoryTotals[categoryNumbers[i] - 1] += amounts[i];
    }
    printf("\n------ SPENDING BY CATEGORY ------\n");
    for (int i = 0; i < 5; i++)
    {
        printf("%s: $%.2f\n", categories[i], categoryTotals[i]);
    }
}

// Save budget and expenses to a file
void saveExpenses(double budget, double amounts[],
                  int categoryNumbers[],
                  char descriptions[][MAX_DESCRIPTION],
                  int count)
{
    FILE *file = fopen(FILE_NAME, "w");
    if (file == NULL)
    {
        printf("Error saving information to file.\n");
        return;
    }
    // Save the budget on the first line
    fprintf(file, "%.2f\n", budget);
    // Save each expense
    for (int i = 0; i < count; i++)
    {
        fprintf(file, "%.2f|%d|%s\n",
                amounts[i],
                categoryNumbers[i],
                descriptions[i]);
    }
    fclose(file);
}

// Load previously saved information
void loadExpenses(double *budget, double amounts[],
                  int categoryNumbers[],
                  char descriptions[][MAX_DESCRIPTION],
                  int *count)
{
    FILE *file = fopen(FILE_NAME, "r");
    char line[200];
    if (file == NULL)
    {
        // No saved file exists yet
        return;
    }
    // Read the saved budget
    if (fgets(line, sizeof(line), file) != NULL)
    {
        *budget = atof(line);
    }
    // Read saved expenses
    while (fgets(line, sizeof(line), file) != NULL)
    {
        if (*count >= MAX_EXPENSES)
        {
            break;
        }
        if (sscanf(line, "%lf|%d|%99[^\n]",
                    &amounts[*count],
                    &categoryNumbers[*count],
                    descriptions[*count]) == 3)
        {
            if (amounts[*count] > 0 &&
                categoryNumbers[*count] >= 1 &&
                categoryNumbers[*count] <= 5)
            {
                (*count)++;
            }
        }
    }
    fclose(file);
}

// Read a line of text from the user
void readLine(char input[], int size)
{
    if (fgets(input, size, stdin) != NULL)
    {
        input[strcspn(input, "\n")] = '\0';
    }
}

// Read a number from the user
double readDouble(void)
{
    char input[100];
    char *end;
    double value;

    while (1)
    {
        readLine(input, sizeof(input));
        value = strtod(input, &end);
        while (*end == ' ' || *end == '\t')
        {
            end++;
        }
        if (end != input && *end == '\0')
        {
            return value;
        }
        printf("Invalid number. Please enter a number: ");
    }
}

// Read an integer from the user
int readInteger(void)
{
    char input[100];
    char *end;
    long value;

    while (1)
    {
        readLine(input, sizeof(input));

        value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t')
        {
            end++;
        }

        if (end != input && *end == '\0')
        {
            return (int)value;
        }

        printf("Invalid choice. Please enter a whole number: ");
    }
}