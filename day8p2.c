#include <stdio.h>
#include <string.h>
#include <math.h>


// Global struct
// Must hold array up to 2*14142136

char array[2*14142136+10000]; // big as needed
char last[14142136];
int array_len;
int step;

void main( int argc, char **argv ) {
	printf("#Day 8 part 2 (and 1, again), patterns\n");

	// Clear node array
	memset( array, 0, sizeof( array ));

	// Setup Puzzle Seed
	strcpy( array, "scqtfwkp" );
	
	// Build array until
	step = 1;
	array_len = 8;
	while( array_len < 2*14142136 ) { // part 1 needs only 1386
		// do the copy
		for( int ii = 0; ii < step; ii++ ) {
			array[array_len+step-ii-1] = array[step+ii-1];
		}
		// Increment array len and step count
		array_len += step++;
	}
	printf("Array len = %d, step = %d \n", array_len, step );
	
	// Get the part 1 answer string to check the string algorithm
	char password[17];
	memcpy( password, array + 1324 -1, 16 );
	password[16] = '\0';
	printf("Day 8 Part 1, Password = [%s]\n", password);

	// Now part 2
	char password2[17];
	password2[16] = '\0';

	// This time its 100000000001324 (10^14+1324)
	// Calculate which step this range is in:
	double offset = 100000000001324.0;
	double tstep = ( -1 + sqrt( 1-64+8*offset ))/2;
	long istep = tstep;
	double step_start, step_end;	

	step_start = 8 + istep*(istep+1)/2; 
	step_end = 8 + (istep+1)*(istep+2)/2; 

	printf("Offset %lf is created after step = %ld where the total length is %lf \n", offset, istep, step_start );

	printf("Step %ld, appends %ld chars onto the string\n", istep+1, istep+1 );

	printf("Before step %ld, the length is %lf, and after %lf \n", istep + 1, step_start, step_end );

	printf("Our offset %ld is %ld chars into the data added during step %ld\n", (long)offset, (long)(offset-step_start), istep+1 );

	printf("Offset %ld is the %ldth char of string appending during step %ld\n", (long)offset, (long)(offset-step_start), istep+1 );

	istep++; // step containing our answer
	for( int ii = 0; ii < istep; ii++ ) {
		last[istep-ii] = array[istep+ii-1];
	}

	memcpy( password2, last + (long)(offset-step_start), 16 );
	printf("Day 8 Part 2, Password2 = [%s]\n", password2);

}
