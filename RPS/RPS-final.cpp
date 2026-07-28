#include<stdio.h>
#include<graphics.h>
#include<stdlib.h>

//------functons start
int player1_points = 0;
int player2_points = 0;


void menu()
{
	settextstyle(3, 0, 3);
	setcolor(WHITE);
	outtextxy(170, 80, "Welcome to Rock, Paper, Scissors");
	outtextxy(160, 200, "Player 1");
	outtextxy(100, 250, "Press z, x, c to choose ");
	
	outtextxy(400, 200, "Player 2");
	outtextxy(350, 250, "Press b, n, m to choose ");
}


int winner(int player1_choice,int player2_choice){
int round;	
//for(round=1;round<=5;round++){
//	printf(" \n ROUND %d",round);
	
 if(player1_choice==player2_choice){
			  	printf(" \n its a tie");
			  }
			  else if((player1_choice==1 && player2_choice==3)||
			         (player1_choice==2 && player2_choice==1)||
			         (player1_choice==3 && player2_choice==2)){
			         	printf(" \n player 1 wins the round");
			         	player1_points++;
					 }
			  	else{
			  		printf(" \n player 2 wins the round");
			  		player2_points++;
			}

		printf(" \n game complete \n");
		printf(" \n player 1 total points:%d",player1_points);
		printf(" \n player 2 total points:%d",player2_points);
		
		if(player1_points>player2_points){
			printf("\n player 1 wins the game");
		}
		else if(player1_points<player2_points){
			printf("\n player 2 wins the game");	
		}
		else{
			printf("\n its a draw");
		
		}
		
		return 1;
	}





int main()
{
	//------------------------------------variables
	
	
	int gd = DETECT, gm;
	initgraph (&gd, &gm, "");
	//game variables
	bool run = true;
	char input;
	int page = 0;
	int screenwidth = 650, screenheight = 500;
	int player1c = 0, player2c = 0;
	int choosen = 0;
	
	
	//-------------------------------------Game Code
	
	while(run)
	{
		//hold frame to avoid flicker
		setactivepage(page);
		setvisualpage(1 - page);
		
		//clear screen every loop
		cleardevice();
		
		//background color
		setbkcolor(9);
		
		while(kbhit())
		{
			input = getch();
			if (input == 'q')
				run = false;
				
			if(input == 'z')
				player1c = 1;
			if(input == 'x')
				player1c = 2;
			if(input == 'c')
				player1c = 3;
				
			if(input == 'b')
				player2c = 1;
			if(input == 'n')
				player2c = 2;
			if(input == 'm')
				player2c = 3;
		}
		
		if(player1c != 0)
		{
			setcolor(RED);
			outtextxy(110, 300, "player has choosen");
			choosen += 1;
		}
		if(player2c != 0)
		{
			setcolor(RED);
			outtextxy(360, 300, "player has choosen");
			choosen += 1;
		}
		
		if (choosen == 2)
			winner(player1c, player2c);
		
		menu();
		
		//update flicker frame
		page = 1 - page;
		
		//frame hold
		delay(5);
	}
	
	closegraph();
	return 0;
}


