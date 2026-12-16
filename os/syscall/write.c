#include<unistd.h>
#include<stdio.h>

#define ALIVE '*'
#define DEAD  '.'

int main(void) {

	/*
    	char buf  [100] = "Hello World!";
	size_t count = buf[0] / sizeof(buf[0]);	
	fflush(stdout); // Will now print everything in the stdout buffer
	
	// We can use the hex 
	ssize_t bytes_written = write(STDOUT_FILENO, buf, count);
	write(STDOUT_FILENO,"\x0A",2);
*/
/* 0  1  2  3  4  5  6  7  8  9  10
// 1  2  3  4  5  6  7  8  9  10 \n == 11
   12 13 14 15 16 17 18 19 20 21 \n == 22
	 */
	char grid[11 * 11]; 

	for(unsigned i = 0; i<11 * 11; i++){
		grid[i] = DEAD;
		if(i % 11 == 0)
		{
			grid[i] = '\n';
		}
	}
	
	write(STDOUT_FILENO,grid, sizeof(grid));
	write(STDOUT_FILENO,"\x0A",2);
	//fprintf(stdout,"sizeof(grid) is %ld\nsizeof(grid[0]) is %ld\n)",
	//		sizeof(grid),sizeof(grid[0])); 
	return 0; 
}
