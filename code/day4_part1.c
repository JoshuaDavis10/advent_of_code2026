/* include/day4.c, all the stuff day 4 part 1 and day 4 part 2 have in common:
 * - barcode struct
 * - make_instructions()
 * - try_instructions()
 */
#include <day4.c>

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);

	/* set barcode array to be the next thing allocated on the arena, without actually pushing to the arena,
	 * the actual pushing of a barcode onto the arena will be done when each barcode is parsed. */
	barcode *barcodes = (barcode *)((void *)main_arena + main_arena->used_bytes);
	barcode *curr_barcode;
	u64 curr_barcode_length = 0;
	u64 total_barcodes = 0;
	for(;;) {
		if(*file_contents == 0)
			break;

		/* '\r' at end of line on windows */
		if(*file_contents == '\r') {
			/* null terminate the barcode */
			*file_contents = '\0';
			curr_barcode = push_struct(main_arena, barcode);
			curr_barcode->data = file_contents - curr_barcode_length;
			curr_barcode->length = curr_barcode_length;
			curr_barcode_length = 0;
			total_barcodes++;
			file_contents++; /* move past the '\n' */
		}
		else {
			curr_barcode_length++;
		}
		file_contents++;
	}

	u64 bidx = 0;
	u64 total_instructions = 0;
	for( ; bidx < total_barcodes; bidx++) {
		barcode b = barcodes[bidx];
		char *instructions = push_array(main_arena, char, b.length + 1);
		u64 instructions_count = 1;

		/* Step 1 */
		/* find first char in the barcode that isn't a '?' */
		u64 c = 0;
		for( ; c < b.length; c++) {
			if(b.data[c] != '?') {
				break;
			}
		}

		/* if we made it to the end of the barcode without finding a 
		 * non '?', then, we only need one instruction cuz it's all '?'s */
		if(c >= b.length) {
			total_instructions++;
			continue; /* go to next barcode */
		}

		/* Step 2 */
		/* try an instruction stream of each possible length */
		while(instructions_count < b.length) {

			/* Step 2b */
			make_instructions(instructions, c, b, instructions_count);

			/* Step 2c */
			if(try_instructions(instructions, instructions_count, b)) {
				total_instructions += instructions_count;
				break; /* stop trying instruction streams, we found the right one */
			}
			instructions_count++;
		}

		/* (Step 2a) */
		/* if we made it here, then instructions_count == b.length, so there's no
		 * "short" instruction stream for this barcode, we just have to literally
		 * send the entire barcode as the instruction stream */
		if(instructions_count == b.length) {
			total_instructions += b.length;
		}

		pop_array(main_arena, char, b.length + 1);
	}
		
	log_info("Solution: %llu", total_instructions);
	
	return(0);
}
