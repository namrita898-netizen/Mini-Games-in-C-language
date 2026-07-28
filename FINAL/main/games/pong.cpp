#include <graphics.h>
#include <stdio.h>

//================================================== FUNCTIONS =========================================

int main();

int menu_display(int screenwidth, int screenheight)
{
	//text output to screen
	settextstyle(3, HORIZ_DIR, 2);
	setcolor(WHITE);
	outtextxy(screenwidth/2 - 90, screenheight/2 - 125, "Welcome to Pong");
	//player 1 control print
	outtextxy(screenwidth/2 - 220, screenheight/2 - 60, "Player 1 Controls:");
	outtextxy(screenwidth/2 - 220, screenheight/2 - 30, "Press W for Up");
	outtextxy(screenwidth/2 - 220, screenheight/2 -  0,  "Press S for down");
	//player 2 control print
	outtextxy(screenwidth/2 + 50, screenheight/2 - 60, "Player 2 Controls:");
	outtextxy(screenwidth/2 + 50, screenheight/2 - 30, "Press K for Up");
	outtextxy(screenwidth/2 + 50, screenheight/2 -  0,  "Press M for down");
	//further instructions
	setcolor(5);
	outtextxy(screenwidth/2 - 120, screenheight/2 + 50,  "Power Ups Cost 10 Coins");
	setcolor(WHITE);
	outtextxy(screenwidth/2 - 85, screenheight/2 + 100,  "Press Q to Quit.");
	outtextxy(screenwidth/2 - 110, screenheight/2 + 130,  "Press S to Start Game.");
}

void paddle_outputter(int player1[], int player2[], int paddle_width, int paddle_height, int paddle_col)
{
	//printing paddles
	setfillstyle(SOLID_FILL, paddle_col);
	setlinestyle(0, 0, 2);
	//paddle 1
	rectangle(player1[0], player1[1], player1[0] + paddle_width, player1[1] + paddle_height);
	floodfill(player1[0] + 2, player1[1] + 2, WHITE);
	//paddle 2
	rectangle(player2[0], player2[1], player2[0] + paddle_width, player2[1] + paddle_height);
	floodfill(player2[0] + 2, player2[1] + 2, WHITE);
}

void ball_outputter(int ballx, int bally) //game ball output
{
	setfillstyle(SOLID_FILL, RED);
	circle(ballx, bally-2, 10);
	floodfill(ballx-2, bally-2, WHITE);
}

void game_center_line()	//the center line
{
	setlinestyle(3, 0, 2);
	line(325, 0, 325, 600);
}

void score_outputter(int screenwidth, int screenheight, int score[]) //outputting scores
{
	char intstr[4]; //used by itoa for int to str
	settextstyle(3, HORIZ_DIR, 6);
	itoa(score[0], intstr, 10);
	outtextxy(screenwidth/2 - 90, screenheight/2 - 230, intstr);
	itoa(score[1], intstr, 10);
	outtextxy(screenwidth/2 + 50, screenheight/2 - 230, intstr);
}

void collision_checker(int* ballx, int bally, int player1[], int player2[], int paddle_height, int *ballspeedx, int *ballspeedy, int screenheight) //checks for ball collision
{
	//collision with paddle1
	if (*ballx - 30 < player1[0] && *ballx > player1[0])
		if (bally >= player1[1] && bally <= player1[1] + paddle_height)
		{
			*ballx = player1[0] + 26;
			*ballspeedx *= -1;
		}
	//collision with paddle2
	if (*ballx + 30 > player2[0] && *ballx < player2[0])
		if (bally >= player2[1] && bally <= player2[1] + paddle_height)
		{
			*ballx = player2[0] - 26;
			*ballspeedx *= -1;
		}
	//collison with top and bottom
	if (bally + 70 > screenheight || bally - 25 < 0)
		*ballspeedy *= -1;
}

