#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include<time.h>
// Struct for user
struct User {
    char name[50];
    int age;
    char gender[10];
    char email[100];
    char username[50];
    char password[50];
    char createdAt[50];
};

// Struct for linked list node
struct Node {
    int data;
    struct Node *next;
};

// Global head for linked list
struct Node *head = NULL;

// Struct for doubly linked list node
struct DNode {
    int data;
    struct DNode* prev;
    struct DNode* next;
};

// Global head for doubly linked list
struct DNode* dHead = NULL;

// Get current list length
int getDListLength() {
    int count = 0;
    struct DNode* temp = dHead;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

// Function declarations
void signup();
void signin();
void deleteAccount();
void removeNewline(char *str);
void linkedListTypeMenu();
void singlyLinkedListMenu();
void insertNode(int value);
void deleteNode(int value);
void displayList();
void doublyLinkedListMenu();
int getDListLength();
void insertAtIndexDoubly(int value, int index);
void deleteAtIndexDoubly( int index);
void displayDList();
bool isValidEmail(const char *email);
bool isValidPassword(const char *password);
void adminMenu();
int countUsers();
void viewAllUsers();
void adminDeleteUser();
void recoverAccount();

// Convert string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Check if gender is valid
int isValidGender(const char *gender) {
    return (strcmp(gender, "male") == 0 ||
            strcmp(gender, "female") == 0 ||
            strcmp(gender, "others") == 0);
}

//account recovery
void recoverAccount() {
    char email[100], newUsername[50], newPassword[50], line[300];// Buffer to store each line  (max 299 chars + null terminator)
    struct User user;
    int found = 0; 
    printf("\n--- Account Recovery ---\n");
    printf("Enter your registered Email: ");
    fgets(email, sizeof(email), stdin);
    removeNewline(email);
    FILE *file = fopen("users.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    // First, verify the account exists
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "Name: %49[^,], Age: %d, Gender: %9[^,], Email: %99[^,], Username: %49[^,], Password: %49[^\n]",
                   user.name, &user.age, user.gender, user.email, user.username, user.password) == 6) {
            if (strcmp(user.email, email) == 0) {
                found = 1;
                break;
            }
        }
    }
    fclose(file);
    if (!found) {
        printf("❌ No account found with that email.\n");
        return;
    }
    // Get new details
    printf("Account found for %s\n", user.name);
    printf("Enter new Username: ");
    fgets(newUsername, sizeof(newUsername), stdin);
    removeNewline(newUsername);
    do {
    printf("Enter new Password: ");
    fgets(newPassword, sizeof(newPassword), stdin);
    removeNewline(newPassword);
    if (!isValidPassword(newPassword)) {
        printf("❌ Invalid password. Make sure it meets the following:\n");
        printf("   - At least 8 characters\n");
        printf("   - At least 1 uppercase letter\n");
        printf("   - At least 1 digit\n");
        printf("   - At least 1 special character (e.g., !@#$%%^&*)\n");
    }
} while (!isValidPassword(newPassword));

    // Now update the file
    file = fopen("users.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    if (file == NULL || tempFile == NULL) {
        printf("Error opening files.\n");
        return;
    }
    while (fgets(line, sizeof(line), file)) {
        // Check if th is the line we need to modify
        if (sscanf(line, "Name: %49[^,], Age: %d, Gender: %9[^,], Email: %99[^,], Username: %49[^,], Password: %49[^\n]",
                   user.name, &user.age, user.gender, user.email, user.username, user.password) == 6) {
            if (strcmp(user.email, email) == 0) {
                // This the user to update - write the modified version
                fprintf(tempFile, "Name: %s, Age: %d, Gender: %s, Email: %s, Username: %s, Password: %s\n",
                        user.name, user.age, user.gender, user.email, newUsername, newPassword);
                continue;
            }
        }
        // For all other lines, write them unchanged
        fputs(line, tempFile);
    }
    fclose(file);
    fclose(tempFile);
    // Replace the original file with the updated one
    remove("users.txt");
    rename("temp.txt", "users.txt");
    printf("✅ Username and Password updated successfully!\n");
}

