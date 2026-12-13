#include <stdio.h>
#include <windows.h>
#include <time.h>
//#include <conio.h> //???

#define FIELDX 20
#define FIELDY 10
#define BODYCHAR 'o'
#define FIELDCHAR ' '
#define FOODCHAR '*'
#define DELAYFORMULA 150 + (150 - (250*((float)siz/(FIELDX*FIELDY))))
#define QUEUESIZE 6

int siz = 3;
char needsRS = 0;
char field[FIELDY][FIELDX];
char weBeGaming = 1;
int velx = -1;
int vely = 0;
short delay = 0;

struct keyQueue{
	unsigned char lastIndex;
	unsigned char curIndex;
	WORD keyCode[QUEUESIZE];
} inQueue = {0};


short* pl;
void move(int vx, int vy) {
	if (needsRS) {
		//handeling resize
		pl = realloc(pl, ++siz * sizeof(short));
		pl[siz-1] = pl[siz-2];
		delay = DELAYFORMULA;
		needsRS = 0;
	}
	for (int i = siz - 1;i >= 1;i--) {
		//checking wheather the snake larps uroboros
		if (pl[i] == pl[0]) {
			weBeGaming = 0;
			printf("GAME OVER\n");
		}
		pl[i] = pl[i - 1];
	}
	pl[0] = ((pl[0] % FIELDX) + vx) + ((pl[0] / FIELDX) + vy) * FIELDX;
	if((pl[0] % FIELDX == 0 && (pl[1]+1==pl[0])) ||
	   (pl[0] % FIELDX == FIELDX - 1) && (pl[1]-1==pl[0]) ||
	    pl[0] > FIELDY*FIELDX || pl[0] < 0){
		//basically checking for if snake bumped into a wall
		weBeGaming = 0;
		printf("GAME OVER\n");
	}
}

char dirCheck() {
	//defining where snake's head will look
	char retV= ' ';
	if (velx == -1) {
		retV = '<';
	}
	else if (velx == 1) {
		retV = '>';
	}
	else if (vely == 1) {
		retV = 'v';
	}
	else if (vely == -1)
		retV = '^';
	return retV;
}


void fillSn(char ch) {
	for (int i = 0;i <= siz - 1;i++) {
		field[pl[i] / FIELDX][pl[i] % FIELDX] = ch;
	}
	field[pl[0] / FIELDX][pl[0] % FIELDX] = dirCheck();
}


int main() {
	delay = DELAYFORMULA;
	char needsA = 1;
	int ax = -1;
	int ay = -1;
	pl = malloc(sizeof(short) * siz);

	HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
	INPUT_RECORD inBuff[50];
	DWORD cNumRead;

	//-------------setting up cmd and its appearence--------------
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD coord = {0,0};
	{
		DWORD written;
		CONSOLE_SCREEN_BUFFER_INFO csbi;
		CONSOLE_CURSOR_INFO temp;
		GetConsoleCursorInfo(hConsole, &temp);
		temp.bVisible = FALSE;
		SetConsoleCursorInfo(hConsole, &temp);
		GetConsoleScreenBufferInfo(hConsole, &csbi);
		DWORD size = csbi.dwSize.X * csbi.dwSize.Y;
		FillConsoleOutputCharacter(hConsole, ' ', size, coord, &written);
	}
	SetConsoleCursorPosition(hConsole,coord);
	//------------------------------------------------------------

	//-----------drawing the borders-----------
	for(short i = 0; i <= FIELDX+1; i++){
		printf("=");
	}
	for(short i = 0; i < FIELDY; i++){
		puts("");
		for(short i = 0; i < FIELDX+1; i++) printf(" ");
		printf("|");
	}
	puts("");
	for(short i = 0; i <= FIELDX+1; i++){
		printf("=");
	}
	coord.Y = 1; coord.X = 0;	 	
	//------------------------------------------

	srand(time(0));
	//drawing initial snake body
	for (int i = 0;i <= siz - 1; i++) {
		pl[i] = FIELDX/2 + i + FIELDY/2 * FIELDX;
	}

	//filling in the field
	for (int i = 0;i <= FIELDY - 1;i++) {
		for (int k = 0;k <= FIELDX - 1;k++) field[i][k] = FIELDCHAR;
	}

	//main game loop start
	while (weBeGaming) {
		if (siz >= (FIELDX * FIELDY) - 2) {
			printf("\n\nyou won't see this anyway\n");
			weBeGaming = 0;
		}
		//FillConsoleOutputCharacter(hConsole, ' ', size, coord, &written);
		SetConsoleCursorPosition(hConsole, coord);
		fillSn(BODYCHAR);

		//checks if food is eaten
		if (pl[0]/FIELDX == ay && pl[0]%FIELDX == ax) {
			field[ay][ax] = dirCheck();
			needsA = 1;
			needsRS = 1;
		}

		//places new food, while making sure it's not inside the snake
		if (needsA) {
			char appleColided = 0;
			do {
				ax = rand() % FIELDX;
				ay = rand() % FIELDY;
				for (int i = 0;i <= siz - 1;i++) {
					if (ax == pl[i] % FIELDX && ay == pl[i] / FIELDX) {
						appleColided = 1;
						break;
					}
					else appleColided = 0;
				}
				needsA = 0;
			} while (appleColided);
		}
		field[ay][ax] = FOODCHAR;
		
		//drawing the field and all that's on it (+ left border)
		for (int i = 0;i <= FIELDY - 1;i++) {
			printf("|");
			for (int k = 0;k <= FIELDX - 1;k++) {
				printf("%c", field[i][k]);
			}
			if (i == 3) printf("|       current size: %d\tdelay: %hd", siz, delay);
			puts("");
		}
		puts("");
		Sleep(delay);
		fillSn(FIELDCHAR);

		//keyboard input handler
		DWORD numEvents = 0;
		GetNumberOfConsoleInputEvents(hStdin, &numEvents);
		if(numEvents > 0){	
			ReadConsoleInput(hStdin, inBuff, 50, &cNumRead);
			for(int i = 0; i < numEvents; i++){
				if(inBuff[i].EventType == KEY_EVENT && inBuff[i].Event.KeyEvent.bKeyDown &&
				   inQueue.lastIndex != QUEUESIZE-1){
					inQueue.keyCode[inQueue.lastIndex++] = inBuff[i].Event.KeyEvent.wVirtualKeyCode;
				}
			}
		}
		if(inQueue.curIndex < inQueue.lastIndex){
			switch (inQueue.keyCode[inQueue.curIndex++]) {
			case 'W':
				velx = 0;
				if (vely != 1) {
					vely = -1;
				}
				break;
			case 'S':
				velx = 0;
				if (vely != -1) {
					vely = 1;
				}
				break;
			case 'D':
				vely = 0;
				if (velx != -1) {
					velx = 1;
				}
				break;
			case 'A':
				vely = 0;
				if (velx != 1) {
					velx = -1;
				}
				break;
			}

			if(inQueue.lastIndex <= inQueue.curIndex){
				inQueue.lastIndex = 0; inQueue.curIndex = 0;
			}
		}
		move(velx, vely);
	}
	free(pl);
	return 0;
}