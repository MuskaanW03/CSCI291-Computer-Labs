#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define EXC_RATE 3.67f
#define AM_MAX   300.00f
#define BUF_SIZE 64

void curr_change(float amCur1, float amMax, float excRate, float *amCur2, float *leftOver) {
    if (amCur1 > amMax) {
        *amCur2   = amMax * excRate;   // convert only up to the cap 
        *leftOver = amCur1 - amMax;    // remainder is returned      
    }
    else {
        *amCur2   = amCur1 * excRate;  
        *leftOver = 0.0f;
    }
}

static int parse_amount(const char *s, float *out) {
    int digits = 0, dots = 0;
    size_t i, len = strlen(s);

    while (len > 0 && isspace((unsigned char)s[len - 1]))
        len--;
        if (len == 0)
            return 0;

    for (i = 0; i < len; i++) {
        if (isdigit((unsigned char)s[i])) {
            digits++; }

        else if (s[i] == '.' && dots == 0) {
            dots++; }

        else {
            return 0; }            
    }
    
    if (digits == 0)
        return 0;

    *out = (float)atof(s);
    return *out > 0.0f;                /* must be strictly positive */
}

int main(void) {
    char  input[BUF_SIZE];
    float usd, convertedAmount, leftoverAmount;

    printf("=== Bank Currency Exchange (USD -> AED) ===\n");
    printf("Rate: 1 USD = %.2f AED | Transaction cap: $%.2f\n\n", EXC_RATE, AM_MAX);

    // Input validation loop
    for (;;)  // creating infinite loop which is broken only once an external statement is placed
    {
        printf("Enter USD amount to exchange: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nNo input received. Exiting.\n");
            return 1;
        }
        
        if (parse_amount(input, &usd))
            break;
        printf("Invalid amount. Enter a positive number (e.g. 250 or 99.50).\n");
    }

    curr_change(usd, AM_MAX, EXC_RATE, &convertedAmount, &leftoverAmount);

    printf("\n--- Transaction Receipt ---\n");
    printf("Amount provided   : $%.2f USD\n", usd);
    printf("Amount converted  : %.2f AED\n", convertedAmount);
    printf("Leftover returned : $%.2f USD\n", leftoverAmount);

    if (leftoverAmount > 0.0f)
        printf("Note: transaction limit of $%.2f exceeded.\n", AM_MAX);

    return 0;
}