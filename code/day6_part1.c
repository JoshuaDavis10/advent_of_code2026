/* sets up aoc main as entry point, and provides all the functions that call windows stuff */
#include <common.c>

#define input_filepath "data/day6.txt"

typedef struct {
	i32 x; 
	i32 y; 
} coordinate;

enum {
    PLACEMENT_ABOVE,
    PLACEMENT_BELOW,
    PLACEMENT_LEFT,
    PLACEMENT_RIGHT,
    PLACEMENT_COUNT
};

typedef struct {
	u32 connections[4]; /* 16 bytes */
    u32 placements[PLACEMENT_COUNT]; /* 16 bytes */
	coordinate coordinates; /* 8 bytes */
	u32 connection_count; /* 4 bytes */
	b32 queued; /* 4 bytes */
	b32 placed; /* 4 bytes */
    char padding[12]; /* make it 64-byte aligned: this is completely pointless, 
                         for this type of program lol 
                         but makes me feel good about myself */
} light; /* 52 bytes, less than a cacheline lets go lol */

/* XXX: debug, delete */
void print_light(light *lights, u32 id)
{
	log_trace("%u-%u,%u,%u,%u (connection count: %u)", 
			   id,
		       lights[id].connections[0],
		       lights[id].connections[1],
		       lights[id].connections[2],
		       lights[id].connections[3],
			   lights[id].connection_count);
}

u32 get_light_pair_shared_connection(light *lights, u32 highest_id, u32 id1, u32 id2, u32 other_shared_id)
{
	if(id1 == id2) /* skip matching id's */
		return(0);

	for(u32 id1_conn = 0; id1_conn < lights[id1].connection_count; id1_conn++) 
		for(u32 id2_conn = 0; id2_conn < lights[id2].connection_count; id2_conn++) 
			if(lights[id1].connections[id1_conn] == lights[id2].connections[id2_conn])
				if(lights[id1].connections[id1_conn] != other_shared_id)
					return(lights[id1].connections[id1_conn]);
		
	
	/* no matches */
	return(0);
}

u32 find_id_with_coordinate(light *lights, u32 highest_id, coordinate coord) {
    u32 id = 1;
    for( ; id <= highest_id; id++) {
        if(lights[id].connection_count == 0)
            continue; /* skip ID's that don't exist in the input, basically */
        if(lights[id].coordinates.x == coord.x && lights[id].coordinates.y == coord.y) {
            return(id);
        }
    }
    return(0);
}

