/* sets up aoc main as entry point, and provides all the functions that call windows stuff */
#include <common.c>

#define input_filepath "data/day4.txt"

typedef struct {
	u64 length;
	char *data;
} barcode;

/* Step 2b */
char *make_instructions(arena *memory, u64 first_char_pos, barcode bar, u64 instructions_count)
{
	char *instructions = push_array(memory, char, instructions_count + 1);
	u64 c = 0;
	/* fill everything before first char with '?' */
	for( ; c < first_char_pos % instructions_count; c++)
		/* '?' is a wildcard and try_instructions() will sub in chars for '?' as chars match up with the '?' slots */
		instructions[c] = '?'; 

	instructions[first_char_pos % instructions_count] = bar.data[first_char_pos];
	c++;

	/* everything after "first char" should just be exactly what immediately follows it in 
	 * the actual barcode */
	for( ; c < instructions_count; c++) 
		instructions[c] = bar.data[first_char_pos + c - (first_char_pos % instructions_count)];

	instructions[instructions_count] = '\0'; /* null terminate, for trace logging */
	log_trace("%s - made instructions: '%s'\tparameters - first_char_pos: %llu, bar.data: %s, instructions_count: %llu",
		      __FUNCTION__, instructions, first_char_pos, bar.data, instructions_count);

	return(instructions);
}

/* Step 2c */
b32 try_instructions(char *instructions, u64 instructions_count, barcode bar)
{
	u64 offset = 0;
	while(1) {
		u64 inst = 0;
		for( ; inst < instructions_count; inst++) {
			if(inst + offset >= bar.length) /* sliding the instruction stream may go off edge of barcode */
				break;
			if(bar.data[inst + offset] == '?') { } /* do nothing, this counts as a match cuz anything can go in a '?' */ 
			if(instructions[inst] == '?' && bar.data[inst + offset] != '?') {
				/* this counts as a match, but now the instruction in this slot HAS to match the corresponding barcode character */
				instructions[inst] = bar.data[inst + offset]; 
			}
			if(instructions[inst] != '?' && bar.data[inst + offset] != '?') {
				/* mismatch between instruction stream and barcode, so the stream failed */
				if(instructions[inst] != bar.data[inst + offset]) {
					log_trace("mismatched chars: '%c' (instructions[%llu]) and '%c' (bar.data[%llu])", 
						      instructions[inst], inst, bar.data[inst + offset], inst + offset);
					log_trace("%s - instruction stream: '%s' failed against barcode: '%s'", __FUNCTION__, instructions, bar.data);
					return(false);
				}
			}
		}
		offset += instructions_count;
		if(offset > bar.length)
			break;
	}
	
	log_trace("%s - instruction stream: '%s' succeeded against barcode: '%s'", __FUNCTION__, instructions, bar.data);
	return(true);
}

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
		u64 instructions_count = 1;
		char *instructions = push_array(main_arena, char, 1);

		/* Step 1 */
		/* find first char in the barcode that isn't a '?' */
		u64 c = 0;
		for( ; c < b.length; c++) {
			if(b.data[c] != '?') {
				instructions[0] = b.data[c]; 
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
			/* pop the instructions from the last loop iteration,
			 * so that make_instructions() can push onto the arena */
			pop_array(main_arena, char, instructions_count); 

			/* Step 2b */
			char *instructions = make_instructions(main_arena, c, b, instructions_count);

			/* Step 2c */
			if(try_instructions(instructions, instructions_count, b)) {
				total_instructions += instructions_count;
				pop_array(main_arena, char, instructions_count + 1); /* pop the instructions off the arena */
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
	}
		
	log_info("Solution: %llu", total_instructions);
	
	return(0);
}
