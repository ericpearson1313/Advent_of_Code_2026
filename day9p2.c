#include <stdio.h>
#include <string.h>

// Global struct
char array[2000][200][200];
int width;
int height;
int aidx;

void array_copy( int dest, int src ) {
	for( int yy = 0; yy < width; yy++ )
		for( int xx = 0; xx < width; xx++ )
			array[dest][yy][xx] = array[src][yy][xx];
}
	

void array_prop( int idx ) {
	// Itterate through array updating empty cells where possible.
	// Continue until no chanages in a full pass
	int changes;
	changes = 1;
	while( changes ) { // Repeat if we made changes 
		changes = 0;
		for( int yy = 0; yy < height; yy++ ) {
			for( int xx = 0; xx < width; xx++ ) {
				if( array[idx][yy][xx] == '.' ) { // can only update empty cells
					int hood[4]; // 0 L, 1 T, 2 R, 3 BA
					// Left
					hood[0] = 0;
					if( xx == 0 ) 
						hood[0] = -1;
					else switch( array[idx][yy][xx-1] ) {
					case '.' : hood[0] = 0; break;
					case '#' : hood[0] = -1; break;
					case '|' : hood[0] = -1; break;
					case '-' : hood[0] = 1; break;
					case 'F' : hood[0] = 1; break;
					case '7' : hood[0] = -1; break;
					case 'L' : hood[0] = 1; break;
					case 'J' : hood[0] = -1; break;
					default  : hood[0] = 0; break;
					}
					// Top
					hood[1] = 0;
					if( yy == 0 ) 
						hood[1] = -1;
					else switch( array[idx][yy-1][xx] ) {
					case '.' : hood[1] = 0; break;
					case '#' : hood[1] = -1; break;
					case '|' : hood[1] = 1; break;
					case '-' : hood[1] = -1; break;
					case 'F' : hood[1] = 1; break;
					case '7' : hood[1] = 1; break;
					case 'L' : hood[1] = -1; break;
					case 'J' : hood[1] = -1; break;
					default  : hood[1] = 0; break;
					}
					// right
					hood[2] = 0;
					if( xx == width - 1 ) 
						hood[2] = -1;
					else switch( array[idx][yy][xx+1] ) {
					case '.' : hood[2] = 0; break;
					case '#' : hood[2] = -1; break;
					case '|' : hood[2] = -1; break;
					case '-' : hood[2] = 1; break;
					case 'F' : hood[2] = -1; break;
					case '7' : hood[2] = 1; break;
					case 'L' : hood[2] = -1; break;
					case 'J' : hood[2] = 1; break;
					default  : hood[2] = 0; break;
					}
					// Bot
					hood[3] = 0;
					if( yy == height - 1) 
						hood[3] = -1;
					else switch( array[idx][yy+1][xx] ) {
					case '.' : hood[3] = 0; break;
					case '#' : hood[3] = -1; break;
					case '|' : hood[3] = 1; break;
					case '-' : hood[3] = -1; break;
					case 'F' : hood[3] = -1; break;
					case '7' : hood[3] = -1; break;
					case 'L' : hood[3] = 1; break;
					case 'J' : hood[3] = 1; break;
					default  : hood[3] = 0; break;
					}
					// Rules
					char new = 0;
					// two blocked neighbours gives answers
					if( hood[0] == -1 && hood[1] == -1 && hood[2] != -1 && hood[3] != -1 ) new = 'F';
					if( hood[0] == -1 && hood[1] != -1 && hood[2] == -1 && hood[3] != -1 ) new = '|';
					if( hood[0] == -1 && hood[1] != -1 && hood[2] != -1 && hood[3] == -1 ) new = 'L';
					if( hood[0] != -1 && hood[1] == -1 && hood[2] == -1 && hood[3] != -1 ) new = '7';
					if( hood[0] != -1 && hood[1] == -1 && hood[2] != -1 && hood[3] == -1 ) new = '-';
					if( hood[0] != -1 && hood[1] != -1 && hood[2] == -1 && hood[3] == -1 ) new = 'J';
					// two connected neighbouurs gives answers
					if( hood[0] ==  1 && hood[1] ==  1 && hood[2] !=  1 && hood[3] !=  1 ) new = 'J';
					if( hood[0] ==  1 && hood[1] !=  1 && hood[2] ==  1 && hood[3] !=  1 ) new = '-';
					if( hood[0] ==  1 && hood[1] !=  1 && hood[2] !=  1 && hood[3] ==  1 ) new = '7';
					if( hood[0] !=  1 && hood[1] ==  1 && hood[2] ==  1 && hood[3] !=  1 ) new = 'L';
					if( hood[0] !=  1 && hood[1] ==  1 && hood[2] !=  1 && hood[3] ==  1 ) new = '|';
					if( hood[0] !=  1 && hood[1] !=  1 && hood[2] ==  1 && hood[3] ==  1 ) new = 'F';

					if( new ) {
						array[idx][yy][xx] = new;
						changes++;
					}
				}
			}
		}
		//printf("==============\n");
		//for( int yy = 0; yy < height; yy++ ) {
		//	for( int xx = 0; xx < width; xx++ ) {
		//		printf("%c", array[idx][yy][xx]);
		//	}
		//	printf("\n");
		//}

	}
}

