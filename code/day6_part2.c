/* include/day6.c, all the stuff day 6 part 1 and day 6 part 2 have in common:
 * - coordinate struct
 * - PLACEMENT enum
 * - light struct
 * - print_light (debug function)
 * - parse_input_and_build_grid()
 *   - associated helper functions (e.g. find_id_with_coordinate())
 */
#include <day6.c>

/* take input coordinate, and translate it to where it would be if input center were at (0, 0) */
coordinate translate_center(coordinate input, coordinate center)
{
    coordinate result;
    result.x = input.x - center.x;
    result.y = input.y - center.y;
    return(result);
}

b32 coordinates_equal(coordinate one, coordinate two)
{
    if(one.x == two.x && one.y == two.y)
        return(true);

    return(false);
}

enum {
    REFL_NONE,
    REFL_XAXIS,
    REFL_YAXIS,
    REFL_COUNT
};

/* reflect coordinate 'c' based on 'r' (X or Y axis) */
coordinate reflect(coordinate c, i32 r)
{
    coordinate result;
    assert(r < REFL_COUNT && r >= 0);
    if(r == REFL_NONE) { 
        result.x = c.x;
        result.y = c.y;
    } else if(r == REFL_XAXIS) {
        result.x =  c.x;
        result.y = -c.y;
    } else if(r == REFL_YAXIS) {
        result.x = -c.x;
        result.y =  c.y;
    } else { assert(0); }

    return(result);
}

