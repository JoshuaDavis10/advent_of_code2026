/* sets up aoc main as entry point, and provides all the functions that call windows stuff */
#include <common.c>

#define input_filepath "data/day5.txt"

enum {
	BUTTON_TYPE_NUMBER,
	BUTTON_TYPE_MULTIPLY,
	BUTTON_TYPE_DIVIDE,
	BUTTON_TYPE_OCTAL,
	BUTTON_TYPE_BACKSPACE,
	BUTTON_TYPE_REPLACE,
	BUTTON_TYPE_COUNT
};

typedef struct {
	i32 type;
	u8 val1;
	u8 val2;
} button;

/* generate a button struct from a string (token) */
b32 token_to_button(token t, button *b) {

	b->type = BUTTON_TYPE_COUNT;
	b->val1 = 0;
	b->val2 = 0;

	/* [N] */
	if(t.length == 3) {
		debug_assert(t.data[0] == '[');
		debug_assert(t.data[1] >= 0x30);
		debug_assert(t.data[1] <= 0x39);
		debug_assert(t.data[2] == ']');

		b->type = BUTTON_TYPE_NUMBER;
		b->val1 = t.data[1] - 0x30;

		log_debug("%s - Token: '%s' -> Button: type = %d, val1 = %u, val2 = %u", 
			__FUNCTION__, t.data, b->type, b->val1, b->val2);
		return(true);
	}

	/* [*N] or [/N] */
	if(t.length == 4) {
		debug_assert(t.data[0] == '[');
		debug_assert(t.data[1] == '/' || t.data[1] == '*');
		debug_assert(t.data[2] >= 0x30);
		debug_assert(t.data[2] <= 0x39);
		debug_assert(t.data[3] == ']');

		if(t.data[1] == '*')
			b->type = BUTTON_TYPE_MULTIPLY;
		if(t.data[1] == '/')
		{
			debug_assert(t.data[2] != 0x30); /* avoid division by 0 if we get a [/0], which would be malformed input anyways... */
			b->type = BUTTON_TYPE_DIVIDE;
		}

		b->val1 = t.data[2] - 0x30;

		log_debug("%s - Token: '%s' -> Button: type = %d, val1 = %u, val2 = %u", 
			__FUNCTION__, t.data, b->type, b->val1, b->val2);
		return(true);
	}

	/* [oct] */
	if(t.length == 5) {
		debug_assert(t.data[0] == '[');
		debug_assert(t.data[1] == 'o');
		debug_assert(t.data[2] == 'c');
		debug_assert(t.data[3] == 't');
		debug_assert(t.data[4] == ']');

		b->type = BUTTON_TYPE_OCTAL;

		log_debug("%s - Token: '%s' -> Button: type = %d, val1 = %u, val2 = %u", 
			__FUNCTION__, t.data, b->type, b->val1, b->val2);
		return(true);
	}

	/* [bksp] or [M->N] */
	if(t.length == 6) {
		debug_assert(t.data[0] == '[');
		debug_assert(t.data[5] == ']');

		/* backspace */
		if(t.data[1] == 'b') {
			debug_assert(t.data[2] == 'k');
			debug_assert(t.data[3] == 's');
			debug_assert(t.data[4] == 'p');
			b->type = BUTTON_TYPE_BACKSPACE;

			log_debug("%s - Token: '%s' -> Button: type = %d, val1 = %u, val2 = %u", 
				__FUNCTION__, t.data, b->type, b->val1, b->val2);
			return(true);
		}
		/* -> */
		else if(t.data[2] == '-' && t.data[3] == '>') {
			debug_assert(t.data[1] >= 0x30);
			debug_assert(t.data[1] <= 0x39);
			debug_assert(t.data[4] >= 0x30);
			debug_assert(t.data[4] <= 0x39);
			b->type = BUTTON_TYPE_REPLACE;
			b->val1 = t.data[1] - 0x30;
			b->val2 = t.data[4] - 0x30;

			log_debug("%s - Token: '%s' -> Button: type = %d, val1 = %u, val2 = %u", 
				__FUNCTION__, t.data, b->type, b->val1, b->val2);
			return(true);
		}
		else {
			assert(0);
		}
	}

	log_error("%s - Unexpected length for a button token: %llu", __FUNCTION__, t.length);
	return(false);
}

/* needed by [oct] and [M->N] type buttons 
 * (OCTAL and REPLACE), see do_button() below */
u64 pow10(u64 power)
{
	u64 out = 1;
	while(power) {
		out *= 10;
		power--;
	}
	return(out);
}

/* use button 'b' on number 'number' and return the result */
u64 do_button(u64 number, button b)
{
	switch(b.type)
	{
		case BUTTON_TYPE_NUMBER:
		{
			/* append button's val1 value to the number */
			return(number * 10 + b.val1);
		} break;
		case BUTTON_TYPE_MULTIPLY:
		{
			return(number * b.val1);
		} break;
		case BUTTON_TYPE_DIVIDE:
		{
			/* NOTE(josh): instructions say the divide rounds down, so an integer division works here */
			return(number / b.val1);
		} break;
		case BUTTON_TYPE_OCTAL:
		{
			u64 out = 0;
			u32 digits = 0;
			while(number != 0)
			{
				u64 digit = number % 8;
				out = pow10(digits) * digit  + out;
				number /= 8;
				digits++;
			}
			return(out);
		} break;
		case BUTTON_TYPE_BACKSPACE:
		{
			return(number / 10);
		} break;
		case BUTTON_TYPE_REPLACE:
		{
			u64 out = 0;
			u32 digits = 0;

			/* handle corner case where the number is zero, and there is a replace button that replaces zeroes */
			if(b.val1 == 0 && number == 0) {
				return(b.val2);
			}

			while(number != 0)
			{
				u64 digit = number % 10;
				if(digit == b.val1)
					out = pow10(digits) * b.val2 + out; /* replace the digit with val2, since it matches val1 */
				else
					out = pow10(digits) * digit  + out;
				number /= 10;
				digits++;
			}

			return(out);
		} break;
		case BUTTON_TYPE_COUNT:
		{
			assert(0);
		} break;
		default:
		{
			assert(0);
		} break;
	}
}
