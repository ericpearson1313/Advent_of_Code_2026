#include <stdio.h>
#include <math.h>
#include <string.h>

int main( int argc, char **argv )
{
	FILE *fp;
	int sum; // the answer
	fp = fopen( "day4_puzzle.txt", "r" );
	sum = 0;

	// Loop thru the file and read 1 line at a time
	while( !feof( fp ) ) {

		// Read a barcode
		char bar_code[20];
		int bar_len;
		char c;

		bar_len = 0;
		c = fgetc( fp );
		for( ; !feof( fp ) && c != '\n'; c = fgetc( fp ) ) {
			bar_code[bar_len++]  = c;
		} 
		
		if( bar_len != 0 ) {
			bar_code[bar_len] = 0; // terminate the string
			//printf("Barcode = [%s], len = %d\n", bar_code, bar_len );
		}

		// Loop thru instruction lengths, 1 to bar_len
		int inst_len;
		int hit = 0; // Step when we hit
		char inst[15];
		for( inst_len = 1; inst_len < bar_len && hit == 0; inst_len++ ) {

			// Loop through inst_len ^6 combinations to genrate inst.
			int tot_trials;
			tot_trials = pow( 6.0, inst_len );

			for( int trial = 0; trial < tot_trials && hit == 0; trial++ ) {
				// generate the trail inst string
				char alph[6] = "roygbv";
				int val = trial;
				for( int xx = 0; xx < inst_len; xx++ ) {
					inst[xx] = alph[ val % 6 ];
					val /= 6;
				}
				inst[inst_len] = 0;
				//.printf("inst_len %d, trial %d, trial [%s]\n", inst_len, trial, inst );

				// Replicate the inst len chars to bar_len
				for( int xx = inst_len; xx < bar_len; xx++ ) {
					inst[xx] = inst[xx-inst_len];
				}
				//printf("expanded trial inst [%s]\n", inst );
				inst[bar_len] = 0;
				//.printf("inst_len %d, trial %d, replicated [%s]\n", inst_len, trial, inst );
					
				// Test the trial against the barcode to bar_len
				int match = 1;
				for( int xx = 0; xx < bar_len && match == 1; xx++ ) {
					if( bar_code[xx] != '?' && bar_code[xx] != inst[xx] )
						match = 0;
				}
				if( match == 1 )
					hit = 1; // found a match
					
			}

		// Update sum
		}
		if( hit == 1 ) inst_len--;
		if( bar_len != 0 ) {
			sum += inst_len;
			printf("Barcode = [%s], len = %d, inst_len = %d, hit = [%s] acc sum = %d\n", bar_code, bar_len, inst_len, inst, sum );
		}
	
	// Answer and done
	}
	printf(" Total instructions needed= %d\n", sum);
	fclose( fp );
	return( 0 );
}
