#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INITIAL_CAPACITY 10
#define VEHICLE_NO_LEN 20
#define DATE_LEN 11
#define TIME_LEN 6
#define DATA_FILE "toll_transactions.csv"

typedef struct {
    char vehicleNumber[VEHICLE_NO_LEN];
    char vehicleType[10];
    char date[DATE_LEN];       /* DD-MM-YYYY */
    char entryTime[TIME_LEN];  /* HH:MM, 24-hour format */
    double tollPaid;
} Transaction;

Transaction *transactions = NULL;
int transactionCount = 0;
int capacity = 0;

/* Sample rates in INR. Change these values if your teacher gives other rates. */
double getBaseToll(const char *type) {
    if (strcmp(type, "Car") == 0) return 100.0;
    if (strcmp(type, "Truck") == 0) return 250.0;
    if (strcmp(type, "Bus") == 0) return 200.0;
    if (strcmp(type, "Bike") == 0) return 50.0;
    return 0.0;
}

int isOffPeak(const char *time) {
    int hour, minute;
    if (sscanf(time, "%d:%d", &hour, &minute) != 2) return 0;
    /* Sample off-peak period: 10:00 PM to 6:00 AM. */
    return (hour >= 22 || hour < 6);
}

int validTime(const char *time) {
    int h, m;
    char extra;
    return sscanf(time, "%d:%d%c", &h, &m, &extra) == 2 &&
           h >= 0 && h <= 23 && m >= 0 && m <= 59 &&
           strlen(time) == 5 && time[2] == ':';
}

int equalsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int validDate(const char *date) {
    int d, m, y;
    char extra;
    if (sscanf(date, "%d-%d-%d%c", &d, &m, &y, &extra) != 3) return 0;
    return d >= 1 && d <= 31 && m >= 1 && m <= 12 && y >= 2000 && y <= 2100
           && strlen(date) == 10 && date[2] == '-' && date[5] == '-';
}

void readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
}

int readInt(const char *prompt) {
    char line[50], extra;
    int value;
    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, "%d %c", &value, &extra) == 1) return value;
        printf("Please enter a valid number.\n");
    }
}

int ensureCapacity(void) {
    if (transactionCount < capacity) return 1;
    int newCapacity = (capacity == 0) ? INITIAL_CAPACITY : capacity * 2;
    Transaction *temp = realloc(transactions, newCapacity * sizeof(Transaction));
    if (temp == NULL) {
        printf("Memory allocation failed. Transaction was not added.\n");
        return 0;
    }
    transactions = temp;
    capacity = newCapacity;
    return 1;
}

void saveTransactions(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Warning: Could not save transactions to file.\n");
        return;
    }
    for (int i = 0; i < transactionCount; i++) {
        fprintf(fp, "%s,%s,%s,%s,%.2f\n",
                transactions[i].vehicleNumber,
                transactions[i].vehicleType,
                transactions[i].date,
                transactions[i].entryTime,
                transactions[i].tollPaid);
    }
    fclose(fp);
}

void loadTransactions(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) return; /* First run: file does not exist yet. */

    char line[150];
    while (fgets(line, sizeof(line), fp) != NULL) {
        Transaction t;
        if (sscanf(line, "%19[^,],%9[^,],%10[^,],%5[^,],%lf",
                   t.vehicleNumber, t.vehicleType, t.date,
                   t.entryTime, &t.tollPaid) == 5) {
            if (!ensureCapacity()) break;
            transactions[transactionCount++] = t;
        }
    }
    fclose(fp);
}

void addTransaction(void) {
    Transaction t;
    readLine("Enter vehicle number (no commas): ", t.vehicleNumber, sizeof(t.vehicleNumber));
    if (strlen(t.vehicleNumber) == 0 || strchr(t.vehicleNumber, ',')) {
        printf("Invalid vehicle number.\n");
        return;
    }

    printf("\nVehicle types:\n1. Car\n2. Truck\n3. Bus\n4. Bike\n");
    int choice = readInt("Select vehicle type: ");
    switch (choice) {
        case 1: strcpy(t.vehicleType, "Car"); break;
        case 2: strcpy(t.vehicleType, "Truck"); break;
        case 3: strcpy(t.vehicleType, "Bus"); break;
        case 4: strcpy(t.vehicleType, "Bike"); break;
        default: printf("Invalid vehicle type.\n"); return;
    }

    readLine("Enter date (DD-MM-YYYY): ", t.date, sizeof(t.date));
    if (!validDate(t.date)) {
        printf("Invalid date format. Please use DD-MM-YYYY.\n");
        return;
    }

    readLine("Enter entry time (HH:MM, 24-hour): ", t.entryTime, sizeof(t.entryTime));
    if (!validTime(t.entryTime)) {
        printf("Invalid time. Please use HH:MM (00:00 to 23:59).\n");
        return;
    }

    double base = getBaseToll(t.vehicleType);
    double discount = isOffPeak(t.entryTime) ? 0.20 : 0.0;
    t.tollPaid = base - (base * discount);

    if (!ensureCapacity()) return;
    transactions[transactionCount++] = t;
    saveTransactions();

    printf("\nTransaction recorded successfully!\n");
    printf("Vehicle type : %s\n", t.vehicleType);
    printf("Base toll    : Rs. %.2f\n", base);
    printf("Discount     : %.0f%%\n", discount * 100);
    printf("Final toll   : Rs. %.2f\n", t.tollPaid);
}

