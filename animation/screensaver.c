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

unsigned get_terminal_cols_SIZE(void){

       int check= 0; 
     unsigned ret = 0; 

    struct winsize ws; 

    check = ioctl(STDIN_FILENO,TIOCGWINSZ,&ws);
    if(check == -1)    {
        fprintf(stderr,"Error occurred calling ioctl...\n"); 
        return -1;     
    } 
        ret = ws.ws_col; 

 return ret;  
}

unsigned get_terminal_rows_SIZE(void){

       int check= 0; 
     unsigned ret = 0; 

    struct winsize ws; 

    check = ioctl(STDIN_FILENO,TIOCGWINSZ,&ws);
    if(check == -1)    {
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
        for(unsigned j = 0; j<GRID_COLS;j++){
            fprintf(stdout,"%c", get_cell_state(grid->cells,i,j)); 
        }
    printf("\n"); 
    }
}

int main (void) {

    grid_t* gridPtr = malloc(sizeof(*gridPtr));
    
    if(gridPtr == NULL) {
        perror("Memory allocation error...\n");
        return EXIT_FAILURE; 
    }
  
 
   
    struct winsize* wsPtr = malloc(sizeof(*wsPtr));
    
    if(wsPtr == NULL) {
        perror("Memory allocation error...\n");     
        return EXIT_FAILURE; 
    }
         


    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, wsPtr) == -1 ||
        wsPtr->ws_col == 0 || wsPtr->ws_row == 0){
            fpritf(stderr,"Error calling ioctl...\n");     
            return EXIT_FAILURE;
    }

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
