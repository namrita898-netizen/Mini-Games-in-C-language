#include<stdio.h>
#include<graphics.h>
#include<stdlib.h>


int main();

//player struct and global variables
struct player
{
	int height = 80;
	int width = 40;
	int xpos = 100;
	int ypos = 310;
	int speed = 11;	
};

struct player play;

bool jump = false;

int enemyx[3] = {};

bool lost = false;

int score_val = 0;

//------functons start

void enemyxupdate(int i)
{
	enemyx[i] = 650 + 200 * (rand() % 3);
}

void floormark(int** floormarks, int gamespeed)
{
	for(int i = 0; i<3; i++)
	{	
		for(int i = 0; i<3; i++)
			*(*(floormarks) + i) -= gamespeed;
		
		setlinestyle(1, 0, 5);
		setcolor(WHITE);
		rectangle(*(*(floormarks) + i), *(*(floormarks + 1) + i), *(*(floormarks) + i)+ 80, *(*(floormarks + 1) + i) + 20);
		setfillstyle(SOLID_FILL, WHITE);
		floodfill(*(*(floormarks) + i)+5, *(*(floormarks + 1) + i)+5, WHITE);
		
		if(*(*(floormarks) + i)+ 80 < 0)
			*(*(floormarks) + i) = 650;
	}
}

void floor(int* x1, int* y1, int screenwidth, int screenheight, int gamespeed) //road display
{
	setlinestyle(1, 0, 5);
	setcolor(0);
	rectangle(0, 310 + play.height, screenwidth, 310 + play.height);
	setfillstyle(SOLID_FILL, 8);
	floodfill(310 + play.height + 5, 310 + play.height + 5, 0);
}

void playerjump(int height) //RECURSIVEEEE application to jump mechanic
{
	if(jump)
	{
		play.ypos -= play.speed;
		if(play.ypos < 100)
			jump = false;
	}
	else
		if(height < 300)
			play.ypos += play.speed;
}

void playershow() //shows a player rectangle
{
	setlinestyle(1, 0, 5);
	setcolor(RED);
	rectangle(play.xpos, play.ypos, play.xpos+play.width, play.height+ play.ypos);
	setfillstyle(BKSLASH_FILL, 12);
	floodfill(play.xpos + 5, play.ypos + 5, RED);
	
	playerjump(play.ypos); //jump mechanics
}

void enemy(int gamespeed)
{
	for(int i = 0; i < 3; i++)
	{
		enemyx[i] -= (4 * gamespeed);
		
		setcolor(RED);
		rectangle(enemyx[i], 350, enemyx[i] + 30, 350 + 50);
		
		if (enemyx[i] < 0)
			enemyxupdate(i);
		
	}	
}

void collide(int* gamespeed) //checks collision
{
	for(int i = 0; i < 3; i++)
	{
		if(play.xpos + play.width < enemyx[i] + 30 && play.xpos > enemyx[i] - 30)
			if(play.ypos + play.height > 350)
			{
				*gamespeed = 0;
				lost = true;
			}
	}
}

void score() //outputs the score
{
	if(not lost)
		score_val++;
	char intstr[4];
	settextstyle(0, 0, 4);
	setcolor(RED);
	itoa(score_val, intstr, 10);
	outtextxy(500, 20, intstr);
}


void reset(int* gamespeed)
{
	enemyxupdate(0);
	enemyxupdate(1);
	enemyxupdate(2);
	
	*gamespeed = 1;
	
	lost = false;
	score_val = 0;
	
}


int dinorun()
{
	//------------------------------------variables
	
	
	int gd = DETECT, gm;
	initgraph (&gd, &gm, "");
	//game variables
	bool run = true;
	char input;
	int page = 0;
	int screenwidth = 650, screenheight = 500;
	//floor
	int gamespeed = 1;
	int floor1x = 0, floor1y = 350;
	//DMA for floor 3 x 3 array
	int** floormarks = (int**) calloc(2, sizeof(int*));
	for(int i = 0; i < 2; i++)
		floormarks[i] = (int *) calloc(3, sizeof(int));
	for(int i = 0; i<3; i++)//intialize
	{	
		*(*(floormarks) + i) = 100 + (240 * i);
		*(*(floormarks + 1) + i) = 420;
	}
	//enemy
	enemyxupdate(0);
	enemyxupdate(1);
	enemyxupdate(2);
	
	//-------------------------------------Game Code
	
	while(run)
	{
		//hold frame to avoid flicker
		setactivepage(page);
		setvisualpage(1 - page);
		
		//clear screen every loop
		cleardevice();
		
		//background color
		setbkcolor(14);
		
		while(kbhit())
		{
			input = getch();
			if (input == 'q')
			{
				run = false;
				closegraph();
				main();
			}
			if(input == ' ' && play.ypos == 310)
			{
				if(lost)
					reset(&gamespeed);
				jump = true;
			}
		}
		
		//floor spawn
		floor(&floor1x, &floor1y, screenwidth, screenheight, gamespeed);
		
		//floor mark spawner
		floormark(floormarks, gamespeed);
		
		//player 
		playershow();
		
		//enemyspawner
		enemy(gamespeed);
		
		//checkcollision
		collide(&gamespeed);
		
		//score
		score();
		settextstyle(0, 0, 2);
		outtextxy(20, 20, "Press Space to Jump, Q to exit");
		if(lost)
		{
			settextstyle(4, 0, 3);
			outtextxy(50, 200, "Game Over Press space to reset");
		}
		//update flicker frame
		page = 1 - page;
		
		//frame hold
		delay(5);
	}
	
	
	closegraph();
	
	return 0;
}


