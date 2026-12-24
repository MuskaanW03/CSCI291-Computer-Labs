#include <stdio.h>

// ==== DEFINING WASH PACKAGE DETAILS ===

// Basic Eco Wash
#define BASIC_ECO_WASH_WATER 20
#define BASIC_ECO_WASH_SOAP 100
#define BASIC_ECO_WASH_WAX 0
#define BASIC_ECO_WASH_DEFAULT_PRICE 15

// Deluxe Foam Wash 
#define DELUXE_FOAM_WASH_WATER 35
#define DELUXE_FOAM_WASH_SOAP 250
#define DELUXE_FOAM_WASH_WAX 50
#define DELUXE_FOAM_WASH_DEFAULT_PRICE 25

// Premium Shine and Wax
#define PREMIUM_SHINE_WAX_WATER 50
#define PREMIUM_SHINE_WAX_SOAP 300
#define PREMIUM_SHINE_WAX_WAX 150
#define PREMIUM_SHINE_WAX_DEFAULT_PRICE 40


// === DEFINING RESOURCE NAME AND DETAILS ===

// Water supply
#define WATER_SUPPLY_INITIAL_INVENTORY 150
#define WATER_SUPPLY_LOW_SUPPLY_THRESHOLD 30
#define WATER_SUPPLY_MAX_CAP 300

// Soap concentrate
#define SOAP_CONCENTRATE_INITIAL_INVENTORY 800
#define SOAP_CONCENTRATE_LOW_SUPPLY_THRESHOLD 200
#define SOAP_CONCENTRATE_MAX_CAP 2000

// Liquid Wax
#define LIQUID_WAX_INITIAL_INVENTORY 400
#define LIQUID_WAX_LOW_SUPPLY_THRESHOLD 50
#define LIQUID_WAX_MAX_CAP 1000

// Admin passcode (NEW)
#define ADMIN_PASSCODE 1357


// Global Inventory Variables 
float water_level = WATER_SUPPLY_INITIAL_INVENTORY;
float soap_level = SOAP_CONCENTRATE_INITIAL_INVENTORY;
float wax_level = LIQUID_WAX_INITIAL_INVENTORY;

float total_sales_revenue = 0.00;

float basic_eco_price = BASIC_ECO_WASH_DEFAULT_PRICE;
float deluxe_foam_price = DELUXE_FOAM_WASH_DEFAULT_PRICE;
float premium_shine_price = PREMIUM_SHINE_WAX_DEFAULT_PRICE;


// Function prototypes
void displayMainMenu(void);
void customerMode(void);
int isPackageAvailable(int pkg);  
void processPayment(float price, float reqWater, float reqSoap, float reqWax, int packageType);
void checkLowResourceAlerts(void);

void adminMode(void);
void displayInventoryAndSales(void);
void replenishIngredients(void);
void changePackagePrices(void);
void resetSalesRevenue(void);


// Main Function
int main(void){
    printf("===================================================\n");
    printf("  WELCOME TO AUTOMATED CAR WASH CONTROLLER SYSTEM  \n");
    printf("===================================================\n");

    displayMainMenu();
    return 0;
}

void displayMainMenu(void){
    int user_choice_main_menu;

    while(1){
        printf("---------------------------------------------------\n");
        printf("                 MAIN SYSTEM MENU                  \n");
        printf("---------------------------------------------------\n");

        printf("1. Purchase a Car Wash Package (Customer Mode)\n");
        printf("2. Maintainence & Operations (Admin Mode)\n");
        printf("3. Exit Application\n");
        printf("---------------------------------------------------\n");
        
        printf("Enter your choice: (1-3): ");
        if (scanf("%d", &user_choice_main_menu) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // Clear invalid input
            }
            if (ch == EOF) {
                return;
            }
            printf("\nInvalid input. Please enter a number.\n");
            continue;
        }
        printf("\n");

        if (user_choice_main_menu==1){
            customerMode();
        }

        else if (user_choice_main_menu==2){
            adminMode();
        }

        else if (user_choice_main_menu==3){
            printf("Thank you for using our system!");
            return;
        }

        else{
            printf("Invalid option. Please choose service 1,2 or 3. \n");
        }
    }
}


