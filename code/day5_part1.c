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

	/* "hash table". cheating a bit, but the largest possible number is "999" in the example input and in actual input, because
	 * only 3 button presses are allowed, so we only need a 1000 entry hash table. the table just stores a boolean for whether
	 * or not that number has been calculated by a button combo yet. */
	b32 hash_table[1000] = {0};

	/* try every 1-button combination */
	u64 button_count = token_count;
	u64 first  = 0;
	u64 second = 0;
	u64 third  = 0;
	u64 result = 0;
	for(first = 0; first < button_count; first++) {
		result = 0;
		result = do_button(result, buttons[first]);

		/* has number been calculated by a previous button combo ? */
		if(hash_table[result]) { /* do nothing */ }
		else {
			hash_table[result] = true;
			log_trace("Button %s: Result = %llu", toks[first].data, result);
			sum += result;
		}
	}

	/* try every 2-button combination */
	for(first = 0; first < button_count; first++) {
		for(second = 0; second < button_count; second++) {
			result = 0;
			result = do_button(result, buttons[first]);
			result = do_button(result, buttons[second]);

			/* has number been calculated by a previous button combo ? */
			if(hash_table[result]) { /* do nothing */ }
			else {
				hash_table[result] = true;
				log_trace("Buttons %s%s: Result = %llu", toks[first].data, toks[second].data, result);
				sum += result;
			}
		}
	}

	/* try every 3-button combination */
	for(first = 0; first < button_count; first++) {
		for(second = 0; second < button_count; second++) {
			for(third = 0; third < button_count; third++) {
				result = 0;
				result = do_button(result, buttons[first]);
				result = do_button(result, buttons[second]);
				result = do_button(result, buttons[third]);

				/* has number been calculated by a previous button combo ? */
				if(hash_table[result]) { /* do nothing */ }
				else {
					hash_table[result] = true;
					log_trace("Buttons %s%s%s: Result = %llu", toks[first].data, toks[second].data, toks[third].data, result);
					sum += result;
				}
			}
		}
	}

	log_info("Solution: %llu", sum);
	return(0);
}