void ball_reseter(int* ballx, int bally, int screenwidth, int* score1, int* score2, int* ballspeedx, int* ballspeedy) //resets ball when out of screen
{
	if (*ballx < -50 || *ballx > screenwidth + 50)
	{
		//score updating by checking ball pos
		if(*ballx < -50)
			*score2 += 1;
		if(*ballx > screenwidth + 50)
			*score1 += 1;
				
		//reseting ball
		*ballx = 325;
		*ballspeedx *= -1;
		*ballspeedy *= -1;
		delay(100);
	}
}

void powerup_displayer(int screenwidth, int screenheight)
{
	
	settextstyle(3, HORIZ_DIR, 2);
	setcolor(RED);
	outtextxy(35 , screenheight/2 + 205,  "Power Ups: ");
	setcolor(WHITE);
	outtextxy(135 , screenheight/2 + 205,  "1- Faster Ball");
	outtextxy(screenwidth/2 - 60 , screenheight/2 + 205,  "2- Theme");
	outtextxy(screenwidth/2 + 35 , screenheight/2 + 205,  "3-Time Freeze");
	outtextxy(screenwidth/2 + 175 , screenheight/2 + 205,  "4- Remove");
}

int pointer=0;
void themechanger(int bkcolors[], int paddlecolors[], int* color, int* paddle_col) //changes color theme pointer
{
	pointer += 1;
	
	if(pointer >= 3)
		pointer = 0;
	
	*color = bkcolors[pointer];
	*paddle_col = paddlecolors[pointer];
	
	
}


int tempx, tempy, set_display = 0;
void powerup_set(int choice, int* ballspeedx, int* ballspeedy, bool* reset, int bkcolors[], int paddlecolors[], int* color, int* paddle_col) //apply power-up
{
	switch (choice)
	{
		case 1: //increasing ball speed
			if(not *reset)
			{
				if(*ballspeedx < 0)
				{
					*ballspeedx = -6;
				}
				else
					*ballspeedx = 6;
				*reset = true;
				set_display = 1;
			}
			break;	
		case 3: //Stops ball
			if(not *reset)
			{
				*ballspeedx = 0;
				*ballspeedy = 0;
				*reset = true;
				set_display = 3;
			}
			break;
		
		case 2:
			themechanger(bkcolors, paddlecolors, color, paddle_col);
			break;
		case 4://Resets everything
			if(*reset)
			{
				if(*ballspeedx == 6)
				{
					*ballspeedx = 4;
				}
				else if(*ballspeedx == -6)
				{
					*ballspeedx = -4;
				}
				else if (tempx < 0 || tempx > 0)
				{
					*ballspeedx = tempx;
					*ballspeedy = tempy;
				}
				set_display = 0;
				*reset = false;
			}
			break;
	}
}


//================================================== MAIN FUNCTION ======================================