//check for password validation
bool isValidPassword(const char *password) {
    int hasUpper = 0, hasDigit = 0, hasSpecial = 0, length = strlen(password);
    if (length < 8) return false;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) hasUpper = 1;
        else if (isdigit(password[i])) hasDigit = 1;
        else if (ispunct(password[i])) hasSpecial = 1;
    }
    return (hasUpper && hasDigit && hasSpecial);
}


void cleanUserFile() {
    FILE *file = fopen("users.txt", "r");
    FILE *temp = fopen("cleaned_users.txt", "w");

    if (file == NULL || temp == NULL) {
        printf("❌ Failed to open files.\n");
        return;
    }

    char prevLine[300] = "";
    char currLine[300];

    while (fgets(currLine, sizeof(currLine), file)) {
        // Check if line starts with "Name"
        if (strncmp(currLine, "Name:", 5) == 0) {
            // If previous line has content, write it to the file (complete entry)
            if (strlen(prevLine) > 0) {
                fprintf(temp, "%s\n", prevLine);
            }
            // Save current line for now
            removeNewline(currLine);
            strcpy(prevLine, currLine);
        } else if (strstr(currLine, "Signup Date:") != NULL) {
            // This line is a continuation of the previous line
            removeNewline(currLine);
            strcat(prevLine, ", ");
            strcat(prevLine, currLine);
        }
    }

    // Write the final line if needed
    if (strlen(prevLine) > 0) {
        fprintf(temp, "%s\n", prevLine);
    }

    fclose(file);
    fclose(temp);

    // Replace original file with cleaned version
    remove("users.txt");
    rename("cleaned_users.txt", "users.txt");

    printf("✅ Cleaned users.txt successfully.\n");
}

