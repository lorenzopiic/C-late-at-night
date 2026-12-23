#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>
#include<limits.h>
#include<sys/ioctl.h>
//#include <dbus/dbus.h>       // for dbus_*   
//#include <dbus/dbus-glib.h>  // for dbus_g_*

unsigned get_grid_cols_SIZE(void);
unsigned get_grid_rows_SIZE(void);

unsigned adjust_size(unsigned size);
unsigned center_grid(unsigned G, unsigned T);
#define ALIVE '*'
#define DEAD '.'
#define TIME (useconds_t) 10000

//#define DEBUG
//#define DEBUGTIMES


typedef struct{
    unsigned cols; 
    unsigned rows;
    unsigned pad_x; 
    unsigned pad_y;  
    char * cells; 
}grid_t; 

void init_size(grid_t* grid, struct winsize* ws){
   
   grid-> cols = adjust_size(ws->ws_col);    
   grid-> rows = adjust_size(ws->ws_row);
   
   grid->pad_x = center_grid(grid->cols, ws->ws_col);  
   grid->pad_y = center_grid(grid->rows, ws->ws_row);  
}

unsigned adjust_size(unsigned size) {
    size -= size >> 2;
    if ((size & 1) == 0 && size > 1)
        size--;
    return size;
}

int init_grid (grid_t* grid){
    
    size_t grid_cells = (size_t)grid->cols * grid->rows;
    grid->cells = malloc(grid_cells);
    if (grid->cells == NULL) {
        perror("Memory allocation error...\n");
        return -1;
    }

    memset(grid->cells, ALIVE, grid_cells);
    return 1; 

}

char get_cell_state(grid_t* grid,unsigned x, unsigned y){
    return grid->cells[y * grid->cols + x];    
}

/*
 G = Grid size after passing through adjust_size() that
 	 forces the grid to an odd number 
	 
 T = Terminal size as returned by ioctl() 
 
 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 
 * * * * * * * * * * * 
 
 G is 11
 T is 21

 T - G is 21 - 11 --> 10 
 
 padding is (T-G) / 2 so in this case:
 (21-10) / 2 = 5

 grid interval is [padding, G + padding - 1]
 so grid is [5, 11 + 5 -1 ] --> [5,15]

              1 2 3 4 5 6  7  8  9  10 11
	0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 
0	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  - 
1	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -
2	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  - 
3	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  - 
4	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  - 
5	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  - 
6 	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  - 
7	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
8	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
9   - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
10  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
11  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
12	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
13	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
14  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
15  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -
16	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -
17	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -
18	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -
19	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -
20	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -

 */

unsigned center_grid(unsigned G, unsigned T) {
	unsigned padding = (T-G) / 2; 
   	return padding; 	
}

void display_grid (grid_t* grid){
#ifdef DEBUG
  goto SKIPCLEAR;
#endif
printf ("\033[H\033[2J\033[3J");
SKIPCLEAR:
/*
  unsigned padding = grid->pad_x * 2; 
 
  for(unsigned p = 0; p<grid->pad_y; p++){ printf("\n"); }

    for(unsigned i = 0; i< grid->rows;i++){
        for(unsigned j = 0; j<grid->cols+padding;j++){
			if( j < grid->pad_x || 
			    j > grid->cols + grid->pad_x - 1 ){
				printf(" "); 
			} else  {
				fprintf(stdout,"%c", get_cell_state(grid,j-grid->pad_x,i)); 
        	}
		}
    printf("\n"); 
    }

  for(unsigned p = 0; p<grid->pad_y; p++){ printf("\n"); }

*/
 write(STDOUT_FILENO, grid->cells, grid->rows*grid->cols);
}

int main (void) {

    grid_t grid;     
    struct winsize ws;
    
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 ||
        ws.ws_col == 0 || ws.ws_row == 0){
            fprintf(stderr,"Error calling ioctl...\n");     
            return EXIT_FAILURE;
    }
    
   init_size(&grid,&ws); 
   init_grid(&grid);
   // check for ret value  //  
   display_grid(&grid);    
	
    return 0;
 }
