/* include/day1.c, all the stuff day 1 part 1 and day 1 part 2 have in common:
 * - id_instance struct definition
 * - g_hash_table
 * - id_hash_table_update() 
 * - id_hash_table_print()
 * - parse_input() */
#include <day1.c> 

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	parse_input(main_arena);
	id_hash_table_print();

	/* determine 3 most common id's by iterating through hash table */
	/* [0] = highest count, [1] = 2nd highest count, [2] = least high count */
	id_instance most_common_ids[3] = {0};

	u64 entry = 0;
	for( ; entry < ID_HASH_TABLE_ENTRY_COUNT; entry++) {
		id_instance *instance = g_hash_table[entry];
		while(instance) {
			u64 count = instance->count;

			/* if it's the highest so far, put it in the [0] slot, and shift everything down */
			if(count >= most_common_ids[0].count) {
				most_common_ids[2] = most_common_ids[1];
				most_common_ids[1] = most_common_ids[0];
				most_common_ids[0] = *instance;
			}
			/* if it's the 2nd highest so far, put it in the [1] slot, and shift everything down */
			else if(count >= most_common_ids[1].count) {
				most_common_ids[2] = most_common_ids[1];
				most_common_ids[1] = *instance;
			}
			/* if it's the 3rd highest so far, put it in the [2] slot */
			else if(count >= most_common_ids[2].count) {
				most_common_ids[2] = *instance;
			}
			instance = instance->next;
		}
	}

	log_debug("Top 3 IDs: %llu, %llu, %llu", most_common_ids[0].id, most_common_ids[1].id, most_common_ids[2].id);

	u64 solution = most_common_ids[0].id * most_common_ids[1].id * most_common_ids[2].id;
	log_info("Solution: %llu", solution);

	return(0);
}