//Main Function
int main() {
    cleanUserFile();
    int choice;
    while (1) {
        printf("\n=== Login Page ===\n");
        printf("1. Sign Up\n");
        printf("2. Sign In\n");
        printf("3. Delete Account\n");
        printf("4. Recover Account\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline
        switch (choice) {
            case 1:
                signup();
                break;
            case 2:
                signin();
                break;
            case 3:
                deleteAccount();
                break;
            case 4:
                recoverAccount();
                break;
            case 5:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
// Replace newline character with null terminator
void removeNewline(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
        i++;
    }
}
// Check for valid and lowercase email
bool isValidEmail(const char* email) {
    // Check for any uppercase letters
    for (int i = 0; email[i]; i++) {
        if (isupper((unsigned char)email[i])) {
            return false;  // ❌ Invalid if any uppercase found
        }
    }
    const char* at = strstr(email, "@");
    if (at == NULL) return false;
    // Check if it ends with valid domain
    if (strstr(email, ".com") || strstr(email, ".in") || strstr(email, ".org") || 
        strstr(email, ".net") || strstr(email, ".edu")) {
        return true;
    }
    return false;
}

// Admin - Count users in users.txt
int countUsers() {
    FILE *file = fopen("users.txt", "r");
    if (file == NULL) return 0;
    int count = 0;
    char ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') count++;
    }
    fclose(file);
    return count;
}
// View all users with count
void viewAllUsers() {
    FILE *file = fopen("users.txt", "r");
    if (file == NULL) {
        printf("⚠ No user data found.\n");
        return;
    }
    char line[300];
    int userCount = 0;
    printf("\n📋 Registered Users:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%d. %s", ++userCount, line); // Each line already ends with \n
    }
    if (userCount == 0) {
        printf("❌ No users registered yet.\n");
    } else {
        printf("\n👥 Total Users Registered: %d\n", userCount);
    }
    fclose(file);
}

//admin delete user
void adminDeleteUser() {
    char username[50];
    struct User user;
    int found = 0;
    printf("\n--- Admin: Delete User ---\n");
    printf("Enter Username to delete: ");
    fgets(username, sizeof(username), stdin);
    removeNewline(username);
    FILE *file = fopen("users.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    if (file == NULL || tempFile == NULL) {
        printf("Error opening file.\n");
        return;
    }
    while (fscanf(file, "Name: %49[^,], Age: %d, Gender: %9[^,], Email: %99[^,], Username: %49[^,], Password: %49[^\n]\n",
                  user.name, &user.age, user.gender, user.email, user.username, user.password) == 6) {
        if (strcmp(user.username, username) == 0) {
            found = 1;
            continue;
        }
        fprintf(tempFile, "Name: %s, Age: %d, Gender: %s, Email: %s, Username: %s, Password: %s\n",
                user.name, user.age, user.gender, user.email, user.username, user.password);
    }
    fclose(file);
    fclose(tempFile);
    remove("users.txt");
    rename("temp.txt", "users.txt");
    if (found) {
        printf("✅ User '%s' deleted successfully.\n", username);
    } else {
        printf("❌ User '%s' not found.\n", username);
    }
}

//admin menu
void adminMenu() {
    int choice;
    while (1) {
        printf("\n=== Admin Menu ===\n");
        printf("1. View All Users\n");
        printf("2. Access Linked List Menu\n");
        printf("3. Delete a User\n");
        printf("4. Logout\n");
        scanf("%d", &choice);
        getchar(); // consume leftover newline
        switch (choice) {
            case 1:
                viewAllUsers();
                break;
            case 2:
                linkedListTypeMenu();
                break;
            case 3:
                adminDeleteUser();
                break;
            case 4:
                printf("🚪 Logged out successfully.\n");
                return;
            default:
                printf("❌ Invalid choice. Please try again.\n");
        }
    }
}

// Sign up
void signup() {
    struct User user;
    printf("\n--- Sign Up ---\n");
     while (1) {
        printf("Enter Name: ");
        fgets(user.name, sizeof(user.name), stdin);
        removeNewline(user.name);
        int valid = 1;
        for (int i = 0; user.name[i] != '\0'; i++) {
            if (!isalpha(user.name[i]) && user.name[i] != ' ') {
                valid = 0;
                break;
            }
        }
        if (valid) break;
        else printf("❌ Invalid name. Only letters and spaces are allowed.\n");
    }
    char buffer[10];
    while (1) {
        printf("Enter Age: ");
        fgets(buffer, sizeof(buffer), stdin);
        removeNewline(buffer);
        int valid = 1;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (!isdigit(buffer[i])) {
                valid = 0;
                break;
            }
        }
        if (valid) {
            user.age = atoi(buffer);
            if (user.age > 0) break;
        }
        printf("❌ Invalid age. Please enter a positive number.\n");
    }

    // Gender validation loop with capital-first format
    do {
        printf("Enter Gender (Male/Female/Others): ");
        fgets(user.gender, sizeof(user.gender), stdin);
        removeNewline(user.gender);  // Remove newline from input

    if (!isValidGender(user.gender)) {
        printf("❌ Invalid gender. Please enter 'Male', 'Female', or 'Others' with the first letter capitalized.\n");
        }
    } while (!isValidGender(user.gender));

    // Email validation loop
    do {
        printf("Enter Email: ");
        fgets(user.email, sizeof(user.email), stdin);
        removeNewline(user.email);
        if (!isValidEmail(user.email)) {
            printf("❌ Invalid email. Please use all lowercase and a valid domain (e.g., gmail.com, outlook.com, apple.com)\n");
        }
    } while (!isValidEmail(user.email));

    printf("Enter Username: ");
    fgets(user.username, sizeof(user.username), stdin);
    removeNewline(user.username);

    // Password validation loop
    do {
        printf("Enter Password: ");
        fgets(user.password, sizeof(user.password), stdin);
        removeNewline(user.password);
        if (!isValidPassword(user.password)) {
            printf("❌ Invalid password. Make sure it meets the following:\n");
            printf("   - At least 8 characters\n");
            printf("   - At least 1 uppercase letter\n");
            printf("   - At least 1 digit\n");
            printf("   - At least 1 special character (e.g., !@#$%%^&*)\n");
        }
    } while (!isValidPassword(user.password));

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(user.createdAt, sizeof(user.createdAt), "%Y-%m-%d %H:%M:%S", t);

    FILE *file = fopen("users.txt", "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    // Write each user on a new line
    fprintf(file, "Name: %s, Age: %d, Gender: %s, Email: %s, Username: %s, Password: %s, Signup Date: %s\n",
        user.name, user.age, user.gender, user.email, user.username, user.password, user.createdAt);

    fclose(file);

    printf("✅ User registered successfully!\n");
}

//signin
void signin() {
    char inputUsername[50], inputPassword[50];
    struct User user;
    int found = 0;
    printf("\n--- Sign In ---\n");
    printf("Enter Username: ");
    fgets(inputUsername, sizeof(inputUsername), stdin);
    removeNewline(inputUsername);

    printf("Enter Password: ");
    fgets(inputPassword, sizeof(inputPassword), stdin);
    removeNewline(inputPassword);

    // Admin login check
    if (strcmp(inputUsername, "boss") == 0 && strcmp(inputPassword, "boss123") == 0) {
        printf("✅ Admin login successful!\n");
        adminMenu();
        return;
    }

    // Regular user login
    FILE *file = fopen("users.txt", "r");
    if (file == NULL) {
        printf("⚠ No user data found. Please sign up first.\n");
        return;
    }

    char line[300];
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "Name: %49[^,], Age: %d, Gender: %9[^,], Email: %99[^,], Username: %49[^,], Password: %49[^,], Signup Date: %49[^\n]",
                   user.name, &user.age, user.gender, user.email, user.username, user.password, user.createdAt) == 7) {
            if (strcmp(user.username, inputUsername) == 0 &&
                strcmp(user.password, inputPassword) == 0) {
                found = 1;
                break;
            }
        }
    }

    fclose(file);

    if (found) {
        printf("✅ Login successful! Welcome, %s!\n", user.name);

        int choice;
        while (1) {
            printf("\n=== Choose Linked List Type ===\n");
            printf("1. Singly Linked List\n");
            printf("2. Doubly Linked List\n");
            printf("3. Exit to Main Menu\n");
            printf("Enter your choice: ");
            scanf("%d", &choice);
            getchar(); // clear newline character

            if (choice == 1) {
                singlyLinkedListMenu();
            } else if (choice == 2) {
                doublyLinkedListMenu();
            } else if (choice == 3) {
                printf("🔙 Returning to Main Menu...\n");
                break;
            } else {
                printf("❌ Invalid choice. Please try again.\n");
            }
        }
    } else {
        printf("❌ Invalid username or password.\n");
    }
}

