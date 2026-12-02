/* include/day1.c, all the stuff day 1 part 1 and day 1 part 2 have in common:
 * - id_instance struct definition
 * - g_hash_table
 * - id_hash_table_update() 
 * - id_hash_table_print()
 * - parse_input() */
#include <day1.c> 

#define MAX_U64 0xFFFFFFFFFFFFFFFFULL

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	parse_input(main_arena);
	id_hash_table_print();

	/* determine 3 least common id's by iterating through hash table */
	/* [0] = lowest count, [1] = 2nd lowest count, [2] = 3rd lowest count */
	id_instance least_common_ids[3];
	least_common_ids[0].count = MAX_U64;
	least_common_ids[1].count = MAX_U64;
	least_common_ids[2].count = MAX_U64;

	u64 entry = 0;
	for( ; entry < ID_HASH_TABLE_ENTRY_COUNT; entry++) {
		id_instance *instance = g_hash_table[entry];
		while(instance) {
			u64 count = instance->count;

			/* if it's the lowest so far, put it in the [0] slot, and shift everything down */
			if(count <= least_common_ids[0].count) {
				least_common_ids[2] = least_common_ids[1];
				least_common_ids[1] = least_common_ids[0];
				least_common_ids[0] = *instance;
			}
			/* if it's the 2nd lowest so far, put it in the [1] slot, and shift everything down */
			else if(count <= least_common_ids[1].count) {
				least_common_ids[2] = least_common_ids[1];
				least_common_ids[1] = *instance;
			}
			/* if it's the 3rd lowest so far, put it in the [2] slot */
			else if(count <= least_common_ids[2].count) {
				least_common_ids[2] = *instance;
			}
			instance = instance->next;
		}
	}

	log_debug("3 Least Common IDs: %llu, %llu, %llu", least_common_ids[0].id, least_common_ids[1].id, least_common_ids[2].id);

	u64 solution = least_common_ids[0].id * least_common_ids[1].id * least_common_ids[2].id;
	log_info("Solution: %llu", solution);

	return(0);
}
