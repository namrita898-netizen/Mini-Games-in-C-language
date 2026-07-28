#include<stdio.h>
#include<graphics.h>

//global variables
int main();
char gameboard[3][3]={' ',' ',' ',
		              ' ',' ',' ',
		              ' ',' ',' ',};
bool win = false;	
bool tie = false;
bool scoreupdate = false;
int score1 = 0, score2 = 0;

//prints the menu write-up display
void menu_display3(int screenwidth, int screenheight)
{
	settextstyle(3, HORIZ_DIR, 2);
	setcolor(15);
	outtextxy(screenwidth/2 - 120, screenheight/2 - 150,  "Welcome to Tic Tac Toe");
	outtextxy(screenwidth/2 - 165, screenheight/2 - 80,  "Use W, A, S, D to choose your box");
	outtextxy(screenwidth/2 - 130, screenheight/2 ,  "Press any key to continue...");
}

void board(int screenwidth, int screenheight)
{
	int startx = 100, starty = 50;
	int selheight = 100, selwidth = 100;
	setlinestyle(0, 0, 20);
	setcolor(15);
	//horizontal
	line(startx + 17, starty + selheight + 26, screenwidth - startx - 6, starty + selheight + 26);
	line(startx + 17, starty + selheight*2 + 75, screenwidth - startx - 6, starty + selheight*2 + 75);
	//vertical
	line(startx + selwidth + 46, starty, startx + selwidth + 46, screenheight - starty + 27);
	line(startx + selheight*3-5, starty, startx + selheight*3-5, screenheight - starty + 27);
}

void selectorshow(int selx, int sely, int selwidth, int selheight) //shows the select box
{
	setlinestyle(0, 0, 5);
	setcolor(11);
	rectangle(selx, sely, selx+selwidth-20, sely+selheight-20);
	setfillstyle(SOLID_FILL, 11);
	floodfill(selx+5, sely+5, 11);
}

void marker() //marks x or o respectively on screen
{
	int x, y;
	for(int i = 0; i < 3; i++)
	{
		for(int j = 0; j < 3; j++)
		{
			if(gameboard[i][j] == 'x')
			{
				setlinestyle(0, 0, 20);
				setcolor(9);
				x = 130 + (j * 150);
				y = 60 + (i * 150);
				line(x, y, x + 90, y + 90);
				line(x + 90, y, x, y + 90);
			}
			else if(gameboard[i][j] == 'o')
			{
				setlinestyle(0, 0, 20);
				setcolor(13);
				x = 130 + (j * 150);
				y = 60 + (i * 150);
				circle(x + 40, y + 40, 50);
			}
		}
	}
}

void reset(int* posx, int* posy, int* selx, int* sely, int* count)
{
	for(int i = 0; i < 3; i++)
		for(int j = 0; j < 3; j++)
			gameboard[i][j] = ' ';
	win = false;	
	tie = false;
	*posx = 0;
	*posy = 0;
	*selx = 110;
	*sely = 40;
	*count = 0;
	scoreupdate = false;
}


//------------------------------------------MAIN FUNCTIONS-------------------------------------------
int checkwinner(){
	for(int i=0;i<3;i++){
    if((gameboard[i][0] == 'x' && gameboard[i][1] == 'x' && gameboard[i][2] == 'x') ||
    (gameboard[0][i] == 'x' && gameboard[1][i] == 'x' && gameboard[2][i] == 'x')){
		printf("player 'X' wins ");
		win = true;
		return ('x');	
	}
	else if((gameboard[0][0]=='x' && gameboard[1][1]=='x' && gameboard[2][2]=='x') ||
	(gameboard[0][2]=='x' && gameboard[1][1]=='x' && gameboard[2][0]=='x')){
		printf("player 'X' wins");
		win = true;
		return ('x');
	}
}
	for(int i=0;i<3;i++){
    if((gameboard[i][0] == 'o' && gameboard[i][1] == 'o' && gameboard[i][2] == 'o') ||
    (gameboard[0][i] == 'o' && gameboard[1][i] == 'o' && gameboard[2][i] == 'o')){ 

		printf("player 'O' wins ");	
		win = true;
		return ('o');
	}
	
	else if((gameboard[0][0]=='o' && gameboard[1][1]=='o' && gameboard[2][2]=='o') ||
	(gameboard[0][2]=='o' && gameboard[1][1]=='o' && gameboard[2][0]=='o')){
		printf("player 'O' wins");
		win = true;
		return ('o');	
}}
return 0;
}

