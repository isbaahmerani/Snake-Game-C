#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include <time.h>

int width = 40;
int height = 20;
	
int snakeX;
int snakeY;

int foodX;
int foodY;
	
int direction;
int gameOver;
int score = 0;

int tailX[100], tailY[100];
int nTail = 0;

void setup(){
	snakeX = width / 2;
	snakeY = height / 2;
	
	direction = 0;
	gameOver = 0;
	srand(time(0));
	generateFood();
}

void draw(){
	COORD cursorPosition;
	cursorPosition.X = 0;
	cursorPosition.Y = 0;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
	
	for(int i = 0; i < width + 2; i++){
		printf("#");
	}
	printf("\n");
	
	for(int row = 0; row < height; row++){
		printf("#");
		for(int col = 0; col < width; col++){
			if(row == snakeY && col == snakeX){
				printf("0");
			}
			else if(row == foodY && col == foodX){
				printf("*");
			}
			else{
				int printed = 0;
				for(int k = 0; k < nTail; k++){
					if(tailX[k] == col && tailY[k] == row){
						printf("o");
						printed = 1;
					}
				}
				if(!printed){
					printf(" ");
				}
			}
		}
		printf("#");
		printf("\n");
	}
	
	for(int i = 0; i < width + 2; i++){
		printf("#");
	}
	printf("\n");
	
	printf("Use W A S D to move\n");
	
	printf("Score: %d\n", score);
	
}

void input(){
	if(kbhit()){
		char key = getch();
		
		if(key == 'W' || key == 'w'){
			direction = 1;
		}
		else if(key == 'S' || key == 's'){
			direction = 2;
		}
		else if(key == 'A' || key == 'a'){
			direction = 3;
		}
		else if(key == 'D' || key == 'd'){
			direction = 4;
		}
	}
}

void logic(){
	int prevX = tailX[0];
	int prevY = tailY[0];
	int prev2X, prev2Y;
	tailX[0] = snakeX;
	tailY[0] = snakeY;
	for(int i = 1; i < nTail; i++){
		prev2X = tailX[i];
		prev2Y = tailY[i];
		tailX[i] = prevX;
		tailY[i] = prevY;
		prevX = prev2X;
		prevY = prev2Y;
	}
	
	if(direction == 1){
		snakeY--;
	}
	else if(direction == 2){
		snakeY++;
	}
	else if(direction == 3){
		snakeX--;
	}
	else if(direction == 4){
		snakeX++;
	}
	
	if(snakeX < 0|| snakeX >= width || snakeY < 0|| snakeY >= height){
		gameOver = 1;
	}
	
	if(snakeX == foodX && snakeY == foodY){
		score++;
		nTail++;
		generateFood();
	}
	
	for(int i = 0; i < nTail; i++){
		if(tailX[i] == snakeX && tailY[i] == snakeY){
			gameOver = 1;
		}
	}
}

void generateFood(){
	foodX = rand() % width;
	foodY = rand() % height;
}

int main(){
	printf("=== Welcome to Snake Game ===\n");
	printf("Use WASD to move\n");
	printf("Press any key to start... \n");
	getch();
	system("cls");
	
	setup();
	
	while(!gameOver){
		draw();
		input();
		logic();
		int delay = 200 - (nTail * 5);
		if(delay < 50) delay = 50;
		Sleep(delay);
	}
	
	printf("Game Over! Final Score: %d\n", score);
	printf("Press any key to exit...");
	getch();
	
	return 0;
}
