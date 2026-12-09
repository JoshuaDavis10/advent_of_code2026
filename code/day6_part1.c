/* sets up aoc main as entry point, and provides all the functions that call windows stuff */
#include <common.c>

#define input_filepath "data/ex_day6.txt"

typedef struct {
	u64 id;
	u64 connections[4];
} light;

/* XXX: debug, delete */
void print_light(light l)
{
	log_trace("%llu-%llu,%llu,%llu,%llu", 
		       l.id,
		       l.connections[0],
		       l.connections[1],
		       l.connections[2],
		       l.connections[3]);
}

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);
	
	light *lights = (light *)arena_get_end(main_arena);

	u64 lights_count = 0;
	b32 dash_found = false;
	u64 id = 0;
	u32 connection = 0;
	while(*file_contents) {
		switch(*file_contents)
		{
			/* newline: always \r\n on windows apparently */
			case '\r': {
				/* same stuff as when a comma is found */
				assert(dash_found);
				lights[lights_count].connections[connection] = id;
				id = 0;
				connection++;

				/* then the '\r' specific stuff */
				file_contents++; /* get past the \n */
				connection = 0;
				dash_found = false;
				print_light(lights[lights_count]);
				lights_count++;
			} break;
			case '-': {
				assert(!dash_found);
				dash_found = true;
				light *l = push_struct(main_arena, light);
				l->id = id;
				/* 0 is a sentinel value for "no connection", since ID's start at 1 */
				l->connections[0] = 0;
				l->connections[1] = 0;
				l->connections[2] = 0;
				l->connections[3] = 0;
				id = 0;
			} break;
			case ',': {
				assert(dash_found);
				lights[lights_count].connections[connection] = id;
				id = 0;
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
				id = id * 10 + (*file_contents - 0x30);
			} break;
			default: {
				log_error("unexpected char encountered during parse: '%c'", *file_contents);
				assert(0);
			} break;
		}
		file_contents++;
	}

	log_debug("lights count: %llu", lights_count);

	/* TODO: next step, 'collapse' the list by:
	 * for each light, look at it's connections
	 * - if any of it's connections don't have IT as 
	 *   a connection, add it as a connection to that light
	 *   if that makes sense. That way each light
	 *   actually stores ALL of it's connections (cuz
	 *   the input file does not have this out of the box,
	 *   for whatever reason), some of the lights don't 
	 *   even have a listing in the inputs, so you'll even have 
	 *   CREATE those in the first place */

	return(0);
}
