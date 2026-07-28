#include<stdio.h>
#include<graphics.h>
#include<stdlib.h>

//player struct and global variables
struct player
{
	int height = 80;
	int width = 40;
	int xpos = 100;
	int ypos = 310;
	int speed = 20;	
};
struct player play;

bool jump = false;

void floormark(int** floormarks)
{
	for(int i = 0; i<3; i++)
	{	
		*(*(floormarks) + i) = 100 + (100 * i);
		*(*(floormarks + 1) + i) = 400;
		
		setlinestyle(1, 0, 5);
		setcolor(RED);
		rectangle(*(*(floormarks) + i), *(*(floormarks + 1) + i), *(*(floormarks) + i)+ 50, *(*(floormarks + 1) + i)+50);
	}
}

void floor(int* x1, int* y1, int screenwidth, int screenheight, int gamespeed)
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
	//floor
	int gamespeed = 100;
	int floor1x = 0, floor1y = 350;
	//DMA for floor 3 x 3 array
	int** floormarks = (int**) calloc(2, sizeof(int*));
	for(int i = 0; i < 2; i++)
		floormarks[i] = (int *) calloc(3, sizeof(int));
		
	
	//-------------------------------------Game Code
	
	for(int i = 0; i<3; i++)
	{	
		*(*(floormarks) + i) = 100 + (100 * i);
		*(*(floormarks + 1) + i) = 300;
	}
	
	while(run)
	{
		//hold frame to avoid flicker
		setactivepage(page);
		setvisualpage(1 - page);
		
		//clear screen every loop
		cleardevice();
		
		//background color
		setbkcolor(WHITE);
		
		while(kbhit())
		{
			input = getch();
			if (input == 'a')
				run = false;
			if(input == ' ' && play.ypos == 310)
				jump = true;	
		}
		
		//floor spawn
		floor(&floor1x, &floor1y, screenwidth, screenheight, gamespeed);
		
		//floor mark spawner
		floormark(floormarks);
		
		//player 
		playershow();
		
		//update flicker frame
		page = 1 - page;
		
		//frame hold
		delay(5);
		
		for(int i = 0; i<3; i++)
		{
			for(int j = 0; j < 2; j++)
				printf("%d ", *(*(floormarks+j) + i));
			printf("\n");
		}
		printf("\n");
		
	}
	
	closegraph();
	return 0;
}