void place(light *lights, u32 highest_id, u32 placed, u32 placing, i32 placement) {
    if(lights[placing].placed) 
        return;
    lights[placed].placements[placement] = placing;
    lights[placing].placed = true;

    /* XXX: a hash table that hashes based on coordinates would be cool, but I'm just gonna do a 
     * linear scan here, cuz I am so done with this one, but basically, we have to fill in
     * this light's placement array for every neighbor, and that neighbor's placement array
     * also has to be adjusted now that this one has been placed */
    switch(placement) {
        case PLACEMENT_RIGHT: 
        {
            lights[placing].placements[PLACEMENT_LEFT] = placed;
            lights[placing].coordinates.x = lights[placed].coordinates.x + 1;
            lights[placing].coordinates.y = lights[placed].coordinates.y;

            /* check above, right, and below */
            /* right */
            coordinate coord;
            coord.x = lights[placing].coordinates.x + 1;
            coord.y = lights[placing].coordinates.y;
            u32 right = find_id_with_coordinate(lights, highest_id, coord);
            if(right) { 
                lights[placing].placements[PLACEMENT_RIGHT] = right; 
                lights[right].placements[PLACEMENT_LEFT]    = placing; 
            }
            
            /* above */
            coord.x = lights[placing].coordinates.x;
            coord.y = lights[placing].coordinates.y - 1;
            u32 above = find_id_with_coordinate(lights, highest_id, coord);
            if(above) { 
                lights[placing].placements[PLACEMENT_ABOVE] = above; 
                lights[above].placements[PLACEMENT_BELOW]   = placing; 
            }

            /* below */
            coord.x = lights[placing].coordinates.x;
            coord.y = lights[placing].coordinates.y + 1;
            u32 below = find_id_with_coordinate(lights, highest_id, coord);
            if(below) { 
                lights[placing].placements[PLACEMENT_BELOW] = below; 
                lights[below].placements[PLACEMENT_ABOVE]   = placing; 
            }

        } break;
        case PLACEMENT_ABOVE: 
        {
            lights[placing].placements[PLACEMENT_BELOW] = placed;
            lights[placing].coordinates.x = lights[placed].coordinates.x;
            lights[placing].coordinates.y = lights[placed].coordinates.y - 1;

            /* check above, left, right */
            /* right */
            coordinate coord;
            coord.x = lights[placing].coordinates.x + 1;
            coord.y = lights[placing].coordinates.y;
            u32 right = find_id_with_coordinate(lights, highest_id, coord);
            if(right) { 
                lights[placing].placements[PLACEMENT_RIGHT] = right; 
                lights[right].placements[PLACEMENT_LEFT]    = placing; 
            }

            /* above */
            coord.x = lights[placing].coordinates.x;
            coord.y = lights[placing].coordinates.y - 1;
            u32 above = find_id_with_coordinate(lights, highest_id, coord);
            if(above) { 
                lights[placing].placements[PLACEMENT_ABOVE] = above; 
                lights[above].placements[PLACEMENT_BELOW]   = placing; 
            }
            
            /* left */
            coord.x = lights[placing].coordinates.x - 1;
            coord.y = lights[placing].coordinates.y;
            u32 left = find_id_with_coordinate(lights, highest_id, coord);
            if(left) { 
                lights[placing].placements[PLACEMENT_LEFT] = left; 
                lights[left].placements[PLACEMENT_RIGHT]   = placing; 
            }

        } break;
        case PLACEMENT_LEFT: 
        {
            lights[placing].placements[PLACEMENT_RIGHT] = placed;
            lights[placing].coordinates.x = lights[placed].coordinates.x - 1;
            lights[placing].coordinates.y = lights[placed].coordinates.y;

            /* check above, left, and below */
            /* above */
            coordinate coord;
            coord.x = lights[placing].coordinates.x;
            coord.y = lights[placing].coordinates.y - 1;
            u32 above = find_id_with_coordinate(lights, highest_id, coord);
            if(above) { 
                lights[placing].placements[PLACEMENT_ABOVE] = above; 
                lights[above].placements[PLACEMENT_BELOW]   = placing; 
            }

            /* left */
            coord.x = lights[placing].coordinates.x - 1;
            coord.y = lights[placing].coordinates.y;
            u32 left = find_id_with_coordinate(lights, highest_id, coord);
            if(left) { 
                lights[placing].placements[PLACEMENT_LEFT] = left; 
                lights[left].placements[PLACEMENT_RIGHT]   = placing; 
            }

            /* below */
            coord.x = lights[placing].coordinates.x;
            coord.y = lights[placing].coordinates.y + 1;
            u32 below = find_id_with_coordinate(lights, highest_id, coord);
            if(below) { 
                lights[placing].placements[PLACEMENT_BELOW] = below; 
                lights[below].placements[PLACEMENT_ABOVE]   = placing; 
            }

        } break;
        case PLACEMENT_BELOW: 
        {
            lights[placing].placements[PLACEMENT_ABOVE] = placed;
            lights[placing].coordinates.x = lights[placed].coordinates.x;
            lights[placing].coordinates.y = lights[placed].coordinates.y + 1;

            /* check left, right, and below */
            /* right */
            coordinate coord;
            coord.x = lights[placing].coordinates.x + 1;
            coord.y = lights[placing].coordinates.y;
            u32 right = find_id_with_coordinate(lights, highest_id, coord);
            if(right) { 
                lights[placing].placements[PLACEMENT_RIGHT] = right; 
                lights[right].placements[PLACEMENT_LEFT]    = placing; 
            }
            
            /* left */
            coord.x = lights[placing].coordinates.x - 1;
            coord.y = lights[placing].coordinates.y;
            u32 left = find_id_with_coordinate(lights, highest_id, coord);
            if(left) { 
                lights[placing].placements[PLACEMENT_LEFT] = left; 
                lights[left].placements[PLACEMENT_RIGHT]   = placing; 
            }

            /* below */
            coord.x = lights[placing].coordinates.x;
            coord.y = lights[placing].coordinates.y + 1;
            u32 below = find_id_with_coordinate(lights, highest_id, coord);
            if(below) { 
                lights[placing].placements[PLACEMENT_BELOW] = below; 
                lights[below].placements[PLACEMENT_ABOVE]   = placing; 
            }

        } break;
        default:
        {
            assert(0);
        } break;
    }


    log_trace("placed %u: (%d, %d)", placing, lights[placing].coordinates.x, lights[placing].coordinates.y);
}

/* get placement of id2 relative to id1 */
i32 get_placement(light *lights, u32 id1, u32 id2)
{
    u32 p = 0;
    for( ; p < PLACEMENT_COUNT; p++) {
        if(lights[id1].placements[p] == id2)
            break;
    }
    return(p);
}

