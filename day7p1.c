#include <stdio.h>
#include <string.h>

typedef struct {
	int x;
	int y;
} point_struct;

typedef struct {
	char id[20];
	int state; // 0 is unassign, 1 co-or valid, 2 co-or offset ref1, 3 co-or middle of ref1, ref2
	point_struct coord;
	char ref1[20];
	char ref2[20];
} node_struct;

// Global struct
node_struct node[1000];
int nidx;

// Recursive solve
point_struct solve( char *id ) {
	// Find ID in lint
	int idx;
	idx = -1;
	for( int nn = 0; nn < nidx && idx == -1; nn++ ) {
		if( !strcmp( id, node[nn].id ) ) {
			idx = nn;
		}
	}
	if( idx == -1 ) printf("Error %s not found\n", id );
	// decide what to do
	if( node[idx].state == 1 ) { 
		// do nothing, alreayd solved
	} else if( node[idx].state == 2 ) { // ref1 + offset
		point_struct coord;
		coord = solve( node[idx].ref1 );
		coord.x += node[idx].coord.x;
		coord.y += node[idx].coord.y;
		node[idx].state = 1; // marh this as solved if viseted again
		node[idx].coord.x = coord.x;
		node[idx].coord.y = coord.y;
	} else if( node[idx].state == 3 ) { // svg of ref1 and ref2
		point_struct coord1, coord2;
		coord1 = solve( node[idx].ref1 );
		coord2 = solve( node[idx].ref2 );
		node[idx].state = 1; // marh this as solved if viseted again
		node[idx].coord.x = ( coord1.x + coord2.x ) / 2;
		node[idx].coord.y = ( coord1.y + coord2.y ) / 2;
		return( node[idx].coord );
	} else {
		printf("Error, id %s has undefined state %d\n", id, node[idx].state );
		
	}
	return( node[idx].coord );
}
	
		


void main( int argc, char **argv ) {
	printf("Day 6 part\n");

	// Clear node array
	memset( node, 0, sizeof( node ));

	// Open File
	FILE *fp;
	//fp = fopen("day7_short_puzzle.txt", "r" );
	fp = fopen("day7_puzzle.txt", "r" );

	// Parse each line into the node array

	nidx=0;
	int ph=0; // phase 0, is start, 
	int val=0;

	char token[256];
	while ( fscanf( fp, "%255s", token ) == 1  ) { // read tokens separted by whitespace
		if( ph == 0 ) {
			strcpy( node[nidx].id, token );
			ph = 1;
		} else if( ph == 1 ) { // Always is
			if( strcmp( token, "is" ) ) printf("ERR, shoujld be 'is'\n" );
			ph = 2;
		} else if( ph == 2 ) { // is at, between or coord
			if( !strcmp( token, "at" ) ) { // known coord
				node[nidx].state = 1; // Known coord
				ph = 3;
			} else if ( !strcmp( token, "between" ) ) {
				node[nidx].state = 3; // between
				ph = 4;
			} else { // offset
				node[nidx].state = 2;
				sscanf( token, "%d,%d", &(node[nidx].coord.x), &(node[nidx].coord.y) );
				ph = 5;
			}
		} else if( ph == 3 ) { // at coord
			sscanf( token, "%d,%d", &(node[nidx].coord.x), &(node[nidx].coord.y) );
			ph = 0;
			nidx++;
		} else if( ph == 4 ) { // ref1 of between
			strcpy( node[nidx].ref1, token );
			ph = 7;
		} else if( ph == 5 ) { // from
			if( strcmp( token, "from" ) ) printf("ERR, shoujld be 'from'\n" );
			ph = 6;
		} else if( ph == 6 ) { // Ref1 
			strcpy( node[nidx].ref1, token );
			ph = 0;
			nidx++;
		} else if( ph == 7 ) { // and
			if( strcmp( token, "and" ) ) printf("ERR, shoujld be 'and'\n" );
			ph = 8;
		} else if( ph == 8 ) { // ref2
			strcpy( node[nidx].ref2, token );
			ph = 0;
			nidx++;
		}
	}
		
	printf(" Read %d instreucitons\n", nidx );
	fclose( fp );

	for( int ii = 0; ii < nidx; ii++) {
		if( node[ii].state ) {
			printf("[%d] id:(%s) st:%d coord:(%d, %d), ref1:(%s), ref2(%s)\n", 
				ii, node[ii].id, node[ii].state, node[ii].coord.x, node[ii].coord.y, node[ii].ref1, node[ii].ref2 );
		}
	}
	
	// Solve for SHOVEL
	point_struct coord;
	coord = solve( "SHOVEL" );
	printf("Day6 Part 1 SHOVEL = %d,%d\n", coord.x, coord.y );
	
}
