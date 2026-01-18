#include <stdio.h>
#include <string.h>
#include<stdlib.h>
#include <unistd.h>
#include <conio.h>

#define MAX_USERS 100
#define CREDENTIAL_LENGTH 30

typedef struct
{
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];
    char confirm_password[CREDENTIAL_LENGTH];
} USER;

USER user[MAX_USERS];
int user_count = 0;

void register_user();
int login_user();
void fix_fgets_input(char *);
void input_password(char *);
void get_password(char*,int);

int main()
{
    int choice;
    int user_index;
    while (1)
    {
        printf("Welcome to user management system: ");
        printf("\n1. Register\n2. Login\n3. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar();//Consume extra enter
        switch (choice)
        {
        case 1:
            register_user();
            break;
        case 2:
            user_index = login_user();
            if (user_index >= 0 && user_index<MAX_USERS)
            {
                printf("\nLogin SuccessFull.Welcome, %s!\n", user[user_index].username);
            }
            else if(user_index==-1)
            {
                printf("\nLog in Failed.Incorrect username and Password\n");
            }
            else
            {
                break;
            }
            break;
        case 3:
            printf("\nExiting the program...");
            return 0;
            break;

        default:
            printf("\nInvalid option. Please Enter Valid choice.");
            break;
        }
    }
    return 0;
}

void register_user()
{
    if (user_count == MAX_USERS)
    {
        printf("\nMaximum %d users supported! No more registration allowed!!!!\n", MAX_USERS);
        return;
    }
    else
    {
        int new_index = user_count;
        printf("Register a new user\n");
        // For username
        printf("Enter username: ");
        fgets(user[new_index].username, CREDENTIAL_LENGTH, stdin);
        fix_fgets_input(user[new_index].username);
    // user[new_index].username[strcspn(user[new_index].username,"\n")]="\0";

    // For password
    label_registration:
        input_password(user[new_index].password);

        // for confirmation password
        input_password(user[new_index].confirm_password);
        if (strcmp(user[new_index].password, user[new_index].confirm_password) == 0)
        {
            printf("Registration Successfull for user %s!\n", user[new_index].username);
            user_count++;
        }
        else
        {
            printf("Password and Confirmed Password Are Not Same Please Enter Carefully\n");
            goto label_registration;
        }
    }
}

int login_user()
{
    int i;
    int n=MAX_USERS+100;
    char username[CREDENTIAL_LENGTH];
    char password[CREDENTIAL_LENGTH];
    printf("Enter username: ");
    fgets(username, CREDENTIAL_LENGTH, stdin);
    fix_fgets_input(username);
    input_password(password);
    for (i = 0; i < 100; i++)
    {
        if (strcmp(username, user[i].username) == 0)
        {
            if (strcmp(password, user[i].confirm_password) == 0)
            {
                return i;
            }
            else
            {
                printf("The Password is invalid for user %s!\n",username);
                return n;
            }
        }
    }
    return -1;
}

void fix_fgets_input(char* string)
{
    int index = strcspn(string, "\n"); // this helps to fined index of \n
    string[index] = '\0';
}

void input_password(char *password)
{
    printf("Enter Password: ");
    get_password(password, CREDENTIAL_LENGTH);
}


void get_password(char *password, int max_length) {
    int i = 0;
    char ch;
    while (1) {
        ch = _getch();  // Read character without echo

        if (ch == 13) {  // Enter key (ASCII 13)
            break;
        } else if (ch == 8 && i > 0) {  // Backspace
            i--;
            printf("\b \b");  // Erase asterisk
        } else if (i < max_length - 1 && ch >= 32 && ch <= 126) {  // Visible characters only
            password[i++] = ch;
            printf("*");  // Show asterisk for each typed character
        }
    }
    password[i] = '\0';  // Null-terminate the password
    printf("\n");        // Move to next line after input
}
