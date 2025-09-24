
#include <stdio.h>
#include "backgammon.h"

int the_board_white[BOARD_SIZE+1] = 
  {0, 0, 0, 0, 0, 0, 5, 0, 3, 0, 0, 0, 0, 
      5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2}; 

int the_board_red[BOARD_SIZE+1] =
  {0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 
      0, 0, 0, 0, 3, 0, 5, 0, 0, 0, 0, 0}; 

int the_bar_white = 0;
int the_bar_red = 0;

int num_white = NUM_PIECES;
int num_red = NUM_PIECES;

/******************** board print routines ********************/

void topHalf();
void bottomHalf();

void print_board()
{
        topHalf();
        printf("\n");
        bottomHalf();
	
	printf("  Bar:  White-%d  Red-%d\n", the_bar_white, the_bar_red);
}

int check_board_bounds(int index) //checks if the index, to or from, is within bounds
{
	if(index >= 1 && index <= 24)
		return VALID_MOVE;
	else
		return INVALID_MOVE;
}

void update_board(int mover, int from, int to) //updates the points
{
	if(mover == WHITE)
	{
		if(from == 25) //for entry moves, only update 'to' point 
			the_board_white[to]++;
		
		else if(to == 0) //for bear off, only update 'from' point
                        the_board_white[from]--;

		else //otherwise update both points
		{
			the_board_white[from]--;
			the_board_white[to]++;
		}
	}

	if(mover == RED)
	{
		if(from == 0)
			the_board_red[to]++;
		
		else if(to == 0)
			the_board_red[from]--;
		else
		{
			the_board_red[from]--;
                	the_board_red[to]++;
		}
	}		
}

void topHalf()
{
        int i, point, checkers;

        /*print the top row of numbers*/
        for(i = 13; i < 25; i++)
        {
                if(i == 18)
                        printf("%-3d   ", i);
                else
                        printf("%-3d",  i);
        }
        printf("\n");

        for(i = 0; i < 5; i++)
        {
                for(point = 13; point < 19; point++) /*top left*/
                {
                        checkers = the_board_white[point] + the_board_red[point];

                        if(checkers > 5) /*max checkers on a point is 5*/
                                checkers = 5;

                        if(checkers >= i+1) /*A checker is only printed if the point value is greater than the row number*/
                        {
                                if(the_board_white[point] > 0 && the_board_red[point] > 0)
                                        printf("%-3c", 'E'); /*'E' for error since there can't be both color on the same point*/
                                else
                                {
                                        if(the_board_white[point] > 0)
                                                printf("%-3c", 'W');
                                        else
                                                printf("%-3c", 'R');                               }
                        }
                        else
                                printf("|  "); /*if no checker, print default board character*/
                }
                printf("   ");

                for(point = 19; point < 25; point++) /*top right*/
                {
                        checkers = the_board_white[point] + the_board_red[point];

                        if(checkers > 5)
                                checkers = 5;

                        if(checkers >= i+1)
                        {
                                if(the_board_white[point] > 0 && the_board_red[point] > 0)
                                        printf("%-3c", 'E');
                                else
                                {
                                        if(the_board_white[point] > 0)
                                                printf("%-3c", 'W');
                                        else
                                                printf("%-3c", 'R');
                                }
                        }
                        else
                                printf("|  ");
                }
                printf("\n");
        }
}

void bottomHalf()
{
        int i, point, checkers;

        for(i = 5; i > 0; i--)
        {
                for(point = 12; point > 6; point--) /*bottom left*/
                {
                        checkers = the_board_white[point] + the_board_red[point];

                        if(checkers > 5)
                                checkers = 5;

                        if(checkers >= i) /*i is the minimum stack height since the loop is running backwards compared to the top half*/
                        {
                                if(the_board_white[point] > 0)
                                        printf("%-3c", 'W');
                                else
                                        printf("%-3c", 'R');
                        }
                        else
                                printf("|  ");
                }
                printf("   ");

                for(point = 6; point > 0; point--) /*bottom right*/
                {
                        checkers = the_board_white[point] + the_board_red[point];

                        if(checkers > 5)
                                checkers = 5;

                        if(checkers >= i)
			{
                                if(the_board_white[point] > 0)
                                        printf("%-3c", 'W');
                                else
                                        printf("%-3c", 'R');
                        }
                        else
                                printf("|  ");
                }
                printf("\n");
        }

        for(i = 12; i > 0; i--) /*bottom row numbers*/
        {
                if(i == 7)
                        printf("%-3d   ", i);
                else
                        printf("%-3d",  i);
        }
        printf("\n");
}

