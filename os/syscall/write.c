#include<unistd.h>
#include<stdio.h>

int main(void) {

    char buf  [100] = "Hello World!";
	size_t count = buf[0] / sizeof(buf[0]);	
	fflush(stdout); // Will now print everything in the stdout buffer
	
	/* We can use the hex*/ 
	ssize_t bytes_written = write(STDOUT_FILENO, buf, count);
	write(STDOUT_FILENO,"\x0A",2);

}
