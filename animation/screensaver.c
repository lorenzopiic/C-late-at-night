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

typedef struct{
	unsigned cols; 
	unsigned rows; 
	char * cells; 
}grid_t; 

	
int init_grid (grid_t* grid){

	grid->cols = GRID_COLS; 
	grid->rows = GRID_ROWS;

	grid->cells = malloc(sizeof(char)* GRID_CELLS);
	if(grid->cells != NULL){	
		for(unsigned i = 0; i<GRID_CELLS; i++){
			grid->cells[i] = ALIVE
		}
	} else {
		perror("Memory Allocation error...\n");
		grid->cells = NULL; 
		free(grid); 
		grid = NULL; 
		return -1; 		
	}
}

void display_grid (grid_t grid){
#ifdef DEBUG
  goto SKIPCLEAR;
#endif
  printf ("\033[H\033[2J\033[3J");
SKIPCLEAR:
  for (unsigned  = 0; y < GRID_ROWS; y++)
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

int main (void) {

	grid_t* gridPtr = malloc(sizeof(*gridPtr));
	
	init_grid(gridPtr); 

	if(gridPtr == NULL){
		return EXIT_FAILURE; 
	}
  
	return 0;
 }
