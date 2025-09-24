#include "backgammon.h"
#include <stdio.h>

int from, to, current_die;
void capture(int mover, int to);
int check_point_entry(int mover, int to);

void make_move() //gets input from the user (from, to)
{
	if(mover == WHITE)
		printf("White's move:  ");

	if(mover == RED)
	        printf("Red's move:  ");

	scanf("%d %d", &from, &to);

        if(from == 0 && to == 0)
        	exit(1);

	current_die = get_used_die(mover, from, to); //figures out which die has been used
}

int check_move(int mover, int from, int to, int die)
{
	if((mover == WHITE && the_bar_white > 0 && from != 0) || (mover == RED && the_bar_red > 0 && from != 0)) //the move should be an entry move if there is at least one checker on the bar
		return INVALID_MOVE;

	if(die1 != die2)
	{	
		if((current_die == die2 && die2_used == TRUE) || (current_die == die1 && die1_used == TRUE))
			return INVALID_MOVE;
	}
	if(from == 0) //recognizes entry move
	{
		if(check_entry_move(mover, from, to, die) == VALID_MOVE)
			return VALID_MOVE;
	}

	if(to == 0) //recognizes bear off move
	{
		if(check_bear_off_move(mover, from, to, die) == VALID_MOVE)
			return VALID_MOVE;
	}

	else if(check_basic_move(mover, from, to, die) == VALID_MOVE)
		return VALID_MOVE;
		
	return INVALID_MOVE;
}

int check_basic_move(int mover, int from, int to, int die)
{
	if(check_board_bounds(from) == VALID_MOVE && check_board_bounds(to) == VALID_MOVE && check_die(mover, from, to, die) == VALID_MOVE && check_point(mover, from, to) == VALID_MOVE) //for a move to be valid, both from and to points must be within the board bounds, the move must match the die, and the 'to' point can't contain more than one of the enemy color.
	{
		if(mover == WHITE) 
		{
			if(the_board_red[to] == 1) //if the "to" point has a checker of the opposing color, the checker is "captured" and sent to the bar
				capture(mover, to);
		}
		if(mover == RED)
		{
                        if(the_board_white[to] == 1)
                                capture(mover, to);
                }
		return VALID_MOVE;
	}
	else
		return INVALID_MOVE;
}
int check_entry_move(int mover, int from, int to, int die)
{
	if(mover == WHITE)
		from = 25; //the white player technically moves from point 25

	if(mover == RED)
		from = 0; //red from 0
	

	if(check_board_bounds(to) == VALID_MOVE && check_die(mover, from, to, die) == VALID_MOVE && check_point_entry(mover, to) == VALID_MOVE)
	{
		if(mover == WHITE) //if the entry move is valid (it passes all checks above), the bar is decremented, and it checks for a possible 'capture'
		{
			the_bar_white--;
			if(the_board_red[to] == 1)
                                capture(mover, to);
		}
	
		if(mover == RED) //same for red
		{
			the_bar_red--;
			 if(the_board_white[to] == 1)
                                capture(mover, to);
		}

		return VALID_MOVE;
	}
}

int check_point_entry(int mover, int to) //check point function specifc to entry moves since the from point does not need to be considered
{
	if(mover == WHITE)
	{
		if(the_board_red[to] > 1)
			return INVALID_MOVE;
	}
	
	if(mover == RED)
	{
		if(the_board_white[to] > 1)
			return INVALID_MOVE;
	}
	
	return VALID_MOVE;
}

int check_bear_off_move(int mover, int from, int to, int die)
{
	int i;
	
	if(current_die == die2 && die2_used == TRUE) 
		return INVALID_MOVE;
	
	if(mover == WHITE)
	{
		if(the_bar_white > 0) //entry move must take priority
			return INVALID_MOVE;
		
		for(i = 24; i > 6; i--) //checks if there are any checkers not in the home quadrant
		{
			if(the_board_white[i] > 0)
				return INVALID_MOVE; //bear off moves can only be done if all checkers are in the home quadrant
		}
	}
		
	if(mover == RED) //same for red
	{	
		if(the_bar_red > 0)
                        return INVALID_MOVE;
		
		for(i = 1; i < 19; i++)
                {
                        if(the_board_red[i] > 0)
                                return INVALID_MOVE;
                }
	}
	
	if(check_board_bounds(from) == VALID_MOVE && check_die(mover, from, to, die) == VALID_MOVE)
	{
		return VALID_MOVE;
	}
}

int check_point(int mover, int from, int to) //checks if there is at least one checker from the original point and not more than one checker of the opposing color on the ending point
{
	if(mover == WHITE)
	{
		if(the_board_red[to] > 1 || the_board_white[from] == 0)
			return INVALID_MOVE;
	}
	if(mover == RED)
	{
		if(the_board_white[to] > 1 || the_board_red[from] == 0)
                        return INVALID_MOVE;
	}
	return VALID_MOVE;	
}

void capture(int mover, int to) //captures a point; sends it to the bar
{
	if(mover == WHITE)
	{
		the_board_red[to]--;
		the_bar_red++;
	}
	if(mover == RED)
	{
		the_board_white[to]--;
		the_bar_white++;
	}	
}
