#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define max_enteries 50
#define name_length 20

void signUp(char storedNames[max_enteries][name_length], int i) {
    FILE *fp = fopen("usernames.txt", "a");
    if (fp == NULL) {
        printf("Error opening file for appending.\n");
        exit(1);
    }

    printf("Enter your name: ");
    scanf("%s", storedNames[i]);

    printf("Enter a password (password must contain 5 letters and one letter should be upper case): ");
    scanf("%s", storedNames[i + 1]);
    
    printf("score: ");
    scanf("%s", storedNames[i+2]);

    fprintf(fp, "%s \n%s\n%s\n", storedNames[i], storedNames[i + 1], storedNames[i + 2]);

    fclose(fp);

    printf("Account created successfully!\n");
}

int main() {
    // TAKING USER INPUT TO LOGIN
    int user_res1, user_res2;
    printf("LOGIN (1) or SIGN UP (2): ");
    scanf("%d", &user_res1);
    getchar();  // Consume the newline character left in the buffer

    char storedNames[max_enteries][name_length];
    int i, found = 0, found1 = 0;
    //first if else condition(1)

    if (user_res1 == 1) {
        char name[name_length];
        char password[name_length];
         a:
        printf("Enter your name: ");
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';

        printf("Enter your password: ");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        
        FILE *fp = fopen("usernames.txt", "r");
        if (fp == NULL) {
            printf("Error opening file for reading.\n");
            exit(1);
        }

        // Read data form the file
       i = 0;
    while (i < max_enteries && fscanf(fp, "%s", storedNames[i]) != EOF) {
    if (strcmp(name, storedNames[i]) == 0) {
        found = 1;

        if (fscanf(fp, "%s", storedNames[i + 1]) != EOF) {
            if (strcmp(password, storedNames[i + 1]) == 0) {
                found1 = 1;
            }
        }

        break;
    }

    i++;
}
        fclose(fp);

        if (found == 1 && found1 == 1)
		{
            printf("Login Successful\n");
        } 
		else {
            printf("You don't have an account. Do you want to create an account? Press 1: ");
            int user_res;
            scanf("%d", &user_res);
            if (user_res == 1) {
                signUp(storedNames, i);
            }
        }
        
        //first if else condition(1)
    } 
	else if (user_res1 == 2) 
	{
        signUp(storedNames, 0);  
        printf("Do you want to exit (0) or LOGIN (1)");
        scanf("%d", & user_res2);
        
        if(user_res2==1)
        {
        	goto a;
		}
		else if(user_res2==0)
		{
			printf("You have ben logged out");
		}
    } 
	else 
	{
        printf("Invalid choice. \n");
    }

    return 0;
}
