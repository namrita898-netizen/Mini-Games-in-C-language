#include<stdio.h>
#include<stdlib.h>

int main(){ 

printf("welcome to the ROCK Paper Scissors Game \n");
printf("enter your turn:\t 1 for ROCK \t 2 for PAPER \t 3 for SCISSORS \n ");

int usersturn,computersturn;

	while(1){
   printf("enter users turn");
   scanf("%d",&usersturn);

    computersturn = rand()%3+1;  //1 2 3
	
	if(usersturn == 1 && computersturn == 2){
	printf("COMPUTER wins \t paper beats rock \n");
	}
    if(usersturn == 1 && computersturn == 3){
	printf("USER wins \t rock beats scissors \n");
    }
	if(usersturn == 2 && computersturn == 1){
	printf("USER wins \t paper beats rock \n");
   }
	if(usersturn == 3 && computersturn == 1){
	printf("COMPUTER wins \t rock beats scissors \n");
	}
	else if(usersturn == computersturn){
		printf("Its a tie! \n");
		}
		else if(usersturn>3){
			exit(1);
		}
		
		}
			
}
