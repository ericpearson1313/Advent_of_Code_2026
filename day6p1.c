#include <stdio.h>
#include <string.h>

typedef struct {
	int num_arc;
	int arc[4];
	int num_in, num_out;
	int in[4], out[4];
	int flag;
	int node_num;
} node_struct;


void main( int argc, char **argv ) {
	printf("Day 6 part\n");
	node_struct node[3000];

	// Clear node array
	memset( node, 0, sizeof( node ));

	// Open File
	FILE *fp;
	//fp = fopen("day6_short_puzzle.txt", "r" );
	fp = fopen("day6_puzzle.txt", "r" );

	// Parse each line into the node array

	char c;
	c = fgetc( fp );
	int arc_start, arc_end;
	int val;
	val = 0;
	while ( !feof( fp ) ) {
		//printf("%c", c );
		switch( c ) {
		case'0':case'1':case'2':case '3':case '4':case'5':case'6':case'7':case'8':case'9':
			val = val * 10 + c - '0';
			break;
		case '-' : // start node val
			arc_start = val;
			val = 0;
			break;
		case ',' : // end node val
			arc_end = val;
			val = 0;
			// add arc to node array;
			node[arc_start].arc[node[arc_start].num_arc++] = arc_end  ;
			node[arc_end  ].arc[node[arc_end  ].num_arc++] = arc_start;
			break;
		case '\n' :  // last end node val
			arc_end = val;
			val = 0;
			// add arc to node array;
			node[arc_start].arc[node[arc_start].num_arc++] = arc_end  ;
			node[arc_end  ].arc[node[arc_end  ].num_arc++] = arc_start;
			break;
		default : // ignore??
			val = 0;
			break;
		}
		c = fgetc( fp );
	}
	fclose( fp );
	
	// Find the 4 corners ( num_arc = 2)
	int cidx;
	int corner[4], next_corner[4];
	cidx = 0;
	for( int ii = 0; ii < 3000; ii++ ) 
		if( node[ii].num_arc == 2 ) 
			corner[cidx++] = ii;
	if ( cidx != 4 ) printf("ERROR: shoudl be 4 corners\n");
	printf("%d Corners %d %d %d %d\n", cidx, corner[0], corner[1], corner[2], corner[3] );


	// Loop through stepping the 4 corners inwards, stop when they converge
	int center_found;
	center_found = 0;

	/////////////////////////////////////////////////
	// First step is special as its from the corners
	/////////////////////////////////////////////////

	for( int cc = 0; cc < 4; cc++ ) { // Step thru all corners inwards
		int neigh[2];
		neigh[0] = node[corner[cc]].arc[0];
		neigh[1] = node[corner[cc]].arc[1];
		// from these nodesi whcih will have 3 arcs in special cae, ignore current corner
		for( int ii = 0; ii < 3; ii++ ) { // step thru 3 arcs of neigh 0A
			for( int jj = 0; jj < 3; jj++ ) {
				if( node[neigh[0]].arc[ii] != corner[cc] &&
				    node[neigh[0]].arc[ii] == node[neigh[1]].arc[jj] ) {
					next_corner[cc] = node[neigh[0]].arc[ii];
				}
			}
		}
	}

	// Flag the all neighbors of current corners
	for( int cc = 0; cc < 4; cc++ )
		for( int ii = 0; ii < node[corner[cc]].num_arc; ii ++ )
			node[ node[corner[cc]].arc[ii] ].flag = 1;

	// Advance to new corners
	for( int ii = 0 ; ii < 4; ii++ ) 
		corner[ii] = next_corner[ii];

	// Display corners and test for sucess
	printf("Corners %d %d %d %d\n", corner[0], corner[1], corner[2], corner[3] );
	// test if we've inseected
	if( corner[0] == corner[1] && corner[1] == corner[2] && corner[2] == corner[3] ) {
		printf("Day 6 part 1 center node = %d\n", corner[0] );
		center_found = 1;
	}

	// Keep on seachign
	while( !center_found ) {

		// now do the next corners inwards
		for( int cc = 0; cc < 4; cc++ ) { 
			// Find the 2 un-flaged neighbors
			int nnum = 0;
			int neigh[2];
			for( int ii = 0; ii < node[corner[cc]].num_arc; ii++ )
				if( node[ node[corner[cc]].arc[ii] ].flag != 1 ) {
					neigh[nnum++] = node[corner[cc]].arc[ii];
				}
			if( nnum != 2 ) printf("Should be 2 neightbors here\n");
			// from these nodes whcih will have 4 arcs, ignore current corner, one should be shared
			for( int ii = 0; ii < 4; ii++ ) { // step thru 4 arcs of neigh 0
				for( int jj = 0; jj < 4; jj++ ) {
					if( node[neigh[0]].arc[ii] != corner[cc] &&
					    node[neigh[1]].arc[jj] != corner[cc] &&
				    	    node[neigh[0]].arc[ii] == node[neigh[1]].arc[jj] ) {
						next_corner[cc] = node[neigh[0]].arc[ii];
					}
				}
			}
		}
		// Flag the all neighbors of current corners
		for( int cc = 0; cc < 4; cc++ )
			for( int ii = 0; ii < node[corner[cc]].num_arc; ii ++ )
				node[ node[corner[cc]].arc[ii] ].flag = 1;

		// Advance to new corners
		for( int ii = 0 ; ii < 4; ii++ ) 
			corner[ii] = next_corner[ii];
	
		// Display corners and test for sucess
		printf("Corners %d %d %d %d\n", corner[0], corner[1], corner[2], corner[3] );
		// test if we've inseected
		if( corner[0] == corner[1] && corner[1] == corner[2] && corner[2] == corner[3] ) {
			center_found = 1;
			printf("Day 6 part 1 center node = %d\n", corner[0] );
			break;
		}
	}

	// Day 6 part 1 answer
	printf("===> Day 6 part 1 center node = %d <===\n", corner[0] );
	
}
