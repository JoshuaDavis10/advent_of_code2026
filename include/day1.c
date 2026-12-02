/* NOTE(josh): all the code that day1_part1.c and day1_part2.c both use is in this file. */

/* sets up aoc_main as entry point, and provides all the functions that call windows stuff */
#include <common.c> /* include/common.c */

/* program should be run from root, either directly via ./bin/<program>.exe or via ./scripts/run.bat <program>, otherwise
 * I suppose this absolute path would not work */
#define input_filepath "data/day1.txt"

/* TODO(josh): should be able to write a more generalized hash table, once you've written a specific-purpose one */
/* NOTE(josh): hash table approach, yes I know there's simpler approaches, thought this would be fun, and you know what, it was. */
/* hash table built specifically for this use case */
#define ID_HASH_TABLE_ENTRY_COUNT 300
typedef struct id_instance {
	u64 id;
	u64 count; /* number of times the id has occured in the input */
	struct id_instance *next;
} id_instance;

static id_instance *g_hash_table[ID_HASH_TABLE_ENTRY_COUNT] = {0}; /* table of id_instance linked list */

void id_hash_table_update(u64 id, arena *memory)
{
	/* hash algorithm is literally just modding by the hash table entry count */
	u64 table_index = id % ID_HASH_TABLE_ENTRY_COUNT;

	id_instance *instance = g_hash_table[table_index];
	id_instance *prev = 0;
	while(instance) {
		if(instance->id == id)
			break; /* instance will point to the instance that has 'id' since we are breaking early */
		prev = instance;
		instance = instance->next;
	}

	/* id does not yet have an entry in the hash table, so give it one */
	if(!instance) {
		if(prev) { /* there are other id instances with this hash table index */
			prev->next = push_struct(memory, id_instance);
			prev->next->id = id;
			prev->next->count = 1;
		}
		else { /* this is the first id instance with this hash table index */
			g_hash_table[table_index] = push_struct(memory, id_instance);
			g_hash_table[table_index]->id = id;
			g_hash_table[table_index]->count = 1;
		}
		return;
	}

	/* if we got here, then the hash table did already have an entry for this id, so we just increment count for the instance
	 * that matches this id */
	instance->count++;
}

/* debug: log the hash table */
void id_hash_table_print()
{
	log_debug("Hash Table Contents:");
	u64 entry = 0;
	for( ; entry < ID_HASH_TABLE_ENTRY_COUNT; entry++) {
		log_debug("\tEntry %llu:", entry);
		id_instance *instance = g_hash_table[entry];
		while(instance)
		{
			log_debug("\t\tInstance - ID: %llu, count: %llu", instance->id, instance->count);
			instance = instance->next;
		}
	}
}

void parse_input(arena *memory)
{
	u64 filesize = get_file_size(input_filepath);

	/* + 1 for a zero byte @ end. File parse below ends when a '\0' is encountered */
	char *file_contents = push_array_zero(memory, char, filesize + 1); 
	assert(read_file_into_buffer(input_filepath, file_contents, filesize));


	/* parse the numbers */
	u64 id = 0;
	for(;;)
	{
		switch(*file_contents)
		{
			/* whitespace */
			case ' ': case '\n':
			case '\r': case '\t':
			{
				/* update hash table */
				/* if we parsed multiple back-to-back whitespace chars this codepath will be reached, 
				 * but id will be 0, since no digits wil have been encountered, if that's the case, then we 
				 * want to skip the hash table update */
				if(id != 0) { 
					log_debug("Updating hash table with ID: %llu", id);
					id_hash_table_update(id, memory);
				}
				id = 0;		
			} break;
			/* digits */
			case '0': case '1': case '2': case '3': case '4': 
			case '5': case '6': case '7': case '8': case '9': 
			{
				/* add digit to the id */
				id = id * 10 + (*file_contents - 0x30);
			} break;
			/* done parsing when we hit a 0 byte */
			case 0:
			{
				goto parse_done;
			} break;
			/* anything other than whitespace or digits is a parse error */
			default:
			{
				log_error("Invalid char found during file parse: '%c' (0x%.2x)", *file_contents, *file_contents);
				assert(0);
			} break;
		}
		file_contents++;
	}

parse_done:
	return;
}
