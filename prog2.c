/*
 * Author: Aidan Fernandes
 * Clemson Login Name: Aferna6
 * Course Number: ECE 2220
 * Semester: Spring 2025
 * Assignment Number: Programming Porject 2
 *
 * Purpose:
 * This program manages data for a single college football player. It allows the user to input,
 * display, and clear various details about the player through a menu-driven interface.
 *
 * Assumptions:
 * - The program assumes that the user will provide valid input formats as prompted.
 * - All string inputs are expected to be free of spaces; for example, the first name should be
 *   entered as a single word.
 * - The program does not handle input errors beyond basic validation.
 *
 * Known Bugs:
 * Has improper error handling for a name that exceeds 32 charcters or a twitter handle that exceeds 15 charcters. 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>      // For linking with -lm
#include <unistd.h>    // For isatty()
#include <ctype.h>

// Constants for input validation
#define MAX_NAME_LENGTH 32
#define MAX_SCHOOL_LENGTH 64
#define MAX_POSITION_LENGTH 3
#define MAX_TWITTER_HANDLE_LENGTH 15
#define MAX_PHONE_LENGTH 10
#define MAX_CLASS_LENGTH 3
#define MAX_NIL_MONEY 1.0e50

typedef struct {
    char firstName[MAX_NAME_LENGTH + 1];
    char middleInitial;
    char lastName[MAX_NAME_LENGTH + 1];
    char school[MAX_SCHOOL_LENGTH + 1];
    char classYear[MAX_CLASS_LENGTH + 1];
    int age;
    int heightFeet;
    int heightInches;
    int weight;
    char position[MAX_POSITION_LENGTH + 1];
    int starRating;
    double nilMoney;
    char twitterHandle[MAX_TWITTER_HANDLE_LENGTH + 2]; // +2 for '@' and null terminator
    char phoneNumber[MAX_PHONE_LENGTH + 1];              // +1 for null terminator
} Player;

// Function prototypes
void initializePlayer(Player *player);
void displayMenu(void);
void pressEnterToContinue(void);
void enterName(Player *player);
void enterSchoolInfo(Player *player);
void enterPhysicalAttributes(Player *player);
void enterPlayerInfo(Player *player);
void enterContacts(Player *player);
void displayPlayerData(const Player *player);
void clearPlayerData(Player *player);
int isValidClassYear(const char *classYear);
int isValidPosition(const char *position);
int isValidTwitterHandle(const char *handle);
int isValidPhoneNumber(const char *phoneNumber);

int main(void) {
    Player player;
    int choice = 0;
    char input[100];

    /* Disable stdout buffering so that output appears immediately */
    setvbuf(stdout, NULL, _IONBF, 0);

    /* Diagnostic: Check if stdout is a terminal */
    if (!isatty(fileno(stdout))) {
        fprintf(stderr, "Warning: stdout is not a terminal. Running in non-interactive mode.\n");
    }

    printf("Starting Player Information Program...\n");

    initializePlayer(&player);

    while (1) {
        displayMenu();
        printf("Select an option (1-8): ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input error. Exiting.\n");
            break;
        }
        if (sscanf(input, "%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 8.\n");
            pressEnterToContinue();
            continue;
        }
        
        switch (choice) {
            case 1:
                enterName(&player);
                break;
            case 2:
                enterSchoolInfo(&player);
                break;
            case 3:
                enterPhysicalAttributes(&player);
                break;
            case 4:
                enterPlayerInfo(&player);
                break;
            case 5:
                enterContacts(&player);
                break;
            case 6:
                displayPlayerData(&player);
                break;
            case 7:
                clearPlayerData(&player);
                break;
            case 8:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid option. Please select a number between 1 and 8.\n");
                break;
        }
        pressEnterToContinue();
    }
    return 0;
}

void initializePlayer(Player *player) {
    strcpy(player->firstName, "Unknown");
    player->middleInitial = '\0';
    strcpy(player->lastName, "Unknown");
    strcpy(player->school, "Unknown");
    strcpy(player->classYear, "Unknown");
    player->age = -1;
    player->heightFeet = -1;
    player->heightInches = -1;
    player->weight = -1;
    strcpy(player->position, "Unknown");
    player->starRating = -1;
    player->nilMoney = -1.0;
    strcpy(player->twitterHandle, "Unknown");
    strcpy(player->phoneNumber, "Unknown");
}

void displayMenu(void) {
    printf("\n--- Player Information Menu ---\n");
    printf("1. Enter Name\n");
    printf("2. Enter School Information\n");
    printf("3. Enter Age, Height, and Weight\n");
    printf("4. Enter Player Information\n");
    printf("5. Enter Contacts\n");
    printf("6. Display the Data\n");
    printf("7. Clear all Data\n");
    printf("8. Quit\n");
}

