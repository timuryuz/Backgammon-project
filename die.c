#include "backgammon.h"
#include <stdio.h>
#include <stdlib.h>
int die1, die2; 

int die1_used = FALSE;
int die2_used = FALSE;

int check_bear_off_die(int mover, int from, int to, int die);

int roll_die() //random dice value from 1 to 6
{
	return ((random() % 6) + 1);
}

void print_die() //displays the rolled die values
{
	die1 = roll_die();
	die2 = roll_die();

	printf("Rolling dice:  %d %d\n", die1, die2);
}

int check_die(int mover, int from, int to, int die)
{
	if(to == 0) //specific die check for bear off moves
		return check_bear_off_die(mover, from, to, die);

	if(mover == WHITE) //white moves in a 'negative' direction, and the difference in point must equal the die value, which is the current_die
	{
		if(((from - to) > 0 ) && (abs(from - to) == die))
			return VALID_MOVE;
	}

	if(mover == RED) //red moves in the 'positive' direction
	{
                if(((from - to) < 0 ) && (abs(from - to) == die))
                        return VALID_MOVE;
        }
               
	return INVALID_MOVE;
}

int check_bear_off_die(int mover, int from, int to, int die) //similar to above, but now the difference in point values can be anything up to the value of the current die. 
{
	if(mover == WHITE)
        {
		to = 0;

                if(((from - to) > 0 ) && (abs(from - to) <= die))
                        return VALID_MOVE;
        }

        if(mover == RED)
        {
		to = 25;

                if(((from - to) < 0 ) && (abs(from - to) <= die))
                        return VALID_MOVE;
        }

        return INVALID_MOVE;
}

int get_used_die(int mover, int from, int to)
{
	int can_use_die1 = FALSE;
	int can_use_die2 = FALSE;

	if(from == 0) //specific to entry moves
	{
		if(mover == WHITE)
			from = 25;

		if(mover == RED)
			from = 0;
	}

	if(to == 0) //specific scenario for when a bear off move is possible with both die, it will pick the dice of lesser value.
	{
		if(die1_used == FALSE && check_die(mover, from, to, die1) == VALID_MOVE) //determines which of the dice are usable for this move
		{
			can_use_die1 = TRUE;
		}

		if(die2_used == FALSE && check_die(mover, from, to, die2) == VALID_MOVE)
		{
			can_use_die2 = TRUE;
		}

		if(can_use_die1 && can_use_die2) //if both die are usable, pick the one with lesser value
		{
			if(die1 < die2)
				return die1;
			else
				return die2;
		}

		else if(can_use_die1)
			return die1;

		else if(can_use_die2)
			return die2;
	}	

	if(check_die(mover, from, to, die1) == VALID_MOVE)
		return die1;
	
	if(check_die(mover, from, to, die2) == VALID_MOVE)
			return die2;

	return INVALID_MOVE;
}

void die_usage() //sets the usage of the die to true after it has been used
{
	if(!die1_used && current_die == die1)
		die1_used = TRUE;

	else if(current_die == die2)
		die2_used = TRUE;		
}
