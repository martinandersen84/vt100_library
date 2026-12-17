#include "vt100.h"

/*
 * Move the cursor relative to the actual position
 * num = number of positions to move (terminals take 0 as 1)
 * dir = direction to move (use defines ANSI_CUR_UP/ANSI_CUR_DOWN/ANSI_CUR_RIGHT/ANSI_CUR_LEFT,
 *       or ANSI_LINE_DOWN/ANSI_LINE_UP to also go to the beginning of the line)
 */
void moveCursorRelative(int num, char dir){
	printf("\x1B[%u%c", num, dir);
}

/*
 * Move the cursor to anywhere of the screen (1,1 is the top left corner)
 * h = horizontal position (column)
 * v = vertical position (row)
 * The sequence is ESC[row;columnH, so v goes first.
 */
void moveCursorAbsolute(int h, int v){
	printf("\x1B[%u;%uH", v, h);
}

/*
 * Select Graphic Rendition (SGR)
 * Accept 1 value
 */
void SGR1(int val1){
	printf("\x1B[%um", val1);
}

/*
 * Select Graphic Rendition (SGR)
 * Accept 2 values
 */
void SGR2(int val1, int val2){
	printf("\x1B[%u;%um", val1, val2);
}

/*
 * Select Graphic Rendition (SGR)
 * Accept 3 values
 */
void SGR3(int val1, int val2, int val3){
	printf("\x1B[%u;%u;%um", val1, val2, val3);
}

/*
 * Reset attributes, clear screen and go top/left
 */
void ClsScr(void){
	printf(ANSI_RESET_ATTR ANSI_CLS ANSI_HOME);
}

/*
 * Color test, shown on terminal
 */
void ColorTest(void){
	for(int attr = 0; attr < 2; attr++){
		for(int fg = 30; fg < 38; fg++){
			for(int bg = 40; bg < 48; bg++){
				printf("\x1B[%u;%u;%um", attr, fg, bg);	//change color
				printf("%u;%u;%u", attr, fg, bg);		//write color on screen
				printf("\x1B[m ");						//reset values and print space			
			}
			printf("\r\n");								//new line
		}
	}
}