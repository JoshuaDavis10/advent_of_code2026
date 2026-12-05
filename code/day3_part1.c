/* include/day3.c, all the stuff day 3 part 1 and day 3 part 2 have in common:
 * - get_grid_element()
 * - create_grid()
 * - input_filepath
 */
#include <day3.c>

/* does most of the actual work */
u64 check_possible_squares(char *grid, i64 row, i64 column, u64 width)
{
	log_trace("%s - Checking grid element (%lld, %lld)...", __FUNCTION__, row, column);
	i64 elements_right = (width - 1) - row;
	i64 elements_below = (width - 1) - column;
	log_trace("\telements_right: %lld", elements_right);
	log_trace("\telements_below: %lld", elements_below);
	assert(elements_right >= 0);
	assert(elements_below >= 0);
	assert(elements_right < width);
	assert(elements_below < width);

	/* whichever path (to the right or below) has the least elements is how many we want to check 
	 * e.g.: 4x3
	 * #..
	 * ...
	 * ...
	 * ...
	 * when we're checking the '#' in the top left, there's no point in checking that bottom row, bc
	 * there's not a column to match it
	 */
	u64 elements_to_check = (elements_right < elements_below) ? elements_right : elements_below;

	u64 actual_squares = 0;
	u32 mask = 0;
	u64 element;
	for(element = 1; element <= elements_to_check; element++) {
		char right    = get_grid_element(grid, row, column + element, width);
		char diagonal = get_grid_element(grid, row + element, column + element, width);
		char below    = get_grid_element(grid, row + element, column, width);
		mask = (right << 16) | (diagonal << 8) | (below);
		log_debug("\tmask: 0x%.8x", mask);

		/* 0x23 is ascii code for '#' */
		if(mask == 0x00232323)
			actual_squares++;
	}
	
	return(actual_squares);
}

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	/* reads input file, determines width, and strips '\r' '\n' from original file contents */
	u64 width;
	char *grid = create_grid(main_arena, &width);

	/* check every grid element, consider it as top left corner of a potential square,
	 * and try every possible square sidelength, to see if a square is made */
	i64 column, row;
	i64 squares = 0;
	for(row = 0; row < width; row++) {
		for(column = 0; column < width; column++) {
			if(get_grid_element(grid, row, column, width) == '.') { /* skip, can't possibly form a square */ }
			else if(get_grid_element(grid, row, column, width) == '#') {
				u64 actual_squares = check_possible_squares(grid, row, column, width);
				squares += actual_squares;
			}
			else {
				/* malformed input if any of the grids have something other than a '.' or '#' */
				assert(0); 
			}
		}
	}

	log_info("Solution: %llu", squares);

	return(0);
}