/* NOTE(josh): share_id1, is "curr_id", share_id2 is "share", i.e. the return value from get_light_pair_shared_connection */
void place_pair(light *lights, u32 highest_id, u32 id1, u32 id2, u32 share_id1, u32 share_id2)
{
    /* if neither placed, can place arbitrarily, I choose to the right and above */
    if(!lights[id1].placed && !lights[id2].placed) {
        place(lights, highest_id, share_id1, id1, PLACEMENT_RIGHT);
        place(lights, highest_id, share_id1, id2, PLACEMENT_ABOVE);
        place(lights, highest_id, id1, share_id2, PLACEMENT_ABOVE);
        return;
    }

    /* id1 is already placed, so figure out it's placement relative to share_id1,
     * and place id2 accordingly (have to check spots for if an id already 
     * exists there ofc) */
    if(lights[id1].placed && !lights[id2].placed) {
        i32 id1_placement = get_placement(lights, share_id1, id1);
        switch(id1_placement) {
            case PLACEMENT_LEFT:
            case PLACEMENT_RIGHT:
            {
                /* check if above is available */
                if(lights[share_id1].placements[PLACEMENT_ABOVE] == 0) {
                    place(lights, highest_id, share_id1, id2, PLACEMENT_ABOVE);
                    place(lights, highest_id, id1, share_id2, PLACEMENT_ABOVE);
                }
                else {
                    assert(lights[share_id1].placements[PLACEMENT_BELOW] == 0);
                    place(lights, highest_id, share_id1, id2, PLACEMENT_BELOW);
                    place(lights, highest_id, id1, share_id2, PLACEMENT_BELOW);
                }
            } break;
            case PLACEMENT_BELOW:
            case PLACEMENT_ABOVE:
            { 
                /* check if left is available */
                if(lights[share_id1].placements[PLACEMENT_LEFT] == 0) {
                    place(lights, highest_id, share_id1, id2, PLACEMENT_LEFT);
                    place(lights, highest_id, id1, share_id2, PLACEMENT_LEFT);
                }
                else {
                    assert(lights[share_id1].placements[PLACEMENT_RIGHT] == 0);
                    place(lights, highest_id, share_id1, id2, PLACEMENT_RIGHT);
                    place(lights, highest_id, id1, share_id2, PLACEMENT_RIGHT);
                }
            } break;
            default:
            { 
                log_error("get_placement(%u, %u) = %u", share_id1, id1, id1_placement);
                assert(0);
            } break;
        }
        return;
    }

    /* same as above case, but id2 is already placed instead of id1 */
    if(!lights[id1].placed && lights[id2].placed) {
        i32 id2_placement = get_placement(lights, share_id1, id2);
        switch(id2_placement) {
            case PLACEMENT_LEFT:
            case PLACEMENT_RIGHT:
            {
                /* check if above is available */
                if(lights[share_id1].placements[PLACEMENT_ABOVE] == 0) {
                    place(lights, highest_id, share_id1, id1, PLACEMENT_ABOVE);
                    place(lights, highest_id, id2, share_id2, PLACEMENT_ABOVE);
                }
                else {
                    assert(lights[share_id1].placements[PLACEMENT_BELOW] == 0);
                    place(lights, highest_id, share_id1, id1, PLACEMENT_BELOW);
                    place(lights, highest_id, id2, share_id2, PLACEMENT_BELOW);
                }
            } break;
            case PLACEMENT_BELOW:
            case PLACEMENT_ABOVE:
            { 
                /* check if left is available */
                if(lights[share_id1].placements[PLACEMENT_LEFT] == 0) {
                    place(lights, highest_id, share_id1, id1, PLACEMENT_LEFT);
                    place(lights, highest_id, id2, share_id2, PLACEMENT_LEFT);
                }
                else {
                    assert(lights[share_id1].placements[PLACEMENT_RIGHT] == 0);
                    place(lights, highest_id, share_id1, id1, PLACEMENT_RIGHT);
                    place(lights, highest_id, id2, share_id2, PLACEMENT_RIGHT);
                }
            } break;
            default:
            { 
                log_error("get_placement(%u, %u) = %u", share_id1, id2, id2_placement);
                assert(0);
            } break;
        }
        return;
    }

    /* both placed */
    if(lights[id1].placed && lights[id2].placed) {
        i32 id1_placement = get_placement(lights, share_id1, id1);
        place(lights, highest_id, id2, share_id2, id1_placement);
        return;
    }

    assert(0);
}

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);
	
	light *lights = (light *)arena_get_end(main_arena);

	u32 highest_id = 0;
	b32 dash_found = false;
	u32 id = 0;
	u32 number = 0;
	u32 connection = 0;
	while(*file_contents) {
		switch(*file_contents)
		{
			/* newline: always \r\n on windows apparently */
			case '\r': {
				/* same stuff as when a comma is found */
				assert(dash_found);
				lights[id].connections[connection] = number;
				number = 0;
				connection++;
				lights[id].connection_count = connection;

				/* then the '\r' specific stuff */
				file_contents++; /* get past the \n */
				connection = 0;
				dash_found = false;
				print_light(lights, id);
			} break;
			case '-': {
				assert(!dash_found);
				dash_found = true;
				id = number;
				if(id > highest_id) {
					/* resize lights array, NOTE(josh): lights[0] won't store anything, 
					 * maybe it can be resereved for a special purpose or something */
					if(highest_id)
						pop_array(main_arena, light, highest_id + 1);
					highest_id = id;
					push_array(main_arena, light, id + 1);
				}
				/* 0 is a sentinel value for "no connection", since ID's start at 1 */
				lights[id].connections[0] = 0;
				lights[id].connections[1] = 0;
				lights[id].connections[2] = 0;
				lights[id].connections[3] = 0;
				lights[id].placements[0] = 0;
				lights[id].placements[1] = 0;
				lights[id].placements[2] = 0;
				lights[id].placements[3] = 0;
				/* set coordinates to something it'll never actually be for input for this light... yeah... */
				lights[id].coordinates.x = -1000000000;
				lights[id].coordinates.y = -1000000000;
				lights[id].queued = false;
				lights[id].placed = false;
				number = 0;
			} break;
			case ',': {
				assert(dash_found);
				lights[id].connections[connection] = number;
				number = 0;
				connection++;
			} break;
			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9': {
				number = number * 10 + (*file_contents - 0x30);
			} break;
			default: {
				log_error("unexpected char encountered during parse: '%c'", *file_contents);
				assert(0);
			} break;
		}
		file_contents++;
	}

	/* expand listing so that every light lists every connection it has, rather than the non-explicit, limited input list */
	/* for each light, check if that light's connections also list that light as a connection, if not, make it so */
	u32 light_id;
	for(light_id = 1; light_id <= highest_id; light_id++) {
		/* for each of this light's connections */
		u32 connection_index;
		for(connection_index = 0; connection_index < lights[light_id].connection_count; connection_index++) {
			u32 connection_id = lights[light_id].connections[connection_index];
			/* check if light @ light_id is in light @ connection_id's connections list */
			u32 c; /* "inner" connection index */
			for(c = 0; c < lights[connection_id].connection_count; c++) {
				if(lights[connection_id].connections[c] == light_id)
					break; /* light_id was found in connection_id's connection list, nothing to do here */
			}
			if(c == lights[connection_id].connection_count) {
				/* light_id was not found in connection_id's connection list, so add it */
				lights[connection_id].connections[lights[connection_id].connection_count] = light_id;
				lights[connection_id].connection_count++;
			}
		}
	}

	log_trace("lights after list expansion:");
	for(light_id = 1; light_id <= highest_id; light_id++) {
		print_light(lights, light_id);
	}

	u32 queue_start = 0;
	u32 *lights_id_queue = push_array_zero(main_arena, u32, highest_id + 1);
	lights_id_queue[0] = 1; /* id 1 is first light in queue */
	u32 queue_end   = 1;

	/* initialize light 1's coords to (0, 0), all other
	 * light coordinates will be built off that origin */
	lights[1].coordinates.x = 0;
	lights[1].coordinates.y = 0;
	lights[1].queued = true;
	lights[1].placed = true;

	while(lights_id_queue[queue_start] != 0) {
		u32 curr_id = lights_id_queue[queue_start];

		/* for each pair of curr_id's connection, check which share 
		 * any connections other than curr_id, and place appropriately */
		for(u32 conn1 = 0; conn1 < lights[curr_id].connection_count; conn1++) {

			/* add connection to the queue, if it hasn't been queued already */
			if(!(lights[lights[curr_id].connections[conn1]].queued)) {
				lights_id_queue[queue_end] = lights[curr_id].connections[conn1];
				lights[lights[curr_id].connections[conn1]].queued = true;
				queue_end++;
			}

			/* check pairs that this connection is in */
			for(u32 conn2 = 0; conn2 < lights[curr_id].connection_count; conn2++) {
				u32 share = 
					get_light_pair_shared_connection(lights, highest_id, lights[curr_id].connections[conn1], lights[curr_id].connections[conn2], curr_id);
				if(share) 
					place_pair(lights, highest_id, lights[curr_id].connections[conn1], lights[curr_id].connections[conn2], curr_id, share);
			}
		}

		queue_start++; /* go to next light in queue */

		/* it should be impossible for >= highest_id lights to be enqueued,
		 * since each only gets enqueued once, then + 1 for the queue element that = 0 @ the end, to signal the loop to end */
		assert(queue_start <= highest_id); 
	}

    /* find righmost, leftmost, uppermost, lowermost coordinates, by scanning light's list */
    i32 right = 0;
    i32 left = 0;
    i32 top = 0;
    i32 bottom = 0;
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