/* return 'c' rotated 90 degrees cockwise */
coordinate rotate(coordinate c)
{
    coordinate result;
    result.x =  c.y; 
    result.y = -c.x;
    return(result);
}

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);
	
    u32 highest_id;
	light *lights = parse_input_and_build_grid(main_arena, file_contents, filesize, &highest_id);

    /* find center - pulled from part 1 code */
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

    /* translate 1, 2, 3 to the coordinate system in which 'center' is at (0, 0) */
    coordinate centered1 = translate_center(lights[1].coordinates, center);
    coordinate centered2 = translate_center(lights[2].coordinates, center);
    coordinate centered3 = translate_center(lights[3].coordinates, center);


    /* from problem statement:
     * ID 1: 47, 30
     * ID 2: 29, 59 
     * ID 3: 56, 35
     */
    /* expected relative differences between 1, 2, 3's positions */
    coordinate expected12 = { 47 - 29, 30 - 59 };
    coordinate expected23 = { 29 - 56, 59 - 35 };
    coordinate expected31 = { 56 - 47, 35 - 30 };
    //coordinate expected12 = { 11 - 10, 20 - 22 };
    //coordinate expected23 = { 10 - 12, 22 - 20 };
    //coordinate expected31 = { 12 - 11, 20 - 20 };

    log_trace("expected12: (%d, %d)", expected12.x, expected12.y);
    log_trace("expected23: (%d, %d)", expected23.x, expected23.y);
    log_trace("expected31: (%d, %d)", expected31.x, expected31.y);
    
    /* try all rotations and the pair of reflections for that rotation and 
     * check if the relative positions match the expected: if so, that's 
     * the correct orientation */
    u32 rotation = 0;
    coordinate rel12;
    coordinate rel23;
    coordinate rel31;

    i32 reflection = REFL_NONE;
    for( ; rotation < 4; rotation++) {
        log_trace("rotation: %u", rotation);
        /* relative differences between 1, 2, 3's positions */
        rel12.x = centered1.x - centered2.x;
        rel12.y = centered1.y - centered2.y;
        rel23.x = centered2.x - centered3.x;
        rel23.y = centered2.y - centered3.y;
        rel31.x = centered3.x - centered1.x;
        rel31.y = centered3.y - centered1.y;

        log_trace("rel12: (%d, %d)", rel12.x, rel12.y);
        log_trace("rel23: (%d, %d)", rel23.x, rel23.y);
        log_trace("rel31: (%d, %d)", rel31.x, rel31.y);

        b32 correct = 
            coordinates_equal(rel12, expected12) &&
            coordinates_equal(rel23, expected23) &&
            coordinates_equal(rel31, expected31);
        if(correct)
            break;

        /* check reflections */

            /* x-axis */
        reflection = REFL_XAXIS;
        log_trace("reflection: %d", reflection);
        centered1 = reflect(centered1, reflection);
        centered2 = reflect(centered2, reflection);
        centered3 = reflect(centered3, reflection);
        log_trace("centered1: (%d, %d)", centered1.x, centered1.y);
        log_trace("centered2: (%d, %d)", centered2.x, centered2.y);
        log_trace("centered3: (%d, %d)", centered3.x, centered3.y);


        rel12.x = centered1.x - centered2.x;
        rel12.y = centered1.y - centered2.y;
        rel23.x = centered2.x - centered3.x;
        rel23.y = centered2.y - centered3.y;
        rel31.x = centered3.x - centered1.x;
        rel31.y = centered3.y - centered1.y;

        log_trace("rel12: (%d, %d)", rel12.x, rel12.y);
        log_trace("rel23: (%d, %d)", rel23.x, rel23.y);
        log_trace("rel31: (%d, %d)", rel31.x, rel31.y);

        correct = 
            coordinates_equal(rel12, expected12) &&
            coordinates_equal(rel23, expected23) &&
            coordinates_equal(rel31, expected31);
        if(correct)
            break;

            /* reflect back */
        centered1 = reflect(centered1, reflection);
        centered2 = reflect(centered2, reflection);
        centered3 = reflect(centered3, reflection);


            /* y-axis */
        reflection = REFL_YAXIS;
        log_trace("reflection: %d", reflection);
        centered1 = reflect(centered1, reflection);
        centered2 = reflect(centered2, reflection);
        centered3 = reflect(centered3, reflection);
        log_trace("centered1: (%d, %d)", centered1.x, centered1.y);
        log_trace("centered2: (%d, %d)", centered2.x, centered2.y);
        log_trace("centered3: (%d, %d)", centered3.x, centered3.y);

        rel12.x = centered1.x - centered2.x;
        rel12.y = centered1.y - centered2.y;
        rel23.x = centered2.x - centered3.x;
        rel23.y = centered2.y - centered3.y;
        rel31.x = centered3.x - centered1.x;
        rel31.y = centered3.y - centered1.y;

        log_trace("rel12: (%d, %d)", rel12.x, rel12.y);
        log_trace("rel23: (%d, %d)", rel23.x, rel23.y);
        log_trace("rel31: (%d, %d)", rel31.x, rel31.y);

        correct = 
            coordinates_equal(rel12, expected12) &&
            coordinates_equal(rel23, expected23) &&
            coordinates_equal(rel31, expected31);
        if(correct)
            break;

            /* reflect back */
        centered1 = reflect(centered1, reflection);
        centered2 = reflect(centered2, reflection);
        centered3 = reflect(centered3, reflection);

        reflection = REFL_NONE;

        /* rotate for next */
            /* 90 degress clockwise */
        centered1 = rotate(centered1);
        centered2 = rotate(centered2);
        centered3 = rotate(centered3);
    }

    log_trace("reflection: %d, rotation: %u", reflection, rotation);
    log_trace("centered1: (%d, %d)", centered1.x, centered1.y);
    log_trace("centered2: (%d, %d)", centered2.x, centered2.y);
    log_trace("centered3: (%d, %d)", centered3.x, centered3.y);

    u32 solution_id = 2026 ;
    //u32 solution_id = 7;

    coordinate solution_coordinate = lights[solution_id].coordinates;
    log_trace("solution_coordinate: %d, %d", solution_coordinate.x, solution_coordinate.y);
    log_trace("center");
    solution_coordinate = translate_center(solution_coordinate, center); 
    log_trace("solution_coordinate: %d, %d", solution_coordinate.x, solution_coordinate.y);

    while(rotation) {
        solution_coordinate = rotate(solution_coordinate);
        log_trace("rotate");
        log_trace("solution_coordinate: %d, %d", solution_coordinate.x, solution_coordinate.y);
        rotation--;
    }
    solution_coordinate = reflect(solution_coordinate, reflection);
    log_trace("reflect");
    log_trace("solution_coordinate: %d, %d", solution_coordinate.x, solution_coordinate.y);

    //coordinate id1_target = {11, 20};
    coordinate id1_target = {47, 30};
    coordinate transform;
    transform.x = id1_target.x - centered1.x;
    transform.y = id1_target.y - centered1.y;
    log_trace("transform: (%d, %d)", transform.x, transform.y);
    solution_coordinate.x = solution_coordinate.x + transform.x;
    solution_coordinate.y = solution_coordinate.y + transform.y;

    log_info("Solution: %d,%d", solution_coordinate.x, solution_coordinate.y);

	return(0);
}