// Delete account
void deleteAccount() {
    char username[50], password[50];
    struct User user;
    int found = 0;
    printf("\n--- Delete Account ---\n");
    printf("Enter Username: ");
    fgets(username, sizeof(username), stdin);
    removeNewline(username);
    printf("Enter Password: ");
    fgets(password, sizeof(password), stdin);
    removeNewline(password);
    FILE *file = fopen("users.txt", "r");
    FILE *tempFile = fopen("temp.txt", "w");
    if (file == NULL || tempFile == NULL) {
        printf("Error opening file.\n");
        return;
    }
    while (fscanf(file, "Name: %49[^,], Age: %d, Gender: %9[^,], Email: %99[^,], Username: %49[^,], Password: %49[^\n]\n",
                  user.name, &user.age, user.gender,
                  user.email, user.username, user.password) == 6) {
        if (strcmp(user.username, username) == 0 && strcmp(user.password, password) == 0) {
            found = 1;
            continue;
        }
        fprintf(tempFile, "Name: %s, Age: %d, Gender: %s, Email: %s, Username: %s, Password: %s\n",
                user.name, user.age, user.gender,
                user.email, user.username, user.password);
    }
    fclose(file);
    fclose(tempFile);
    remove("users.txt");
    rename("temp.txt", "users.txt");
    if (found) {
        printf("✅ Account deleted successfully.\n");
    } else {
        printf("❌ No matching account found.\n");
    }
}

// Linked List Functions
//insert node
void insertNode(int value) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;
    if (head == NULL) {
        head = newNode;
    } else {
        struct Node *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    printf("✅ Node inserted.\n");
}

//delete node
void deleteNode(int value) {
    struct Node *temp = head, *prev = NULL;
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    if (head->data == value) {
        head = head->next;
        free(temp);
        printf("✅ Node deleted.\n");
        return;
    }
    while (temp != NULL && temp->data != value) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("❌ Node not found.\n");
        return;
    }
    prev->next = temp->next;
    free(temp);
    printf("✅ Node deleted.\n");
}

