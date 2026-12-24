// file_validator.c  -  Corrupted Student Record File Processor

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define LINE_SIZE 128
#define NAME_SIZE 64

// 1 if every char is printable and none is a digit; 0 otherwise. 
static int valid_name(const char *name) {
    size_t i, len = strlen(name);
    if (len == 0)
        return 0;
        for (i = 0; i < len; i++) {
            unsigned char c = (unsigned char)name[i];
        if (!isprint(c) || isdigit(c))
            return 0;
    }
    return 1;
}

// 1 if s is an integer string such as "85", "-3", "+70"; 0 otherwise. 
static int valid_integer(const char *s) {
    size_t i = 0, len = strlen(s);
    if (len == 0)
        return 0;
    if (s[0] == '-' || s[0] == '+')
        i = 1;
    if (i == len)                    
        return 0;
    for (; i < len; i++)
        if (!isdigit((unsigned char)s[i]))
            return 0;
    return 1;
}

int main(void) {
    FILE *fp = fopen("students.txt", "r");
    char  line[LINE_SIZE];
    char  name[NAME_SIZE], markStr[NAME_SIZE], extra[NAME_SIZE];
    int   lineNo = 0, validCount = 0, corruptCount = 0;
    long  totalMarks = 0;

    if (fp == NULL) {
        perror("Error opening students.txt");
        return 1;
    }

    printf("===== PROCESSING students.txt =====\n");
    printf("%-20s %s\n", "Name", "Mark");
    printf("--------------------------\n");

    while (fgets(line, sizeof(line), fp) != NULL) {
        int fields;
        lineNo++;

        // strip trailing newline / carriage return 
        line[strcspn(line, "\r\n")] = '\0';

        // Skip blank lines silently (not counted as records). 
        if (line[0] == '\0')
            continue;

        // Expect exactly two tokens: name and mark. 
        fields = sscanf(line, "%63s %63s %63s", name, markStr, extra);

        if (fields != 2 || !valid_name(name) || !valid_integer(markStr)){
            corruptCount++;
            /* log the skipped line so it shows up in the output */
            printf("[SKIPPED] line %d: \"%s\"\n", lineNo, line);
            continue;
        }

        printf("%-20s %d\n", name, atoi(markStr));
        totalMarks += atoi(markStr);
        validCount++;
    }

    fclose(fp);

    printf("\n===== SUMMARY =====\n");
    printf("Valid records     : %d\n", validCount);
    printf("Corrupted records : %d\n", corruptCount);
    
    if (validCount > 0)
        printf("Average mark      : %.2f\n", (double)totalMarks / validCount);

    else
        printf("Average mark      : N/A (no valid records)\n");

    return 0;
}