int isPackageAvailable(int pkg) {
    if (pkg == 1) {
        return (water_level >= BASIC_ECO_WASH_WATER && soap_level >= BASIC_ECO_WASH_SOAP && wax_level >= BASIC_ECO_WASH_WAX);
    }
    else if (pkg == 2) {
        return (water_level >= DELUXE_FOAM_WASH_WATER && soap_level >= DELUXE_FOAM_WASH_SOAP && wax_level >= DELUXE_FOAM_WASH_WAX);
    }
    else if (pkg == 3) {
        return (water_level >= PREMIUM_SHINE_WAX_WATER && soap_level >= PREMIUM_SHINE_WAX_SOAP && wax_level >= PREMIUM_SHINE_WAX_WAX);
    }
    else {
        return 0;
    }
}

void customerMode(void) {
    int pkg;
    int confirmation;

    while (1) {
        printf("---------------------------------------------------\n");
        printf("            AVAILABLE CAR WASH PACKAGES            \n");
        printf("---------------------------------------------------\n");

        printf("1. Basic Eco Wash       : AED %.2f", basic_eco_price);
        if (!isPackageAvailable(1)) {
            printf(" [UNAVAILABLE - Low Supplies]");
        }
        printf("\n");

        printf("2. Deluxe Foam Wash     : AED %.2f", deluxe_foam_price);    
        if (!isPackageAvailable(2)) {
            printf(" [UNAVAILABLE - Low Supplies]");
        }
        printf("\n");

        printf("3. Premium Shine & Wax  : AED %.2f", premium_shine_price);
        if (!isPackageAvailable(3)) {
            printf(" [UNAVAILABLE - Low Supplies]");
        }
        printf("\n");

        printf("0. Cancel & Return to Main Menu\n");
        printf("---------------------------------------------------\n");

        printf("Select a wash package (0-3): ");

        if (scanf("%d", &pkg) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            while (getchar() != '\n');
            continue;
        }
        printf("\n");

        // Handle cancellation
        if (pkg == 0) {
            return;
        }

        // Validate the package number
        if (pkg < 1 || pkg > 3) {
            printf("Invalid selection. Please choose 0, 1, 2, or 3.\n");
            continue;
        }

        // Check resource availability
        if (!isPackageAvailable(pkg)) {
            printf("This package is unavailable due to low supplies.\n");
            continue;
        }

        // Ask for confirmation
        printf("You selected option %d. Confirm order? (1 = Yes, 0 = No/Re-select): ", pkg);
        scanf("%d", &confirmation);

        if (confirmation != 1) {
            printf("Order cancelled. Returning to package selection.\n\n");
            continue;
        }

        // Process the selected package
        if (pkg == 1) {
            processPayment(basic_eco_price, BASIC_ECO_WASH_WATER, BASIC_ECO_WASH_SOAP, BASIC_ECO_WASH_WAX, 1);
        }
        else if (pkg == 2) {
            processPayment(deluxe_foam_price, DELUXE_FOAM_WASH_WATER, DELUXE_FOAM_WASH_SOAP, DELUXE_FOAM_WASH_WAX, 2);
        }
        else if (pkg == 3) {
            processPayment(premium_shine_price, PREMIUM_SHINE_WAX_WATER, PREMIUM_SHINE_WAX_SOAP, PREMIUM_SHINE_WAX_WAX, 3);
        }
        return;
    }
}

