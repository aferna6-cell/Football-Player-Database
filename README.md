# Football Player Database

A menu-driven C application for managing college football player information with comprehensive data validation. Implements structured data types, input sanitization, and interactive user interface for athlete profile management.

## Overview

This program provides a complete data management system for college football player profiles. It uses structured data types to organize player information and implements robust input validation to ensure data integrity across all fields including personal details, athletic attributes, and contact information.

## Features

### Comprehensive Player Profile
- **Personal Information**: First name, middle initial, last name
- **Academic Details**: School name and class year classification
- **Physical Attributes**: Age, height (feet/inches), weight
- **Athletic Information**: Position, star rating, NIL compensation
- **Contact Details**: Twitter handle and phone number

### Data Validation System
- **Length constraints**: Enforced maximum character limits
- **Format validation**: Specific formats for phone numbers and social media
- **Range checking**: Numerical values within realistic bounds
- **Enumerated values**: Controlled vocabulary for positions and class years

### Interactive Menu Interface
- **Organized input**: Grouped data entry by category
- **Real-time validation**: Immediate feedback on invalid input
- **Data display**: Formatted output with proper field labels
- **Data management**: Clear all data functionality

## Data Structure

### Player Information Fields
```c
typedef struct {
    char firstName[MAX_NAME_LENGTH + 1];           // Max 32 characters
    char middleInitial;                            // Single character
    char lastName[MAX_NAME_LENGTH + 1];            // Max 32 characters
    char school[MAX_SCHOOL_LENGTH + 1];            // Max 64 characters
    char classYear[MAX_CLASS_LENGTH + 1];          // FR, SO, JR, SR, GR, RFR, RSO
    int age;                                       // 21-99 years
    int heightFeet;                                // 4-7 feet
    int heightInches;                              // 0-11 inches
    int weight;                                    // 100-500 pounds
    char position[MAX_POSITION_LENGTH + 1];        // QB, RB, WR, etc.
    int starRating;                                // 0-5 stars
    double nilMoney;                               // 0 to 1.0e50
    char twitterHandle[MAX_TWITTER_HANDLE_LENGTH + 2];  // Must start with '@'
    char phoneNumber[MAX_PHONE_LENGTH + 1];        // Exactly 10 digits
} Player;
```

## Compilation

```bash
gcc -Wall -g -std=c99 prog2.c -o football_player -lm
```

Note: `-lm` flag required for math library functions

## Usage

```bash
./football_player
```

### Menu Options

1. **Enter Name** - Input player's full name with validation
2. **Enter School Information** - School name and class year
3. **Enter Age, Height, and Weight** - Physical characteristics
4. **Enter Player Information** - Position, rating, and NIL details
5. **Enter Contacts** - Social media and phone information
6. **Display the Data** - Show complete player profile
7. **Clear all Data** - Reset to default values
8. **Quit** - Exit program

### Example Session

```
--- Player Information Menu ---
1. Enter Name
2. Enter School Information
3. Enter Age, Height, and Weight
4. Enter Player Information
5. Enter Contacts
6. Display the Data
7. Clear all Data
8. Quit
Select an option (1-8): 1

Enter first name (max 32 characters): John
Enter middle initial (press Enter to skip): D
Enter last name (max 32 characters): Smith

Select an option (1-8): 6

--- Player Data ---
Name: John D. Smith
School: Unknown
Class Year: Unknown
Age: -1
Height: -1' -1"
Weight: -1 lbs
Position: Unknown
Star Rating: -1
NIL Money: $-1.00
Twitter Handle: Unknown
Phone Number: Unknown
```

## Input Validation

### String Validation
- **Name fields**: Maximum 32 characters, no empty strings
- **School name**: 2-64 characters required
- **Twitter handle**: Must start with '@', max 15 characters plus '@'
- **Phone number**: Exactly 10 digits, no formatting characters

### Numerical Validation
- **Age**: 21-99 years (college eligibility range)
- **Height**: 4-7 feet, 0-11 inches
- **Weight**: 100-500 pounds (realistic athlete range)
- **Star rating**: 0-5 (recruiting rating system)
- **NIL money**: 0 to 1.0e50 (unlimited but non-negative)

### Enumerated Values
- **Class Year**: FR, SO, JR, SR, GR, RFR, RSO
- **Position**: QB, RB, WR, TE, OL, DL, LB, CB, S, K

## Technical Implementation

### Input Processing
- **Buffer management**: Safe string input with bounds checking
- **Format parsing**: Robust scanf usage with error handling
- **Validation loops**: Retry until valid input received
- **User feedback**: Clear error messages for invalid input

### Data Management
- **Initialization**: Default "Unknown" values for empty fields
- **Memory safety**: Fixed-size arrays with proper bounds
- **Type safety**: Appropriate data types for each field
- **State management**: Consistent data structure updates

### User Interface
- **Menu system**: Clear numbered options
- **Input prompts**: Descriptive field requirements
- **Output formatting**: Organized data display
- **Error handling**: Graceful recovery from input errors

## Validation Functions

### Position Validation
```c
int isValidPosition(const char *position) {
    return (strcmp(position, "QB") == 0 || strcmp(position, "RB") == 0 ||
            strcmp(position, "WR") == 0 || strcmp(position, "TE") == 0 ||
            // ... additional valid positions
           );
}
```

### Phone Number Validation
```c
int isValidPhoneNumber(const char *phoneNumber) {
    if (strlen(phoneNumber) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (!isdigit(phoneNumber[i])) return 0;
    }
    return 1;
}
```

### Twitter Handle Validation
```c
int isValidTwitterHandle(const char *handle) {
    return (handle[0] == '@' && strlen(handle) <= MAX_TWITTER_HANDLE_LENGTH + 1);
}
```

## Error Handling

### Input Error Recovery
- **Format errors**: Clear input buffer and retry
- **Range violations**: Display valid ranges and prompt again
- **Empty input**: Distinguish between optional and required fields
- **Buffer overflow**: Prevent with proper length checking

### Data Integrity
- **Default values**: Meaningful defaults for uninitialized fields
- **Type validation**: Ensure correct data types for all fields
- **Range enforcement**: Prevent unrealistic values
- **Format compliance**: Strict adherence to expected formats

## Program Flow

### Initialization Phase
1. Set stdout to unbuffered mode for immediate output
2. Check if running in interactive terminal
3. Initialize player structure with default values
4. Display welcome message

### Main Loop
1. Display menu options
2. Read user selection
3. Validate menu choice
4. Execute corresponding function
5. Wait for user acknowledgment
6. Repeat until quit selected

### Data Entry Process
1. Prompt for specific field input
2. Read input into buffer
3. Validate according to field requirements
4. Display error message if invalid
5. Store valid input in player structure
6. Confirm successful entry

## Educational Objectives

### Programming Concepts
- **Structured data types**: Complex data organization
- **Input validation**: Robust data sanitization
- **Menu-driven interfaces**: User-friendly program design
- **Error handling**: Graceful failure recovery
- **String processing**: Safe string manipulation

### Software Engineering Practices
- **Data validation**: Ensuring data integrity
- **User experience**: Clear prompts and feedback
- **Modular design**: Separate functions for different tasks
- **Documentation**: Clear code comments and structure
- **Testing**: Comprehensive input validation coverage

## Author
Aidan Fernandes  
ECE 2220 - Spring 2025  
Clemson University

## Educational Context
This project demonstrates:
- Structured data type implementation
- Comprehensive input validation techniques
- Interactive menu-driven program design
- String processing and manipulation
- Error handling and user feedback systems
