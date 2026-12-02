#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>
#include<limits.h>
#include<sys/ioctl.h>

#define GRID_COLS ( get_grid_cols_SIZE())
#define GRID_ROWS ( get_grid_rows_SIZE())

#define ALIVE '*'
#define DEAD '.'
#define TIME (useconds_t) 10000


//#define DEBUG
//#define DEBUGTIMES

typedef char grid_t[GRID_COLS][GRID_ROWS];

	
void
init_grid (grid_t grid, char state)
{
  for (unsigned y = 0; y < GRID_ROWS; y++)
    {
      for (unsigned x = 0; x < GRID_COLS; x++)
	{
	  grid[x][y] = state;
	}
    }
}

void
display_grid (grid_t grid)
{
#ifdef DEBUG
  goto SKIPCLEAR;
#endif
#ifdef DEBUGTIMES
  puts("\n"); 
  goto SKIPCLEAR; 
 #endif
  printf ("\033[H\033[2J\033[3J");
SKIPCLEAR:
  for (unsigned y = 0; y < GRID_ROWS; y++)
    {
      for (unsigned x = 0; x < GRID_COLS; x++)
	{
	  if (x == 0)
	    {
	      printf ("\t\t\t\t");
	    }
	  printf ("%c ", grid[x][y]);
	}
      printf ("\n");
    }
}

unsigned
count_cells (grid_t grid, char state_to_check)
{

  unsigned ret = 0;

  for (int y = 0; y < GRID_ROWS; y++)
    {
      for (int x = 0; x < GRID_COLS; x++)
	{
	  if (grid[x][y] == state_to_check)
	    {
	      ret++;
	    }
	}
    }
  return ret;
}

void
randomize_grid (grid_t grid, char* symbols_table)
{

  static int times = 0;
  
  unsigned index = 0; 
  char current_state = '0'; 

  if(times % 2 == 0){
 
  while ((count_cells (grid, DEAD)) > 0)
    {

      unsigned x = (rand () % GRID_COLS);

      unsigned y = (rand () % GRID_ROWS);


#ifdef DEBUG
      printf ("x = %ld\ny = %ld\nremainings = %d\n",
	      x, y, count_remainings (grid));
#endif
    
	  /* if (times % 100 == 0)
	{
	  x = 0;
	}
      else if (times % 200 == 0)
	{
	  y = 0;
	  times = 0;
	}
	*/

      grid[x][y] = current_state;
      display_grid (grid);
      usleep (TIME);

	  index = (rand() % 10); 
	  current_state = symbols_table[index];
	}
  } else {
	
	while ((count_cells (grid, DEAD)) < GRID_CELLS)
    {

      unsigned x = (rand () % GRID_COLS);

      unsigned y = (rand () % GRID_ROWS);

#ifdef DEBUG
      printf ("x = %ld\ny = %ld\nremainings = %d\n",
	      x, y, count_remainings (grid));
#endif
    

      grid[x][y] = DEAD;
      display_grid (grid);
      usleep (TIME);

		}	
   }
 #ifdef DEBUGTIMES
	printf("\n\ntimes = %d \n\n", times); 
#endif
  times++; 
  return;
}

int
main (void)
{
  grid_t buf;

struct winsize* myWindow = malloc(sizeof(*myWindow)); 
  
  if(myWindow == NULL){ return EXIT_FAILURE; }

  int ret = 0; 
 
  ret = ioctl(STDIN_FILENO,TIOCGWINSZ,myWindow); 



#ifdef DEBUG_WINSIZE
  fprintf(stderr,"ret >>> %d\ncurrent_row >>> %d\ncurrent_col >>> %d\n",
		  				ret, myWindow->ws_row, myWindow->ws_col); 
#endif
  /* srand (time (NULL));

  init_grid (buf, DEAD);
  int counter = 0;

  char current_state = '0';
	
  char symbols[10] = {'0','1','2','3','4','5','6','7','8','9'};
	
  while (counter < 10)
    {
      randomize_grid (buf, symbols);	  
      counter++;
    }
*/
  return 0;
 }
