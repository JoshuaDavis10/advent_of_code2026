/* include/day4.c, all the stuff day 4 part 1 and day 4 part 2 have in common:
 * - barcode struct
 * - make_instructions()
 * - try_instructions()
 */
#include <day4.c>

/* entry point, called by either main() or mainCRTStartup() in include/common.c */
i32 aoc_main(i32 argc, char **argv, arena *main_arena)
{
	u64 total_instructions = 0;

	u64 filesize;
	char *file_contents = get_file_contents(main_arena, input_filepath, &filesize);

	/* parse file contents into 1 big barcode,
	 * so basically copy everything into a buffer, and
	 * skip '\r' and '\n' */
	barcode b; 
	b.data = push_array(main_arena, char, filesize);
	b.length = 0;
	while(*file_contents) {
		switch(*file_contents)
		{
			case '\r': case '\n':
			{
				/* do nothing */
			} break;
			case 'r':
			case 'o':
			case 'y':
			case 'g':
			case 'b':
			case 'v':
			case '?':
			{
				b.data[b.length] = *file_contents;
				b.length++;
			} break;
			default:
			{
				log_error("invalid character in input stream: '%c' (0x%.2x)", *file_contents, *file_contents);
				assert(0);
			} break;
		}
		file_contents++;
	}
	b.data[b.length] = '\0';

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
		total_instructions = 1;
	}
	else {
		/* Step 2 */
		/* try an instruction stream of each possible length */
		while(instructions_count < b.length) {

			/* Step 2b */
			make_instructions(instructions, c, b, instructions_count);

			/* Step 2c */
			if(try_instructions(instructions, instructions_count, b)) {
				total_instructions = instructions_count;
				break; /* stop trying instruction streams, we found the right one */
			}
			instructions_count++;
		}
	}

	/* (Step 2a) */
	/* if we made it here, then there's no "short" instruction stream for this barcode, 
	 * we just have to literally send the entire barcode as the instruction stream */
	if(instructions_count == b.length) {
		total_instructions = b.length;
	}
		
	log_info("Solution: %llu", total_instructions);
	
	return(0);
}
