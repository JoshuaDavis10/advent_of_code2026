/* NOTE(josh): all the code that day3_part1.c and day3_part2.c both use is in this file. */

/* sets up aoc_main as entry point, and provides all the functions that call windows stuff */
#include <common.c>

#define input_filepath "data/day3.txt"

char inline get_grid_element(char *grid, i64 row, i64 column, i64 width)
{
	/* if it is an out of bounds grid element, return a '.', this is useful for day3 part 2. Some
	 * of the rotations it tries, will have out of bounds row/column, and returning a '.' will 
	 * signal to it that that rotation is not a square */
	if(row < 0 || column < 0 || row >= width || column >= width) {
		return('.');
	}
	return(grid[row * width + column]);
}

/* copy original file contents to a new buffer, and strip '\r' and '\n' instances */
char *create_grid(arena *memory, u64 *width)
{
	u64 filesize;
	char *file_contents = get_file_contents(memory, input_filepath, &filesize);

	/* determine width. I will choose to assume that the width and height match,
	 * because this is true for every example input, and my actual input */
	*width = 0;
	char *tmp_fc = file_contents;

	/* on windows, so newlines are "\r\n" */
	while(*tmp_fc++ != '\r') 
		(*width)++;
	log_trace("width: %llu", *width);

	char *grid = push_array(memory, char, (*width) * (*width));
	u64 grid_index = 0;
	for(;;) {
		if(*file_contents == 0)
			break;

		if(*file_contents == '\r' || *file_contents == '\n') { /* skip '\r' and '\n' */}
		else 
			grid[grid_index++] = *file_contents;
		file_contents++;
	}

	return(grid);
}