void displayTransactions(void) {
    if (transactionCount == 0) {
        printf("\nNo transactions available.\n");
        return;
    }
    printf("\n%-5s %-18s %-10s %-12s %-8s %-12s\n",
           "No.", "Vehicle Number", "Type", "Date", "Time", "Toll (Rs.)");
    printf("--------------------------------------------------------------------------\n");
    for (int i = 0; i < transactionCount; i++) {
        printf("%-5d %-18s %-10s %-12s %-8s %-12.2f\n",
               i + 1, transactions[i].vehicleNumber,
               transactions[i].vehicleType, transactions[i].date,
               transactions[i].entryTime, transactions[i].tollPaid);
    }
}

void searchTransactions(void) {
    char key[40];
    int found = 0;
    printf("\n1. Search by vehicle number\n2. Search by date\n");
    int choice = readInt("Choose search option: ");
    if (choice == 1) readLine("Enter vehicle number: ", key, sizeof(key));
    else if (choice == 2) readLine("Enter date (DD-MM-YYYY): ", key, sizeof(key));
    else {
        printf("Invalid option.\n");
        return;
    }

    for (int i = 0; i < transactionCount; i++) {
        int match = (choice == 1)
            ? (equalsIgnoreCase(transactions[i].vehicleNumber, key) == 0)
            : (strcmp(transactions[i].date, key) == 0);
        if (match) {
            if (!found) {
                printf("\n%-18s %-10s %-12s %-8s %-12s\n",
                       "Vehicle Number", "Type", "Date", "Time", "Toll (Rs.)");
            }
            printf("%-18s %-10s %-12s %-8s %-12.2f\n",
                   transactions[i].vehicleNumber, transactions[i].vehicleType,
                   transactions[i].date, transactions[i].entryTime,
                   transactions[i].tollPaid);
            found = 1;
        }
    }
    if (!found) printf("No matching transaction found.\n");
}

void dailyReport(void) {
    char date[DATE_LEN];
    int counts[4] = {0, 0, 0, 0};
    const char *types[] = {"Car", "Truck", "Bus", "Bike"};
    double total = 0.0;
    int totalVehicles = 0;

    readLine("Enter report date (DD-MM-YYYY): ", date, sizeof(date));
    if (!validDate(date)) {
        printf("Invalid date format.\n");
        return;
    }

    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactions[i].date, date) == 0) {
            total += transactions[i].tollPaid;
            totalVehicles++;
            for (int j = 0; j < 4; j++) {
                if (strcmp(transactions[i].vehicleType, types[j]) == 0) {
                    counts[j]++;
                    break;
                }
            }
        }
    }

    printf("\n========== DAILY TOLL REPORT ==========\n");
    printf("Date: %s\n", date);
    for (int i = 0; i < 4; i++)
        printf("%-8s : %d\n", types[i], counts[i]);
    printf("---------------------------------------\n");
    printf("Total vehicles : %d\n", totalVehicles);
    printf("Total collection: Rs. %.2f\n", total);
    printf("=======================================\n");
}

void showMenu(void) {
    printf("\n========== VEHICLE TOLL MANAGEMENT ==========\n");
    printf("1. Register vehicle and collect toll\n");
    printf("2. View all transactions\n");
    printf("3. Search transactions\n");
    printf("4. Generate daily report\n");
    printf("5. Save transactions\n");
    printf("0. Exit\n");
    printf("=============================================\n");
}

int main(void) {
    transactions = NULL;
    loadTransactions();

    printf("Welcome to Automated Vehicle Toll Management System!\n");
    printf("%d previous transaction(s) loaded.\n", transactionCount);

    int choice;
    do {
        showMenu();
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addTransaction(); break;
            case 2: displayTransactions(); break;
            case 3: searchTransactions(); break;
            case 4: dailyReport(); break;
            case 5:
                saveTransactions();
                printf("Transactions saved successfully.\n");
                break;
            case 0:
                saveTransactions();
                printf("Data saved. Exiting program...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    free(transactions);
    transactions = NULL;
    return 0;
}
