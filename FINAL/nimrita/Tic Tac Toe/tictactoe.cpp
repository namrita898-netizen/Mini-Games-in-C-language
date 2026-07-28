#include<stdio.h>
char gameboard[3][3]={' ',' ',' ',
		              ' ',' ',' ',
		              ' ',' ',' ',};
bool win = false;	


void displayboard(){
	for(int i=0;i<=2;i++){
		for(int j=0;j<=2;j++){ 
		if(j==2){
			printf("%c",gameboard[i][j]);
		}
		else{
			printf("%c | ",gameboard[i][j]);
	}
	
		}
		printf("\n");
		if(i!=2){
			printf("----------- \n");
			}	
		}	
	}
	
int checkwinner(){
	for(int i=0;i<3;i++){
    if((gameboard[i][0] == 'x' && gameboard[i][1] == 'x' && gameboard[i][2] == 'x') ||
    (gameboard[0][i] == 'x' && gameboard[1][i] == 'x' && gameboard[2][i] == 'x')){
		printf("player 'X' wins ");
		win = true;
		return 1;	
	}
	else if((gameboard[0][0]=='x' && gameboard[1][1]=='x' && gameboard[2][2]=='x') ||
	(gameboard[0][2]=='x' && gameboard[1][1]=='x' && gameboard[2][0]=='x')){
		printf("player 'X' wins");
		win = true;
		return 1;
	}
}
	for(int i=0;i<3;i++){
    if((gameboard[i][0] == 'o' && gameboard[i][1] == 'o' && gameboard[i][2] == 'o') ||
    (gameboard[0][i] == 'o' && gameboard[1][i] == 'o' && gameboard[2][i] == 'o')){ 

		printf("player 'O' wins ");	
		win = true;
		return 1;
	}
	
	else if((gameboard[0][0]=='o' && gameboard[1][1]=='o' && gameboard[2][2]=='o') ||
	(gameboard[0][2]=='o' && gameboard[1][1]=='o' && gameboard[2][0]=='o')){
		printf("player 'O' wins");
		win = true;
		return 1;	
}

}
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

void inputvalues(int count){
	int rows,column;
	scanf("%d",&rows);
	scanf("%d",&column);
	int run = 1;
	while(run==1){
		if((rows<0 || rows>2 ) || (column<0 || column>2) || gameboard[rows][column] !=' ')
		{
		
		printf("invalid number:try again");
		printf("\n");
			scanf("%d",&rows);
	        scanf("%d",&column);
		}
		else{
			run = 0;
		}
	
	 }
	if(count %2==0){
		gameboard[rows][column]='x';
	}
	else{
		gameboard[rows][column]='o';
		
	}
	
}


int main(){
	printf("welcome to the TIC TAC TOE GAME \n");
printf("for player1:'x' \t for player2:'o' \n");

	int count=0;
	
	int run = 1;

	while(run==1){
		
		inputvalues(count);
		displayboard();
		count++;
		checkwinner();
		checktie();
	
		
		if(checkwinner())
			run = 0;
		
				if(checktie())
				run = 0;
			}
			return 0;
			
			}