void pressEnterToContinue(void) {
    char dummy[10];
    printf("\nPress Enter to continue...");
    fgets(dummy, sizeof(dummy), stdin);
}

void enterName(Player *player) {
    char buffer[100];
    
    // Loop until a valid first name is entered (<= MAX_NAME_LENGTH)
    while (1) {
        printf("Enter first name (max %d characters): ", MAX_NAME_LENGTH);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            // Remove trailing newline if present.
            buffer[strcspn(buffer, "\n")] = '\0';
            if (strlen(buffer) > MAX_NAME_LENGTH) {
                printf("Error: First name cannot exceed %d characters.\n", MAX_NAME_LENGTH);
            } else if (strlen(buffer) == 0) {
                printf("Error: First name cannot be empty.\n");
            } else {
                strcpy(player->firstName, buffer);
                break;
            }
        }
    }
    
    // Middle initial is optional.
    printf("Enter middle initial (press Enter to skip): ");
    if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (buffer[0] != '\n')
            player->middleInitial = buffer[0];
        else
            player->middleInitial = '\0';
    }
    
    // Loop until a valid last name is entered (<= MAX_NAME_LENGTH)
    while (1) {
        printf("Enter last name (max %d characters): ", MAX_NAME_LENGTH);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            buffer[strcspn(buffer, "\n")] = '\0';
            if (strlen(buffer) > MAX_NAME_LENGTH) {
                printf("Error: Last name cannot exceed %d characters.\n", MAX_NAME_LENGTH);
            } else if (strlen(buffer) == 0) {
                printf("Error: Last name cannot be empty.\n");
            } else {
                strcpy(player->lastName, buffer);
                break;
            }
        }
    }
}

