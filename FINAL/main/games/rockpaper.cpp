#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<conio.h>

int player1_points = 0;
int player2_points = 0;


int putvalue(){
		int value;
	printf(" \n choose: 1 for ROCK \t 2 for paper \t 3 for scissors ");
	scanf("%d",&value);	
	if(value<0 || value>3){
		printf("printf invalid number");
		
	}
	return value;

}

int autocomputervalue(){
	int computervalue;
	srand(time(NULL));
    computervalue = rand()%3+1;	
	printf("%d",computervalue);
	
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
		printf("\n");
		
		return 1;
	}
		
	

int playervsplayer(){
	
	int player1_choice,player2_choice;
	printf(" \n enter player 1 choice ");
	player1_choice = putvalue();
	printf(" \n enter player 2 choice ");
	player2_choice = putvalue();
	winner(player1_choice,player2_choice);
}

int playervscomputer(){
	
	int playerchoice,computerchoice;
	printf("enter player_choice \n");
	playerchoice = putvalue();
	printf("enter computer_choice \n");
	computerchoice = autocomputervalue();
	winner(playerchoice,computerchoice);
	
}

int rps(){
printf(" \t welcome to the ROCK Paper Scissors Game \t \n");
//	printf(" \n ROUND %d",round);
printf(" \t choice 1 for: playervsplayer  \n \t choice 2 for: playervscomputer \t \n");
	int choice;
	printf(" \n enter choice:");
	scanf("%d",&choice);
	for(int round=1;round<=5;round++){
	if(choice==1){
		playervsplayer();
	}
	else if(choice==2){
		 playervscomputer();
	}
	else{
		printf("invalid num \n");
	}	
}
		main();
		return 0;	
}














