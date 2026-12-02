/* include/day2.c, all the stuff day 2 part 1 and day 2 part 2 have in common:
 * - get_color_index()
 * - get_file_contents()
 * - input_filepath
 * - #include <common.c>
 */
#include <day2.c>

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{

	u64 filesize;
	char *file_contents = get_file_contents(main_arena, &filesize);

	u64 instruction = 0;
	u64 distance = 0;
	char current_color = 'r'; /* start @ red */
	for( ; instruction < filesize; instruction++) {
		switch(file_contents[instruction])
		{
			/* these appear at end of file; parse will ignore them */
			case '\r':
			case '\n':
			{
			} break;

			/* colors */
			case 'r': case 'o': case 'y': case 'g': case 'b': case 'v':
			{
				u32 current_color_index     = get_color_index(current_color);
				u32 instruction_color_index = get_color_index(file_contents[instruction]);
				u32 distance_increment = 0;
				if(instruction_color_index > current_color_index)
					distance_increment = instruction_color_index - current_color_index;
				else /* # steps to get back to 'r' + # steps from 'r' to the instruction color */
					distance_increment = 6 - current_color_index + instruction_color_index; 

				log_debug("Current waypoint: %c, Instruction: %c, Distance Increment: %u", current_color, file_contents[instruction], distance_increment);
				current_color = file_contents[instruction];
				distance += distance_increment;
			} break;

			/* any other char encountered is a parse error */
			default:
			{
			} break;
		}
	}

	log_info("Solution: %llu", distance);
	return(0);
}
