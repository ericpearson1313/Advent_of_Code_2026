#include <stdio.h>
#include <math.h>
#include <string.h>

int main( int argc, char **argv )
{
	FILE *fp;
	int sum; // the answer
	//fp = fopen( "day4_short_puzzle.txt", "r" );
	fp = fopen( "day4_puzzle.txt", "r" );
	sum = 0;

	// Loop thru the file and read 1 line at a time
	while( !feof( fp ) ) {

		printf("-----\n");
		// Read a barcode
		char bar_code[32768];
		int bar_len;
		char c;

		bar_len = 0;
		c = fgetc( fp );
		//for( ; !feof( fp ) && c != '\n'; c = fgetc( fp ) ) {
		for( ; !feof( fp ) ; c = fgetc( fp ) ) {
			if( c != '\n' )
			bar_code[bar_len++]  = c;
		} 
		
		if( bar_len != 0 ) {
			bar_code[bar_len] = 0; // terminate the string
			//printf("Barcode = [%s], len = %d\n", bar_code, bar_len );
		}

		// Loop thru instruction lengths, 1 to bar_len
		int inst_len;
		int hit = 0; // Step when we hit
		char inst[32768];
		char inst_master[32768];
		for( inst_len = 1; inst_len < bar_len && hit == 0; inst_len++ ) {

			// Populate constants of inst, as replicate over bar_code, 
			// abort and goto next length if contraction occurs
			
			int valid_len = 1;
			int num_field = inst_len;
			memset( inst_master, '?', sizeof( inst_master ) );
			inst_master[inst_len] = '\0';
			for( int xx = 0; xx < bar_len && valid_len == 1; xx++ ) {
				int inst_idx = xx % inst_len;
				// if not already set, and not ? then set constant
				if( inst_master[inst_idx] == '?' && bar_code[xx] != '?' ) {
					inst_master[inst_idx] = bar_code[xx];
					num_field--;
				// However if already set and a contraction, abort
				} else if( inst_master[inst_idx] != '?' && bar_code[xx] != '?' && inst_master[inst_idx] != bar_code[xx] ) {
					valid_len = 0;
				}
			}
			if( !valid_len ) {
				printf("not inst_len = %d\n", inst_len );
				continue; // next length
			}
			printf("Inst Master, len %d [%s]\n", inst_len, inst_master );

			// Loop through feilds values
			int tot_trials;
			tot_trials = pow( 6.0, num_field );
			for( int trial = 0; trial < tot_trials && hit == 0; trial++ ) {

				// Populate the ? fields
				char alph[6] = "roygbv";
				int val = trial;
				for( int xx = 0; xx < inst_len; xx++ ) {
					if( inst_master[xx] == '?' ) {
						inst[xx] = alph[ val % 6 ];
						val /= 6;
					} else {
						inst[xx] = inst_master[xx];
					}
				}
				inst[inst_len] = '\0';
					
				// Replicate out to bar_len and test for match
				int match = 1;
				for( int xx = 0; xx < bar_len && match == 1; xx++ ) {
					if( bar_code[xx] != '?' && bar_code[xx] != inst[xx%inst_len] )
						match = 0;
				}
				if( match == 1 )
					hit = 1; // found a match
				printf("trial[%d]= [%s] hit %d \n", trial, inst, hit );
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