void enterSchoolInfo(Player *player) {
    char buffer[100];
    // Validate school name length (must be between 2 and MAX_SCHOOL_LENGTH)
    while (1) {
        printf("Enter school name (2 to %d characters): ", MAX_SCHOOL_LENGTH);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
        if (strlen(buffer) < 2 || strlen(buffer) > MAX_SCHOOL_LENGTH) {
            printf("Error: School name must be between 2 and %d characters.\n", MAX_SCHOOL_LENGTH);
        } else {
            strcpy(player->school, buffer);
            break;
        }
    }
    
    // Validate class year using isValidClassYear
    while (1) {
        printf("Enter class year (e.g., FR, SO, JR, SR, GR, RFR, RSO): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        sscanf(buffer, "%3s", player->classYear);
        if (!isValidClassYear(player->classYear)) {
            printf("Error: Invalid class year entered. Valid values are FR, SO, JR, SR, GR, RFR, RSO.\n");
        } else {
            break;
        }
    }
}

void enterPhysicalAttributes(Player *player) {
    char buffer[100];
    int temp;
    // Validate age (21-99)
    while (1) {
        printf("Enter age (21-99): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        if (sscanf(buffer, "%d", &temp) != 1) {
            printf("Error: Please enter a valid integer for age.\n");
        } else if (temp < 21 || temp > 99) {
            printf("Error: Age must be between 21 and 99.\n");
        } else {
            player->age = temp;
            break;
        }
    }
    
    // Validate height in feet (4-7)
    while (1) {
        printf("Enter height (feet 4-7): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        if (sscanf(buffer, "%d", &temp) != 1) {
            printf("Error: Please enter a valid integer for feet.\n");
        } else if (temp < 4 || temp > 7) {
            printf("Error: Height in feet must be between 4 and 7.\n");
        } else {
            player->heightFeet = temp;
            break;
        }
    }
    
    // Validate height in inches (0-11)
    while (1) {
        printf("Enter height (inches 0-11): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        if (sscanf(buffer, "%d", &temp) != 1) {
            printf("Error: Please enter a valid integer for inches.\n");
        } else if (temp < 0 || temp > 11) {
            printf("Error: Height in inches must be between 0 and 11.\n");
        } else {
            player->heightInches = temp;
            break;
        }
    }
    
    // Validate weight (100-500)
    while (1) {
        printf("Enter weight (100-500 lbs): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        if (sscanf(buffer, "%d", &temp) != 1) {
            printf("Error: Please enter a valid integer for weight.\n");
        } else if (temp < 100 || temp > 500) {
            printf("Error: Weight must be between 100 and 500 lbs.\n");
        } else {
            player->weight = temp;
            break;
        }
    }
}

void enterPlayerInfo(Player *player) {
    char buffer[100];
    char pos[MAX_POSITION_LENGTH + 1];
    int temp;
    // Validate position using isValidPosition
    while (1) {
        printf("Enter position (e.g., QB, RB, WR, TE, OL, DL, LB, CB, S, K): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        sscanf(buffer, "%3s", pos);
        if (!isValidPosition(pos)) {
            printf("Error: Invalid position entered. Please try again.\n");
        } else {
            strcpy(player->position, pos);
            break;
        }
    }
    
    // Validate star rating (0-5)
    while (1) {
        printf("Enter star rating (0-5): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        if (sscanf(buffer, "%d", &temp) != 1) {
            printf("Error: Please enter a valid integer for star rating.\n");
        } else if (temp < 0 || temp > 5) {
            printf("Error: Star rating must be between 0 and 5.\n");
        } else {
            player->starRating = temp;
            break;
        }
    }
    
    // Validate NIL money (0 <= amount <= MAX_NIL_MONEY)
    double money;
    while (1) {
        printf("Enter NIL Money amount (0 to %.2e): ", MAX_NIL_MONEY);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        if (sscanf(buffer, "%lf", &money) != 1) {
            printf("Error: Please enter a valid number for NIL Money.\n");
        } else if (money < 0 || money > MAX_NIL_MONEY) {
            printf("Error: NIL Money must be between 0 and %.2e.\n", MAX_NIL_MONEY);
        } else {
            player->nilMoney = money;
            break;
        }
    }
}

void enterContacts(Player *player) {
    char buffer[100];
    char twitter[MAX_TWITTER_HANDLE_LENGTH + 2];
    
    // Validate Twitter handle (must start with '@')
    while (1) {
        printf("Enter Twitter handle (must start with '@'): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        sscanf(buffer, "%16s", twitter);
        if (!isValidTwitterHandle(twitter)) {
            printf("Error: Twitter handle must start with '@' and be at most %d characters long.\n", MAX_TWITTER_HANDLE_LENGTH + 1);
        } else {
            strcpy(player->twitterHandle, twitter);
            break;
        }
    }
    
    // Validate phone number (exactly 10 digits, no dashes)
    while (1) {
        printf("Enter phone number (10 digits, no dashes): ");
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Input error. Try again.\n");
            continue;
        }
        sscanf(buffer, "%10s", player->phoneNumber);
        if (!isValidPhoneNumber(player->phoneNumber)) {
            printf("Error: Phone number must be exactly 10 digits.\n");
        } else {
            break;
        }
    }
}

void displayPlayerData(const Player *player) {
    printf("\n--- Player Data ---\n");
    printf("Name: %s", player->firstName);
    if (player->middleInitial != '\0')
        printf(" %c.", player->middleInitial);
    printf(" %s\n", player->lastName);
    printf("School: %s\n", player->school);
    printf("Class Year: %s\n", player->classYear);
    printf("Age: %d\n", player->age);
    printf("Height: %d' %d\"\n", player->heightFeet, player->heightInches);
    printf("Weight: %d lbs\n", player->weight);
    printf("Position: %s\n", player->position);
    printf("Star Rating: %d\n", player->starRating);
    printf("NIL Money: $%.2f\n", player->nilMoney);
    printf("Twitter Handle: %s\n", player->twitterHandle);
    printf("Phone Number: %s\n", player->phoneNumber);
}

void clearPlayerData(Player *player) {
    initializePlayer(player);
    printf("Player data has been cleared.\n");
}

int isValidClassYear(const char *classYear) {
    return (strcmp(classYear, "FR") == 0 || strcmp(classYear, "SO") == 0 ||
            strcmp(classYear, "JR") == 0 || strcmp(classYear, "SR") == 0 ||
            strcmp(classYear, "GR") == 0 || strcmp(classYear, "RFR") == 0 ||
            strcmp(classYear, "RSO") == 0);
}

int isValidPosition(const char *position) {
    return (strcmp(position, "QB") == 0 || strcmp(position, "RB") == 0 ||
            strcmp(position, "WR") == 0 || strcmp(position, "TE") == 0 ||
            strcmp(position, "OL") == 0 || strcmp(position, "DL") == 0 ||
            strcmp(position, "LB") == 0 || strcmp(position, "CB") == 0 ||
            strcmp(position, "S") == 0  || strcmp(position, "K") == 0);
}

int isValidTwitterHandle(const char *handle) {
    // The handle must start with '@' and the total length (including '@') must be <= MAX_TWITTER_HANDLE_LENGTH+1.
    return (handle[0] == '@' && strlen(handle) <= MAX_TWITTER_HANDLE_LENGTH + 1);
}

int isValidPhoneNumber(const char *phoneNumber) {
    if (strlen(phoneNumber) != MAX_PHONE_LENGTH)
        return 0;
    for (int i = 0; i < MAX_PHONE_LENGTH; i++) {
        if (!isdigit(phoneNumber[i]))
            return 0;
    }
    return 1;
}
