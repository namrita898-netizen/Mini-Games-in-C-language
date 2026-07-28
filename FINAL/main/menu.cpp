#include<stdio.h>
#include<graphics.h>

#include "./games/test.cpp"
#include "./games/pong.cpp"
#include "./games/tictactoe.cpp"
#include "./games/rockpaper.cpp"

#include<string.h>
#include<stdlib.h>

#define max_enteries 50
#define name_length 20

bool login1 = false;

void signUp(char storedNames[max_enteries][name_length], int i) {
    FILE *fp = fopen("usernames.txt", "a");
    if (fp == NULL) 
	{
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

int login() {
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
            login1 = true;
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








//==============================================================================
//prints the menu write-up display
void menu_display1(int screenwidth, int screenheight)
{
	settextstyle(10, 0, 5);
	setcolor(15);
	setbkcolor(0);
	outtextxy(screenwidth/2 - 245, screenheight/2 - 150,  "WELCOME TO GAME-HUB");
	settextstyle(10, HORIZ_DIR, 3);
	outtextxy(screenwidth/2 - 215, screenheight/2 - 70,  "Ping Pong");
	outtextxy(screenwidth/2 - 215, screenheight/2 - 20,  "Dino Run ");
	outtextxy(screenwidth/2 - 215, screenheight/2 + 30,  "Tic Tac Toe");
	outtextxy(screenwidth/2 - 215, screenheight/2 + 80,  "Rock Paper Scissors");
}

//the struct for the coordinates of arrow pointer
struct point
{
	int x_axis;
	int y_axis;	
};

//for moving of pointer image on click up or down
void move_pointer(int* y_axis, bool choice)
{
	if(choice)
	{
		if(*y_axis < 285)
			*y_axis += 50;
	}
	else if(not choice)
	{
		if(*y_axis > 165)
			*y_axis -= 50;
	}
}


int main()
{
	//------------------------------------variables
	
	int gd = DETECT, gm;
	initgraph (&gd, &gm, "");
	
	//game variables
	//game
	int run = 1;
	int screenwidth = 650, screenheight = 500;
	int page = 0;
	char input;
	
	//pointer
	struct point pointer;
	pointer.x_axis = 50;
	pointer.y_axis = 165;
	int* y_axis = &pointer.y_axis;
	int point_val = 0;
	
	//-----------------------------------game code
	
	while(run)
	{	
		if(not login1){
//			closegraph();
			login();
	}else{
			//for inputs to the program
			while(kbhit())
			{
				input = getch();
				
				if(input == 's')
				{
					move_pointer(y_axis, true);
					point_val += 1;
				}
					
				if(input == 'w')
				{
					move_pointer(y_axis, false);
					point_val -=1;
				}
				if(input == 'k')
				{
					switch(point_val)
					{
						case 0:
							pong();
						break;
						case 1:
							dinorun();
						break;
						case 2:
							tictactoe();
						break;
						case 3:
							closegraph();
							rps();
						break;
					}
				}
					
			}
			
			//hold frame to avoid flicker
			setactivepage(page);
			setvisualpage(1 - page);
			
			//clear screen every loop
			cleardevice();
			
			//background image
			readimagefile("bg.jpg", -10, -10, screenwidth, screenheight);
			
			//background color
			setbkcolor(15);
			
			//menu texts
			menu_display1(screenwidth, screenheight);
			
			//pointer setup
			readimagefile("pointer.jpg", pointer.x_axis, pointer.y_axis, pointer.x_axis+50, pointer.y_axis+50);
			
			//update flicker frame
			page = 1 - page;
			
			//frame hold
			delay(5);
		}
	}
	
	closegraph();
	
	return 0;
}


//=======================================================================================