int checktie(){
		if((gameboard[0][0] !=' ' && gameboard[0][1] !=' ' && gameboard[0][2] !=' ') && 
			(gameboard[1][0] !=' ' && gameboard[1][1] !=' ' && gameboard[1][2] !=' ') &&
			(gameboard[2][0] !=' ' && gameboard[2][1] !=' ' && gameboard[2][2] !=' ') && not win){
				printf("its a tie!");
				return 1;
		}
		return 0;
}

void inputvalues(int* count, int rows, int column){

	if((rows<0 || rows>2 ) || (column<0 || column>2) || gameboard[rows][column] !=' ')
	{
		printf("invalid number:try again");
		printf("\n");
	}
	else
	{
		if(*count % 2 == 0)
		{
			gameboard[rows][column]='x';
			*count += 1;
		}
		else
		{
			gameboard[rows][column]='o';
			*count += 1;
		}
	}
}


int tictactoe()
{
	//------------------------------------variables
	
	
	int gd = DETECT, gm;
	initgraph (&gd, &gm, "");
	//game variables
	//game
	bool menu_run = true, run = false;
	int screenwidth = 630, screenheight = 470;
	int page = 0, runpage = 0;
	char input;
	//selector
	int selwidth = 140, selheight = 140;
	int selx = 110, sely = 40;
	int posx = 0, posy = 0;
	//Nimrita's variables
	int count=0;
	
	
	//-----------------------------------game code
	
	while(menu_run)
	{	
		//for inputs to the program
		while(kbhit())
		{
			input = getch();
			
			if(input)
				run = true;
		}
		
		//hold frame to avoid flicker
		setactivepage(page);
		setvisualpage(1 - page);
		
		//clear screen every loop
		cleardevice();
	
		//background color
		setbkcolor(9);
		
		//--------------------------------main game
		
		while(run)
		{
			//hold frame to avoid flicker
			setactivepage(runpage);
			setvisualpage(1 - runpage);
			
			//clear screen every loop
			cleardevice();
			
			//for inputs to the program
			while(kbhit())
			{
				input = getch();
				if(input == 's' && sely < 230 && not win)
				{
					sely += 150;
					posx += 1;
				}
				if(input == 'w' && sely > 50 && not win)
				{
					sely -= 150;
					posx -= 1;
				}
				if(input == 'd' && selx < 390 && not win)
				{
					selx += 150;
					posy += 1;
				}
				if(input =='a' && selx > 140 && not win)
				{
					selx -= 150;
					posy -= 1;
				}
				if(input == 'k')
				{
					inputvalues(&count, posx, posy);
					if(win || tie)	
						reset(&posx, &posy, &selx, &sely, &count);
				}
				if(input == 'q')
				{
					closegraph();
					main();
				}
					
			}
			
			//background color
			setbkcolor(10);
			
			//board display
			board(screenwidth, screenheight);
			
			//selectordisplay
			selectorshow(selx, sely, selwidth, selheight);
			
			//shows all markers on board
			marker();
			
			
			//----------main function calls----------
			
			for(int i = 0; i < 3; i++)
			{
				for(int j = 0; j < 3; j++)
					printf("%c ", gameboard[i][j]);
				printf("\n");
			}
		
		
			if(checkwinner() == 'x')
			{
				settextstyle(8, 0, 18);
				setcolor(5);
				outtextxy(60, 200, "Player X wins");
				settextstyle(8, 0, 16);
				outtextxy(100, 260, "Press k to reset");
				if(not scoreupdate)
				{
					score1 += 1;
					scoreupdate = true;
				}
			}
			else if(checkwinner() == 'o')
			{
				settextstyle(8, 0, 18);
				setcolor(5);
				outtextxy(60, 200, "Player O wins");
				settextstyle(8, 0, 16);
				outtextxy(100, 260, "Press k to reset");
				if(not scoreupdate)
				{
					score2 += 1;
					scoreupdate = true;
				}
			}
			
			if(checktie())
			{
				settextstyle(8, 0, 18);
				setcolor(5);
				outtextxy(140, 200, "Its a Tie");
				settextstyle(8, 0, 16);
				outtextxy(120, 260, "Press k to reset");
				tie = true;
			}
			
			//score printer
			char intstr[4]; //used by itoa for int to str
			settextstyle(3, HORIZ_DIR, 7);
			setcolor(WHITE);
			itoa(score1, intstr, 10);
			outtextxy(screenwidth/2 - 290, screenheight/2 - 230, intstr);
			itoa(score2, intstr, 10);
			outtextxy(screenwidth/2 + 260, screenheight/2 - 230, intstr);
			
			
			//update flicker frame
			runpage = 1 - runpage;
			
			//frame hold
			delay(5);
		}
		
		//menu
		menu_display3(screenwidth, screenheight);
		
		//update flicker frame
		page = 1 - page;
		
		//frame hold
		delay(5);
		
	}
	
	closegraph();
	
	return 0;
}
