/* NOTE(josh): all the code that day4_part1.c and day4_part2.c both use is in this file. */

/* sets up aoc main as entry point, and provides all the functions that call windows stuff */
#include <common.c>

#define input_filepath "data/day4.txt"

typedef struct {
	u64 length;
	char *data;
} barcode;

/* Step 2b */
void make_instructions(char *instructions, u64 first_char_pos, barcode bar, u64 instructions_count)
{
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
