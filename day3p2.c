#include <stdio.h>

int main( int argc, char **argv )
{
	FILE *fp;
	fp = fopen( "day3_puzzle.txt", "r" );

	char map[141][141];

	// REad in the map

	char *ptr, c;
	ptr = &(map[0][0]);
	while( !feof( fp ) ) {
		c = fgetc( fp );
		if( c == '.' ) 
			*ptr++ = 0;
		else if( c == '#' )
			*ptr++ = 1;
	}
	
	// Print the map
	for( int y = 0; y < 141; y++ ) {
		for( int x = 0; x < 141; x++ ) 
			printf("%c", ( map[y][x] ) ? '#' : '.' );
		printf("\n");
	}


	// Count the squares
	int count;
	count = 0;
	printf(" count = %d\n", count);
	for( int y = 0; y < 140; y++ ) {
		for( int x = 0; x < 140; x++ ) {
			int max_sq;
			max_sq = 140-x;
			max_sq = ( (140-y) < max_sq ) ? (140-y) : max_sq;
			printf("Search X=%d, y=%d, max size=%d\n", x, y, max_sq);
			for( int size = 1; size <= max_sq; size++ ) 
				for( int rot = 0; rot < size; rot++ )
					if( map[y         ][x     +rot]== 1 && 
				    	    map[y+size-rot][x         ]== 1 && 
				    	    map[y     +rot][x+size    ]== 1 && 
                                            map[y+size    ][x+size-rot]== 1 ) {
						printf("Found X=%d, y=%d, s=%d r=%d\n", x, y, size, rot );
						count++;
				}
		}
	}
		
	printf(" count = %d\n", count);
	return( 0 );
}
