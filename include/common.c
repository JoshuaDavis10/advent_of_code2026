#ifdef _WIN32
#else
#error "This program only compiles for win32"
#endif

#include <stdint.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t  i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef float  f32;
typedef double f64;

typedef uint32_t b32;

#define false 0
#define true  1

#include <win32.c> /* include/win32.c */

/* forward declare entry point, the .c file that includes us will define it */
i32 aoc_main(i32 argc, char **argv, arena *main_arena);

#ifdef AOC_DEBUG_BUILD
i32 main(i32 argc, char **argv)
{
	arena *main_arena = arena_create(0); /* default reservation size */
#else
i32 mainCRTStartup()
{
	arena *main_arena = arena_create(0); /* default reservation size */
	i32 argc;
	char **argv = win32_parse_command_line_args(&argc, main_arena);
#endif

	return(aoc_main(argc, argv, main_arena));
}
