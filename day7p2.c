#include <stdio.h>
#include <string.h>

typedef struct {
	int valid;
	int x;
	int y;
} point_struct;

typedef struct {
	char id[20];
	int solved;
	int state; // 0 is unassign, 1 co-or valid, 2 co-or offset ref1, 3 co-or middle of ref1, ref2 
	point_struct coord;
	char ref1[20];
	char ref2[20];
} node_struct;

// Global struct
node_struct node[5000];
int nidx;

void main( int argc, char **argv ) {
	printf("#Day 6 part 2, just pipe into python3 to use z3 solver\n");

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
				node[nidx].solved = 1;
				ph = 3;
			} else if ( !strcmp( token, "between" ) ) {
				node[nidx].state = 3; // between
				ph = 4;
			} else { // offset
				node[nidx].state = 2;
				sscanf( token, "%d,%d", &(node[nidx].coord.x), &(node[nidx].coord.y) );
				node[nidx].coord.x *= 2; // double to keep thing integer during midpoints
				node[nidx].coord.y *= 2; // double to keep thing integer during midpoints
				node[nidx].coord.valid = 1;
				ph = 5;
			}
		} else if( ph == 3 ) { // at coord
			sscanf( token, "%d,%d", &(node[nidx].coord.x), &(node[nidx].coord.y) );
			node[nidx].coord.x *= 2; // double to keep thing integer during midpoints
			node[nidx].coord.y *= 2; // double to keep thing integer during midpoints
			node[nidx].coord.valid = 1;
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
		
	//printf(" Read %d instreucitons\n", nidx );
	fclose( fp );

	// Dump the variable names (will need to sort and remove dups
	for( int ii = 0; ii < nidx; ii++) {
		if( node[ii].state ) {

			//printf("[%d] id:(%s) st:%d coord:(%d, %d), ref1:(%s), ref2(%s)\n", 
			//	ii, node[ii].id, node[ii].state, node[ii].coord.x, node[ii].coord.y, node[ii].ref1, node[ii].ref2 );
		}
	}
	

	// List of coordinates:
	// will need to sort and remove dups
	//printf("Day7 part2, format for Z3 input\n");
	//printf("\n");
	//printf(">>>>>>>>>>>>>>> CUT <<<<<<<<<<<<<<<<<<<<<\n");
	printf("#!/usr/bin/env python3\n");
	printf("\n");
	printf("from z3 import *\n");
	printf("\n");
	printf("# Unknown integer variables\n");
	for( int ii = 0; ii < nidx; ii++ ) {
		if( node[ii].state ) {
			printf("%s_x, %s_y = Ints(\'%s_x %s_y\')\n", node[ii].id, node[ii].id, node[ii].id, node[ii].id );
			if( node[ii].state > 1 ) 
				printf("%s_x, %s_y = Ints(\'%s_x %s_y\')\n", node[ii].ref1, node[ii].ref1 , node[ii].ref1, node[ii].ref1);
			if( node[ii].state > 2 ) 
				printf("%s_x, %s_y = Ints(\'%s_x %s_y\')\n", node[ii].ref2, node[ii].ref2, node[ii].ref2, node[ii].ref2 );
		}
	}

	// SOlver code
	printf("\n");
	printf("s = Solver()\n");
	printf("\n");

	// Equations
	printf("# Equations\n");
	for( int ii = 0; ii < nidx; ii++ ) {
		if( node[ii].state == 1 ) { // VAR == val 
			printf("s.assert_and_track(%s_x == %d, \"x%d\")\n", node[ii].id, node[ii].coord.x, ii );
			printf("s.assert_and_track(%s_y == %d, \"y%d\")\n", node[ii].id, node[ii].coord.y, ii );
		} else if( node[ii].state == 2 ) { // VAR = REF1 + val
			printf("s.assert_and_track(%s_x == %s_x + %d, \"x%d\")\n", node[ii].id, node[ii].ref1, node[ii].coord.x, ii );
			printf("s.assert_and_track(%s_y == %s_y + %d, \"y%d\")\n", node[ii].id, node[ii].ref1, node[ii].coord.y, ii );
		} else if( node[ii].state == 3 ) { // 2*VAR = REF1 + REF2
			printf("s.assert_and_track(2 * %s_x == %s_x + %s_x, \"x%d\")\n", node[ii].id, node[ii].ref1, node[ii].ref2, ii );
			printf("s.assert_and_track(2 * %s_y == %s_y + %s_y, \"y%d\")\n", node[ii].id, node[ii].ref1, node[ii].ref2, ii );
		}
		printf("\n");
	}

	printf("r = s.check()\n");
	printf("\n");
	printf("if r == sat:\n");
	printf("    m = s.model()\n");
	printf("    print(\"SHOVEL =\", (m[SHOVEL_x].as_long() // 2, m[SHOVEL_y].as_long() // 2))\n");
	printf("    print(\"X =\", (m[X_x].as_long() // 2, m[X_y].as_long() // 2))\n");
	printf("else:\n");
	printf("    print(\"UNSAT\")\n");
	printf("    print(s.unsat_core())\n");
}