void main( int argc, char **argv ) {
	printf("#Day 9 part 1, PCB Fixing\n");

	// Clear node array
	memset( array, 0, sizeof( array ));
	width = 0;
	height = 0;

	// Pick a frame for now
	int idx = 39;

	// Open File
	FILE *fp;
	fp = fopen("day9_short_puzzle.txt", "r" );
	//fp = fopen("day9_puzzle.txt", "r" );

	// Parse each line into the node array
	char c;
	c = fgetc( fp );
	int x, y;
	x = 0;
	width = 0;
	height = 0;
	printf("Reading Array\n");
	while( !feof( fp ) ) {
		//printf("%c", c );
		if( c == '\n' ) {
			height++;
			x = 0;
		} else { // assume a valid char
			array[idx][height][x++] = c;
		}
		width = ( x > width ) ? x : width;
		// Get next char
		c = fgetc( fp );
	}
	fclose( fp );

	// Print array

	printf("==============\n");
	printf("Starting Array\n");
	printf("width %d height %d\n", width, height );
	printf("==============\n");
	for( int yy = 0; yy < height; yy++ ) {
		for( int xx = 0; xx < width; xx++ ) {
			printf("%c", array[idx][yy][xx]);
		}
		printf("\n");
	}

	// Itterate through array updating empty cells where possible.
	array_prop( idx ); 
	
	printf("==============\n");
	printf("Final Matrix =\n");
	printf("width %d height %d\n", width, height );
	printf("==============\n");
	for( int yy = 0; yy < height; yy++ ) {
		for( int xx = 0; xx < width; xx++ ) {
			printf("%c", array[idx][yy][xx]);
		}
		printf("\n");
	}

	// Evaluate the array cost
	long cost;
	cost = 0;
	for( int yy = 0; yy < height; yy++ ) {
		for( int xx = 0; xx < width; xx++ ) {
			int cell_cost = 0;
			switch( array[idx][yy][xx] ) {
			case '.' :
			case '#' : cell_cost = 0; break;
			case '|' : cell_cost = 2; break;
			case '-' : cell_cost = 3; break;
			case 'F' : cell_cost = 5; break;
			case '7' : cell_cost = 7; break;
			case 'L' : cell_cost =11; break;
			case 'J' : cell_cost =13; break;
			default  : cell_cost = 0; break;
			}
			cell_cost *=  (1+yy+xx*1000);
			cost += cell_cost;
		}
	}

	printf("Day 9 Part 1, COST = %ld us\n", cost);
}