void processPayment(float price, float reqWater, float reqSoap, float reqWax, int packageType)
{
    float coin;
    float totalInserted = 0.0;
    float remaining;
    float change;
    int input_status;
    int ch;

    printf("\n=========================================================\n");
    switch (packageType)
    {
        case 1:
            printf(" PAYMENT PROCESS: Basic Eco Wash\n");
            break;

        case 2:
            printf(" PAYMENT PROCESS: Deluxe Foam Wash\n");
            break;

        case 3:
            printf(" PAYMENT PROCESS: Premium Shine & Wax\n");
            break;

        default:
            printf(" PAYMENT PROCESS: Unknown\n");
            break;
    }

    printf(" TOTAL AMOUNT DUE: AED %.2f\n", price);
    printf(" Accepted Coins  : 1.00 AED, 0.50 AED, 0.25 AED\n");
    printf("=========================================================\n");

    while (totalInserted < price)
    {
        remaining = price - totalInserted;

        printf("\n Outstanding Balance : AED %.2f\n", remaining);
        printf(" Insert Coin (1.0, 0.50, 0.25): ");

        input_status = scanf("%f", &coin);

        if (input_status != 1)
        {
            printf(" [REJECTED] Invalid input. Please collect your coin.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                // Clear invalid input
            }
            continue;
        }

        if (coin != 1.00f && coin != 0.50f && coin != 0.25f)
        {
            printf(" [REJECTED] Invalid coin (AED %.2f). Please collect your coin.\n", coin);

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                // Clear invalid input
            }
            continue;
        }
        totalInserted += coin;

        printf(" [ACCEPTED] Coin AED %.2f added. Total Paid: AED %.2f\n", coin, totalInserted);
    }

    // Calculate change in AED
    change = totalInserted - price;

    // Deduct ingredients after successful payment
    water_level -= reqWater;
    soap_level -= reqSoap;
    wax_level -= reqWax;

    // Update cumulative sales revenue
    total_sales_revenue += price;

    printf("\n\n=========================================================\n");

    switch (packageType)
    {
        case 1:
            printf(" SUCCESS! DISPENSING WASH SERVICE: Basic Eco Wash\n");
            break;

        case 2:
            printf(" SUCCESS! DISPENSING WASH SERVICE: Deluxe Foam Wash\n");
            break;

        case 3:
            printf(" SUCCESS! DISPENSING WASH SERVICE: Premium Shine & Wax\n");
            break;

        default:
            printf(" SUCCESS! DISPENSING WASH SERVICE: Unknown\n");
            break;
    }

    printf("---------------------------------------------------------\n");
    printf(" Package Price : AED %.2f\n", price);
    printf(" Total Paid    : AED %.2f\n", totalInserted);
    printf(" Change Due    : AED %.2f\n", change);
    printf("=========================================================\n");
    printf(" Please drive your vehicle into the bay. Thank you!\n");

    // Check for low-resource warnings
    checkLowResourceAlerts();
}

void checkLowResourceAlerts(void) {
    if (water_level <= WATER_SUPPLY_LOW_SUPPLY_THRESHOLD) {
        printf("WARNING: Water supply is low (%.1f L remaining).\n", water_level);
    }

    if (soap_level <= SOAP_CONCENTRATE_LOW_SUPPLY_THRESHOLD) {
        printf("WARNING: Soap concentrate is low (%.1f mL remaining).\n", soap_level);
    }

    if (wax_level <= LIQUID_WAX_LOW_SUPPLY_THRESHOLD) {
        printf("WARNING: Liquid wax is low (%.1f mL remaining).\n", wax_level);
    }
}

void adminMode(void) {
    int admin_choice;
    int passcode;

    printf("---------------------------------------------------\n");
    printf("            ADMIN MAINTAINENCE MODE ACCESS         \n");
    printf("---------------------------------------------------\n");
    printf("Enter Admin Passcode: ");

    if (scanf("%d", &passcode) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
            // Clear invalid input
        }
        passcode = 0;
    }

    if (passcode != ADMIN_PASSCODE) {
        printf("\n[ACCESS DENIED] Incorrect passcode entered!\n\n");
        return;
    }

    printf("\n[ACCESS GRANTED] Welcome, System Operator.\n");

    while (1) {
        printf("\n===================================================\n");
        printf("             ADMIN MODE - OPERATIONS               \n");
        printf("===================================================\n");
        printf("1. Display Inventory and Sales\n");
        printf("2. Replenish Ingredients\n");
        printf("3. Change Package Prices\n");
        printf("4. Reset Sales Revenue\n");
        printf("0. Return to Main Menu\n");
        printf("===================================================\n");
        printf("Select an admin operation (0-4): ");

        if (scanf("%d", &admin_choice) != 1) {
            printf("Invalid input. Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                // Clear invalid input
            }

            continue;
        }

        if (admin_choice == 1) {
            displayInventoryAndSales();
        }
        else if (admin_choice == 2) {
            replenishIngredients();
        }
        else if (admin_choice == 3) {
            changePackagePrices();
        }
        else if (admin_choice == 4) {
            resetSalesRevenue();
        }
        else if (admin_choice == 0) {
            return;
        }
        else {
            printf("Invalid option. Please choose 0-4.\n");
        }
    }
}

void displayInventoryAndSales(void) {
    printf("\n---------------------------------------------------\n");
    printf("          CURRENT INVENTORY AND SALES              \n");
    printf("---------------------------------------------------\n");
    printf("Water Level   : %.1f L\n", water_level);
    printf("Soap Level    : %.1f mL\n", soap_level);
    printf("Wax Level     : %.1f mL\n", wax_level);
    printf("Total Revenue : AED %.2f\n", total_sales_revenue);
    printf("---------------------------------------------------\n");
}

