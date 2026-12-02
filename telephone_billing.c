/*
 * Telephone Billing System
 * Student : GORIPARTHI BHARADWAJ
 * Roll No : 26AG1A66E8
 * Rate    : Rs. 2 per minute
 *
 * Build : gcc -std=c11 -Wall -Wextra -pedantic telephone_billing.c -o telephone_billing
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define CUSTOMER_FILE "customers.csv"
#define CALL_FILE "call_records.csv"
#define RATE_PER_MINUTE 2.0
#define MAX_TEXT 100
#define MAX_PHONE 20
#define MAX_DATE 30

typedef struct {
    int customerId;
    char name[MAX_TEXT];
    char phone[MAX_PHONE];
    char address[MAX_TEXT];
} Customer;

typedef struct {
    int callId;
    int customerId;
    char receiver[MAX_PHONE];
    int durationMinutes;
    char callDate[MAX_DATE];
} CallRecord;


static void trimNewline(char *s) {
    s[strcspn(s, "\n")] = '\0';
}


static void readLine(const char *prompt, char *buffer, size_t size) {
    for (;;) {
        printf("%s", prompt);
        if (!fgets(buffer, (int)size, stdin)) {
            buffer[0] = '\0';
            return;
        }
        trimNewline(buffer);
        if (buffer[0] != '\0') return;
        puts("Input cannot be empty. Please try again.");
    }
}


static int readInt(const char *prompt, int minValue, int maxValue) {
    char buffer[80], *end;
    long value;
    for (;;) {
        readLine(prompt, buffer, sizeof buffer);
        value = strtol(buffer, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (end != buffer && *end == '\0' && value >= minValue && value <= maxValue)
            return (int)value;
        printf("Please enter a number between %d and %d.\n", minValue, maxValue);
    }
}


static int customerExists(int id) {
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    Customer c;
    if (!fp) return 0;
    while (fscanf(fp, "%d,%99[^,],%19[^,],%99[^\n]\n", &c.customerId,
                  c.name, c.phone, c.address) == 4) {
        if (c.customerId == id) { fclose(fp); return 1; }
    }
    fclose(fp);
    return 0;
}


static int getNextCallId(void) {
    FILE *fp = fopen(CALL_FILE, "r");
    CallRecord r;
    int maxId = 0;
    if (!fp) return 1;
    while (fscanf(fp, "%d,%d,%19[^,],%d,%29[^\n]\n", &r.callId,
                  &r.customerId, r.receiver, &r.durationMinutes, r.callDate) == 5) {
        if (r.callId > maxId) maxId = r.callId;
    }
    fclose(fp);
    return maxId + 1;
}


static void addCustomer(void) {
    Customer c;
    FILE *fp;
    puts("\n========== ADD CUSTOMER ==========");
    c.customerId = readInt("Enter customer ID: ", 1, 999999999);
    if (customerExists(c.customerId)) {
        puts("Customer ID already exists. Customer was not added.");
        return;
    }
    readLine("Enter customer name: ", c.name, sizeof c.name);
    readLine("Enter phone number: ", c.phone, sizeof c.phone);
    readLine("Enter address: ", c.address, sizeof c.address);
    if (strchr(c.name, ',') || strchr(c.phone, ',') || strchr(c.address, ',')) {
        puts("Commas are not allowed in fields because records are stored as CSV.");
        puts("Customer was not added. Please enter the details again without commas.");
        return;
    }
    fp = fopen(CUSTOMER_FILE, "a");
    if (!fp) { perror("Unable to open customer file"); return; }
    fprintf(fp, "%d,%s,%s,%s\n", c.customerId, c.name, c.phone, c.address);
    fclose(fp);
    puts("Customer added and saved successfully.");
}


static void recordCall(void) {
    CallRecord r;
    FILE *fp;
    puts("\n========== RECORD CALL ==========");
    r.customerId = readInt("Enter customer ID (caller): ", 1, 999999999);
    if (!customerExists(r.customerId)) {
        puts("Customer ID not found. Add the customer first.");
        return;
    }
    readLine("Enter receiver phone number: ", r.receiver, sizeof r.receiver);
    r.durationMinutes = readInt("Enter call duration in minutes: ", 1, 1000000);
    readLine("Enter call date (e.g., 01-12-2026): ", r.callDate, sizeof r.callDate);
    if (strchr(r.receiver, ',') || strchr(r.callDate, ',')) {
        puts("Commas are not allowed in these fields. Call record not saved.");
        return;
    }
    r.callId = getNextCallId();
    fp = fopen(CALL_FILE, "a");
    if (!fp) { perror("Unable to open call records file"); return; }
    fprintf(fp, "%d,%d,%s,%d,%s\n", r.callId, r.customerId,
            r.receiver, r.durationMinutes, r.callDate);
    fclose(fp);
    printf("Call recorded successfully. Call reference: %d\n", r.callId);
    printf("Call charge: Rs. %.2f\n", r.durationMinutes * RATE_PER_MINUTE);
}


static void listCustomers(void) {
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    Customer c;
    int found = 0;
    puts("\n============================== CUSTOMER DIRECTORY ==============================");
    printf("%-10s %-25s %-18s %s\n", "ID", "NAME", "PHONE", "ADDRESS");
    puts("----------------------------------------------------------------------------");
    if (!fp) { puts("No customers saved yet."); return; }
    while (fscanf(fp, "%d,%99[^,],%19[^,],%99[^\n]\n", &c.customerId,
                  c.name, c.phone, c.address) == 4) {
        printf("%-10d %-25s %-18s %s\n", c.customerId, c.name, c.phone, c.address);
        found = 1;
    }
    if (!found) puts("No customer records found.");
    fclose(fp);
}


static void listCalls(void) {
    FILE *fp = fopen(CALL_FILE, "r");
    CallRecord r;
    int found = 0;
    puts("\n=============================== CALL HISTORY ================================");
    printf("%-8s %-12s %-18s %-12s %-15s\n", "CALL ID", "CUSTOMER ID", "RECEIVER", "MINUTES", "DATE");
    puts("------------------------------------------------------------------------");
    if (!fp) { puts("No call records saved yet."); return; }
    while (fscanf(fp, "%d,%d,%19[^,],%d,%29[^\n]\n", &r.callId,
                  &r.customerId, r.receiver, &r.durationMinutes, r.callDate) == 5) {
        printf("%-8d %-12d %-18s %-12d %-15s\n", r.callId, r.customerId,
               r.receiver, r.durationMinutes, r.callDate);
        found = 1;
    }
    if (!found) puts("No call records found.");
    fclose(fp);
}


static void generateBill(void) {
    int id, foundCustomer = 0, callCount = 0, totalMinutes = 0;
    Customer c;
    CallRecord r;
    FILE *fp;
    id = readInt("Enter customer ID to generate bill: ", 1, 999999999);
    fp = fopen(CUSTOMER_FILE, "r");
    if (fp) {
        while (fscanf(fp, "%d,%99[^,],%19[^,],%99[^\n]\n", &c.customerId,
                      c.name, c.phone, c.address) == 4) {
            if (c.customerId == id) { foundCustomer = 1; break; }
        }
        fclose(fp);
    }
    if (!foundCustomer) { puts("Customer not found."); return; }
    puts("\n============================= TELEPHONE BILL =============================");
    printf("Customer ID : %d\nCustomer   : %s\nPhone      : %s\nAddress    : %s\n",
           c.customerId, c.name, c.phone, c.address);
    puts("------------------------------------------------------------------------");
    printf("%-8s %-18s %-10s %-12s %-12s\n", "CALL ID", "RECEIVER", "MINUTES", "RATE/MIN", "CHARGE");
    puts("------------------------------------------------------------------------");
    fp = fopen(CALL_FILE, "r");
    if (fp) {
        while (fscanf(fp, "%d,%d,%19[^,],%d,%29[^\n]\n", &r.callId,
                      &r.customerId, r.receiver, &r.durationMinutes, r.callDate) == 5) {
            if (r.customerId == id) {
                printf("%-8d %-18s %-10d Rs.%-9.2f Rs.%-9.2f\n", r.callId,
                       r.receiver, r.durationMinutes, RATE_PER_MINUTE,
                       r.durationMinutes * RATE_PER_MINUTE);
                totalMinutes += r.durationMinutes;
                callCount++;
            }
        }
        fclose(fp);
    }
    puts("------------------------------------------------------------------------");
    printf("Total calls       : %d\nTotal minutes     : %d\nRate per minute   : Rs. %.2f\nTOTAL BILL        : Rs. %.2f\n",
           callCount, totalMinutes, RATE_PER_MINUTE, totalMinutes * RATE_PER_MINUTE);
    puts("========================================================================");
}


static void showMenu(void) {
    puts("\n╔══════════════════════════════════════════════════╗");
    puts("║            TELEPHONE BILLING SYSTEM             ║");
    puts("║                 Rate: Rs. 2/min                ║");
    puts("╠══════════════════════════════════════════════════╣");
    puts("║  1. Add Customer                               ║");
    puts("║  2. Record a Call                              ║");
    puts("║  3. View Customers                             ║");
    puts("║  4. View Call History                         ║");
    puts("║  5. Generate Customer Bill                     ║");
    puts("║  6. Exit                                       ║");
    puts("╚══════════════════════════════════════════════════╝");
}


int main(void) {
    int choice;
    puts("Telephone Billing System started.");
    puts("Customer and call information is stored in local CSV files.");
    do {
        showMenu();
        choice = readInt("Choose an option (1-6): ", 1, 6);
        switch (choice) {
            case 1: addCustomer(); break;
            case 2: recordCall(); break;
            case 3: listCustomers(); break;
            case 4: listCalls(); break;
            case 5: generateBill(); break;
            case 6: puts("Thank you for using Telephone Billing System. Goodbye!"); break;
            default: break;
        }
    } while (choice != 6);
    return 0;
}
