#include <stdio.h>

// [n] digit
int b_dig( int val, int n ) { return( val * 10 +  n ); }

// [*n] mult
int b_mul( int val, int n ) { return( val * n ); }

// [/n] div
int b_div( int val, int n ) { return( val / n ); }

// [n->m] substitute
int b_sub( int val, int n, int m ) {
	char num[100], *str;
	int newval;
	sprintf( num, "%d", val );
	str = num;
    	while (*str) {
        	if (*str == (char)('0'+n) )
            		*str = (char)('0'+m);
       		str++;
    	}
	sscanf( num, "%d", &newval);
	return( newval );
}

	

// [oct] octal
int b_oct( int val ) {
	char str[100];
	int dec;
	sprintf( str, "%o", val );
	sscanf( str, "%d", &dec );
	return( dec );
}

// [bksp] del
int b_del( int val ) { return( val / 10 ); }

// Button Functions 1 to 6
int button ( int val, int fn ) {
	int newval;
	switch( fn ) {
	//case 0: newval = b_dig( val, 9 ); break;
	//case 1: newval = b_mul( val, 9 ); break;
	//case 2: newval = b_div( val, 2 ); break;
	//case 3: newval = b_sub( val, 1, 9 ); break;
	//case 4: newval = b_oct( val ); break;
	//case 5: newval = b_del( val ); break;
	case 0: newval = b_oct( val ); break;
	case 1: newval = b_dig( val, 7 ); break;
	case 2: newval = b_sub( val, 0, 5 ); break;
	case 3: newval = b_mul( val, 7 ); break;
	case 4: newval = b_div( val, 3 ); break;
	case 5: newval = b_sub( val, 1, 9 ); break;
	case 6: newval = b_mul( val, 6 ); break;
	case 7: newval = b_del( val ); break;
	case 8: newval = b_dig( val, 1 ); break;
	default: printf("ERROR, unknown funciton\n"); break;
	}
	if( newval > 9999 ) newval = val; // max 4 digits else operation does nothign
	//printf("Button[%d] val %d newval %d\n", fn, val, newval );
	return( newval );
}

void main( int argc, char **argv ) {
	printf("Trial test");
	char list[10000];
	int num_buttons = 9;
	for( int ii = 0; ii < 10000; ii++ ) list[ii] = 0;

	// Zero length
	list[0] = 1;
	// Approach, walkt thrug the lsit, for ecvery non zero apply each funciton.
	// At then end get the tally. if tally is the same as before, then done as no new nubmers wer added

	int tally = 1;
	int newtally = 0;
	while( newtally != tally ) {
		tally = newtally;
		// arcs from all non zero values
		for( int ii = 0; ii < 10000; ii++ ) {
			for( int ff = 0; ff < num_buttons; ff++ ) {
				if( list[ii] == 1 ) {
					list[button( ii, ff )] = 1;
				}
			}
		}
		// New tally
		newtally = 0;
		for( int ii = 0; ii < 10000; ii++ ) {
			if( list[ii] == 1 ) {
				newtally += ii;
			}
		}
	}
	printf("Tally %d\n", tally );
}
