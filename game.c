#include "backgammon.h"
#include <stdio.h>

int mover;

void main()
{
	int status, move_count;

	mover = WHITE; //white starts the game
	
	print_board();

	while(TRUE)
	{
		print_die();
		die1_used = FALSE; //both die have not been used at the beginning of a turn
		die2_used = FALSE;

		do{
			make_move(); //gets input from player (to, from)
			status = check_move(mover, from, to, current_die); //checks the validity of the move

			if(status == INVALID_MOVE)
				printf("Invalid move\n");
			else //if the move is valid, update which die has been used, update and print the board
			{
				die_usage();
				update_board(mover, from, to);
				print_board();
			}

		}while(!die1_used || !die2_used); //a move is not complete until both die have been succesfully used

		if(mover == WHITE) //change turn
		{
			mover = RED;
		}

		else
		{
			mover = WHITE;
		}
	}
	
}

