#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>
#include<limits.h>
#include<sys/ioctl.h>

unsigned get_grid_cols_SIZE(void);
unsigned get_grid_rows_SIZE(void);

#define GRID_COLS ( get_grid_cols_SIZE())
#define GRID_ROWS ( get_grid_rows_SIZE())

#define GRID_CELLS (GRID_COLS * GRID_ROWS)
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

unsigned get_grid_cols_SIZE(void){
	
   	int check= 0; 
 	unsigned ret = 0; 
	
	struct winsize ws; 
	
	check = ioctl(STDIN_FILENO,TIOCGWINSZ,&ws);
	if(check == -1)	{
		fprintf(stderr,"Error occurred calling ioctl...\n"); 
		return -1; 	
	} 
		ret = ws.ws_col; 

 return ret;  
}

unsigned get_grid_rows_SIZE(void){
	
   	int check= 0; 
 	unsigned ret = 0; 
	
	struct winsize ws; 
	
	check = ioctl(STDIN_FILENO,TIOCGWINSZ,&ws);
	if(check == -1)	{
		fprintf(stderr,"Error occurred calling ioctl...\n"); 
		return -1; 	
	} 
		ret = ws.ws_row;  

 return ret;  
}

int init_grid (grid_t* grid){

	grid->cols = GRID_COLS; 
	grid->rows = GRID_ROWS;

	grid->cells = malloc(sizeof(char)* GRID_CELLS);
	if(grid->cells != NULL){	
		for(unsigned i = 0; i<GRID_CELLS; i++){
			grid->cells[i] = ALIVE;
		}
	} else {
		perror("Memory Allocation error...\n");
		grid->cells = NULL; 
		free(grid); 
		grid = NULL; 
		return -1; 		
	}
}

char get_cell_state(char* grid,unsigned x, unsigned y){
	return grid[y * GRID_COLS + x];	
}

void display_grid (grid_t* grid){
#ifdef DEBUG
  goto SKIPCLEAR;
#endif
  printf ("\033[H\033[2J\033[3J");
SKIPCLEAR:
	for(unsigned i = 0; i< GRID_ROWS;i++){
		for(unsigned j = 0; j<GRID_COLS; j++){
			fprintf(stdout,"%c ", get_cell_state(grid->cells,i,j)); 
		}
	}
	printf("\n"); 
}

/*
unsigned count_cells (grid_t grid, char state_to_check) {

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
*/
/*
void randomize_grid (grid_t grid, char* symbols_table) {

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
*/
int main (void) {

	grid_t* gridPtr = malloc(sizeof(*gridPtr));
	
	int retValue = 0; 

	retValue = init_grid(gridPtr);
   
	display_grid(gridPtr);	
	if(retValue == -1){
		return EXIT_FAILURE; 
	}	

	if(gridPtr == NULL){
		return EXIT_FAILURE; 
	}
  
	return 0;
 }
