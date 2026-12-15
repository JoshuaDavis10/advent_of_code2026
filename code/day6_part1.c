/* sets up aoc main as entry point, and provides all the functions that call windows stuff */
#include <common.c>

#define input_filepath "data/ex_day6.txt"

typedef struct {
	i64 x; 
	i64 y; 
} coordinate;

typedef struct {
	u64 connections[4];
	coordinate coordinates;
	u32 connection_count;
	b32 queued;
	b32 placed;
} light;

/* XXX: debug, delete */
void print_light(light *lights, u64 id)
{
	log_trace("%llu-%llu,%llu,%llu,%llu (connection count: %u)", 
			   id,
		       lights[id].connections[0],
		       lights[id].connections[1],
		       lights[id].connections[2],
		       lights[id].connections[3],
			   lights[id].connection_count);
}

u64 get_light_pair_shared_connection(light *lights, u64 highest_id, u64 id1, u64 id2, u64 other_shared_id)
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

/* NOTE(josh): share_id1, is "curr_id", share_id2 is "share", i.e. the return value from get_light_pair_shared_connection */
void place_pair(light *lights, u64 highest_id, u64 id1, u64 id2, u64 share_id1, u64 share_id2)
{
	/* XXX: this function is so bad... oh my goodness, it's so bad, we need some more utility functions or 
	 * primitives of some sort to make this easier... maybe connections needs to store relative position like above or below, or
	 * right or left, idk. geez this is horrible, it's not even a hard algorithm, it's just the code is horrific to write. */

	log_trace("\t\tpair: %llu, %llu - share 1: %llu, share 2: %llu", id1, id2, share_id1, share_id2);

	/* both of them are already placed, trivial */
	if(lights[id1].placed && lights[id2].placed)
		return;

	/* id1 and shared placed, id2's placement is trivial, just not easy to write code for LOL */
	u64 place = 0;
	u64 placed = 0;
	b32 one_is_already_placed = false;
	if(lights[id1].placed && lights[share_id2].placed) {
		one_is_already_placed = true;
		place = id2;
		placed = id1;
	}

	/* id2 and shared placed, id1's placement is trivial, just not easy to write code for LOL */
	if(lights[id2].placed && lights[share_id2].placed) {
		one_is_already_placed = true;
		place = id1;
		placed = id2;
	}

	if(one_is_already_placed) {
		i64 diffx = lights[share_id1].coordinates.x - lights[share_id2].coordinates.x;
		i64 diffy = lights[share_id1].coordinates.y - lights[share_id2].coordinates.y;

		
		/* 1X
		 * X2
		 */
		if(diffx == -1 && diffy == -1) {
			/* 'placed' is below share_id1, so place 'place' to the rigth of share_id1 */
			if(lights[share_id1].coordinates.x - lights[placed].coordinates.x == 0) {
				lights[place].coordinates.x = lights[share_id1].coordinates.x + 1;
				lights[place].coordinates.y = lights[share_id1].coordinates.y;
			}
			/* 'placed' is to the right of share_id1, so place 'place' below share_id1 */
			else {
				lights[place].coordinates.x = lights[share_id1].coordinates.x;
				lights[place].coordinates.y = lights[share_id1].coordinates.y + 1;
			}
		}

		/* 2X
		 * X1
		 */
		if(diffx == 1 && diffy == 1) {
			/* 'placed' is above share_id1, so place 'place' to the left of share_id1 */
			if(lights[share_id1].coordinates.x - lights[placed].coordinates.x == 0) {
				lights[placed].coordinates.x = lights[share_id1].coordinates.x - 1;
				lights[placed].coordinates.y = lights[share_id1].coordinates.y;
			}
			/* 'placed' is to the left of share_id1, so place 'place' above share_id1 */
			else {
				lights[placed].coordinates.x = lights[share_id1].coordinates.x;
				lights[placed].coordinates.y = lights[share_id1].coordinates.y - 1;
			}
		}

		/* X1
		 * 2X
		 */
		if(diffx == 1 && diffy == -1) {
			/* 'placed' is below share_id1, so place 'place' to the left of share_id1 */
			if(lights[share_id1].coordinates.x - lights[placed].coordinates.x == 0) {
				lights[placed].coordinates.x = lights[share_id1].coordinates.x - 1;
				lights[placed].coordinates.y = lights[share_id1].coordinates.y;
			}
			/* 'placed' is to the left of share_id1, so place 'place' below share_id1 */
			else {
				lights[placed].coordinates.x = lights[share_id1].coordinates.x;
				lights[placed].coordinates.y = lights[share_id1].coordinates.y + 1;
			}
		}

		/* X2
		 * 1X
		 */
		if(diffx == -1 && diffy == 1) {
			/* 'placed' is above share_id1, so place 'place' to the right of share_id1 */
			if(lights[share_id1].coordinates.x - lights[placed].coordinates.x == 0) {
				lights[placed].coordinates.x = lights[share_id1].coordinates.x + 1;
				lights[placed].coordinates.y = lights[share_id1].coordinates.y;
			}
			/* 'placed' is to the right of share_id1, so place 'place' above share_id1 */
			else {
				lights[placed].coordinates.x = lights[share_id1].coordinates.x;
				lights[placed].coordinates.y = lights[share_id1].coordinates.y - 1;
			}
		}

		log_trace("%s - %llu: coords = (%lld, %lld)", __FUNCTION__, place, lights[place].coordinates.x, lights[place].coordinates.y);
		lights[place].placed = true;
		return;
	}

	/* XXX: what if one is placed, but the share_id1 is not...? BRUH, a whole other set of cases, yay... */

	/* neither placed case - because of the way the pairs are iterated through, if neither have 
	 * been placed, then no pairs have been placed, so we place them arbitrarily */
	lights[id1].coordinates.x = lights[share_id1].coordinates.x + 1; /* place to the right */
	lights[id2].coordinates.y = lights[share_id1].coordinates.y + 1; /* place above */
	log_trace("%s - %llu: coords = (%lld, %lld)", __FUNCTION__, id1, lights[id1].coordinates.x, lights[id1].coordinates.y);
	log_trace("%s - %llu: coords = (%lld, %lld)", __FUNCTION__, id2, lights[id2].coordinates.x, lights[id2].coordinates.y);
	lights[id1].placed = true;
	lights[id2].placed = true;
}

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);
	
	light *lights = (light *)arena_get_end(main_arena);

	u64 highest_id = 0;
	b32 dash_found = false;
	u64 id = 0;
	u64 number = 0;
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
				/* 0 out coordinates for this light */
				lights[id].coordinates.x = 0;
				lights[id].coordinates.y = 0;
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
	u64 light_id;
	for(light_id = 1; light_id <= highest_id; light_id++) {
		log_trace("light: %llu", light_id);
		/* for each of this light's connections */
		u64 connection_index;
		for(connection_index = 0; connection_index < lights[light_id].connection_count; connection_index++) {
			u64 connection_id = lights[light_id].connections[connection_index];
			log_trace("\tconnection: %llu (id: %llu)", connection_index, connection_id);
			/* check if light @ light_id is in light @ connection_id's connections list */
			u64 c; /* "inner" connection index */
			for(c = 0; c < lights[connection_id].connection_count; c++) {
				log_trace("\t\tc: %llu (id: %llu)", c, lights[connection_id].connections[c]);
				if(lights[connection_id].connections[c] == light_id)
					break; /* light_id was found in connection_id's connection list, nothing to do here */
			}
			if(c == lights[connection_id].connection_count) {
				/* light_id was not found in connection_id's connection list, so add it */
				log_trace("\t\tadding %llu to %llu's connection list", light_id, connection_id);
				lights[connection_id].connections[lights[connection_id].connection_count] = light_id;
				lights[connection_id].connection_count++;
			}
		}
	}

	log_trace("lights after list expansion:");
	for(light_id = 1; light_id <= highest_id; light_id++) {
		print_light(lights, light_id);
	}

	u64 queue_start = 0;
	u64 *lights_id_queue = push_array_zero(main_arena, u64, highest_id + 1);
	log_trace("lights: 0x%p", lights);
	log_trace("lights_id_queue: 0x%p", lights_id_queue);
	log_trace("lights + highest_id + 1: 0x%p", lights + highest_id + 1);
	lights_id_queue[0] = 1; /* id 1 is first light in queue */
	u64 queue_end   = 1;

	/* initialize light 1's coords to (0, 0), all other
	 * light coordinates will be built off that origin */
	lights[1].coordinates.x = 0;
	lights[1].coordinates.y = 0;
	lights[1].queued = true;
	lights[1].placed = true;

	while(lights_id_queue[queue_start] != 0) {
		u64 curr_id = lights_id_queue[queue_start];

		/* for each pair of curr_id's connection, check which share 
		 * any connections other than curr_id, and place appropriately */
		log_trace("curr_id: %llu (queue_start: %llu, queue_end: %llu)", curr_id, queue_start, queue_end);
		for(u32 conn1 = 0; conn1 < lights[curr_id].connection_count; conn1++) {

			/* add connection to the queue, if it hasn't been queued already */
			if(!(lights[lights[curr_id].connections[conn1]].queued)) {
				log_trace("\tqueueing: %llu", lights[curr_id].connections[conn1]);
				lights_id_queue[queue_end] = lights[curr_id].connections[conn1];
				lights[lights[curr_id].connections[conn1]].queued = true;
				queue_end++;
			}

			/* check pairs that this connection is in */
			for(u32 conn2 = 0; conn2 < lights[curr_id].connection_count; conn2++) {
				u64 share = 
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

	return(0);
}
