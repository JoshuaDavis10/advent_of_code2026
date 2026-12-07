/* include/day5.c, all the stuff day 5 part 1 and day 5 part 2 have in commin:
 * - button types enum
 * - button struct 
 * - token_to_button()
 * - do_button()
 */
#include <day5.c>

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 sum = 0;

	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);

	/* tokenize the file */
	u64 token_count;
	token *toks = tokenize(main_arena, file_contents, filesize, &token_count);

	/* turn the tokens into buttons */
	button *buttons = push_array(main_arena, button, token_count);
	u64 t = 0;
	for( ; t < token_count; t++) { 
		assert(token_to_button(toks[t], (buttons + t)));	
	}
	u64 button_count = token_count;

	/* 10000 possilbe numbers at most, because numbers with more than 4 digits aren't even allowed */
	b32 hash_table[10000] = {0};

	/* there can't be more than 10000 possible numbers, cuz 4 digit limit */
	u64 *unique_numbers = push_array(main_arena, u64, 10000);

	/* initial chunk is just the number 0 */
	u64 chunk_offset = 0;
	u64 chunk_size = 1;
	unique_numbers[0] = 0;

	/* for each chunk... until no more possible numbers can be generated */
	for(;;) {

		log_trace("Chunk: offset = %llu, size = %llu", chunk_offset, chunk_size);
		/* unique numbers found in this chunk */
		u64 unique_numbers_found = 0; 

		/* try every number in the chunk */
		for(u64 n = 0 ; n < chunk_size; n++) {
			/* try every button on the current number 'n' */
			for(u64 b = 0; b < button_count; b++) {
				/* use the button on the number */
				u64 result = do_button(unique_numbers[chunk_offset + n], buttons[b]);
				if(result >= 10000)
					continue;

				/* figure out if the number is unique */
				if(hash_table[result]) { /* do nothing */ }
				else {
					hash_table[result] = true;
					/* add the new unique number to the "next" chunk */
					unique_numbers[chunk_offset + chunk_size + unique_numbers_found] = result;
					unique_numbers_found++;

					log_trace("\tFound unique number %llu (Button: '%s' used on number: %llu)", 
			                  result, toks[b].data, unique_numbers[chunk_offset + n]);

					/* add the unique number to the solution (the solution is just the sum of all the unique numbers) */	
					sum += result;
				}
			}
		}

		/* go to next chunk, and adjust chunk size based on the number of unique numbers we generated from current chunk */
		chunk_offset += chunk_size;
		chunk_size = unique_numbers_found;

		/* if we didn't find any unique 4 digit numbers this chunk, then we're done */
		if(chunk_size == 0)
			break;
	}

	log_info("Solution: %llu", sum);
	return(0);
}
