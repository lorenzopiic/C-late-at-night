#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>
#include<limits.h>
#include<sys/ioctl.h>

unsigned get_grid_cols_SIZE(void);
unsigned get_grid_rows_SIZE(void);

unsigned adjust_size(unsigned size);

#define ALIVE '*'
#define DEAD '.'
#define TIME (useconds_t) 10000

//#define DEBUG
//#define DEBUGTIMES

/* The animation works properly with odd numbers */ 
unsigned adjust_size(unsigned size){
    size = size - (size >> 2);

    if((size & 1) == 0){
        size++;
    }
    return size; 
}

typedef struct{
    unsigned cols; 
    unsigned rows;
    unsigned pad_x; 
    unsigned pad_y;  
    char * cells; 
}grid_t; 

void init_size(grid_t* grid, struct winsize* ws){
   grid-> cols = ws->ws_col;    
   grid-> rows = ws->ws_row;  
}
int init_grid (grid_t* grid){

    unsigned grid_cells = grid->cols * grid->rows; 
    grid->cells = malloc(sizeof(char) * grid_cells);
    if(grid->cells != NULL){    
        for(unsigned i = 0; i < grid_cells; i++){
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

char get_cell_state(grid_t* grid,unsigned x, unsigned y){
    return grid->cells[y * grid->cols + x];    
}

void display_grid (grid_t* grid){
#ifdef DEBUG
  goto SKIPCLEAR;
#endif
  printf ("\033[H\033[2J\033[3J");
SKIPCLEAR:
    for(unsigned i = 0; i< grid->rows;i++){
        for(unsigned j = 0; j<grid->cols;j++){
            fprintf(stdout,"%c", get_cell_state(grid,j,i)); 
        }
    printf("\n"); 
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
   init_grid(&grid); 
   display_grid(&grid);    

    return 0;
 }