//display node list
void displayList() {
    struct Node *temp = head;
    if (temp == NULL) {
        printf("List is empty.\n");
        return;
    }
    printf("🔗 Linked List: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Insert node at specific index
void insertAtIndexDoubly(int value, int index) {
    int length = getDListLength();

    if (index < 0 || index > length) {
        printf("❌ Invalid index: %d. Current index length is: %d.\n", index, length);
        return;
    }

    struct DNode* newNode = (struct DNode*)malloc(sizeof(struct DNode));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;

    if (index == 0) {
        newNode->next = dHead;  
        if (dHead != NULL)
            dHead->prev = newNode;
        dHead = newNode;
        printf("✅ Inserted %d at index 0.\n", value);
        return;
    }

    struct DNode* temp = dHead;
    for (int i = 0; i < index - 1; i++)
        temp = temp->next;

    newNode->next = temp->next;
    newNode->prev = temp;
    if (temp->next != NULL)
        temp->next->prev = newNode;
    temp->next = newNode;
    printf("✅ Inserted %d at index %d.\n", value, index);
}

// Delete node at specific index
void deleteAtIndexDoubly(int index) {
    int length = getDListLength();

    if (index < 0 || index >= length) {
        printf("❌ Invalid index: %d. Current index length is: %d.\n", index, length);
        return;
    }

    struct DNode* temp = dHead;

    if (index == 0) {
        int value = temp->data;
        dHead = temp->next;
        if (dHead != NULL)
            dHead->prev = NULL;
        free(temp);
        printf("✅ Deleted node at index 0 (value = %d).\n", value);
        return;
    }

    for (int i = 0; i < index; i++)
        temp = temp->next;

    int value = temp->data;
    if (temp->prev != NULL)
        temp->prev->next = temp->next; 
    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);
    printf("✅ Deleted node at index %d (value = %d).\n", index, value);
}

// Display the doubly linked list
void displayDList() {
    struct DNode* temp = dHead;
    if (temp == NULL) {
        printf("🔗 List is empty.\n");
        return;
    }

    printf("🔗 Doubly Linked List: ");
    while (temp != NULL) {
        printf("%d <=> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

//Menu to Select Between Singly and Doubly Linked List
void linkedListTypeMenu() {
    int choice;

    while (1) {  // 🔁 Loop ensures menu reappears after each action
        printf("\n=== Choose Linked List Type ===\n");
        printf("1. Singly Linked List\n");
        printf("2. Doubly Linked List\n");
        printf("3. Exit to Main Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from buffer

        switch (choice) {
            case 1:
                singlyLinkedListMenu();  // Returns here after logout
                break;
            case 2:
                doublyLinkedListMenu();  // Returns here after logout
                break;
            case 3:
                printf("🔙 Returning to Main Menu...\n");
                return;  // Back to login menu
            default:
                printf("❌ Invalid choice. Please try again.\n");
        }
    }
}

//lsinglylinkedlist menu 
void singlyLinkedListMenu() {
    int choice, value;

    while (1) {
        printf("\n=== Singly Linked List Menu ===\n");
        printf("1. Insert Node\n");
        printf("2. Delete Node\n");
        printf("3. Display List\n");
        printf("4. Return to Linked List Type Menu\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                insertNode(value);
                break;

            case 2:
                printf("Enter value to delete: ");
                scanf("%d", &value);
                deleteNode(value);
                break;

            case 3:
                displayList();
                break;

            case 4:
                printf("👋 Exiting Singly Linked List\n");
                return;  // Goes back to linkedListTypeMenu
            default:
                printf("❌ Invalid choice.\n");
        }
    }
}

// Menu for Doubly Linked List
void doublyLinkedListMenu() {
    int choice, value, index;

    while (1) {
        printf("\n=== Doubly Linked List Menu ===\n");
        printf("1. Insert at Index\n");
        printf("2. Delete at Index\n");
        printf("3. Display List\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to insert: ");
                scanf("%d", &value);
                printf("Enter index to insert at: ");
                scanf("%d", &index);
                insertAtIndexDoubly(value, index);
                break;
            case 2:
                printf("Enter index to delete: ");
                scanf("%d", &index);
                deleteAtIndexDoubly(index);
                break;
            case 3:
                displayDList();
                break;
            case 4:
                printf("👋 Exiting Doubly Linked List.\n");
                return;
                break;
            default:
                printf("⚠ Invalid choice. Try again.\n");
        }
    }
}