

#define NUM_PIECES 15
#define WHITE 1
#define RED 2

#define VALID_MOVE 1
#define INVALID_MOVE 2

#define TRUE 1
#define FALSE 0


/* board definition */
#define BOARD_SIZE 24
extern int the_board_white[BOARD_SIZE+1];
extern int the_board_red[BOARD_SIZE+1];
extern int the_bar_white;
extern int the_bar_red;
extern int num_white;
extern int num_red;

extern int mover;
extern int from;
extern int to;
extern int die1;
extern int die2;
extern int current_die;
extern int die1_used;
extern int die2_used;

/* required functions */
void print_board();
int check_move(int mover, int from, int to, int die);
int check_basic_move(int mover, int from, int to, int die);
int check_entry_move(int mover, int from, int to, int die);
int check_bear_off_move(int mover, int from, int to, int die);
int check_die(int mover, int from, int to, int die);
int check_board_bounds(int index);
int roll_die();
void print_die();
int get_used_die(int mover, int from, int to);
void make_move();
void update_board(int mover, int from, int to);
void die_usage();
