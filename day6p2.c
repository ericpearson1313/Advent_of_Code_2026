#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MIN(a,b) ((a) < (b) ? (a) : (b))

typedef struct {
	int num_arc;
	int arc[4];
	int flag;
	int dflag[9];
	int ddist[9];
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
	int max_node;
	max_node = 0;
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
			max_node = ( max_node < arc_start ) ? arc_start : max_node;
			max_node = ( max_node < arc_end   ) ? arc_end   : max_node;
			break;
		case '\n' :  // last end node val
			arc_end = val;
			val = 0;
			// add arc to node array;
			node[arc_start].arc[node[arc_start].num_arc++] = arc_end  ;
			node[arc_end  ].arc[node[arc_end  ].num_arc++] = arc_start;
			max_node = ( max_node < arc_start ) ? arc_start : max_node;
			max_node = ( max_node < arc_end   ) ? arc_end   : max_node;
			break;
		default : // ignore??
			val = 0;
			break;
		}
		c = fgetc( fp );
	}
	fclose( fp );
	printf( "Max node %d \n", max_node );

	// Seed the D1, D2, D3
	node[1].dflag[0]=1;
	node[2].dflag[1]=1;
	node[3].dflag[2]=1;
	// Seed node 2026
	node[4].dflag[3]=1;
	// Seed the corners 71 734 1271 1679
	node[71].dflag[4]=1;
	node[734].dflag[5]=1;
	node[1271].dflag[6]=1;
	node[1679].dflag[7]=1;
	// Seed Center
	node[1594].dflag[8]=1;


	int ndf = 9;
	// Loop through 'enough times' incrementing distantce until full
	for( int rep = 0; rep < 200; rep++ ) {
		printf(".");
		for( int nn = 0; nn < 3000; nn++ ) { // Walk through the array
			for( int df = 0; df < ndf; df++ ) { // for each dflag
				if( node[nn].num_arc ) { //	if( !flag[] ) 
					for( int aa = 0; aa < node[nn].num_arc; aa++ ) { //for each neighbot, 
						if( node[ node[nn].arc[aa] ].dflag[df] ) { //ir dflag set, 
							if( !node[nn].dflag[df] ) {
								node[nn].ddist[df] = node[ node[nn].arc[aa] ].ddist[df] + 1;
								node[nn].dflag[df] = 1; //takes his ddist + 1 and set dflag
								//printf("%d",df);
								if( df == 5 ) printf(" %d ", node[nn].ddist[df] );
								//if( nn == 2026 ) printf("<----2026--%d--<", node[nn].ddist[df] );
							} else if( (node[ node[nn].arc[aa] ].ddist[df] + 1) < node[nn].ddist[df] ) {
								node[nn].ddist[df] = node[ node[nn].arc[aa] ].ddist[df] + 1;
								//printf("%d",df);
								if( df == 5 ) printf(" %d ", node[nn].ddist[df] );
								//if( nn == 2026 ) printf("<----2026--%d--<", node[nn].ddist[df] );
							}
						}
					}
				}
			}
		}
	}
	
	printf("\n");
	int D1, D2, D3;
	int C1, C2, C3, C4, C5;
	int F1;

	C1 = node[1594].ddist[4];
	C2 = node[1594].ddist[5];
	C3 = node[1594].ddist[6];
	C4 = node[1594].ddist[7];
	C5 = node[1594].ddist[8];
	printf("Node[1594] C1 = %d C2 = %d, C3 = %d, C4 = %d\n", C1, C2, C3, C4 );
	
	C1 = node[2026].ddist[4];
	C2 = node[2026].ddist[5];
	C3 = node[2026].ddist[6];
	C4 = node[2026].ddist[7];
	C5 = node[2026].ddist[8];
	printf("Node[2026] C1 = %d C2 = %d, C3 = %d, C4 = %d\n", C1, C2, C3, C4 );
	C1 = node[1].ddist[4];
	C2 = node[1].ddist[5];
	C3 = node[1].ddist[6];
	C4 = node[1].ddist[7];
	C5 = node[1].ddist[8];
	printf("Node[1] C1 = %d C2 = %d, C3 = %d, C4 = %d\n", C1, C2, C3, C4 );
	C1 = node[2].ddist[4];
	C2 = node[2].ddist[5];
	C3 = node[2].ddist[6];
	C4 = node[2].ddist[7];
	C5 = node[2].ddist[8];
	printf("Node[2] C1 = %d C2 = %d, C3 = %d, C4 = %d\n", C1, C2, C3, C4 );
	C1 = node[3].ddist[4];
	C2 = node[3].ddist[5];
	C3 = node[3].ddist[6];
	C4 = node[3].ddist[7];
	C5 = node[3].ddist[8];
	printf("Node[3] C1 = %d C2 = %d, C3 = %d, C4 = %d\n", C1, C2, C3, C4 );

	D1 = node[1].ddist[0];
	D2 = node[1].ddist[1];
	D3 = node[1].ddist[2];
	printf("Node[1] D1 = %d D2 = %d, D3 = %d\n", D1, D2, D3 );

	D1 = node[2].ddist[0];
	D2 = node[2].ddist[1];
	D3 = node[2].ddist[2];
	printf("Node[2] D1 = %d D2 = %d, D3 = %d\n", D1, D2, D3 );

	D1 = node[3].ddist[0];
	D2 = node[3].ddist[1];
	D3 = node[3].ddist[2];
	printf("Node[3] D1 = %d D2 = %d, D3 = %d\n", D1, D2, D3 );

	D1 = node[2026].ddist[0];
	D2 = node[2026].ddist[1];
	D3 = node[2026].ddist[2];
	printf("Node[2026] D1 = %d D2 = %d, D3 = %d\n", D1, D2, D3 );

	// Solve equality equations

	int solve_x = 0;
	int solve_y = 0;

	for( int xx = 0; xx < 100; xx++ ) {
		printf(".");
		for( int yy = 0; yy < 100; yy++ ) {
			if( (abs(xx-47)+abs(yy-30)) == D1 &&
			    (abs(xx-29)+abs(yy-59)) == D2 &&
			    (abs(xx-56)+abs(yy-35)) == D3 ) {
				printf("found %d,%d\n", xx, yy );
				solve_x = xx;
				solve_y = yy;
			}
		}
	}
	printf("\n");
	
	// Day 6 part 1 answer
	printf("===> Day 6 part 2 = [%d,%d] <===\n", solve_x, solve_y );
	
}
