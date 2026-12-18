/* include/day6.c, all the stuff day 6 part 1 and day 6 part 2 have in common:
 * - coordinate struct
 * - PLACEMENT enum
 * - light struct
 * - print_light (debug function)
 * - parse_input_and_build_grid()
 *   - associated helper functions (e.g. find_id_with_coordinate())
 */
#include <day6.c>

/* NOTE(josh): I know this doesn't seem like much code, look at include/day6.c... it has a lot:
 * particularly parse_input_and_build_grid(), it's like most of the work for part 1, but part 2
 * also needs it so I put it in the shared day6 file... */

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);
	
    u32 highest_id;
	light *lights = parse_input_and_build_grid(main_arena, file_contents, filesize, &highest_id);

    /* find righmost, leftmost, uppermost, lowermost coordinates, by scanning light's list */
    i32 right = 0;
    i32 left = 0;
    i32 top = 0;
    i32 bottom = 0;

    u32 light_id;
    for(light_id = 1; light_id <= highest_id; light_id++) {
        if(lights[light_id].coordinates.x > right) { right = lights[light_id].coordinates.x; }
        if(lights[light_id].coordinates.x < left ) { left  = lights[light_id].coordinates.x; }

        if(lights[light_id].coordinates.y > bottom) { bottom = lights[light_id].coordinates.y; }
        if(lights[light_id].coordinates.y < top   ) { top    = lights[light_id].coordinates.y; }
    }
    log_trace("right: %d, left: %d, top: %d, bottom: %d", right, left, top, bottom);

    coordinate center;
    center.x = (right + left) / 2;
    center.y = (bottom + top) / 2;
    log_trace("center: %d, %d", center.x, center.y);
    u32 solution = find_id_with_coordinate(lights, highest_id, center);
    log_info("Solution: %u", solution);
	return(0);
}
