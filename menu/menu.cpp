#include<stdio.h>
#include<graphics.h>

//prints the menu write-up display
void menu_display(int screenwidth, int screenheight)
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
	
	//-----------------------------------game code
	
	while(run)
	{	
		//for inputs to the program
		while(kbhit())
		{
			input = getch();
			
			if(input == 's')
				move_pointer(y_axis, true);
			if(input == 'w')
				move_pointer(y_axis, false);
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
		menu_display(screenwidth, screenheight);
		
		//pointer setup
		readimagefile("pointer.jpg", pointer.x_axis, pointer.y_axis, pointer.x_axis+50, pointer.y_axis+50);
		
		//update flicker frame
		page = 1 - page;
		
		//frame hold
		delay(5);
		
	}
	
	closegraph();
	
	return 0;
}
