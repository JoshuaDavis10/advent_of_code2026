/* NOTE(josh): all the code that day2_part1.c and day2_part2.c both use is in this file. */

/* sets up aoc_main as entry point, and provides all the functions that call windows stuff */
#include <common.c> /* include/common.c */

/* program should be run from root, either directly via ./bin/<program>.exe or via ./scripts/run.bat <program>, otherwise
 * I suppose this absolute path would not work */
#define input_filepath "data/day2.txt"

/* return a color's index in a waypoint segment */
u32 get_color_index(char color)
{
	switch(color) {
		case 'r': { return(0); } break;
		case 'o': { return(1);} break;
		case 'y': { return(2);} break;
		case 'g': { return(3);} break;
		case 'b': { return(4);} break;
		case 'v': { return(5);} break;
		default: { assert(0); } break;
	}
}
