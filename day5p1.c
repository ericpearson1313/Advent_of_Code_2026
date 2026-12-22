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
	//printf("Button[%d] val %d newval %d\n", fn, val, newval );
	return( newval );
}

void main( int argc, char **argv ) {
	printf("Trial test");
	char list[1000];
	int num_buttons = 9;
	for( int ii = 0; ii < 1000; ii++ ) list[ii] = 0;


	int val;
	// Zero length
	list[0] = 1;
	// single length
	for( int ff = 0; ff < num_buttons; ff++ ) {
		val = 0;
		val = button( val, ff );
		printf("fn %d, val %d\n", ff, val );
		list[val] = 1;
	}
	// double lentth
	for( int f1 = 0; f1 < num_buttons; f1++ ) {
		for( int f2 = 0; f2 < num_buttons; f2++ ) {
			val = 0;
			val = button( val, f1 );
			val = button( val, f2 );
			printf("fn %d-%d, val %d\n", f1, f2, val );
			list[val] = 1;
		} 
	}
	// double lentth
	for( int f1 = 0; f1 < num_buttons; f1++ ) {
		for( int f2 = 0; f2 < num_buttons; f2++ ) {
			for( int f3 = 0; f3 < num_buttons; f3++ ) {
			val = 0;
			val = button( val, f1 );
			val = button( val, f2 );
			val = button( val, f3 );
			printf("fn %d-%d-%d, val %d\n", f1, f2, f3, val );
			list[val] = 1;
			}
		} 
	}
	// Dump list of values found
	int total = 0;
	for( int ii = 0; ii < 1000; ii++ ) {
		if( list[ii] == 1 ) {
			total += ii;
			printf("%d ", ii );
		}
	}
	printf( "\n");
	printf(" Total = %d\n", total );
}
