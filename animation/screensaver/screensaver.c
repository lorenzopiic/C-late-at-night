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
#define TIME (useconds_t) 1000

//#define DEBUG
//#define DEBUGTIMES


typedef struct{
    unsigned cols; 
    unsigned rows;
    unsigned pad_x; 
    unsigned pad_y; 
    unsigned size;  
    char * cells; 
}grid_t; 

/**/ 

void init_size(grid_t* grid, struct winsize* ws){
   
   grid-> cols = adjust_size(ws->ws_col);    
   grid-> rows = adjust_size(ws->ws_row);
   
   grid->pad_x = center_grid(grid->cols, ws->ws_col);  
   grid->pad_y = center_grid(grid->rows, ws->ws_row);  
   grid->size =  (grid->cols * grid->rows) + 
                 (grid->pad_y * 2)         + 
                 ((grid->pad_x * 2 + 1) * grid->rows);
 
}

unsigned adjust_size(unsigned size) {
    size -= size >> 2;
    if ((size & 1) == 0 && size > 1)
        size--;
    return size;
}

/*
 I want to use the syscall write();

 To calculate the right amount of space to allocate grid->cells we do: 
 - Of course we have grid->cols * grid-rows 
 - row padding of '\n'
 - cols padding before
 - cols padding after 
 - row padding of '\n'

 'R' is the exact lenght of a ROW: 
  - pad_x * 2 to get the total row padding
  - cols for the effective number of cols in a row of the grid
  - +1 to reserve space for the newline
*/

int init_grid (grid_t* grid){ 
    grid->cells = malloc(grid->size);
    if (grid->cells == NULL) {
        perror("Memory allocation error trying to allocate grid->cells...\n");
        return -1;
    }
    unsigned R = grid->pad_x * 2 + grid->cols + 1;  
    unsigned times = grid->pad_y; 
    for(unsigned i = 0; i<grid->size; i++ ){
        if (i < grid->pad_y ||
            i >= grid->size - grid->pad_y ){
                grid->cells[i] = '\n';
       } else if (i == times + R -1){
            times+= R;
            grid->cells[i] = '\n'; 
       } else if ( i < grid->pad_x + times || 
                i >= grid->cols + grid->pad_x + times){
                grid->cells[i] = ' ';
    } else {   
        grid->cells[i] = DEAD; 
    }
}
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
	0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
0	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n
1	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n
2	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n
3	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n 
4	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n 
5	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
6 	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n 
7	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
8	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
9   - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
10  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
11  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
12	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
13	- - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
14  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
15  - - - - - * * * * * *  *  *  *  *  *  -  -  -  -  -  \n
16	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n
17	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n
18	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n
19	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n
20	- - - - - - - - - - -  -  -  -  -  -  -  -  -  -  -  \n

 */

unsigned center_grid(unsigned G, unsigned T) {
	unsigned padding = (T-G) / 2; 
   	return padding; 	
}

void display_grid (grid_t* grid){
#ifdef DEBUG
  goto SKIPCLEAR;
#endif
char buf[4] = "\033[H";
write(STDOUT_FILENO, buf,3);
SKIPCLEAR:
 write(STDOUT_FILENO, grid->cells, grid->size-1);
}

unsigned count_remainings(grid_t* grid, char state_to_check){
	
	unsigned ret = grid->cols * grid->rows; 
    
	for(int i = 0; i < grid->size; i++){
			if(grid->cells[i] == state_to_check){
				ret--;
			}
	}
        return ret;
}
void randomize_grid(grid_t* grid, char current_state){

     static int times = 0;

     while((count_remainings(grid,current_state)) != 0 ){
		 unsigned x = (rand() % INT_MAX);
		 if(x >= grid-> cols) {
			 x = x % grid->cols;
        } // cols wrap around // 
        unsigned y = (rand() % INT_MAX);
		if(y >= grid->rows){
            y = y % grid->rows;
        } // rows wrap around // 

#ifdef DEBUG
		printf("x = %ld\ny = %ld\nremainings = %d\n",
               x,y,count_remainings(grid,state_to_check));
#endif
		if(times % 100 == 0){
			x = 0;
       }
		unsigned R = grid->pad_x * 2 + grid->cols + 1;   // full line  length, '\n' included
		grid->cells[grid->pad_y + y * R + grid->pad_x + x] = current_state;
        display_grid(grid);
		usleep(TIME);
        times++;
        }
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
 
   int ret = init_grid(&grid);
   if (ret != 1){
    fprintf(stderr,"Error in init_grid()\n\n");
    return 1;
}
   char clear[14] = "\033[H\033[2J\033[3J";
   write(STDOUT_FILENO,clear,11);  
   
   int counter = 0;
   
   char current_state = ALIVE;

  while(counter < 10){
	  randomize_grid(&grid,current_state);
      
	  if(counter % 2 == 0){
		  current_state = ALIVE;
        } else {
          current_state = DEAD;
        }
        counter++;
        write(STDOUT_FILENO,clear,11);  
    }

	
    return 0;
 }