void replenishIngredients(void) {
    float add_water;
    float add_soap;
    float add_wax;
    int ch;

    printf("\n---------------------------------------------------\n");
    printf("            REPLENISH INGREDIENT INVENTORY         \n");
    printf("---------------------------------------------------\n");

    printf("Current Water: %.1f L (Max: %.1f L)\n", water_level, (float)WATER_SUPPLY_MAX_CAP);
    printf("Enter Water to add (Liters): ");
    if (scanf("%f", &add_water) != 1 || add_water < 0) {
        printf("Invalid amount. Replenishment cancelled.\n");
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Clear invalid input
        }
        return;
    }

    printf("Current Soap: %.1f mL (Max: %.1f mL)\n", soap_level, (float)SOAP_CONCENTRATE_MAX_CAP);
    printf("Enter Soap to add (mL): ");
    if (scanf("%f", &add_soap) != 1 || add_soap < 0) {
        printf("Invalid amount. Replenishment cancelled.\n");
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Clear invalid input
        }
        return;
    }

    printf("Current Wax: %.1f mL (Max: %.1f mL)\n", wax_level, (float)LIQUID_WAX_MAX_CAP);
    printf("Enter Wax to add (mL): ");
    if (scanf("%f", &add_wax) != 1 || add_wax < 0) {
        printf("Invalid amount. Replenishment cancelled.\n");
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Clear invalid input
        }
        return;
    }

    // Add quantities and cap at maximum tank capacity
    water_level += add_water;
    if (water_level > WATER_SUPPLY_MAX_CAP) {
        water_level = WATER_SUPPLY_MAX_CAP;
    }

    soap_level += add_soap;
    if (soap_level > SOAP_CONCENTRATE_MAX_CAP) {
        soap_level = SOAP_CONCENTRATE_MAX_CAP;
    }

    wax_level += add_wax;
    if (wax_level > LIQUID_WAX_MAX_CAP) {
        wax_level = LIQUID_WAX_MAX_CAP;
    }

    printf("\n===================================================\n");
    printf(" [SUCCESS] INVENTORY REPLENISHED SUCCESSFULLY!\n");
    printf("---------------------------------------------------\n");
    printf("  Updated Water Level : %.1f L\n", water_level);
    printf("  Updated Soap Level  : %.1f mL\n", soap_level);
    printf("  Updated Wax Level   : %.1f mL\n", wax_level);
    printf("===================================================\n");
}

void changePackagePrices(void) {
    int pkg;
    float new_price;
    int ch;

    printf("\n---------------------------------------------------\n");
    printf("              CHANGE WASH PACKAGE PRICES           \n");
    printf("---------------------------------------------------\n");
    printf("1. Basic Eco Wash       : AED %.2f\n", basic_eco_price);
    printf("2. Deluxe Foam Wash     : AED %.2f\n", deluxe_foam_price);
    printf("3. Premium Shine & Wax  : AED %.2f\n", premium_shine_price);
    printf("0. Cancel\n");
    printf("---------------------------------------------------\n");
    printf("Select a package to update (0-3): ");

    if (scanf("%d", &pkg) != 1) {
        printf("Invalid input. Price change cancelled.\n");
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Clear invalid input
        }
        return;
    }

    if (pkg == 0) {
        return;
    }

    if (pkg < 1 || pkg > 3) {
        printf("Invalid selection. Price change cancelled.\n");
        return;
    }

    printf("Enter new price (AED): ");
    if (scanf("%f", &new_price) != 1 || new_price <= 0) {
        printf("Invalid price. Price change cancelled.\n");
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Clear invalid input
        }
        return;
    }

    if (pkg == 1) {
        basic_eco_price = new_price;
    }
    else if (pkg == 2) {
        deluxe_foam_price = new_price;
    }
    else {
        premium_shine_price = new_price;
    }

    printf("[SUCCESS] Price updated to AED %.2f.\n", new_price);
}


void resetSalesRevenue(void) {
    int confirmation;
    int ch;

    printf("\n---------------------------------------------------\n");
    printf("              RESET TOTAL SALES REVENUE            \n");
    printf("---------------------------------------------------\n");
    printf("Current Total Revenue: AED %.2f\n", total_sales_revenue);
    printf("REMINDER: Please collect the cash box earnings first.\n");
    printf("Confirm reset? (1 = Yes, 0 = No): ");

    if (scanf("%d", &confirmation) != 1) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Clear invalid input
        }
        confirmation = 0;
    }

    if (confirmation == 1) {
        total_sales_revenue = 0.00;
        printf("[SUCCESS] Total sales revenue reset to AED 0.00.\n");
    }
    else {
        printf("Reset cancelled.\n");
    }
}