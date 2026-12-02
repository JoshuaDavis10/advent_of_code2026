/* include/day2.c, all the stuff day 2 part 1 and day 2 part 2 have in common:
 * - get_color_index()
 * - get_file_contents()
 * - input_filepath
 * - #include <common.c>
 */
#include <day2.c>

/* 0b111111 */
#define ALL_INSTRUCTIONS_USED_BITMASK 0x3F

static const char *colors_table = "roygbv";

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{

	u64 filesize;
	char *file_contents = get_file_contents(main_arena, &filesize);

	u64 instruction_counts[6] = {0};

	u64 instruction = 0;		
	for( ; instruction < filesize; instruction++) {
		if(file_contents[instruction] == '\n' || file_contents[instruction] == '\r')
			continue; /* ignore \r, \n */
		instruction_counts[get_color_index(file_contents[instruction])]++;
	}

	char current_color = 'r';
	u8 instructions_used_bitmask = 0;
	u64 distance = 0;
	while(instructions_used_bitmask != ALL_INSTRUCTIONS_USED_BITMASK) {

		/* current color is the instruction that will give us the most distance, so use all of them */
		u32 color_index = get_color_index(current_color);
		log_debug("Using all '%c' instructions... (count: %llu)", current_color, instruction_counts[color_index]);
		log_debug("Adding %llu to distance...", instruction_counts[color_index] * 6);
		distance += instruction_counts[color_index] * 6;
		instruction_counts[color_index] = 0;
		instructions_used_bitmask |= 1 << color_index;

		/* find color that has most distance from current color, and still has instructions left */
		u32 color = 0;
		u32 most_distance_color = 6; /* sentinel value */
		u32 most_distance_increment = 0;
		for( ; color < 6; color++) {
			if(instruction_counts[color] == 0) {
				instructions_used_bitmask |= 1 << color;
				continue;
			}
			/* else */
			u32 distance_increment = 0;
			if(color > color_index)
				distance_increment = color - color_index;
			else /* # steps to get back to 'r' + # steps from 'r' to the color */
				distance_increment = 6 - color_index + color; 

			if(distance_increment > most_distance_increment) {
				most_distance_color = color;
				most_distance_increment = distance_increment;
			}
		}

		/* if we didn't pick a color to go to, then all the instructions must have been used */
		if(most_distance_color == 6) {
			assert(instructions_used_bitmask == ALL_INSTRUCTIONS_USED_BITMASK);
			break;
		}

		/* move to the furthest color that still has available instructions, and add that distance */
		instruction_counts[most_distance_color]--;
		current_color = colors_table[most_distance_color];
		log_debug("Selected '%c' as current_color (distance from previous current_color = %u)", current_color, most_distance_increment);
		log_debug("Adding %u to distance...", most_distance_increment);
		distance += most_distance_increment;
	}

	log_info("Solution: %llu", distance);
	return(0);
}