int pong()
{
	//------------------------------------variables
	
	
	int gd = DETECT, gm;
	initgraph (&gd, &gm, "");
	//game and game menu
	int run = 0;
	int menu_run = 1;
	char input;
	int screenwidth = 650, screenheight = 500;
	int page = 0;
	int menu_page = 0;
	//ball
   	int ballspeedx = 4, ballspeedy = 2;
   	int ballx = 325, bally = 200;
   	bool ballmove = false;
   	//paddles
   	int paddle_speed = 30;
   	int paddle_width = 10, paddle_height = 70;
   	//paddles control
   	char p1up = 'w', p1down = 's';
   	char p2up = 'k', p2down = 'm';
   	// first term x axis, second is y axis
   	int player1[2] = {30, 150};
	int player2[2] = {600, 150};
	//player 1 and 2 score array
	int score[2] = {0, 0};
	//powerups
	bool reset = false;
	int bkcolors[3] = {7, 12, 3};
	int paddlecolors[3] = {5, 6, 7};
	int color = bkcolors[0];
	int paddle_col = paddlecolors[0]; 
	
	//-----------------------------------game code
	
	
	//while loop for the start menu
	while(menu_run)
	{
		//screen duplicate
		setactivepage(menu_page);
		setvisualpage(1 - menu_page);
		
		//clear screen every loop
		cleardevice();
		
		//background color
		setbkcolor(12);
		
		//input handler
		while (kbhit())
		{
			input = getch();
			//for quiting menu
			if(input == 'q' || input == 'Q')
			{
				menu_run = 0;
				closegraph();
				main();
			}
			//for starting game
			if(input == 's' || input == 'S')
				run = 1;		
		}
		
		//menu display text
		menu_display(screenwidth, screenheight);
		
		//screen duplicate update
		menu_page = 1 - menu_page;
		
		//ball move off
		ballmove = false;
		
		//frame hold
		delay(5);
		
		
		//---------------------game loop start
		
		
		while(run)
		{
			setactivepage(page);
			setvisualpage(1 - page);
			//clear screen every loop
			cleardevice();
			
			//background color
			setbkcolor(color);
			
			//Inputs to the game & movement
			while (kbhit())
			{
				input = getch();
				//quiting
				if (input == 'p' || input == 'P')
					run = 0;
				//paddle 1 inputs
				if (input == p1up)
					if (player1[1] > 0)
						player1[1] -= paddle_speed;
				if (input == p1down)
					if (player1[1] < screenheight - 110)
						player1[1] += paddle_speed;
				//paddle 2 inputs
				if (input == p2up)
					if (player2[1] > 0)
						player2[1] -= paddle_speed;
				if (input == p2down)
					if (player2[1] < screenheight - 110)
						player2[1] += paddle_speed;
				//game start check
				if(input == 'A' || input == 'a')
					ballmove = true;
				//power-ups input
				if(input == '1'){
					powerup_set(1, &ballspeedx, &ballspeedy, &reset, bkcolors, paddlecolors, &color, &paddle_col);
				}
				if(input == '2'){
					powerup_set(2, &ballspeedx, &ballspeedy, &reset, bkcolors, paddlecolors, &color, &paddle_col);
				}
				if(input == '3'){
					powerup_set(3, &ballspeedx, &ballspeedy, &reset, bkcolors, paddlecolors, &color, &paddle_col);
				}
				if(input == '4'){
					powerup_set(4, &ballspeedx, &ballspeedy, &reset, bkcolors, paddlecolors, &color, &paddle_col);
				}
			}

			//the center line
			game_center_line();
			
			//score displayer
			score_outputter(screenwidth, screenheight, score);
			
			//paddle displayer
			paddle_outputter(player1, player2, paddle_width, paddle_height, paddle_col);
			
			//ball displayer
			ball_outputter(ballx, bally);
			
			//ball pos update only when started
			if(ballmove)
			{
				ballx += ballspeedx;
				bally += ballspeedy;
			}
			else
			{
				outtextxy(screenwidth/2 - 220, screenheight/2 + 50,  "Press A to START"); 
			}
			
			//check for collisions
			collision_checker(&ballx, bally, player1, player2, paddle_height, &ballspeedx, &ballspeedy, screenheight);
			
			//reset ball when out of screen
			ball_reseter(&ballx, bally, screenwidth, &score[0], &score[1], &ballspeedx, &ballspeedy);
			
			//Power-up tab display
			if(set_display == 1)
			{
				settextstyle(3, HORIZ_DIR, 2);
				setcolor(5);
				outtextxy(115 , screenheight/2 + 205,  "BALL SPEED INCREASED PRESS 4 TO CANCEL");
				setcolor(WHITE);
			}else if(set_display == 3)
			{
				settextstyle(3, HORIZ_DIR, 2);
				setcolor(5);
				outtextxy(145 , screenheight/2 + 205,  "TIME STOPPED, PRESS 4 WHEN READY");
				setcolor(WHITE);
			}
			else if(set_display == 0)
				powerup_displayer(screenwidth, screenheight);
				
			//temporary cordinates save for powerup
			if (ballspeedx != 0)
			{
				tempx = ballspeedx;
				tempy = ballspeedy;				
			}
			
			page = 1 - page;
			
			//frame hold
			delay(5);
			
		}
	}
	
	closegraph();
	return 0;
}

